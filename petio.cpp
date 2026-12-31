#include <stdint.h>

#include <machine.h>
#include <memory.h>
#include <flash_filer.h>
#include <pia.h>
#include <via.h>
#include <debugging.h>
#include <pwm_sound.h>

#include "petio.h"

// see http://www.zimmers.net/anonftp/pub/cbm/firmware/computers/pet/PET-Interfaces.txt
// and http://www.6502.org/users/andre/petindex/progmod.html

// device offsets (base is 0xe800)
#define PIA1_OFFSET	0x0010
#define PIA2_OFFSET	0x0020
#define VIA_OFFSET	0x0040

// via port-b
#define VIDEO_RETRACE	0x20

// 1ms internal clock tick
#define TICK_PERIOD	1000

petio::petio(flash_file &tape, sound_sink &sound): _tape(tape), _sound(sound) {
	put(pia1, PIA1_OFFSET);
	put(pia2, PIA2_OFFSET);
	put(via, VIA_OFFSET);
}

void petio::reset() {

	sound_reset();
	pia1.reset();
	pia2.reset();
	via.reset();

	via.register_portb_input_handler([this]() { return _ticks >= 14? VIDEO_RETRACE: 0; });

	if (_timer >= 0)
		_machine->cancel_timer(_timer);

	_timer = _machine->interval_timer(TICK_PERIOD, [this]() { tick(); });
}

// 60Hz is approx 16.67ms. Using 17 ticks @ 1ms = 58.8Hz.
// 0-13 = Active Display (14ms)
// 14-16 = Retrace (3ms)
void petio::tick() {

	pia1.write_cb1(_ticks < 14);

	if (++_ticks == 17)
		_ticks = 0;
}

void petio::write(Memory::address a, uint8_t r) {

	Devices::write(a, r);

	switch (a - VIA_OFFSET) {
	case 0x08:
		sound_frequency(r);
		break;
	case 0x0a:
		sound_octave(r);
		break;
	case 0x0b:
		sound_on_off((r & VIA::ACR_SHIFT_MASK) == VIA::ACR_SO_T2_RATE);
		break;
	}
}

#include "config.h"
#if ROM_SET == series1
#define TXTTAB	0x7a
#define VARTAB	0x7c
#define ARYTAB	0x7e
#define STREND	0x80
#define STAL	0xe3
#define EAL	0xe5
#else
#define TXTTAB	0x28
#define VARTAB	0x2a
#define ARYTAB	0x2c
#define STREND	0x2e
#define STAL	0xc7
#define EAL	0xc9
#endif

bool petio::load_prg() {

	extern Memory memory;

	if (!_tape.more())
		return false;

	uint8_t lo = _tape.read();
	uint8_t hi = _tape.read();
	Memory::address a = lo + (hi << 8);
	while (_tape.more())
		memory.write(a++, _tape.read());
	_tape.seek(0);

	// based on mem_get/set_basic_text() from vice/petmem.c
	memory.write(STAL, memory.read(TXTTAB));
	memory.write(STAL+1, memory.read(TXTTAB+1));

	lo = (uint8_t)(a & 0xff);
	memory.write(VARTAB, lo);
	memory.write(ARYTAB, lo);
	memory.write(STREND, lo);
	memory.write(EAL, lo);

	hi = (uint8_t)(a >> 8);
	memory.write(VARTAB+1, hi);
	memory.write(ARYTAB+1, hi);
	memory.write(STREND+1, hi);
	memory.write(EAL+1, hi);

	return true;
}

void petio::sound_off() {
	_sound.off();
}

void petio::sound_on() {
	if (_freq > 0) {
		unsigned f = _freq;
		if (_octave == 51)
			f *= 2;
		else if (_octave == 85)
			f *= 4;
		_sound.tone(f);
	}
}

void petio::sound_frequency(uint8_t p) {
	if (p == 0)
		sound_off();
	else {
		_freq = 1000000 / (16*p + 32);
		sound_on();
	}
}

void petio::sound_octave(uint8_t o) {
	_octave = o;
	sound_on_off(o == 15 || o == 51 || o == 85);
}

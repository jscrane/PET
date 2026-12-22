#pragma once

#include <display.h>

class screen: public Display, public Memory::Device {
public:
	void checkpoint(Checkpoint &s) override;
	void restore(Checkpoint &s) override;

	screen(): Memory::Device(sizeof(_mem)), _resolution(0), _upr(false) {}
	void begin();

	void set_upper(bool);

private:
	void write(Memory::address a, uint8_t c) override;
	uint8_t read(Memory::address a) override { return _mem[a]; }

	void _redraw(void);

	uint8_t _mem[SCREEN_RAM_SIZE];
	uint8_t _resolution;
	bool _upr;
};

#pragma once

// Screen
#define BG_COLOUR	BLACK
#define CHARS_PER_LINE  40
#define SCREEN_LINES	25
#define SCREEN_RAM_SIZE	0x0400

#if defined(USE_VGA) || defined(USE_DVI)
#define ORIENT	portrait
#elif defined(USE_ESPI)
#define ORIENT	reverse_landscape
#endif

// where programs and images are stored
#if defined(USE_SD)
#define PROGRAMS        "/pet/"
#else
#define PROGRAMS        "/"
#endif

// rom set
#define series1	1
#define series2	2
#define series4	4

// models
#define pet2001	2
#define pet3032	3
#define pet4032	4

#if !defined(MODEL)
#define MODEL	pet4032
#endif

#if MODEL == pet4032
#define ROM_SET		series4
#define RAM		32768
#define CHARSET_ROM	"roms/characters2.h"
#define FG_COLOUR	GREEN

#elif MODEL == pet3032
#define ROM_SET		series2
#define RAM		32768
#define CHARSET_ROM	"roms/characters2.h"
#define FG_COLOUR	GREEN

#elif MODEL == pet2001
#define ROM_SET		series1
#define RAM		8192
#define CHARSET_ROM	"roms/characters1.h"
#define FG_COLOUR	WHITE

#else
#error "Unknown model: MODEL"
#endif

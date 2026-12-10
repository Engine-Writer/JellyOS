#pragma once

#include <utilities/strops.h++>
#include <utilities/types.h++>

namespace Terminal
{
constexpr uint16_t VGA_PORT_INDEX = 0x3D4;
constexpr uint16_t VGA_PORT_DATA = 0x3D5;

// VGA color constants (Foreground/Background)
enum class VGAColor
{
    BLACK = 0,
    BLUE = 1,
    GREEN = 2,
    CYAN = 3,
    RED = 4,
    MAGENTA = 5,
    BROWN = 6,
    LIGHT_GREY = 7,
    DARK_GREY = 8,
    LIGHT_BLUE = 9,
    LIGHT_GREEN = 10,
    LIGHT_CYAN = 11,
    LIGHT_RED = 12,
    LIGHT_MAGENTA = 13,
    LIGHT_BROWN = 14,
    WHITE = 15,
};

using VGAColorEntry = uint8_t;
using VGAEntry = uint16_t;

struct CursorPosition
{
    uint8_t x;
    uint8_t y;
};

constexpr VGAColor FG_INFO = VGAColor::LIGHT_GREY;  // Neutral informational messages
constexpr VGAColor FG_OK = VGAColor::LIGHT_GREEN;   // Success/OK messages
constexpr VGAColor FG_WARN = VGAColor::LIGHT_BROWN; // Warnings (yellowish)
constexpr VGAColor FG_ERROR = VGAColor::LIGHT_RED;  // Errors (bright red)
constexpr VGAColor FG_DEBUG = VGAColor::LIGHT_CYAN; // Debug/info with emphasis
constexpr VGAColor FG_FATAL = VGAColor::RED;        // Critical errors (darker red)
constexpr VGAColor FG_HINT = VGAColor::LIGHT_BLUE;  // Tips or hints
constexpr VGAColor FG_PROMPT = VGAColor::WHITE;     // User prompts or input text

extern uint8_t SCREEN_WIDTH;
extern uint8_t SCREEN_HEIGHT;
extern volatile uint16_t *BASE_VGA_MEMORY;

// Function prototypes for terminal handling
// Inlines
static inline VGAColorEntry make_color(VGAColor fg, VGAColor bg)
{
    return static_cast<uint8_t>(fg) | static_cast<uint8_t>(bg) << 4;
}

static inline VGAEntry make_vga_entry(char c, VGAColorEntry color)
{
    return static_cast<uint8_t>(c) | static_cast<uint8_t>(color) << 8;
}

// C++ stuff
void initialize();
void setcolor(VGAColorEntry color);
void putentryat(char c, VGAColorEntry color, size_t x, size_t y);
void scroll();
void putchar(char c);
void write(const char *data, size_t size);
void puts(const char *data);
void clear(VGAColorEntry color);
// TODO: printf and maybe println idk

void set_cursor_position(CursorPosition position);
CursorPosition get_cursor_position();

extern size_t cursor_row;
extern size_t cursor_column;
extern VGAColorEntry current_color;
extern volatile uint16_t *screen_buffer;
} // namespace Terminal

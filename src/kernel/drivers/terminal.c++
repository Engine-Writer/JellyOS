#include <arch/native/io.h++>
#include <drivers/api.h++>
#include <drivers/terminal.h++>
#include <utilities/memops.h++>
#include <utilities/strops.h++>
#include <utilities/types.h++>

namespace Jelly::Drivers::Terminal
{

uint8_t SCREEN_WIDTH = 80;
uint8_t SCREEN_HEIGHT = 25;
volatile uint16_t *BASE_VGA_MEMORY = (volatile uint16_t *)0xB8000;

size_t cursor_row;
size_t cursor_column;
VGAColorEntry current_color;
volatile uint16_t *screen_buffer;

bool initialize()
{
    cursor_row = 0;
    cursor_column = 0;
    current_color = make_color(VGAColor::WHITE, VGAColor::BLACK); // White on Black
    screen_buffer = BASE_VGA_MEMORY;

    for (size_t y = 0; y < SCREEN_HEIGHT; y++)
    {
        for (size_t x = 0; x < SCREEN_WIDTH; x++)
        {
            const size_t index = y * SCREEN_WIDTH + x;
            screen_buffer[index] = make_vga_entry(' ', current_color);
        }
    }

    Jelly::Arch::Native::IO::outb(VGA_PORT_INDEX, 0x0C);
    Jelly::Arch::Native::IO::outb(VGA_PORT_DATA, 0x00);

    Jelly::Arch::Native::IO::outb(VGA_PORT_INDEX, 0x0D);
    Jelly::Arch::Native::IO::outb(VGA_PORT_DATA, 0x00);
    return true;
}

void setcolor(VGAColorEntry color)
{
    current_color = color;
}

void putentryat(char c, VGAColorEntry color, size_t x, size_t y)
{
    if (x >= SCREEN_WIDTH || y >= SCREEN_HEIGHT)
    {
        return; // Ignore out-of-bounds writes
    }
    const size_t index = y * SCREEN_WIDTH + x;
    screen_buffer[index] = make_vga_entry(c, color);
}

void scroll()
{
    // Shift all rows up by one
    for (size_t y = 1; y < SCREEN_HEIGHT; y++)
    {
        for (size_t x = 0; x < SCREEN_WIDTH; x++)
        {
            screen_buffer[(y - 1) * SCREEN_WIDTH + x] = screen_buffer[y * SCREEN_WIDTH + x];
        }
    }

    // Clear the last row
    for (size_t x = 0; x < SCREEN_WIDTH; x++)
    {
        screen_buffer[(SCREEN_HEIGHT - 1) * SCREEN_WIDTH + x] = make_vga_entry(' ', current_color);
    }
}

void putchar(char c)
{
    switch (c)
    {
    case '\n':
        cursor_column = 0;
        if (++cursor_row == SCREEN_HEIGHT)
        {
            cursor_row--;
            scroll();
        }
        break;

    case '\r':
        cursor_column = 0;
        break;

    default:
        putentryat(c, current_color, cursor_column, cursor_row);

        if (++cursor_column == SCREEN_WIDTH)
        {
            cursor_column = 0;
            if (++cursor_row == SCREEN_HEIGHT)
            {
                cursor_row--;
                scroll();
            }
        }
    }
    set_cursor_position({.x = static_cast<u8>(cursor_column), .y = static_cast<u8>(cursor_row)});
}

void write(const char *data, size_t size)
{
    for (size_t i = 0; i < size; i++)
        putchar(data[i]);
}

void puts(const char *data)
{
    while (*data)
        putchar(*data++);
}

void clear(VGAColorEntry color)
{
    cursor_row = 0;
    cursor_column = 0;
    current_color = color;
    for (u16 p = 0; p < (SCREEN_WIDTH * SCREEN_HEIGHT); p++)
        screen_buffer[p] = make_vga_entry(' ', color);

    set_cursor_position({.x = 0, .y = 0});
}

void set_cursor_position(CursorPosition position)
{
    u16 index = position.y * SCREEN_WIDTH + position.x;

    cursor_column = position.x;
    cursor_row = position.y;

    Jelly::Arch::Native::IO::outb(VGA_PORT_INDEX, 0x0E);
    Jelly::Arch::Native::IO::outb(VGA_PORT_DATA, (index >> 8) & 0xFF);

    Jelly::Arch::Native::IO::outb(VGA_PORT_INDEX, 0x0F);
    Jelly::Arch::Native::IO::outb(VGA_PORT_DATA, index & 0xFF);
}

CursorPosition get_cursor_position()
{
    u16 position = 0;

    // Read the high byte
    Jelly::Arch::Native::IO::outb(VGA_PORT_INDEX, 0x0E); // Cursor high byte index
    position = Jelly::Arch::Native::IO::inb(VGA_PORT_DATA) << 8;

    // Read the low byte
    Jelly::Arch::Native::IO::outb(VGA_PORT_INDEX, 0x0F); // Cursor low byte index
    position |= Jelly::Arch::Native::IO::inb(VGA_PORT_DATA);

    CursorPosition cursor_position;
    cursor_position.x = position % SCREEN_WIDTH; // Column (x)
    cursor_position.y = position / SCREEN_WIDTH; // Row (y)

    return cursor_position;
}

void shutdown()
{
}
} // namespace Jelly::Drivers::Terminal

REGISTER_DRIVER(terminal, "Terminal", "Core Terminal Driver", "1.0.0", DRVLICENSE_DEFAULT,
                Jelly::Drivers::DriverInitOrder::Urgent, Jelly::Drivers::Terminal::initialize,
                Jelly::Drivers::Terminal::shutdown);

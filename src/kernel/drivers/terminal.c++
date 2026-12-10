#include <arch/x86/io.h++>
#include <drivers/terminal.h++>
#include <utilities/memops.h++>
#include <utilities/strops.h++>
#include <utilities/types.h++>

using namespace Terminal;

uint8_t Terminal::SCREEN_WIDTH = 80;
uint8_t Terminal::SCREEN_HEIGHT = 25;
volatile uint16_t *Terminal::BASE_VGA_MEMORY = (volatile uint16_t *)0xB8000;

size_t Terminal::cursor_row;
size_t Terminal::cursor_column;
VGAColorEntry Terminal::current_color;
volatile uint16_t *Terminal::screen_buffer;

void Terminal::initialize()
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

    outb(VGA_PORT_INDEX, 0x0C);
    outb(VGA_PORT_DATA, 0x00);

    outb(VGA_PORT_INDEX, 0x0D);
    outb(VGA_PORT_DATA, 0x00);
}

void Terminal::setcolor(VGAColorEntry color)
{
    current_color = color;
}

void Terminal::putentryat(char c, VGAColorEntry color, size_t x, size_t y)
{
    if (x >= SCREEN_WIDTH || y >= SCREEN_HEIGHT)
    {
        return; // Ignore out-of-bounds writes
    }
    const size_t index = y * SCREEN_WIDTH + x;
    screen_buffer[index] = make_vga_entry(c, color);
}

void Terminal::scroll()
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

void Terminal::putchar(char c)
{
    switch (c)
    {
    case '\n':
        cursor_column = 0;
        if (++cursor_row == SCREEN_HEIGHT)
        {
            cursor_row--;
            Terminal::scroll();
        }
        break;

    case '\r':
        cursor_column = 0;
        break;

    default:
        Terminal::putentryat(c, current_color, cursor_column, cursor_row);

        if (++cursor_column == SCREEN_WIDTH)
        {
            cursor_column = 0;
            if (++cursor_row == SCREEN_HEIGHT)
            {
                cursor_row--;
                Terminal::scroll();
            }
        }
    }
    set_cursor_position({.x = static_cast<uint8_t>(cursor_column), .y = static_cast<uint8_t>(cursor_row)});
}

void Terminal::write(const char *data, size_t size)
{
    for (size_t i = 0; i < size; i++)
        Terminal::putchar(data[i]);
}

void Terminal::puts(const char *data)
{
    while (*data)
        Terminal::putchar(*data++);
}

void Terminal::clear(VGAColorEntry color)
{
    cursor_row = 0;
    cursor_column = 0;
    current_color = color;
    for (uint16_t p = 0; p < (SCREEN_WIDTH * SCREEN_HEIGHT); p++)
        screen_buffer[p] = make_vga_entry(' ', color);

    set_cursor_position({.x = 0, .y = 0});
}

void Terminal::set_cursor_position(CursorPosition position)
{
    uint16_t index = position.y * SCREEN_WIDTH + position.x;

    cursor_column = position.x;
    cursor_row = position.y;

    outb(VGA_PORT_INDEX, 0x0E);
    outb(VGA_PORT_DATA, (index >> 8) & 0xFF);

    outb(VGA_PORT_INDEX, 0x0F);
    outb(VGA_PORT_DATA, index & 0xFF);
}

CursorPosition Terminal::get_cursor_position()
{
    uint16_t position = 0;

    // Read the high byte
    outb(VGA_PORT_INDEX, 0x0E); // Cursor high byte index
    position = inb(VGA_PORT_DATA) << 8;

    // Read the low byte
    outb(VGA_PORT_INDEX, 0x0F); // Cursor low byte index
    position |= inb(VGA_PORT_DATA);

    CursorPosition cursor_position;
    cursor_position.x = position % SCREEN_WIDTH; // Column (x)
    cursor_position.y = position / SCREEN_WIDTH; // Row (y)

    return cursor_position;
}

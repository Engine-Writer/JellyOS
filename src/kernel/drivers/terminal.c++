#include <arch/x86/io.h++>
#include <drivers/terminal.h++>
#include <utilities/memops.h++>
#include <utilities/strops.h++>
#include <utilities/types.h++>

using namespace Terminal;

u8 Terminal::SCREEN_WIDTH = 80;
u8 Terminal::SCREEN_HEIGHT = 25;
volatile u16 *Terminal::BASE_VGA_MEMORY = (volatile u16 *)0xB8000;

size_t Terminal::cursorRow;
size_t Terminal::cursorColumn;
VGAColorEntry Terminal::currentColor;
volatile u16 *Terminal::screenBuffer;

void Terminal::initialize()
{
    cursorRow = 0;
    cursorColumn = 0;
    currentColor = make_color(VGAColor::WHITE, VGAColor::BLACK); // White on Black
    screenBuffer = BASE_VGA_MEMORY;

    for (size_t y = 0; y < SCREEN_HEIGHT; y++)
    {
        for (size_t x = 0; x < SCREEN_WIDTH; x++)
        {
            const size_t index = y * SCREEN_WIDTH + x;
            screenBuffer[index] = make_vga_entry(' ', currentColor);
        }
    }

    outb(VGA_PORT_INDEX, 0x0C);
    outb(VGA_PORT_DATA, 0x00);

    outb(VGA_PORT_INDEX, 0x0D);
    outb(VGA_PORT_DATA, 0x00);
}

void Terminal::setcolor(VGAColorEntry color)
{
    currentColor = color;
}

void Terminal::putentryat(char c, VGAColorEntry color, size_t x, size_t y)
{
    if (x >= SCREEN_WIDTH || y >= SCREEN_HEIGHT)
    {
        return; // Ignore out-of-bounds writes
    }
    const size_t index = y * SCREEN_WIDTH + x;
    screenBuffer[index] = make_vga_entry(c, color);
}

void Terminal::scroll()
{
    // Shift all rows up by one
    for (size_t y = 1; y < SCREEN_HEIGHT; y++)
    {
        for (size_t x = 0; x < SCREEN_WIDTH; x++)
        {
            screenBuffer[(y - 1) * SCREEN_WIDTH + x] = screenBuffer[y * SCREEN_WIDTH + x];
        }
    }

    // Clear the last row
    for (size_t x = 0; x < SCREEN_WIDTH; x++)
    {
        screenBuffer[(SCREEN_HEIGHT - 1) * SCREEN_WIDTH + x] = make_vga_entry(' ', currentColor);
    }
}

void Terminal::putchar(char c)
{
    switch (c)
    {
    case '\n':
        cursorColumn = 0;
        if (++cursorRow == SCREEN_HEIGHT)
        {
            cursorRow--;
            Terminal::scroll();
        }
        break;

    case '\r':
        cursorColumn = 0;
        break;

    default:
        Terminal::putentryat(c, currentColor, cursorColumn, cursorRow);

        if (++cursorColumn == SCREEN_WIDTH)
        {
            cursorColumn = 0;
            if (++cursorRow == SCREEN_HEIGHT)
            {
                cursorRow--;
                Terminal::scroll();
            }
        }
    }
    set_cursor_position({.x = static_cast<u8>(cursorColumn), .y = static_cast<u8>(cursorRow)});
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
    cursorRow = 0;
    cursorColumn = 0;
    currentColor = color;
    for (u16 p = 0; p < (SCREEN_WIDTH * SCREEN_HEIGHT); p++)
        screenBuffer[p] = make_vga_entry(' ', color);

    set_cursor_position({.x = 0, .y = 0});
}

void Terminal::set_cursor_position(CursorPosition position)
{
    u16 index = position.y * SCREEN_WIDTH + position.x;

    cursorColumn = position.x;
    cursorRow = position.y;

    outb(VGA_PORT_INDEX, 0x0E);
    outb(VGA_PORT_DATA, (index >> 8) & 0xFF);

    outb(VGA_PORT_INDEX, 0x0F);
    outb(VGA_PORT_DATA, index & 0xFF);
}

CursorPosition Terminal::get_cursor_position()
{
    u16 position = 0;

    // Read the high byte
    outb(VGA_PORT_INDEX, 0x0E); // Cursor high byte index
    position = inb(VGA_PORT_DATA) << 8;

    // Read the low byte
    outb(VGA_PORT_INDEX, 0x0F); // Cursor low byte index
    position |= inb(VGA_PORT_DATA);

    CursorPosition cursorPosition;
    cursorPosition.x = position % SCREEN_WIDTH; // Column (x)
    cursorPosition.y = position / SCREEN_WIDTH; // Row (y)

    return cursorPosition;
}

#include <arch/x86/io.h++>
#include <drivers/terminal.h++>
#include <utilities/memops.h++>
#include <utilities/strops.h++>
#include <utilities/types.h++>

using namespace Terminal;

u8 Terminal::VGA_WIDTH = 80;
u8 Terminal::VGA_HEIGHT = 25;
volatile u16 *Terminal::VGA_MEMORY = (volatile u16 *)0xB8000;

size_t Terminal::terminalRow;
size_t Terminal::terminalColumn;
VGAColorEntry Terminal::terminalColor;
volatile u16 *Terminal::terminalBuffer;

void Terminal::initialize()
{
    terminalRow = 0;
    terminalColumn = 0;
    terminalColor = make_color(VGAColor::WHITE, VGAColor::BLACK); // White on Black
    terminalBuffer = VGA_MEMORY;

    for (size_t y = 0; y < VGA_HEIGHT; y++)
    {
        for (size_t x = 0; x < VGA_WIDTH; x++)
        {
            const size_t index = y * VGA_WIDTH + x;
            terminalBuffer[index] = make_vga_entry(' ', terminalColor);
        }
    }

    outb(VGA_PORT_INDEX, 0x0C);
    outb(VGA_PORT_DATA, 0x00);

    outb(VGA_PORT_INDEX, 0x0D);
    outb(VGA_PORT_DATA, 0x00);
}

void Terminal::setcolor(VGAColorEntry color)
{
    terminalColor = color;
}

void Terminal::putentryat(char c, VGAColorEntry color, size_t x, size_t y)
{
    if (x >= VGA_WIDTH || y >= VGA_HEIGHT)
    {
        return; // Ignore out-of-bounds writes
    }
    const size_t index = y * VGA_WIDTH + x;
    terminalBuffer[index] = make_vga_entry(c, color);
}

void Terminal::scroll()
{
    // Shift all rows up by one
    for (size_t y = 1; y < VGA_HEIGHT; y++)
    {
        for (size_t x = 0; x < VGA_WIDTH; x++)
        {
            terminalBuffer[(y - 1) * VGA_WIDTH + x] = terminalBuffer[y * VGA_WIDTH + x];
        }
    }

    // Clear the last row
    for (size_t x = 0; x < VGA_WIDTH; x++)
    {
        terminalBuffer[(VGA_HEIGHT - 1) * VGA_WIDTH + x] = make_vga_entry(' ', terminalColor);
    }
}

void Terminal::putchar(char c)
{
    if (c == '\n')
    {
        terminalColumn = 0;
        if (++terminalRow == VGA_HEIGHT)
        {
            terminalRow--;
            Terminal::scroll();
        }
        return;
    }

    Terminal::putentryat(c, terminalColor, terminalColumn, terminalRow);

    if (++terminalColumn == VGA_WIDTH)
    {
        terminalColumn = 0;
        if (++terminalRow == VGA_HEIGHT)
        {
            terminalRow--;
            Terminal::scroll();
        }
    }
}

void Terminal::write(const char *data, size_t size)
{
    for (size_t i = 0; i < size; i++)
    {
        Terminal::putchar(data[i]);
    }
}

void Terminal::writestring(const char *data)
{
    while (*data)
    {
        Terminal::putchar(*data++);
    }
}

void Terminal::clear(VGAColorEntry color)
{
    terminalRow = 0;
    terminalColumn = 0;
    terminalColor = color;
    for (u16 p = 0; p < (VGA_WIDTH * VGA_HEIGHT); p++)
    {
        terminalBuffer[p] = make_vga_entry(' ', color);
    }

    set_cursor_position({.x = 0, .y = 0});
}

void Terminal::set_cursor_position(CursorPosition position)
{
    u16 index = position.y * VGA_WIDTH + position.x;

    terminalColumn = position.x;
    terminalRow = position.y;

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
    cursorPosition.x = position % VGA_WIDTH; // Column (x)
    cursorPosition.y = position / VGA_WIDTH; // Row (y)

    return cursorPosition;
}

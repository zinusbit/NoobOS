#include "../include/print.h"
#include <stdint.h>

volatile uint16_t *vga_buffer = (uint16_t *)0xB8000;

char *vgaBuff = (char *)0xb8000; // VGA text buffer is located at physical address 0xb8000
int vgaBuffPos = 0;              // Position of VGA buffer

static uint16_t cursor_x = 0; // cursor x position
static uint16_t cursor_y = 0; // cursor y position

void clear_screen(void)
{
    /*
        We are multiplying the screen width by 2 because we are using an 8 bit pointer instead of a 16 bit.
        So we need to increment twice on horizontal axis to reach the next VGA character.
    */

    int screen_size = (VGA_WIDTH * 2) * VGA_HEIGHT;

    for (int i = 0; i < screen_size; i++)
    {
        vgaBuff[i] = 0;
    }
}

void handle_next_line(void)
{
    int row = vgaBuffPos / 160;
    row++;  // next row
    if (row >= VGA_HEIGHT) {
        // at bottom: either stop or scroll; here we just clamp
        row = VGA_HEIGHT - 1;
    }
    vgaBuffPos = row * 160;
    // clear the new row
    for (int i = 0; i < VGA_WIDTH * 2; i++) {
        vgaBuff[vgaBuffPos + i] = 0;
    }
}

void put_char(char c)
{
    if (c == '\n') {
        handle_next_line();
        return;
    }

    if (c == '\b') {
        // prevent going before the beginning of the screen
        if (vgaBuffPos < 2)
            return;

        // move backward by one VGA cell (2 bytes)
        vgaBuffPos -= 2;

        vgaBuff[vgaBuffPos] = ' ';
        vgaBuff[vgaBuffPos + 1] = 15;

        return;
    }

    if (vgaBuffPos >= VGA_WIDTH * VGA_HEIGHT * 2)
        return;

    vgaBuff[vgaBuffPos] = c;
    vgaBuff[vgaBuffPos + 1] = 15;
    vgaBuffPos += 2;
}

void print_msg(char *msg, int color_value)
{
    if (color_value == 0) {
        color_value = 15;
    } 

    while (*msg != '\0') {
        if (*msg == '\n') {
            handle_next_line();
            msg++;
            continue;
        }
        if (vgaBuffPos >= VGA_WIDTH * VGA_HEIGHT * 2) {
            msg++;
            continue;
        }
        vgaBuff[vgaBuffPos] = *msg;
        vgaBuff[vgaBuffPos + 1] = color_value;
        vgaBuffPos += 2;
        msg++;

    }

    
}

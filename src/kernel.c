#include <stdbool.h>
#include "./include/print.h"
#include "./include/util.h"
#include "./include/keyboard.h"

void kernel_main() {
    clear_screen();
    print_msg("kernel_main was called!\n", 0); // if color value is 0 then the color will be white
    print_msg("this is  fun!\n", 15);
    
    while (1) {
        uint8_t status = ps2_read_status();
        bool shift_pressed;
        if (status & 1) {
            uint8_t scancode = keyboard_handler();
            if (scancode == 0x2A || scancode == 0x36)
                shift_pressed = true;

            if (scancode == 0xAA || scancode == 0xB6)
                shift_pressed = false;

            char c = keyboard_process_scancode(scancode, shift_pressed);

            if (c != 0) {
                put_char(c);
            }

        }
        
    }

}

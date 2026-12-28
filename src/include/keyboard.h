#include <stdint.h>



uint8_t keyboard_handler(void);
char scancode_to_char(uint8_t scancode);
char keyboard_process_scancode(uint8_t scancode, bool shift_pressed);
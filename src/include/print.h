#define VGA_HEIGHT 25 // screen height
#define VGA_WIDTH 80  // screen width

void clear_screen(void);
void handle_next_line();
void print_msg(char *msg, int color);
void put_char(char c);
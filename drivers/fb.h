// drivers/fb.h
#ifndef FRAMEBUFFER_H
#define FRAMEBUFFER_H

// Standard dimensions for VGA Text Mode
#define FB_ROWS 25
#define FB_COLS 80

// API functions
void fb_clear();
void fb_write_cell(unsigned int i, char c, unsigned char fg, unsigned char bg);
void fb_move_cursor(unsigned short x, unsigned short y);
void fb_write_str(const char* buf, unsigned char fg, unsigned char bg);
// drivers/fb.h (Additions)
void fb_write_char(char c, unsigned char fg, unsigned char bg);
void fb_backspace();
void fb_newline();
void fb_print(const char *str);
#endif /* FRAMEBUFFER_H */

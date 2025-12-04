 #ifndef INCLUDE_KEYBOARD_H
 #define INCLUDE_KEYBOARD_H
 #define INPUT_BUFFER_SIZE 256
 #define KEYBOARD_MAX_ASCII 58
 #include "drivers/type.h"
 int keyboard_read_scan_code(void);
 int keyboard_scan_code_to_ascii(int scan_code);
 #endif

#ifndef INCLUDE_TERMINAL_H
#define INCLUDE_TERMINAL_H

#include "type.h"
struct command {
    const char* name;
    void (*function)(char* args);
};
void terminal_run();
s8int getc();

#endif

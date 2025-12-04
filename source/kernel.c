// source/kernel.c
// Task 2 Required Function 1: sum_of_three
#include "drivers/fb.h"
int sum_of_three(int a, int b, int c) {
    return a + b + c;
}

// Task 2 Required Function 2: multiply_by_two
int multiply_by_two(int num) {
    return num * 2;
}

// Task 2 Required Function 3: max_of_two
int max_of_two(int x, int y) {
    return (x > y) ? x : y;
}

// The C entry point, called from loader.asm
void kernel_main() {
     fb_clear();
     fb_write_str("Tiny OS",11,1);
     fb_move_cursor(0,1);
     fb_write_str("FrameBuffer Driver Loaded Successfully!",14,0);
    // Run the tests for the required functions
    int result_sum = sum_of_three(10, 20, 30);
    //int result_mult = multiply_by_two(11);
    //int result_max = max_of_two(500, 499);

    // Cast to void to prevent compiler warnings/optimization of unused variables
    (void)result_sum;
    //(void)result_mult;
    //(void)result_max;
    fb_move_cursor(5,3);
    fb_write_str("This text is offset by 5 columns ",15,0);
    // Control returns to loader.asm, which executes cli/hlt.
}

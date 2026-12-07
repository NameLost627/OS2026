#include <stdio.h>
#include <ulib.h>

int zero;

int
main(void) {
    volatile int one = 1;
    cprintf("value is %d.\n", one / zero);
    panic("FAIL: T.T\n");
}


#include "util.h"

int main( int argc, char* argv[] ) {
    volatile int8_t vector1[16] = {0xF, 0x8, 0x9, 0xA, 0x3, 0xC, 0xD, 0xE, 0xF, 0x8, 0x9, 0xA, 0x3, 0xC, 0xD, 0xE};
    volatile int8_t vector2[16] = {0x3, 0x0, 0x1, 0x2, 0x3, 0x2, 0x5, 0x6, 0x3, 0x0, 0x1, 0x2, 0x3, 0x2, 0x5, 0x6};
    //volatile int8_t vector3[16] = {0x1, 0x0, 0x1, 0x0, 0x1, 0x0, 0x1, 0x0, 0x1, 0x0, 0x1, 0x0, 0x1, 0x0, 0x1, 0x0};
    //volatile int8_t vector4[16] = {0x1, 0x2, 0x3, 0x4, 0x5, 0x6, 0x7, 0x8, 0x9, 0xa, 0xb, 0xc, 0xd, 0xe, 0xf, 0x10};
    int8_t result[8];

    unsigned long val = 0;
    unsigned long n = 16;
    /*
    */
    asm volatile(
        //"vsetvli %[val], %[n], e32, ta, ma"
        "vsetvli %[val], %[n], e8, m1, ta, ma \n"
        : [val] "=r" (val)
        : [n] "r" (n)
    );
    asm volatile(
        "vle8.v v4, (%[vector1]) \n"
        "vle8.v v8, (%[vector2]) \n"
        "vslideup.vi v12, v4, 8 \n"
        "vslideup.vi v16, v8, 8 \n"
        "vor.vv v12, v4, v12 \n"
        "vor.vv v16, v8, v16 \n"
        //"vle8.v v12, (%[vector3]) \n"
        //"vle8.v v16, (%[vector4]) \n"
        //"vmseq.vv v12, v4, v8 \n"
        //"vmul.vv v12, v4, v8 \n"
        "vmconv.vv v24, v4, v8, v0.t\n"
        "vmul.vv v20, v12, v16 \n"
        //"vslideup.vi v12, v4, 4 \n"

        //"vse32.v v12, (%[result]) \n"
        :
        : [vector1] "r" (vector1), [vector2] "r" (vector2)//, [vector3] "r" (vector3), [vector4] "r" (vector4), [result] "r" (result)
    );


}

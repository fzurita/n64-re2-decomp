typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef unsigned long long u64;
typedef long long s64;
typedef float f32;
typedef double f64;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    u8 f00;
    u8 f01;
    u8 pad0[0x18 - 2];
    s16 f18;
    u8 pad1[2];
    u8 f1c;
    u8 pad2[1];
    u8 f1e;
    u8 pad3[0x7C - 0x1F];
} S38f7c;

extern S38f7c D_800eebac;

void func_80038f7c(void) {
    S38f7c *end = &D_800eebac;
    S38f7c *p = end - 96;

    do {
        s32 clear;
        p++;
        clear = 1;
        if (p->f1c == 0) {
            clear = 0;
        } else if (p->f1c == 5) {
            if (p->f1e == 2) {
                clear = 0;
            }
            if (p->f1e == 3) {
                clear = 0;
            }
        }
        if (clear) {
            p->f01 = 0;
            p->f00 = 0;
            p->f18 = 0;
        }
    } while (p != end);
}

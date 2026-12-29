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
    u8 f0;
    s8 f1;
    s8 f2;
    s8 f3;
    s8 f4;
    u8 pad5[3];
    s8 f8;
    u8 pad9[0x16B];
} Elem6d0b0;

extern Elem6d0b0 D_80113ad0[14];
extern s32 D_80114f28;

void func_8006d0b0(void) {
    s32 i;
    Elem6d0b0 *p = D_80113ad0;

    i = 14;
    do {
        i--;
        p->f3 = i;
        p->f1 = 0;
        p->f2 = 0;
        p->f4 = -1;
        p->f8 = -1;
        p++;
    } while (i != 0);
    D_80114f28 = 0x138201C3;
}

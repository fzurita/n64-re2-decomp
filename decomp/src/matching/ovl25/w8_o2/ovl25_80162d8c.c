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
    u32 flags;
    u8 pad04[0x174];
} Part;

typedef struct {
    u32 flags;
    u8 pad04[0x230];
    Part *parts;
} Work;

extern u8 ovl25_D_80163020[];

void ovl25_80162d8c(Work *arg0, u8 arg1, u8 arg2) {
    u8 i;
    Part *p;
    u8 *tbl;
    s32 base;

    i = 7;
    tbl = ovl25_D_80163020;
    base = arg1 * 7 - 1;
    do {
        p = &arg0->parts[*(u8 *)((u32)(i + base) + (u32)tbl)];
        if (arg2) {
            p->flags |= 1;
        } else {
            p->flags &= ~1;
        }
    } while (--i);
    if (arg2) {
        arg0->flags &= ~2;
    } else {
        arg0->flags |= 2;
    }
}

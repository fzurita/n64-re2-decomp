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
    u8 pad[0x14];
    s32 f14;
} Sub896c0;

typedef struct {
    u8 pad0[0xB4];
    Sub896c0 *fB4;
    u8 padB8[4];
    Sub896c0 *fBC;
    u8 padC0[0xB8];
} Elem896c0;

typedef struct {
    u8 pad0[0x1A3];
    u8 f1A3;
    u8 pad1[0x90];
    Elem896c0 *f234;
} Arg896c0;

s32 func_800896c0(Arg896c0 *arg0) {
    s32 count = arg0->f1A3;
    Elem896c0 *p = arg0->f234;
    s32 total = 0;

    while (--count != -1) {
        total += 0xC;
        total += p->fB4->f14 * 0x14;
        total += p->fBC->f14 * 0x1A;
        p++;
    }
    return total;
}

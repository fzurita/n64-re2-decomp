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
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;

typedef struct {
    u8 b[8];
} Unaligned8;

typedef struct {
    u32 f0;
    u32 pad4;
    MATRIX f8;
    Unaligned8 f28;
    u8 pad30[8];
    MATRIX f38;
    Unaligned8 f58;
    u8 pad60[4];
    u32 f64;
    u8 pad68[0xA9];
    u8 f111;
    u8 f112;
    u8 pad113;
    Unaligned8 f114;
    u16 f11C;
    u16 f11E;
    u8 pad120[4];
    Unaligned8 f124;
    u32 f12C;
    u32 f130;
    u32 f134;
    u32 f138;
    u32 f13C;
    u32 f140;
    u8 pad144[0x34];
} Part4a0a8;

typedef struct {
    u8 pad0[0x1A3];
    u8 f1A3;
    u8 pad1A4[0x90];
    Part4a0a8 *f234;
    u8 pad238[8];
    Part4a0a8 *f240;
} Obj4a0a8;

void func_8004a0a8(Obj4a0a8 *arg0) {
    Part4a0a8 *src = arg0->f234;
    Part4a0a8 *dst = arg0->f240;
    s32 cnt = arg0->f1A3;

    do {
        dst->f0 = src->f0;
        dst->f8 = src->f8;
        dst->f38 = src->f38;
        dst->f64 = src->f64;
        dst->f12C = src->f12C;
        dst->f11C = src->f11C;
        dst->f111 = src->f111;
        dst->f112 = src->f112;
        dst->f11E = src->f11E;
        dst->f124 = src->f124;
        dst->f114 = src->f114;
        dst->f58 = src->f58;
        dst->f28 = src->f28;
        dst->f130 = src->f130;
        dst->f134 = src->f134;
        dst->f138 = src->f138;
        dst->f13C = src->f13C;
        dst->f140 = src->f140;
        src++;
        dst++;
        cnt--;
    } while (cnt != 0);
}

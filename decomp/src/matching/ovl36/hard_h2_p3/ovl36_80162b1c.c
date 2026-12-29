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
    u32 f0;
    u8 pad4[0x120];
    s16 f124;
    s16 f126;
    s16 f128;
    u8 pad12A[6];
    s32 f130;
    s32 f134;
    u8 pad138[0x40];
} Part;

typedef struct {
    u8 pad0[4];
    u16 f4;
    u16 f6;
} Sub208;

typedef struct {
    u8 pad0[4];
    s32 f4;
    u8 pad8[0x1E0];
    s32 f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    u8 pad1F6[0x12];
    Sub208 *f208;
    u8 pad20C[0x28];
    Part *f234;
    u8 pad238[0x88];
    u8 f2C0;
} Work;

extern void func_800341dc(void *, u32);
extern void func_80035b84(void *);
extern void func_80089d54(void *, s32, s32, s32);
extern void ovl36_80162e00(void *, s32, u32);
extern u8 ovl36_D_80163088[];

void ovl36_80162b1c(Work *arg0, s32 arg1, s32 arg2) {
    Sub208 *p208 = arg0->f208;
    u32 i;
    Part *p;

    if (*((u8 *)arg0 + 6) == 0) {
        *((u8 *)arg0 + 6) = 1;
        arg0->f1E8 = 0;
        func_80089d54(arg0, arg1, arg2, 0x80);
        ovl36_80162e00(arg0, 0, ovl36_D_80163088[*((u8 *)arg0 + 5) - 1]);
        func_800341dc(p208, 0xAF4FAF00);
        if (arg0->f2C0 != 0) {
            func_80035b84(arg0);
        }
        arg0->f1F4 = 0x1000;
        for (i = 0; i < 3; i++) {
            p = &arg0->f234[i];
            p->f124 = 0x1000;
            p->f126 = 0x1000;
            p->f128 = 0x1000;
            p->f130 = 0x400000;
            p->f134 = 0x10101000;
            p->f0 |= 0x480;
        }
    } else {
        for (i = 0; i < 3; i++) {
            p = &arg0->f234[i];
            p->f126 = arg0->f1F4;
        }
        arg0->f1F4 -= 0x200;
        p208->f6 += 0x20;
        p208->f4 += 0x10;
        if (arg0->f1F4 < 0x100) {
            arg0->f1F4 = 0x1000;
            arg0->f4 = (*((u8 *)arg0 + 5) << 16) + 0x07000000;
        }
    }
}

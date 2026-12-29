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
    s32 f0;
    u8 pad4[0x50];
    s32 f54;
    s32 f58;
    s32 f5C;
    s32 f60;
} Sub60;

typedef struct {
    u32 f0;
    u8 pad4[0x5C];
    Sub60 f60;
    u8 padC4[0x60];
    s16 f124;
    s16 f126;
    s16 f128;
    u8 pad12A[0x4E];
} Part;

typedef struct {
    u8 pad0[6];
    s8 f6;
    s8 f7;
    u8 pad8[1];
    u8 f9;
    u8 padA[2];
    u8 fC;
    u8 fD;
    u8 fE;
    u8 padF[8];
    s8 f17;
    s8 f18;
} Sub2B4;

typedef struct {
    u8 pad0[4];
    s32 f4;
    u8 pad8[0x24];
    s32 f2C;
    u8 pad30[0x1B8];
    s32 f1E8;
    u8 pad1EC[0x48];
    Part *f234;
    u8 pad238[0x26];
    s16 f25E;
    u8 pad260[0xF];
    u8 f26F;
    u8 pad270[0x44];
    Sub2B4 f2B4;
} Work;

void ovl35_80164bbc(Work *arg0) {
    Sub2B4 *t0 = &arg0->f2B4;
    u32 i;
    Part *p;

    switch (*((u8 *)arg0 + 7)) {
    case 0:
        *((u8 *)arg0 + 7) = 1;
        arg0->f1E8 = 0;
        arg0->f2C = arg0->f25E;
        t0->f6 = 1;
        t0->f7 = 0;
        t0->f9 |= 0x80;
        if (t0->f17 == 0) {
            for (i = 3; i < 7; i++) {
                p = &arg0->f234[i];
                p->f128 = 0xFFF;
                p->f126 = 0xFFF;
                p->f124 = 0xFFF;
                p->f0 |= 0x400;
            }
            t0->f18 = 0x20;
        }
    case 1:
        for (i = 3; i < 7; i++) {
            p = &arg0->f234[i];
            p->f124 -= 0x80;
            p->f126 -= 0x80;
            p->f128 -= 0x80;
        }
        if (p->f124 <= 0x400) {
            *((u8 *)arg0 + 7) = 2;
        }
        break;
    case 2:
        if (arg0->f2B4.f17 == 0) {
            Part *src = &arg0->f234[13];
            Part *dst = &arg0->f234[3];
            for (i = 0; i < 4; i++, src++, dst++) {
                dst->f0 &= ~0x400;
                dst->f60.f54 = src->f60.f54;
                dst->f60.f5C = src->f60.f5C;
                dst->f60.f58 = src->f60.f58;
                dst->f60.f60 = src->f60.f60;
                dst->f60.f0 = src->f60.f0;
            }
            arg0->f2B4.f9 = 0;
        } else {
            arg0->f2B4.f18 = 0x10;
        }
        arg0->f4 = 0x01010000;
        arg0->f2B4.f9 &= 0x7F;
        arg0->f26F &= 0x7F;
        t0->fC = *((u8 *)arg0 + 5);
        t0->fD = *((u8 *)arg0 + 6);
        t0->fE = *((u8 *)arg0 + 7);
        break;
    }
}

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
    u32 f00;
    u8 pad0[0x48];
    s32 f4c;
    u8 pad1[0x178 - 0x50];
} S4a490Item;

typedef struct {
    u8 pad0[0x1A3];
    u8 f1a3;
    u8 pad1[0x234 - 0x1A4];
    S4a490Item *f234;
} S4a490Obj;

typedef struct {
    u8 pad[0x24];
    u8 *f24;
} S4a490Room;

typedef struct {
    u8 pad0[0x1827C];
    S4a490Room *f1827c;
    u8 pad1[0x19A41 - 0x18280];
    u8 f19a41;
    u8 pad2[0x215FC - 0x19A42];
    s16 f215fc;
} S4a490Glob;

extern u8 func_8004a328(u8 *, u8, s32 *);
extern S4a490Glob D_800c76b0;

void func_8004a490(S4a490Obj *arg0) {
    S4a490Item *p = arg0->f234;
    s32 count = arg0->f1a3;
    u8 f41 = D_800c76b0.f19a41;
    u8 *base = D_800c76b0.f1827c->f24 + (D_800c76b0.f215fc << 5);

    do {
        if (p->f00 & 0x8000) {
            p->f00 &= ~0x4000;
            if (func_8004a328(base, f41, &p->f4c) == 0) {
                p->f00 |= 0x4000;
            }
        }
        count--;
        p++;
    } while (count != 0);
}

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

typedef struct Work Work;
struct Work {
    u32 f00;
    union {
        s32 w;
        struct {
            u8 b0, b1;
            union {
                u16 h;
                struct {
                    u8 b2, b3;
                } b;
            } lo;
        } b;
    } f04;
    u8 pad08[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x32];
    u16 f66;
    u8 pad68[0x140];
    s16 f1A8;
    u8 pad1AA[0x48];
    s16 f1F2;
    s16 f1F4;
    s16 f1F6;
    u8 pad1F8[0xE];
    u8 f206;
    u8 pad207[0x68];
    u8 f26F;
    u8 pad270[0x1C];
    s32 f28C;
    s32 f290;
    u8 pad294[0x20];
    Work *f2B4;
    u8 pad2B8[2];
    s8 f2BA;
};

extern s32 func_80032e74(Work *, s32, s32, s32);
extern u32 func_80033604(void);
extern void func_80089d54(Work *, s32, s32, s32);
extern void ovl18_80162b9c(Work *, s32, s32);
extern s32 ovl18_80162c90(Work *);
extern Work D_800e1130;

void ovl18_801626bc(Work *arg0, s32 arg1, s32 arg2) {
    Work *tgt = arg0->f2B4;
    s32 r;

    if (arg0->f04.b.lo.b.b2 == 0) {
        arg0->f04.b.lo.b.b2 = 1;
        arg0->f1F4 = 0x1C2;
        arg0->f1F6 = (func_80033604() & 1) ? 0x20 : -0x20;
        arg0->f206 = func_80033604() & 0x1F;
        arg0->f00 |= 0x0C000000;
    }
    r = func_80032e74(arg0, tgt->f28, tgt->f30, 0x100);
    arg0->f66 += (s8)arg0->f2BA + arg0->f1F6;
    arg0->f2BA *= -1;
    func_80089d54(arg0, arg1, arg2, 0x400);
    arg0->f206++;
    if (!(arg0->f206 & 0xF)) {
        ovl18_80162b9c(arg0, 0, 0x82);
        arg0->f206 += func_80033604() & 7;
    }
    {
        s32 cond = (arg0->f2B4 == &D_800e1130) ? (arg0->f28C < 0x7D0) : (arg0->f290 < 0x7D0);
        if (cond && r == 0 && !(tgt->f26F & 0x80)) {
            arg0->f04.b.b1 = 3;
            arg0->f04.b.lo.h = 0;
        }
    }
    arg0->f2C = arg0->f1A8 + 0xA;
    if (ovl18_80162c90(arg0) >= 0) {
        arg0->f04.b.b1 = 1;
        arg0->f04.b.lo.h = 0;
        return;
    }
    if (--arg0->f1F4 == 0) {
        arg0->f1F2 = -1;
        arg0->f04.w = 0x03000000;
    }
}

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
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;

typedef struct {
    u32 f0;
    u8 pad4[0x34];
    u8 f38;
    u8 pad39[0xF7];
    s32 f130;
    s32 f134;
    u8 pad138[0x40];
} S_part;

typedef struct {
    u8 pad0[6];
    u8 f6;
    u8 pad7[0x25];
    s32 f2C;
    u8 pad30[0x36];
    u16 f66;
    u8 pad68[0x180];
    union {
        s32 w;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } f1E8;
    u8 pad1EC[8];
    u16 f1F4;
    u8 pad1F6[0x10];
    s8 f206;
    s8 f207;
    u8 pad208[0x1C];
    s32 f224;
    s32 f228;
    u8 pad22C[8];
    S_part *f234;
    u8 pad238[0x24];
    u8 f25C;
} S_arg0;

extern void func_8003331c(S_arg0 *, s32, s32, s32);
extern u8 func_80033604(void);
extern void func_80037780(s32, s32, void *, SVECTOR *);
extern u8 func_80089d54(S_arg0 *, s32, s32, s32);

void func_800819b8(S_arg0 *arg0) {
    SVECTOR sv;
    s8 arr[2] = { 15, 17 };
    u8 v;

    switch (arg0->f6) {
    case 0:
        arg0->f1E8.w = 0x0D000F00;
        arg0->f1F4 = 0x800;
        arg0->f6 = 1;
        arg0->f206 = 6;
        arg0->f207 = 6;
        arg0->f25C |= 1;
    case 1:
        if (arg0->f206 != 0) {
            arg0->f206--;
            arg0->f2C += 50;
        }
        if (arg0->f206 == 0 && arg0->f207 != 0) {
            arg0->f207--;
            arg0->f2C -= 50;
        }
        arg0->f66 += arg0->f1F4;
        func_8003331c(arg0, arg0->f224, arg0->f228, 0);
        arg0->f66 -= arg0->f1F4;
        arg0->f6 += func_80089d54(arg0, arg0->f224, arg0->f228, 0x100);
        v = arg0->f1E8.b.b1;
        if (v >= 0x29 && v < 0x63 && (v & 1) == 0) {
            S_part *p = arg0->f234;
            sv.vx = 0;
            sv.vy = 0;
            sv.vz = 0;
            func_80037780((func_80033604() << 3) + 0x400, func_80033604() << 4, &p[8].f38, &sv);
        }
        if (arg0->f1E8.b.b1 >= 0x64 && arg0->f1E8.b.b1 < 0x69) {
            S_part *q;
            {
                S_part *p = arg0->f234;
                sv.vx = 0;
                sv.vy = 0;
                sv.vz = 0;
                func_80037780(0x1000, func_80033604() << 4, &p[8].f38, &sv);
            }
            {
                S_part *p = arg0->f234;
                sv.vx = 0;
                sv.vy = 0;
                sv.vz = 0;
                func_80037780(0x1400, func_80033604() << 4, &p[8].f38, &sv);
            }
            q = &arg0->f234[8];
            arg0->f234[8].f0 |= 0x80;
            q->f130 = 0x40;
            q->f134 = 0x202030;
            q = &arg0->f234[0];
            q->f130 = 0x80;
            q->f134 = 0x101030;
            q->f0 |= 0x80;
        }
        break;
    case 2:
        break;
    }
}

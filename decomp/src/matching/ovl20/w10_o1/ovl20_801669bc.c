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
    u8 pad4[0x56];
    u16 f5A;
    u8 pad5C[0x11C];
} Part;

typedef struct {
    u8 pad0[4];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f4;
    u8 pad8[0x5E];
    u16 f66;
    u8 pad68[0x180];
    s32 f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    u8 pad1F6[0x3E];
    Part *f234;
    u8 pad238[0x24];
    u8 f25C;
    u8 pad25D[0x5D];
    u16 f2BA;
    u8 pad2BC[2];
    u8 f2BE;
} Work;

extern void func_80032b5c(void *, s32);
extern void func_800334c8(void *, s32, s32, s32);
extern u32 func_80033604(void);
extern s32 func_80089d54(void *, s32, s32, s32);
extern s8 ovl20_D_80167fca;
extern s8 ovl20_D_80167fcb;

void ovl20_801669bc(Work *arg0, s32 arg1, s32 arg2) {
    s32 pad[10];
    Part *p;

    arg0->f2BE |= 0x82;
    switch (arg0->f4.b.b2) {
    case 0:
        p = arg0->f234;
        arg0->f1E8 = 0x06000700;
        arg0->f4.b.b2 = 1;
        arg0->f1F4 = 0;
        arg0->f25C &= 0xFD;
        arg0->f66 += p->f5A;
        p->f5A = 0;
        arg0->f2BA |= 0x1000;
    case 1:
        func_800334c8(arg0, arg1, arg2, 0);
        if (func_80089d54(arg0, arg1, arg2, 0x200) != 0) {
            arg0->f4.w = 0x01010000;
            arg0->f2BE &= 0x7F;
            p = &arg0->f234[2];
            p[0].f0 &= ~0xC00;
            p[1].f0 &= ~0xC00;
            arg0->f2BA &= 0xEFFF;
        }
        func_80032b5c(arg0, 0);
        break;
    }
    if ((*((u8 *)arg0 + 0x1E9) & 0xF) == 0) {
        ovl20_D_80167fca = 3 - (func_80033604() & 0xFF) % 6U;
        ovl20_D_80167fcb = 15 - (func_80033604() & 0xFF) % 30U;
    }
}

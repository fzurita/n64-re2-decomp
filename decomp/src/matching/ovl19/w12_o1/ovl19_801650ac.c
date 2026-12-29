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
    u8 pad04[0x34];
    u8 f38[0xF8];
    s32 f130;
    s32 f134;
    u8 pad138[0x40];
} Part178;

typedef struct {
    u8 pad00[4];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f04;
    u8 pad08[0x20];
    s32 f28;
    u8 pad2C[0x3A];
    s16 f66;
    u8 pad68[0x180];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f1E8;
    u8 pad1EC[0x48];
    Part178 *f234;
    u8 pad238[0x24];
    s8 f25C;
    u8 pad25D[0x12];
    u8 f26F;
} Work;

extern void func_80032b5c(Work *, s32);
extern void func_800334c8(Work *, s32, s32, s32);
extern u32 func_80033604(void);
extern void func_80037780(s32, s16, void *, s32);
extern void func_80077adc(s32, s32 *);
extern s32 func_80089d54(Work *, s32, s32, s32);

void ovl19_801650ac(Work *arg0, s32 arg1, s32 arg2) {
    s32 pad[2];
    Part178 *p;

    switch (arg0->f04.b.b2) {
    case 0:
        arg0->f1E8.w = 0x700;
        arg0->f04.b.b2 = 1;
        func_80077adc(0x04000001, &arg0->f28);
    case 1:
        func_80089d54(arg0, arg1, arg2, 0x200);
        break;
    case 2:
        arg0->f1E8.w = 0x04000700;
        arg0->f04.b.b2 = 3;
        arg0->f26F &= 0x7F;
    case 3:
        if (func_80089d54(arg0, arg1, arg2, 0x100) != 0) {
            arg0->f04.w = 0x01000000;
        }
        break;
    case 4:
        p = arg0->f234;
        arg0->f1E8.w = 0x01000F00;
        arg0->f04.b.b2 = 5;
        arg0->f25C = 1;
        p->f130 = 0x40;
        p->f134 = 0x101010;
        p->f00 |= 0x80;
        goto lbl_150;
    case 6:
        p = &arg0->f234[8];
        arg0->f1E8.w = 0x02000F00;
        arg0->f04.b.b2 = 7;
        p->f00 |= 0x80;
        p->f130 = 0x40;
        p->f134 = 0x101010;
    case 5:
    case 7:
    lbl_150:
        func_80089d54(arg0, arg1, arg2, 0x100);
        break;
    case 8:
        arg0->f1E8.w = 0x03000F00;
        arg0->f04.b.b2 = 9;
        p = &arg0->f234[8];
        func_80037780(0x213E8, arg0->f66, p->f38, 0);
        func_80037780(0x21000, (s16)(arg0->f66 + 0x800), p->f38, 0);
    case 9:
        {
            Part178 *base = arg0->f234;
            p = &base[8];
            if (arg0->f1E8.b.b1 < 0xF && !(arg0->f1E8.b.b1 & 1)) {
                func_80037780(((func_80033604() & 0xFF) << 3) + 0x400, arg0->f66, base[8].f38, 0);
            }
            if (arg0->f1E8.b.b1 == 0x2D || arg0->f1E8.b.b1 == 0x30 || arg0->f1E8.b.b1 == 5) {
                func_80037780(0x21000, arg0->f66, p->f38, 0);
            }
        }
        func_800334c8(arg0, arg1, arg2, 0);
        arg0->f04.b.b2 += func_80089d54(arg0, arg1, arg2, 0x100);
        func_80032b5c(arg0, 0);
        break;
    case 10:
        arg0->f04.w = 0x07000000;
        break;
    }
}

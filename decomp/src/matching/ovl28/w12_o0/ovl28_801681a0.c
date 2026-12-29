#include "common.h"

typedef struct {
    u32 f00;
    u8 pad04[0x34];
    u8 f38[0xF8];
    s32 f130;
    s32 f134;
    u8 pad138[0x40];
} Part; /* size 0x178 */

typedef struct {
    u32 f00;
    u8 pad04[2];
    u8 f06;
    u8 pad07[0x21];
    s32 f28[3];
    u8 pad34[0x32];
    s16 f66;
    u8 pad68[0x180];
    union {
        u32 word;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } bytes;
    } f1E8;
    u8 pad1EC[0x48];
    Part *f234;
    u8 pad238[0x24];
    s8 f25C;
    u8 pad25D[0x12];
    u8 f26F;
} EnemyWork;

typedef struct {
    u8 pad0[0x19A5C];
    u32 f19A5C;
    u8 pad19A60[0x212];
    s16 f19C72;
} GState;

extern u32 func_80033604(void);
extern void func_80037780(s32, s32, void *, s32);
extern void func_80052bd0(s32, s32);
extern void func_80052c6c(s32, s32, s32);
extern void func_80052d10(s32, s32, s32, s32);
extern void func_80077adc(s32, void *);
extern s32 func_80089d54(EnemyWork *, s32, s32, s32);
extern GState D_800c76b0;

void ovl28_801681a0(EnemyWork *arg0, s32 arg1, s32 arg2) {
    Part *p;

    switch (arg0->f06) {
        case 0:
            arg0->f1E8.word = 0x07000300;
            arg0->f06 = 1;
            D_800c76b0.f19A5C |= 0x40;
            arg0->f25C = 1;
            arg0->f26F |= 0x80;
            D_800c76b0.f19C72 = -1;
            func_80037780(0x21000, arg0->f66, arg0->f234[8].f38, 0);
            func_80077adc(0x04020001, arg0->f28);
            func_80052bd0(2, 0);
            func_80052c6c(10, 250, 0);
            func_80052d10(30, 250, 80, 10);
            func_80052bd0(2, 55);
            func_80052bd0(3, 60);
            func_80052bd0(3, 66);
            func_80052bd0(8, 75);
            func_80052c6c(30, 120, 45);
            func_80052d10(30, 120, 0, 75);
            func_80052c6c(5, 250, 170);
            func_80052d10(60, 250, 0, 175);
        case 1:
            if (arg0->f1E8.bytes.b1 == 0x17) {
                func_80077adc(0x04030001, arg0->f28);
            }
            if (arg0->f1E8.bytes.b1 < 10) {
                p = &arg0->f234[0];
                func_80037780(((func_80033604() & 1) << 16) | 0x1000, arg0->f66, p->f38, 0);
                p = &arg0->f234[0];
                func_80037780(((func_80033604() & 1) << 16) | 0x1000, arg0->f66, p[8].f38, 0);
            }
            if (arg0->f1E8.bytes.b1 == 5) {
                p = &arg0->f234[8];
                p->f00 |= 0x80;
                p->f130 = 0x40;
                p->f134 = 0x202030;
                p = &arg0->f234[0];
                p->f130 = 0x80;
                p->f134 = 0x101030;
                p->f00 |= 0x80;
            }
            if (func_80089d54(arg0, arg1, arg2, 0x400) != 0) {
                arg0->f06 = 2;
                arg0->f00 |= 2;
            }
            break;
        case 2:
            break;
    }
}

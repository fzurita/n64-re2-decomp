#include "common.h"

typedef struct {
    s16 x, y, z;
} SVec;

typedef struct {
    u8 pad0[0xC];
    s16 f0C;
    u8 pad0E[0xA];
    s16 f18;
} SubObj;

typedef struct {
    u8 pad0[0x120];
    SubObj *f120;
} Arg1Work;

typedef struct {
    u8 pad0[0x66];
    s16 f66;
    u8 pad68[0x1CC];
    u8 *f234;
    u8 pad238[0x7D];
    u8 f2B5;
    u8 pad2B6[1];
    u8 f2B7;
    u16 f2B8;
    s16 f2BA;
} EnemyWork;

extern u32 func_80033604(void);
extern void func_80037780(s32, s16, u8 *, SVec *);
extern void func_80052bd0(s32, s32);
extern void func_80052c6c(s32, s32, s32);
extern void func_80077d18(s32, void *);

void ovl32_801661ec(EnemyWork *arg0, Arg1Work *arg1) {
    SVec sv;
    u8 *p234;

    switch (arg0->f2B5) {
    case 0:
        arg0->f2B5 = 1;
        arg0->f2B8 = 0;
        arg0->f2BA = 0;
        arg0->f2B7 = 0;
        func_80052bd0(0x1E, 0);
        func_80052c6c(0x23, 0xFA, 0xF);
    case 1:
        if (arg1->f120->f18 != 0) {
            arg1->f120->f18 >>= 1;
            arg0->f2B8 = 0x400;
        }
        arg1->f120->f0C -= arg0->f2B8;
        if (arg1->f120->f0C < -0xFD0) {
            arg0->f2B5 = 2;
        }
        arg0->f2B8 += 0x20;
        break;
    case 2:
        arg1->f120->f0C += arg0->f2B8;
        if (arg1->f120->f0C >= 0x2711) {
            arg0->f2B5 = 3;
            arg0->f2B7 = (func_80033604() & 0x3F) + 0x40;
            arg0->f2B8 = 0;
            arg0->f2BA = (func_80033604() & 0xFF) + ((func_80033604() & 0xFF) << 1) + ((func_80033604() & 0xFF) << 2) + ((func_80033604() & 0xFF) << 3) + ((func_80033604() & 0xFF) << 4);
            func_80077d18((func_80033604() & 1) ? 6 : 0xE, arg0);
            p234 = arg0->f234;
            sv.x = 0;
            sv.y = 0x100 - ((func_80033604() & 0xFF) << 1);
            sv.z = 0x100 - ((func_80033604() & 0xFF) << 1);
            p234 += 0x618;
            func_80037780(((func_80033604() & 0xFF) << 2) + 0x1FA0, arg0->f66, p234, &sv);
            sv.x = 0;
            sv.y = 0x100 - ((func_80033604() & 0xFF) << 1);
            sv.z = 0x100 - ((func_80033604() & 0xFF) << 1);
            func_80037780((((func_80033604() & 0xFF) << 2) + 0x1FA0) | 0x10000, arg0->f66, p234, &sv);
            func_80052bd0((func_80033604() & 3) + 2, func_80033604() & 3);
            func_80052c6c((func_80033604() & 3) + 3, 0xFA, func_80033604() & 3);
        }
        break;
    case 3:
        arg1->f120->f0C -= arg0->f2B8;
        if (arg1->f120->f0C < arg0->f2BA) {
            arg0->f2B5 = 2;
            arg0->f2B8 = ((func_80033604() & 0xFF) << 2) + 0x800;
        }
        arg0->f2B8 += (s8)arg0->f2B7;
        break;
    }
}

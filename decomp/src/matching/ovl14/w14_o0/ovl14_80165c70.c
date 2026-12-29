#include "common.h"

typedef struct {
    s16 x, y, z, pad;
} SVec;

typedef struct {
    u32 f00;
    u32 f04;
    u8 pad08[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x32];
    s16 f66;
    u8 pad68[0x17A];
    s16 f1E2;
    u8 pad1E4[4];
    u32 f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    s16 f1F6;
    u8 pad1F8[0xE];
    u8 f206;
    u8 f207;
    u8 pad208[0x56];
    s16 f25E;
    u8 pad260[0xF];
    u8 f26F;
    u8 pad270[0x4C];
    s32 f2BC;
    u8 pad2C0[8];
    u16 f2C8;
    u8 pad2CA[4];
    s8 f2CE;
} EnemyWork;

extern void func_80032c6c(void *, s32, s32);
extern void func_800334c8(void *, s32, s32, s32);
extern void func_80036dc4(void *, s32, s32, s32);
extern void func_80036e70(void *);
extern void func_800837d0(s16, SVec *, SVec *);
extern s32 func_8008a994(void *, s32, s32, s32);
extern void ovl14_801629c0(void *);
extern SVec ovl14_D_80168858;

void ovl14_80165c70(EnemyWork *arg0, s32 arg1, s32 arg2) {
    s32 diff;
    s32 abs_diff;

    switch (*((u8 *)arg0 + 6)) {
    case 0:
        arg0->f1F4 = 0;
        arg0->f1F6 = 0;
        arg0->f00 |= 0xC;
        arg0->f26F |= 0x80;
        diff = arg0->f207 - arg0->f206;
        abs_diff = diff < 0 ? -diff : diff;
        if (abs_diff >= 2) {
            diff /= -3;
        }
        if (arg0->f2C >= arg0->f25E - 0x903) {
            if (arg0->f2C > arg0->f25E - 0x631 || arg0->f2C < arg0->f25E - 0x66D) {
                s32 tmp = (u16)arg0->f2C + 0x64F;
                arg0->f1F6 = arg0->f25E - tmp;
                arg0->f1E2 = arg0->f1F6 / 22;
            } else {
                arg0->f1E2 = 0;
                arg0->f2C = arg0->f25E - 0x64F;
            }
            arg0->f1E8 = (diff < 0 ? 0x1A000000 : 0x0C000000) | 0xF00;
            *((u8 *)arg0 + 6) += 1;
        } else {
            arg0->f1E8 = 0x1B000F00;
            if (diff < 0) {
                arg0->f1F6 = 1;
            }
            *((u8 *)arg0 + 6) = 3;
            ovl14_801629c0(arg0);
            goto case_3;
        }
    case 1:
        if ((u16)(arg0->f1F6 + 0x14) >= 0x29U) {
            arg0->f1F6 -= arg0->f1E2;
            arg0->f2C += arg0->f1E2;
        }
        if (func_8008a994(arg0, arg1, arg2, 0x100) != 0) {
            SVec sp10 = ovl14_D_80168858;
            func_800837d0(arg0->f207 << 10, &sp10, &sp10);
            arg0->f28 += sp10.x;
            arg0->f30 += sp10.z;
            arg0->f2C = 0;
            func_80036e70(arg0);
            arg0->f2BC = 0;
            arg0->f66 = arg0->f206 << 10;
            *((u8 *)arg0 + 6) += 1;
        }
        break;
    case 2:
        *((s8 *)arg0 + 0x1E9) = 0;
        func_80036dc4(arg0, 3, 3, 0);
        arg0->f2CE = 4;
        arg0->f2C8 |= 2;
        arg0->f1F4++;
        arg0->f00 &= ~0xC;
        arg0->f26F &= 0x7F;
        if (arg0->f1F4 >= 4) {
            arg0->f04 = 0x010E0000;
        }
        break;
    case 3:
    case_3:
        func_800334c8(arg0, arg1, arg2, 0);
        if (func_8008a994(arg0, arg1, arg2, (arg0->f1F6 << 16) | 0x100) != 0) {
            *((u8 *)arg0 + 6) = 0;
        }
        if (arg0->f1F6 != 0) {
            func_80032c6c(arg0, 0x800, 0);
        } else {
            func_80032c6c(arg0, 0, 0);
        }
        break;
    }
}

/* Merged Pure-C TU: ovl14/ovl14_mod_07 (10 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;
typedef struct {
    u8 pad[0x2A];
    s16 unk2A;
    u8 pad2[6];
    s16 unk32;
} Global1130;

extern s32 ovl14_D_80168bf4;
extern s32 ovl14_D_80168d4c;
extern s32 D_800e9028;
extern Global1130 D_800e1130;

extern s32 func_80036be4();
extern f32 func_80077d18();
extern s32 ovl14_80167024();
extern s32 func_80036e70();
extern s32 ovl14_80162ba4();
extern s32 ovl14_8016775c();
extern s32 ovl14_80167c6c();
extern s32 func_80037780();
extern s32 func_8004276c();
extern s32 func_80032d14();

void ovl14_801681d8(void *arg0) {
    switch (*(u8 *)((u8 *)arg0 + 6)) {
    case 0:
        ovl14_80167024(arg0);
        break;
    case 1:
        func_80077d18(8, arg0);
        (*(u8 *)((u8 *)arg0 + 6))++;
        break;
    case 2:
        if (func_80036be4(arg0, 0xB, 0xF, 0) != 0) {
            *(s8 *)((u8 *)arg0 + 0x2B7) = 1;
            (*(u8 *)((u8 *)arg0 + 6))++;
        }
        break;
    }
}

void ovl14_80168288(void *arg0) {
    switch ((*(u8 *)((s8 *)(arg0) + (6)))) {
    case 0:
        func_80036e70(arg0);
        func_80077d18(8, arg0);
        ovl14_80162ba4(arg0, (s32 *)((unsigned char *)&ovl14_D_80168bf4 + ((*(u8 *)((s8 *)(arg0) + (0x2CB))) * 8)), 0);
        (*(s8 *)((s8 *)(arg0) + (0x1E8))) = 0;
        (*(u8 *)((s8 *)(arg0) + (6)))++;
    case 1:
        (*(u8 *)((s8 *)(arg0) + (6))) += func_80036be4(arg0, 9, 0, 0);
        break;
    case 2:
        (*(u8 *)((s8 *)(arg0) + (6)))++;
        break;
    case 3:
        if (func_80036be4(arg0, 0xB, 0xF, 0) != 0) {
            (*(s8 *)((s8 *)(arg0) + (0x2B7))) = 1;
            (*(u8 *)((s8 *)(arg0) + (6)))++;
        }
        break;
    }
}

void ovl14_80168388(void *arg0) {
    switch (*(u8 *)((s8 *)(arg0) + (6))) {
    case 0:
        ovl14_8016775c(arg0);
        break;
    case 1:
        func_80077d18(8, arg0);
        (*(u8 *)((s8 *)(arg0) + (6)))++;
        break;
    case 2:
        if (func_80036be4(arg0, 0xB, 0xF, 0) != 0) {
            (*(s8 *)((s8 *)(arg0) + (0x2B7))) = 1;
            (*(u8 *)((s8 *)(arg0) + (6)))++;
        }
        break;
    }
}

void ovl14_80168438(void) {

}

void ovl14_80168440(void) {

}

void ovl14_80168448(void *arg0) {
    ((s32 (*)()) (&ovl14_D_80168d4c)[(*(u8 *)((s8 *)(arg0) + (5)))])();
}

void ovl14_8016847c(void *arg0) {
    switch ((*(u8 *)((s8 *)(arg0) + (6)))) {
    case 0:
        ovl14_80167c6c(arg0);
        break;
    case 1:
        func_80077d18(8, arg0);
        (*(u8 *)((s8 *)(arg0) + (6))) += 1;
        break;
    case 2:
        if (func_80036be4(arg0, 0xB, 0xF, 0) != 0) {
            (*(s8 *)((s8 *)(arg0) + (0x2B7))) = 1;
            (*(u8 *)((s8 *)(arg0) + (6))) += 1;
        }
        break;
    }
}

void ovl14_8016852c(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    SVECTOR sv;
    u8 *temp_s0;

    temp_s0 = *(u8 **)((s8 *)(arg0) + (0x234)) + (arg5 * 0x178);
    func_8004276c(temp_s0 + 0x38, arg6, &sv);
    sv.vx += (*(s16 *)(temp_s0 + 0x4E));
    sv.vy += (*(s16 *)(temp_s0 + 0x52));
    sv.vz += (*(s16 *)(temp_s0 + 0x56));
    func_80037780((arg1 << 0x18) | (arg2 << 0x10) | arg3, (s16) arg4, &D_800e9028, &sv);
}

void ovl14_80168600(void *arg0, s32 arg1, s32 arg2, s32 arg3, s16 arg4, s32 arg5, s32 arg6) {
    func_80037780((arg1 << 0x18) | (arg2 << 0x10) | arg3, arg4, (*(s32 *)((s8 *)(arg0) + (0x234))) + (arg5 * 0x178) + 0x38, arg6);
}

s16 ovl14_80168654(void *arg0) {
    s16 var_v1;
    s16 temp_a0;
    s32 res;
    Global1130 *g = &D_800e1130;

    temp_a0 = (func_80032d14((*(s16 *)((s8 *)(arg0) + (0x2A))), (*(s16 *)((s8 *)(arg0) + (0x32))), g->unk2A, g->unk32) - (*(u16 *)((s8 *)(arg0) + (0x66)))) & 0xFFF;
    var_v1 = temp_a0;
    if (temp_a0 >= 0x801) {
        var_v1 = temp_a0 | 0xF000;
    }
    do {
        do {
            res = (s32)var_v1 << 16;
        } while (0);
    } while (0);
    return res >> 16;
}

/* Merged Pure-C TU: ovl01/game/ovl01_mod_208 (11 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    u8 f0;
    u8 f1;
} Pair2;
typedef struct {
    s32 f00;
    u8 pad04[0xA4];
    s32 fa8; s32 fac; s32 fb0; s32 fb4;
    u8 padb8[0xC];
    u16 fc4; u16 fc6; s32 fc8; s32 fcc;
    u8 padd0[0x178 - 0xD0];
} S7aElem;
typedef struct {
    u8 pad0[0x1AA];
    u16 f1aa;
    u8 pad1ac[0x88];
    S7aElem *f234;
} S7aArg;
typedef struct {
    u8 pad[0x21962];
    u8 f21962;
} S7ac14Glob;
typedef struct {
    u8 pad[0x234];
    u8 *f234;
} S7ac14Obj;

extern Pair2 D_8011a860[];
extern s32 D_80124838;
extern S7ac14Glob D_800c76b0;

void func_8007a7e4(void *arg0) {
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 var_a2;
    void *temp_v1;

    var_a2 = 7;
    if ((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0x200) {
        do {
            temp_v1 = (void *)((*(s32 *)((s8 *)(arg0) + (0x234))) + (D_8011a860[var_a2 - 1].f0 * 0x178));
            if ((*(s16 *)((s8 *)(temp_v1) + (0x11C))) == 0) {
                temp_v0 = (*(s32 *)((s8 *)(temp_v1) + (0x60))) + 0x10101;
                (*(s32 *)((s8 *)(temp_v1) + (0x60))) = temp_v0;
                if ((temp_v0 & 0xFFFFFF) == 0x404040) {
                    (*(s16 *)((s8 *)(temp_v1) + (0x11C))) = 1;
                }
            }
            if ((*(s16 *)((s8 *)(temp_v1) + (0x11C))) == 1) {
                temp_v0_2 = (*(s32 *)((s8 *)(temp_v1) + (0x60))) + 0xFFFEFEFF;
                (*(s32 *)((s8 *)(temp_v1) + (0x60))) = temp_v0_2;
                if (!(temp_v0_2 & 0xFFFFFF)) {
                    (*(s16 *)((s8 *)(temp_v1) + (0x11C))) = 2;
                    (*(u16 *)((s8 *)(arg0) + (0x1AA))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0xFDFF);
                    (*(s32 *)((s8 *)(temp_v1) + (4))) = (s32) ((*(s32 *)((s8 *)(temp_v1) + (4))) & ~2);
                }
            }
            var_a2 -= 1;
        } while (var_a2 != 0);
        temp_v0_3 = D_80124838 - 2;
        D_80124838 = temp_v0_3;
        if (temp_v0_3 < 0) {
            D_80124838 = 0;
        }
    }
}

void func_8007a8e0(void) {

}

void func_8007a8e8(void *arg0) {
    u16 temp_v1;

    temp_v1 = (*(u16 *)((s8 *)(arg0) + (0x1AA)));
    if (temp_v1 & 0x100) {
        (*(u16 *)((s8 *)(arg0) + (0x1AA))) = (u16) (temp_v1 & 0xFEFF);
    }
}

void func_8007a904(S7aArg *arg0) {
    extern s32 func_8008794c();

    if (arg0->f1aa & 0x100) {
        S7aElem *arr = arg0->f234;
        S7aElem *src = &arr[16];
        S7aElem *dst = &arr[1];
        arg0->f1aa &= 0xFEFF;
        dst->fa8 = src->fa8;
        dst->fac = src->fac;
        dst->fb0 = src->fb0;
        dst->fb4 = src->fb4;
        dst->fc4 = src->fc4;
        dst->fc6 = src->fc6;
        dst->fcc = src->fcc;
        dst->fc8 = src->fc8;
        if (((u32)dst << 1) & 1U) { dst->f00 = 0; }
        arr[16].f00 = 0;
        arg0->f234[2].f00 = 0;
        arg0->f234[3].f00 = 0;
        arg0->f234[4].f00 = 0;
        arg0->f234[5].f00 = 0;
        do { arg0->f234[6].f00 = 0; } while (0);
        arg0->f234[7].f00 = 0;
        func_8008794c(arg0, &arg0->f234[8], 1);
        func_8008794c(arg0, &arg0->f234[0], 1);
        func_8008794c(arg0, &arg0->f234[9], 1);
        func_8008794c(arg0, &arg0->f234[10], 1);
        func_8008794c(arg0, &arg0->f234[12], 1);
        func_8008794c(arg0, &arg0->f234[13], 1);
    }
}

void func_8007aa2c(void *arg0) {
    extern s32 func_8008794c();

    u16 temp_v1;

    temp_v1 = (*(u16 *)((s8 *)(arg0) + (0x1AA)));
    if (temp_v1 & 0x100) {
        (*(u16 *)((s8 *)(arg0) + (0x1AA))) = (u16) (temp_v1 & 0xFEFF);
        func_8008794c(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))) + 0xD38, 1);
        func_8008794c(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))), 1);
        func_8008794c(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))) + 0xBC0, 1);
        func_8008794c(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))) + 0x11A0, 1);
    }
}

void func_8007aaa8(void *arg0) {
    extern s32 func_8008794c();

    u16 temp_v1;

    temp_v1 = (*(u16 *)((s8 *)(arg0) + (0x1AA)));
    if (temp_v1 & 0x100) {
        (*(u16 *)((s8 *)(arg0) + (0x1AA))) = (u16) (temp_v1 & 0xFEFF);
        func_8008794c(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))) + 0x11A0, 1);
        func_8008794c(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))) + 0xD38, 1);
        func_8008794c(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))), 1);
        func_8008794c(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))) + 0xBC0, 1);
    }
}

void func_8007ab24(void *arg0) {
    extern void func_8008794c(void *, s32, s32);

    u16 temp_v1;

    temp_v1 = (*(u16 *)((s8 *)(arg0) + (0x1AA)));
    if (temp_v1 & 0x100) {
        (*(u16 *)((s8 *)(arg0) + (0x1AA))) = (u16) (temp_v1 & 0xFEFF);
        func_8008794c(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))) + 0x11A0, 1);
        func_8008794c(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))) + 0xD38, 1);
        func_8008794c(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))), 1);
        func_8008794c(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))) + 0x178, 1);
        func_8008794c(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))) + 0x2F0, 1);
        func_8008794c(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))) + 0x758, 1);
        func_8008794c(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))) + 0xEB0, 1);
        func_8008794c(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))) + 0x1318, 1);
        func_8008794c(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))) + 0xBC0, 1);
        func_8008794c(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))), 1);
    }
}

void func_8007ac14(S7ac14Obj *arg0) {
    extern void func_8008794c(S7ac14Obj *, void *, s32);

    if (D_800c76b0.f21962 & 0xC) {
        func_8008794c(arg0, arg0->f234, 1);
        func_8008794c(arg0, arg0->f234 + 0xBC0, 1);
        func_8008794c(arg0, arg0->f234 + 0xD38, 1);
        func_8008794c(arg0, arg0->f234 + 0xEB0, 1);
        func_8008794c(arg0, arg0->f234 + 0x11A0, 1);
        func_8008794c(arg0, arg0->f234 + 0x1318, 1);
    }
}

void func_8007acc0(void *arg0) {
    extern s32 func_8008794c();

    u16 temp_v1;

    temp_v1 = (*(u16 *)((s8 *)(arg0) + (0x1AA)));
    if (temp_v1 & 0x100) {
        (*(u16 *)((s8 *)(arg0) + (0x1AA))) = (u16) (temp_v1 & 0xFEFF);
        func_8008794c(arg0, (*(s32 **)((s8 *)(arg0) + (0x234))), 1);
        func_8008794c(arg0, (unsigned char *)((*(s32 **)((s8 *)(arg0) + (0x234)))) + 0xBC0, 1);
    }
}

void func_8007ad14(void *arg0) {
    extern s32 func_8008794c();

    u16 temp_v1;

    temp_v1 = (*(u16 *)((s8 *)(arg0) + (0x1AA)));
    if (temp_v1 & 0x200) {
        (*(u16 *)((s8 *)(arg0) + (0x1AA))) = (u16) (temp_v1 & 0xFDFF);
        func_8008794c(arg0, (*(s32 **)((s8 *)(arg0) + (0x234))), 1);
        func_8008794c(arg0, (unsigned char *)((*(s32 **)((s8 *)(arg0) + (0x234)))) + 0xBC0, 1);
    }
}

void func_8007ad68(void) {

}

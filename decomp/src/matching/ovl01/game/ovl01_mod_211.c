/* Merged Pure-C TU: ovl01/game/ovl01_mod_211 (36 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    u8 pad0[0x1AA];
    union { u16 h; struct { u8 hi; u8 lo; } b; } f1AA;
    u8 pad1AC[0x10C];
    u16 f2B8;
} Arg7bc9c;
typedef struct {
    u8 pad[5];
    u8 unk5;
} Obj_8007bd9c;
typedef struct {
    u8 pad[5];
    u8 f5;
} Unk_func_8007be18;
typedef struct {
    u8 pad[5];
    u8 f5;
} Unk7be94;
typedef void (*Fn3)(void *, s32, s32);
typedef void (*Fn1)(void *);
typedef struct {
    u8 pad[5];
    u8 f5;
} Unk_func_8007c008;
typedef struct {
    u8 pad[5];
    u8 f5;
} Unk7c084;
typedef struct {
    u8 pad[5];
    u8 f5;
} Unk_func_8007c1f8;
typedef struct {
    u8 pad[5];
    u8 f5;
} Unk7c274;
typedef struct S_obj {
    u8 pad0[4];
    s32 f4;
    u8 pad8[0x26];
    u16 f2E;
    u8 pad30[0x1C0];
    u16 f1F0;
    s16 f1F2;
    u8 pad1F4[0x5C];
    struct S_obj *f250;
} S_obj;
typedef struct Obj7c5b4 {
    u8 pad0[4];
    s32 f4;
    u8 pad8[0x26];
    s16 f2E;
    u8 pad30[0x17A];
    u16 f1AA;
    u8 pad1AC[0x44];
    u16 f1F0;
    s16 f1F2;
    u8 pad1F4[0x5C];
    struct Obj7c5b4 *f250;
} Obj7c5b4;
typedef struct {
    u8 pad0[4];
    u32 f04;
    u8 pad08[0x1A2];
    u16 f1AA;
    u8 pad1AC[0x41];
    u8 f1ED;
    u8 pad1EE[4];
    s16 f1F2;
    u8 pad1F4[10];
    s16 f1FE;
    u8 pad200[0x8C];
    u32 f28C;
    u8 pad290[0x24];
    s16 f2B4;
    s16 f2B6;
    u16 f2B8;
    u16 f2BA;
} Obj7c724;
typedef struct {
    u8 pad0[6];
    u8 f06;
} Obj7c724_06;
typedef struct {
    u8 pad0[8];
    u8 f08;
} Target7c724;
typedef struct {
    u8 pad0[0x19A7A];
    u16 f19A7A;
    u8 pad19A7C[9];
    u8 f19A85;
    u8 pad19A86[0x22];
    s32 f19AA8;
    s32 f19AAC;
    s32 f19AB0;
    u8 pad19AB4[0x7EAB];
    u8 f2195F;
} GlobalC76B0;
typedef struct {
    u8 pad0[0x2195F];
    u8 f2195F;
} S_800c76b0;
typedef struct {
    u8 pad0[8];
    u8 f8;
} S_b54c;
typedef struct {
    u32 f0;
    u32 f4;
    u8 pad8[0x1A2];
    u16 f1AA;
    u8 pad1AC[0x41];
    u8 f1ED;
    u8 pad1EE[4];
    s16 f1F2;
    u8 pad1F4[0xA];
    s16 f1FE;
    u8 pad200[0xB4];
    s16 f2B4;
    s16 f2B6;
    s16 f2B8;
    u16 f2BA;
} S_arg0;
typedef struct {
    u16 a[3];
} S7caec;
typedef struct {
    u8 pad0[6];
    u8 f06;
    u8 pad1[0x1E1];
    s32 f1e8;
    u8 pad2[1];
    s8 f1ed;
    u8 pad3[0x2E];
    s32 f21c;
    s32 f220;
} Arg7caec;
typedef struct {
    u32 f0;
    s32 f4;
    u8 pad8[0x1A2];
    u16 f1AA;
    u8 pad1AC[0x44];
    u16 f1F0;
    s16 f1F2;
    u8 pad1F4[0x5C];
    void *f250;
    u8 pad254[0x72];
    u8 f2C6;
} Obj_7cb74;
typedef struct Obj7cc24 {
    u8 pad0[4];
    s32 f4;
    u8 pad8[0x26];
    s16 f2E;
    u8 pad30[0x17A];
    u16 f1AA;
    u8 pad1AC[0x44];
    u16 f1F0;
    s16 f1F2;
    u8 pad1F4[0x5C];
    struct Obj7cc24 *f250;
} Obj7cc24;
typedef struct {
    u8 pad0[0x19A85];
    u8 f19A85;
} S_800c76b0_u24;
typedef struct {
    u8 pad0[8];
    u8 f8;
    u8 pad9[0x1F];
    s32 f28;
    u8 pad2C[4];
    s32 f30;
} Sub_b54c;
typedef struct {
    u8 pad0[4];
    u32 f4;
    u8 pad8[0x5E];
    u16 f66;
    u8 pad68[0x142];
    u16 f1AA;
    u32 f1AC;
    u8 pad1B0[0x3D];
    s8 f1ED;
    u8 pad1EE[0x72];
    s16 f260;
    s16 f262;
    u8 pad264[0x28];
    u32 f28C;
    u8 pad290[0x28];
    u16 f2B8;
    u16 f2BA;
    s16 f2BC;
    u16 pad2BE;
    s16 f2C0;
} Arg_7ccec;
typedef struct {
    u8 pad_0[0x4];
    s32 f_0x4;
    u8 pad_1[0x5E];
    u16 f_0x66;
    u8 pad_2[0x144];
    s32 f_0x1AC;
    u8 pad_3[0xB0];
    s16 f_0x260;
    s16 f_0x262;
    u8 pad_4[0x54];
    u16 f_0x2B8;
    u16 f_0x2BA;
    s16 f_0x2BC;
    u8 pad_5[0x2];
    u16 f_0x2C0;
} M2cAutoStruct_func_8007cf98_arg0;
typedef struct {
    u8 pad[0x19A85];
    u8 f19a85;
} G800c76b0;
typedef struct {
    s16 a[3];
} S16x3;
typedef struct {
    u8 pad0[4];
    u32 f04;
    u8 pad08[0x1A0];
    s16 f1A8;
    u8 pad1AA[2];
    u32 f1AC;
    u8 pad1B0[0x30];
    s16 f1E0;
    u8 pad1E2[6];
    s32 f1E8;
    u8 pad1EC[1];
    s8 f1ED;
    u8 pad1EE[6];
    s16 f1F4;
    s16 f1F6;
    u8 pad1F8[0x1C];
    s32 *f214;
    u8 pad218[4];
    s32 f21C;
    s32 f220;
    u8 pad224[0x3A];
    s16 f25E;
    u8 pad260[0x2C];
    u32 f28C;
    u8 pad290[0x2A];
    u16 f2BA;
} Arg7d154;
typedef struct {
    u8 pad0[6];
    u8 f06;
} Arg7d154_06;
typedef struct {
    u8 pad0[0x28];
    s32 f28;
    s32 f2C;
    s32 f30;
} TargetObj;
typedef struct {
    u8 pad0[4];
    s32 f4;
    u8 pad8[0x5E];
    u16 f66;
    u8 pad68[0x144];
    u32 f1AC;
    u8 pad1B0[0xB0];
    s16 f260;
    s16 f262;
    u8 pad264[0x54];
    u16 f2B8;
    u16 f2BA;
    s16 f2BC;
    s16 pad2BE;
    s16 f2C0;
} WorkObj;
typedef struct M2cAutoStruct_func_8007d4b0_arg0 { u8 pad_0[0x4]; s32 f_0x4; u8 pad_1[0x5E]; u16 f_0x66; u8 pad_2[0x144]; s32 f_0x1AC; u8 pad_3[0xB0]; s16 f_0x260; s16 f_0x262; u8 pad_4[0x54]; u16 f_0x2B8; u16 f_0x2BA; s16 f_0x2BC; u8 pad_5[0x2]; u16 f_0x2C0; } M2cAutoStruct_func_8007d4b0_arg0;
typedef struct {
    s8 a[3];
} S_b9c20;
typedef struct {
    u8 pad0[6];
    u8 f6;
    u8 pad7[0x1A1];
    s16 f1A8;
    u8 pad1AA[0x36];
    s16 f1E0;
    u8 pad1E2[6];
    s32 f1E8;
    u8 pad1EC[0];
    u8 pad1EC_x[0];
} S_dummy;
typedef struct {
    u8 pad0[6];
    u8 f6;
    u8 pad7[0x1A1];
    s16 f1A8;
    u8 pad1AA[0x36];
    s16 f1E0;
    u8 pad1E2[6];
    s32 f1E8;
    u8 pad1EC;
    s8 f1ED;
    u8 pad1EE[0x26];
    s32 *f214;
    u8 pad218[4];
    s32 f21C;
    s32 f220;
    u8 pad224[0x3A];
    s16 f25E;
} S_arg0_bad;
typedef struct {
    u8 pad0[6];
    u8 f6;
    u8 pad7[0x1A1];
    s16 f1A8;
    u8 pad1AA[0x36];
    s16 f1E0;
    u8 pad1E2[6];
    s32 f1E8;
    u8 pad1EC;
    s8 f1ED;
    u8 pad1EE[0x26];
    s32 *f214;
    u8 pad218[4];
    s32 f21C;
    s32 f220;
    u8 pad224[0x3A];
    s16 f25E;
} S_arg0_ok;
typedef struct {
    u8 pad0[6];
    u8 f6;
    u8 pad7[0x1A1];
    s16 f1A8;
    u8 pad1AA[0x36];
    s16 f1E0;
    u8 pad1E2[6];
    s32 f1E8;
    u8 pad1EC[1];
    s8 f1ED;
    u8 pad1EE[0x26];
    u32 *f214;
    u8 pad218[4];
    s32 f21C;
    s32 f220;
    u8 pad224[0x3A];
    s16 f25E;
} S_arg0_fix;
typedef struct {
    u8 pad0[6];
    u8 f6;
    u8 pad7[0x1A1];
    s16 f1A8;
    u8 pad1AA[0x36];
    s16 f1E0;
    u8 pad1E2[6];
    union {
        s32 f1E8;
        struct {
            u8 b0;
            u8 b1;
            u8 f1EA;
            u8 b3;
        } bytes;
    } u1E8;
    u8 pad1EC;
    s8 f1ED;
    u8 pad1EE[0x26];
    u32 *f214;
    u8 pad218[4];
    s32 f21C;
    s32 f220;
    u8 pad224[0x3A];
    s16 f25E;
} S_arg0_u29;
typedef struct {
    u8 pad[0x19AE6];
    s16 f19ae6;
} G800c76b0_u30;
typedef struct {
    u8 a[3];
} Byte3;
typedef struct {
    u8 pad0[6];
    u8 f06;
    u8 pad07[0x21];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x1AC];
    s16 f1E0;
    u8 pad1E2[6];
    s32 f1E8;
    u8 pad1EC[1];
    s8 f1ED;
    u8 pad1EE[6];
    s16 f1F4;
    s16 f1F6;
    u8 pad1F8[0xE];
    u8 f206;
    u8 pad207[0xD];
    s32 *f214;
} Arg7d814;
typedef struct {
    u8 pad0[0x1EA];
    u8 f1EA;
} Arg7d814_1EA;
typedef struct {
    u8 pad[0x19AA8];
    s32 f19AA8;
    s32 pad19AAC;
    s32 f19AB0;
} S_800c76b0_u32;
typedef struct {
    s16 a[3];
} S7d9e0Tbl;
typedef struct {
    u8 pad0[6];
    u8 f06;
    u8 pad1[0x1E0 - 7];
    s32 f1e0;
    s16 f1e4;
    u8 pad2[2];
    s32 f1e8;
    u8 pad3[1];
    s8 f1ed;
    u8 pad4[0x214 - 0x1EE];
    s32 *f214;
    u8 pad5[4];
    s32 f21c;
    s32 f220;
} S7d9e0Obj;

extern void (*D_8011af48[])(void *, s32, s32);
extern u8 D_8011af74[];
extern u8 D_8011af7f;
extern void (*D_8011af80[])(Obj_8007bd9c *);
extern void (*D_8011aff0[])(Unk_func_8007be18 *);
extern void (*D_8011b028[])(Unk7be94 *);
extern Fn1 D_8011b060[];
extern void (*D_8011b098[])(void *);
extern void (*D_8011b0d0[])(Unk_func_8007c008 *);
extern void (*D_8011b108[])(Unk7c084 *);
extern Fn1 D_8011b140[];
extern void (*D_8011b178[])(void *);
extern void (*D_8011b1b0[])(Unk_func_8007c1f8 *);
extern void (*D_8011b1e8[])(Unk7c274 *);
extern u16 D_8011b562;
extern u16 D_8011b560;
extern s32 D_800e1130;
extern u8 D_8011b220[];
extern void (*D_8011b250[])(void *, u16);
extern void (*D_8011b25c[])(S_arg0 *, u16);
extern S7caec D_800b9c10;
extern void (*D_8011b268[])(void *, u16);
extern S_b9c20 D_800b9c20;
extern Byte3 D_800b9c24;
extern void (*D_8011b274[])(void *);

extern void func_800807cc(void);
extern u32 func_80080af4(void *, s32);
extern s32 func_80032f64();
extern void func_80033680(void *, s32, s32);
extern void func_8007db38(void *, s32, s32);

void func_8007bc9c(Arg7bc9c *arg0, s32 arg1, s32 arg2) {
    u8 prev;
    func_800807cc();
    if (D_8011af7f == 0) {
        prev = arg0->f1AA.b.lo & 0xF;
        arg0->f1AA.h &= 0xFF00;
        arg0->f1AA.h |= func_80080af4(arg0, 0xBB8);
        arg0->f2B8 &= 0x7FFF;
        if (prev != (arg0->f1AA.h & 0xF)) {
            arg0->f2B8 &= 0x7FFC;
            arg0->f2B8 = (arg0->f2B8 | D_8011af74[arg0->f1AA.h & 0xF]) | 0x8000;
        }
        D_8011af7f = 0xF;
    } else {
        D_8011af7f--;
    }
    D_8011af48[arg0->f1AA.h & 0xF](arg0, arg1, arg2);
}

void func_8007bd9c(Obj_8007bd9c *arg0, s32 arg1, s32 arg2) {
    extern void (*D_8011afb8[])(Obj_8007bd9c *, s32, s32);

    D_8011af80[arg0->unk5](arg0);
    D_8011afb8[arg0->unk5](arg0, arg1, arg2);
}

void func_8007be18(Unk_func_8007be18 *arg0, s32 arg1, s32 arg2) {
    extern void (*D_8011afb8[])(Unk_func_8007be18 *, s32, s32);

    D_8011aff0[arg0->f5](arg0);
    D_8011afb8[arg0->f5](arg0, arg1, arg2);
}

void func_8007be94(Unk7be94 *arg0, s32 arg1, s32 arg2) {
    extern void (*D_8011afb8[])(Unk7be94 *, s32, s32);

    D_8011b028[arg0->f5](arg0);
    D_8011afb8[arg0->f5](arg0, arg1, arg2);
}

void func_8007bf10(void *arg0, s32 arg1, s32 arg2) {
    extern Fn3 D_8011afb8[];

    D_8011b060[*(u8 *)((u8 *)arg0 + 5)](arg0);
    D_8011afb8[*(u8 *)((u8 *)arg0 + 5)](arg0, arg1, arg2);
}

void func_8007bf8c(void *arg0, s32 arg1, s32 arg2) {
    extern void (*D_8011afb8[])(void *, s32, s32);

    D_8011b098[(*(u8 *)((s8 *)(arg0) + (5)))](arg0);
    D_8011afb8[(*(u8 *)((s8 *)(arg0) + (5)))](arg0, arg1, arg2);
}

void func_8007c008(Unk_func_8007c008 *arg0, s32 arg1, s32 arg2) {
    extern void (*D_8011afb8[])(Unk_func_8007c008 *, s32, s32);

    D_8011b0d0[arg0->f5](arg0);
    D_8011afb8[arg0->f5](arg0, arg1, arg2);
}

void func_8007c084(Unk7c084 *arg0, s32 arg1, s32 arg2) {
    extern void (*D_8011afb8[])(Unk7c084 *, s32, s32);

    D_8011b108[arg0->f5](arg0);
    D_8011afb8[arg0->f5](arg0, arg1, arg2);
}

void func_8007c100(void *arg0, s32 arg1, s32 arg2) {
    extern Fn3 D_8011afb8[];

    D_8011b140[*(u8 *)((u8 *)arg0 + 5)](arg0);
    D_8011afb8[*(u8 *)((u8 *)arg0 + 5)](arg0, arg1, arg2);
}

void func_8007c17c(void *arg0, s32 arg1, s32 arg2) {
    extern void (*D_8011afb8[])(void *, s32, s32);

    D_8011b178[(*(u8 *)((s8 *)(arg0) + (5)))](arg0);
    D_8011afb8[(*(u8 *)((s8 *)(arg0) + (5)))](arg0, arg1, arg2);
}

void func_8007c1f8(Unk_func_8007c1f8 *arg0, s32 arg1, s32 arg2) {
    extern void (*D_8011afb8[])(Unk_func_8007c1f8 *, s32, s32);

    D_8011b1b0[arg0->f5](arg0);
    D_8011afb8[arg0->f5](arg0, arg1, arg2);
}

void func_8007c274(Unk7c274 *arg0, s32 arg1, s32 arg2) {
    extern void (*D_8011afb8[])(Unk7c274 *, s32, s32);

    D_8011b1e8[arg0->f5](arg0);
    D_8011afb8[arg0->f5](arg0, arg1, arg2);
}

void func_8007c2f0(void *arg0, s32 arg1) {
    extern s32 func_80080c68();
    extern s32 func_80080d64();
    extern s32 D_8011b54c;

    s32 var_a1;
    u16 temp_v1;

    var_a1 = D_8011b54c;
    if ((*(u8 *)((s8 *)(arg0) + (0x2C6))) == 0) {
        if ((arg1 & 0xF) == 0xA) {
            var_a1 = func_80080c68(arg0, var_a1);
            if (var_a1 == 0) {
                return;
            }
            if (((*(s16 *)((s8 *)(var_a1) + (0x1F2))) < 0) || ((*(u16 *)((s8 *)(var_a1) + (0x1AA))) & 0x2000)) {
                var_a1 = func_80080d64(arg0, (void *) var_a1);
            }
        }
        if ((var_a1 != 0) && ((*(s16 *)((s8 *)(var_a1) + (0x1F2))) >= 0)) {
            temp_v1 = (*(u16 *)((s8 *)(var_a1) + (0x1AA)));
            if (!(temp_v1 & 0x2000)) {
                (*(s32 *)((s8 *)(arg0) + (4))) = 0x01050000;
                (*(s32 *)((s8 *)(arg0) + (0x250))) = var_a1;
                (*(u16 *)((s8 *)(arg0) + (0x1F0))) = ((*(u16 *)((s8 *)(arg0) + (0x1F0))) & 0x1FFF) | 0x4000;
            } else if ((temp_v1 & 1) && ((*(s32 *)(var_a1)) & 0x04000000)) {
                (*(s32 *)((s8 *)(arg0) + (4))) = 0x01050000;
                (*(s32 *)((s8 *)(arg0) + (0x250))) = var_a1;
                (*(u16 *)((s8 *)(arg0) + (0x1F0))) = ((*(u16 *)((s8 *)(arg0) + (0x1F0))) & 0x1FFF) | 0x2000;
            }
        }
    }
}

void func_8007c3e0(void *arg0) {
    extern s32 D_8011b54c;
    extern s32 D_8011b550;

    s32 var_a1;
    u16 temp_v1;
    u16 t;

    var_a1 = D_8011b54c;
    if ((*(u8 *)((s8 *)(arg0) + (0x2C6))) == 0) {
        if ((var_a1 != 0) && ((*(s16 *)((s8 *)(var_a1) + (0x1F2))) >= 0)) {
            temp_v1 = (*(u16 *)((s8 *)(var_a1) + (0x1AA)));
            if (temp_v1 & 0x2000) {
                if ((temp_v1 & 1) && ((*(s32 *)(var_a1)) & 0x04000000)) {
                    (*(s32 *)((s8 *)(arg0) + (4))) = 0x01050000;
                    (*(s32 *)((s8 *)(arg0) + (0x250))) = var_a1;
                    (*(u16 *)((s8 *)(arg0) + (0x1F0))) = (u16) (((*(u16 *)((s8 *)(arg0) + (0x1F0))) & 0x1FFF) | 0x2000);
                }
                goto block_8;
            }
            goto block_12;
        }
block_8:
        var_a1 = D_8011b550;
        t = D_8011b562;
        if ((var_a1 != 0) && ((*(s16 *)((s8 *)(var_a1) + (0x1F2))) >= 0) && !((*(u16 *)((s8 *)(var_a1) + (0x1AA))) & 0x2000) && (t < 0xBB8U)) {
block_12:
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x01050000;
            (*(s32 *)((s8 *)(arg0) + (0x250))) = var_a1;
            (*(u16 *)((s8 *)(arg0) + (0x1F0))) = (u16) (((*(u16 *)((s8 *)(arg0) + (0x1F0))) & 0x1FFF) | 0x4000);
        }
    }
}

void func_8007c4a8(S_obj *arg0, s32 arg1) {
    extern S_obj *func_80080c68(S_obj *);
    extern S_obj *func_80080d64(S_obj *, S_obj *);
    extern S_obj *D_8011b54c;

    S_obj *target = D_8011b54c;
    u32 dist = D_8011b560;

    if ((arg1 & 0xF) == 10) {
        target = func_80080c68(arg0);
        if (target != NULL && target->f1F2 < 0) {
            target = func_80080d64(arg0, target);
        }
    }
    if (target != NULL) {
        s16 dy = target->f2E - arg0->f2E;
        if (target->f1F2 >= 0 && dist < 1500) {
            if (dy > -5000) {
                if (dy < 2000) {
                    arg0->f4 = 0x01050000;
                    arg0->f250 = target;
                    arg0->f1F0 = (arg0->f1F0 & 0x1FFF) | 0x4000;
                    if (dy < -2000 && dy > -5000) {
                        arg0->f1F0 = (arg0->f1F0 & 0x1FFF) | 0x8000;
                    }
                    if (dy > -500 && dy < 2000) {
                        arg0->f1F0 = (arg0->f1F0 & 0x1FFF) | 0x2000;
                    }
                }
            }
        }
    }
}

void func_8007c5b4(Obj7c5b4 *arg0) {
    extern Obj7c5b4 *D_8011b54c;
    extern Obj7c5b4 *D_8011b550;

    Obj7c5b4 *p;
    s16 dy;
    u16 dist;

    p = D_8011b54c;
    if (p != (void *)0) {
        dy = p->f2E - arg0->f2E;
        if (p->f1F2 >= 0 && !(p->f1AA & 0x2000) && dy > -5000 && dy < 2000) {
            arg0->f4 = 0x01050000;
            arg0->f250 = p;
            arg0->f1F0 = (arg0->f1F0 & 0x1FFF) | 0x4000;
            dy = p->f2E - arg0->f2E;
            if (dy < -2000 && dy > -5000) {
                arg0->f1F0 = (arg0->f1F0 & 0x1FFF) | 0x8000;
            }
            if (dy > -500 && dy < 2000) {
                arg0->f1F0 = (arg0->f1F0 & 0x1FFF) | 0x2000;
            }
            return;
        }
    }
    p = D_8011b550;
    dist = D_8011b562;
    if (p != (void *)0) {
        dy = p->f2E - arg0->f2E;
        if (p->f1F2 >= 0 && !(p->f1AA & 0x2000) && dist < 2000 && dy > -5000 && dy < 2000) {
            arg0->f4 = 0x01050000;
            arg0->f250 = p;
            arg0->f1F0 = (arg0->f1F0 & 0x1FFF) | 0x4000;
            if (dy < -2000 && dy > -5000) {
                arg0->f1F0 = (arg0->f1F0 & 0x1FFF) | 0x8000;
            }
            if (dy > -500 && dy < 2000) {
                arg0->f1F0 = (arg0->f1F0 & 0x1FFF) | 0x2000;
            }
        }
    }
}

void func_8007c714(void) {

}

void func_8007c71c(void) {

}

void func_8007c724(Obj7c724 *arg0) {
    extern s32 func_80032e74(void *, s32, s32, s32);
    extern u32 func_80033160(void *, void *);
    extern GlobalC76B0 D_800c76b0;
    extern Target7c724 *D_8011b54c;

    s32 res;
    s32 ok;

    if (((Obj7c724_06 *)arg0)->f06 == 0) {
        s32 ratio;
        arg0->f1ED = 0;
        ratio = (arg0->f1F2 << 12) / arg0->f1FE;
        if (D_800c76b0.f2195F & 1) {
            arg0->f1ED = 1;
        }
        if (ratio < 2000) {
            arg0->f1ED = 1;
        }
        if (ratio < 800) {
            arg0->f1ED = 2;
        }
    }
    if (D_8011b54c != NULL && (D_800c76b0.f19A7A & 1)) {
        D_8011b250[D_8011b220[D_8011b54c->f08 - 16]](arg0, arg0->f1AA);
    }
    res = func_80032e74(arg0, arg0->f2B4, arg0->f2B6, 0x400);
    if (arg0->f2B8 & 0x8000) {
        u32 cmd = 0x01010000;
        if (res != 0) cmd = 0x010C0000;
        arg0->f04 = cmd;
        return;
    }
    if ((arg0->f1AA & 0xF) == 10 && arg0->f2BA > 500) {
        u32 cmd = 0x01010000;
        if (res != 0) cmd = 0x010C0000;
        arg0->f04 = cmd;
        return;
    }
    if (arg0->f2BA > 3000) {
        u32 cmd = 0x01010000;
        if (res != 0) cmd = 0x010C0000;
        arg0->f04 = cmd;
        return;
    }
    if (arg0->f2BA > 6000) {
        u32 cmd = 0x01020000;
        if (res != 0) cmd = 0x010D0000;
        arg0->f04 = cmd;
        return;
    }
    ok = 0;
    if (arg0->f28C < 4000 && D_800c76b0.f19A85 == 2 && !(func_80033160(arg0, &D_800e1130) & 0xFF)) {
        ok = func_80032e74(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 0x200) == 0;
    }
    if (ok) {
        arg0->f04 = 0x01030000;
        return;
    }
    {
        s32 ok2 = 0;
        if (arg0->f28C < 1000 && D_800c76b0.f19A85 == 1 && !(func_80033160(arg0, &D_800e1130) & 0xFF)) {
            ok2 = func_80032e74(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 0x200) == 0;
        }
        if (ok2) {
            arg0->f04 = 0x01030000;
        }
    }
}

void func_8007c9b4(S_arg0 *arg0) {
    extern s32 func_80032e74(S_arg0 *, s32, s32, s32);
    extern S_800c76b0 D_800c76b0;
    extern S_b54c *D_8011b54c;

    S_b54c *p = D_8011b54c;
    s32 res;
    u16 d;

    if (((u8 *)arg0)[6] == 0) {
        s32 val;
        arg0->f1ED = 0;
        val = (arg0->f1F2 << 12) / arg0->f1FE;
        if (D_800c76b0.f2195F & 1) {
            arg0->f1ED = 1;
        }
        if (val < 2000) {
            arg0->f1ED = 1;
        }
        if (val < 800) {
            arg0->f1ED = 2;
        }
    }
    if (p != NULL) {
        D_8011b25c[D_8011b220[p->f8 - 16]](arg0, arg0->f1AA);
    }
    res = func_80032e74(arg0, arg0->f2B4, arg0->f2B6, 0x400);
    d = arg0->f2BA;
    if (d > 3000) {
        u32 val = 0x01010000;
        if (res != 0) {
            val = 0x010C0000;
        }
        arg0->f4 = val;
    } else if (d > 6000) {
        if (res != 0) {
            arg0->f4 = 0x010D0000;
        } else {
            arg0->f4 = 0x01020000;
        }
    }
}

void func_8007caec(Arg7caec *arg0) {
    extern void func_80089d54(Arg7caec *, s32, s32, s32);

    S7caec sp10 = D_800b9c10;
    u32 v;

    switch (arg0->f06) {
    case 0:
        v = sp10.a[arg0->f1ed];
        arg0->f06 = 1;
        arg0->f1e8 = (v << 24) + 0x700;
    case 1:
        func_80089d54(arg0, arg0->f21c, arg0->f220, 0x200);
        break;
    }
}

void func_8007cb74(Obj_7cb74 *arg0) {
    extern Obj_7cb74 *D_8011b54c;

    Obj_7cb74 *p = D_8011b54c;
    u16 dist = D_8011b560;
    if (arg0->f2C6 != 0) {
        return;
    }
    if (p == NULL) {
        return;
    }
    if (p->f1F2 >= 0 && !(p->f1AA & 0x2000) && dist < 2500) {
        arg0->f4 = 0x01050000;
        arg0->f250 = p;
        arg0->f1F0 = (arg0->f1F0 & 0x1FFF) | 0x4000;
        return;
    }
    if (p->f1F2 >= 0 && (p->f1AA & 1) && (p->f0 & 0x04000000)) {
        arg0->f4 = 0x01050000;
        arg0->f250 = p;
        arg0->f1F0 = (arg0->f1F0 & 0x1FFF) | 0x2000;
    }
}

void func_8007cc24(Obj7cc24 *arg0) {
    extern Obj7cc24 *D_8011b54c;

    Obj7cc24 *p = D_8011b54c;
    u16 dist = D_8011b560;
    s16 dy;

    if (p != (void *)0) {
        dy = p->f2E - arg0->f2E;
        if (p->f1F2 >= 0 && !(p->f1AA & 0x2000) && dist < 2500 && dy > -5000 && dy < 2000) {
            arg0->f4 = 0x01050000;
            arg0->f250 = p;
            arg0->f1F0 = (arg0->f1F0 & 0x1FFF) | 0x4000;
            if (dy < -2000 && dy > -5000) {
                arg0->f1F0 = (arg0->f1F0 & 0x1FFF) | 0x8000;
            }
            if (dy > -500 && dy < 2000) {
                arg0->f1F0 = (arg0->f1F0 & 0x1FFF) | 0x2000;
            }
        }
    }
}

void func_8007cce4(void) {

}

void func_8007ccec(Arg_7ccec *arg0) {
    extern void func_80032dbc(void *, s32, s32, s32);
    extern s32 func_80032e74(void *, s32, s32, s32);
    extern void func_80032ef4(void *, s32, s32);
    extern u8 func_80033160(void *, void *);
    extern u32 func_80033604(void);
    extern void func_8004e774(void *);
    extern S_800c76b0_u24 D_800c76b0;
    extern Sub_b54c *D_8011b54c;

    Sub_b54c *p = D_8011b54c;
    u32 dist = D_8011b560;

    if (arg0->f1AC & 1) {
        if (!(arg0->f2B8 & 0x1000)) {
            if (++arg0->f2C0 > 60) {
                s32 r1;
                s32 r2;
                s32 off;
                arg0->f2B8 |= 0x1000;
                r1 = func_80033604();
                r2 = func_80033604();
                off = ((((s32)(r1 & 0xFF) >> (r2 & 3)) & 1) << 8) - 0x880;
                arg0->f2C0 = 30;
                arg0->f2BC = arg0->f66 - off;
                return;
            }
        }
    }
    if (!(arg0->f1AC & 1) && !(arg0->f2B8 & 0x1000)) {
        arg0->f2C0 = 0;
    }
    if ((arg0->f2B8 & 0x1000) && arg0->f2C0 != 0) {
        func_80032ef4(arg0, arg0->f2BC, 40);
        if (--arg0->f2C0 == 0) {
            arg0->f2B8 &= ~0x1000;
        }
        return;
    }
    if (p != NULL) {
        if (arg0->f1ED != 0) {
            D_8011b268[D_8011b220[p->f8 - 16]](arg0, arg0->f1AA);
        }
        if (dist < 2000 && dist < arg0->f28C) {
            D_8011b268[D_8011b220[p->f8 - 16]](arg0, arg0->f1AA);
        }
    }
    if (arg0->f2BA < 300) {
        arg0->f4 = 0x010B0000;
        return;
    }
    if (arg0->f2BA > 5000) {
        arg0->f4 = 0x01020000;
        return;
    }
    if (arg0->f2BA < 2000 && D_800c76b0.f19A85 == 2 && !func_80033160(arg0, &D_800e1130)) {
        arg0->f4 = 0x01030000;
        return;
    }
    if (dist < 1500 && func_80032e74(arg0, p->f28, p->f30, 1200) == 0 && !(arg0->f1AC & 1)) {
        func_80032dbc(arg0, p->f28, p->f30, -40);
    } else {
        func_80032dbc(arg0, arg0->f260, arg0->f262, 40);
    }
    func_8004e774(arg0);
}

void func_8007cf98(M2cAutoStruct_func_8007cf98_arg0 *arg0) {
    extern s32 func_80032dbc();
    extern s32 func_80032ef4();
    extern s32 func_80033160();
    extern s32 func_80033604();
    extern s32 func_8004e774();
    extern G800c76b0 D_800c76b0;

    s32 temp_s0;
    s32 temp_s0_2;
    u16 temp_v0;
    u16 temp_v0_2;
    u16 temp_v1;

    if (arg0->f_0x1AC & 1) {
        if (!(arg0->f_0x2B8 & 0x1000)) {
            temp_v0 = arg0->f_0x2C0 + 1;
            arg0->f_0x2C0 = temp_v0;
            if ((s16) temp_v0 >= 0x3D) {
                arg0->f_0x2B8 = (u16) (arg0->f_0x2B8 | 0x1000);
                temp_s0 = func_80033604();
                temp_s0_2 = ((((s32) (temp_s0 & 0xFF) >> (func_80033604() & 3)) & 1) << 8) - 0x880;
                arg0->f_0x2C0 = 0x1EU;
                arg0->f_0x2BC = (s16) (arg0->f_0x66 - temp_s0_2);
                return;
            }
        }
        if (!(arg0->f_0x1AC & 1)) {
            goto block_5;
        }
        goto block_7;
    }
block_5:
    if (!(arg0->f_0x2B8 & 0x1000)) {
        arg0->f_0x2C0 = 0U;
block_7:
        if (arg0->f_0x2B8 & 0x1000) {
            goto block_8;
        }
        goto block_11;
    }
block_8:
    if ((s16) arg0->f_0x2C0 != 0) {
        func_80032ef4(arg0, arg0->f_0x2BC, 0x28);
        temp_v0_2 = arg0->f_0x2C0 - 1;
        arg0->f_0x2C0 = temp_v0_2;
        if ((temp_v0_2 << 0x10) == 0) {
            arg0->f_0x2B8 = (u16) (arg0->f_0x2B8 & 0xEFFF);
        }
    } else {
block_11:
        temp_v1 = arg0->f_0x2BA;
        if (temp_v1 < 0x12CU) {
            arg0->f_0x4 = 0x010B0000;
            return;
        }
        if (temp_v1 >= 0x1389U) {
            arg0->f_0x4 = 0x01020000;
            return;
        }
        if (temp_v1 < 0x7D0U) {
            if ((D_800c76b0.f19a85 == 2) && !(func_80033160(arg0, &D_800e1130) & 0xFF)) {
                arg0->f_0x4 = 0x01030000;
                return;
            }
        }
        func_80032dbc(arg0, arg0->f_0x260, arg0->f_0x262, 0x28);
        func_8004e774(arg0);
    }
}

void func_8007d154(Arg7d154 *arg0) {
    extern void func_80032b5c(void *, s32);
    extern void func_800334c8(void *, s32, s32, s32);
    extern void func_80077f30(s32, s32, void *);
    extern void func_80089d54(void *, s32, s32, s32);
    extern S16x3 D_800b9c18;

    S16x3 tbl;
    s32 flags;

    tbl = D_800b9c18;
    switch (((Arg7d154_06 *)arg0)->f06) {
    case 0:
        arg0->f1E8 = (tbl.a[arg0->f1ED] << 24) + 0x700;
        ((Arg7d154_06 *)arg0)->f06 = 1;
        arg0->f1F4 = 60;
        arg0->f1F6 = 60;
    case 1:
        func_800334c8(arg0, arg0->f21C, arg0->f220, 0);
        func_80089d54(arg0, arg0->f21C, arg0->f220, 0x200);
        flags = *arg0->f214;
        if (flags & 0x4000) {
            func_80077f30(0, (((u32)(flags & 0x2000) >> 13) * 3) + 4, arg0);
        }
        if (arg0->f2BA < 1500 && (arg0->f1AC & 1)) {
            if (--arg0->f1F4 == 0) {
                arg0->f04 = 0x01040000;
            }
        } else {
            arg0->f1F4 = 60;
        }
        if (arg0->f28C < 1500) {
            if (--arg0->f1F6 == 0) {
                arg0->f04 = 0x01040000;
            }
        } else {
            arg0->f1F6 = 60;
        }
        break;
    }
    if (arg0->f1A8 < arg0->f25E - 500) {
        arg0->f1E0 -= arg0->f1E0 / 3;
    }
    func_80032b5c(arg0, 0);
}

void func_8007d300(WorkObj *arg0) {
    extern void func_80032dbc(WorkObj *, s32, s32, s32);
    extern s32 func_80032e74(WorkObj *, s32, s32, s32);
    extern void func_80032ef4(WorkObj *, s32, s32);
    extern s32 func_80033604(void);
    extern void func_8004e774(WorkObj *);
    extern TargetObj *D_8011b54c;

    TargetObj *tgt = D_8011b54c;
    u32 dist = D_8011b560;

    if ((arg0->f1AC & 1) && !(arg0->f2B8 & 0x1000)) {
        arg0->f2C0++;
        if (arg0->f2C0 >= 61) {
            s32 r1, r2, d;
            arg0->f2B8 |= 0x1000;
            r1 = func_80033604();
            r2 = func_80033604();
            d = ((((r1 & 0xFF) >> (r2 & 3)) & 1) << 8) - 0x880;
            arg0->f2C0 = 15;
            arg0->f2BC = arg0->f66 - d;
            return;
        }
    }
    if (!(arg0->f1AC & 1) && !(arg0->f2B8 & 0x1000)) {
        arg0->f2C0 = 0;
    }
    if ((arg0->f2B8 & 0x1000) && arg0->f2C0 != 0) {
        func_80032ef4(arg0, arg0->f2BC, 80);
        if (--arg0->f2C0 == 0) {
            arg0->f2B8 &= ~0x1000;
        }
        return;
    }
    if (arg0->f2BA < 3000) {
        arg0->f4 = 0x01010000;
        return;
    }
    if (dist < 2000 && func_80032e74(arg0, tgt->f28, tgt->f30, 0x400) == 0 && !(arg0->f1AC & 1)) {
        func_80032dbc(arg0, tgt->f28, tgt->f30, -56);
    } else {
        func_80032dbc(arg0, arg0->f260, arg0->f262, 56);
    }
    func_8004e774(arg0);
}

void func_8007d4b0(M2cAutoStruct_func_8007d4b0_arg0 *arg0) {
    extern s32 func_80032dbc();
    extern s32 func_80032ef4();
    extern s32 func_80033604();
    extern s32 func_8004e774();

    s32 temp_s0;
    s32 temp_s0_2;
    u16 temp_v0;
    u16 temp_v0_2;

    if (arg0->f_0x1AC & 1) {
        if (!(arg0->f_0x2B8 & 0x1000)) {
            temp_v0 = arg0->f_0x2C0 + 1;
            arg0->f_0x2C0 = temp_v0;
            if ((s16) temp_v0 >= 0x3D) {
                arg0->f_0x2B8 = (u16) (arg0->f_0x2B8 | 0x1000);
                temp_s0 = func_80033604();
                temp_s0_2 = ((((s32) (temp_s0 & 0xFF) >> (func_80033604() & 3)) & 1) << 8) - 0x880;
                arg0->f_0x2C0 = 0xFU;
                arg0->f_0x2BC = (s16) (arg0->f_0x66 - temp_s0_2);
                return;
            }
        }
        if (!(arg0->f_0x1AC & 1)) {
            goto block_5;
        }
        goto block_7;
    }
block_5:
    if (!(arg0->f_0x2B8 & 0x1000)) {
        arg0->f_0x2C0 = 0U;
block_7:
        if (arg0->f_0x2B8 & 0x1000) {
            goto block_8;
        }
        goto block_11;
    }
block_8:
    if ((s16) arg0->f_0x2C0 != 0) {
        func_80032ef4(arg0, arg0->f_0x2BC, 0x50);
        temp_v0_2 = arg0->f_0x2C0 - 1;
        arg0->f_0x2C0 = temp_v0_2;
        if ((temp_v0_2 << 0x10) == 0) {
            arg0->f_0x2B8 = (u16) (arg0->f_0x2B8 & 0xEFFF);
        }
    } else {
block_11:
        if ((u16) arg0->f_0x2BA < 0xBB8U) {
            arg0->f_0x4 = 0x01010000;
            return;
        }
        func_80032dbc(arg0, arg0->f_0x260, arg0->f_0x262, 0x38);
        func_8004e774(arg0);
    }
}

void func_8007d608(S_arg0_u29 *arg0) {
    extern void func_80032b5c(S_arg0_u29 *, s32);
    extern void func_800334c8(S_arg0_u29 *, s32, s32, s32);
    extern void func_80077f30(s32, s32, S_arg0_u29 *);
    extern void func_80089d54(S_arg0_u29 *, s32, s32, s32);

    S_b9c20 tab = D_800b9c20;
    u32 flags;

    switch (arg0->f6) {
    case 0: {
        u8 b = tab.a[arg0->f1ED];
        arg0->f6 = 1;
        arg0->u1E8.f1E8 = (b << 24) + 0x700;
    }
    case 1:
        func_800334c8(arg0, arg0->f21C, arg0->f220, 0);
        func_80089d54(arg0, arg0->f21C, arg0->f220, 0x200);
        flags = *arg0->f214;
        if (flags & 0x4000) {
            func_80077f30(1, (((flags & 0x2000) >> 13) * 3) + 4, arg0);
        }
        break;
    }
    if (arg0->u1E8.bytes.f1EA != 0) {
        arg0->f1E0 >>= 1;
    }
    if (arg0->f1A8 < arg0->f25E - 500) {
        arg0->f1E0 -= arg0->f1E0 / 3;
    }
    func_80032b5c(arg0, 0);
}

void func_8007d748(s32 arg0) {
    extern s32 func_80032e74();
    extern G800c76b0_u30 D_800c76b0;

    s32 temp_v0_2;

    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        temp_v0_2 = func_80032e74((s32) &D_800e1130, (*(s32 *)((s8 *)(arg0) + (0x28))), (*(s32 *)((s8 *)(arg0) + (0x30))), 1);
        (*(u16 *)((s8 *)(arg0) + (0x1F6))) = (u16) (temp_v0_2 * 0x60);
        if ((temp_v0_2 * 0x600000) == 0) {
            (*(u16 *)((s8 *)(arg0) + (0x1F6))) = 0x60U;
        }
        (*(s8 *)((s8 *)(arg0) + (0x206))) = 0;
    }
    if ((func_80032f64(arg0, (s32) D_800c76b0.f19ae6, 0x200) == 0) && ((*(s8 *)((s8 *)(arg0) + (0x206))) >= 6)) {
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x01000000;
    }
    if ((*(s8 *)((s8 *)(arg0) + (0x206))) >= 0x79) {
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x01000000;
    }
    (*(u16 *)((s8 *)(arg0) + (0x66))) += (*(u16 *)((s8 *)(arg0) + (0x1F6)));
}

void func_8007d814(Arg7d814 *arg0, s32 arg1, s32 arg2) {
    extern void func_80032b5c(void *, s32);
    extern s32 func_80032e74(void *, s32, s32, s32);
    extern void func_800334c8(void *, s32, s32, s32);
    extern void func_80077f30(s32, s32, void *);
    extern void func_80089d54(void *, s32, s32, s32);

    Byte3 tbl;
    s32 v;
    s32 flags;

    tbl = D_800b9c24;
    switch (arg0->f06) {
    case 0:
        arg0->f1E8 = ((u32)tbl.a[arg0->f1ED] << 24) + 0x700;
        arg0->f06 = 1;
        arg0->f206 = 0;
        v = func_80032e74(&D_800e1130, arg0->f28, arg0->f30, 1);
        arg0->f1F6 = (s16)(v << 7);
        if (arg0->f1F6 == 0) {
            arg0->f1F6 = 0x80;
        }
        arg0->f1F4 = 0x3C;
    case 1:
        func_800334c8(arg0, arg1, arg2, 0);
        func_80089d54(arg0, arg1, arg2, 0x200);
        flags = *arg0->f214;
        if (flags & 0x4000) {
            func_80077f30(0, (((u32)(flags & 0x2000) >> 13) * 3) + 4, arg0);
        }
        arg0->f206++;
        break;
    }
    if (((Arg7d814_1EA *)arg0)->f1EA != 0) {
        arg0->f1E0 >>= 1;
    }
    func_80032b5c(arg0, 0);
}

void func_8007d970(void *arg0) {
    extern void func_80032dbc(void *, s32, s32, s32);
    extern s32 func_80032e74(void *, s32, s32, s32);
    extern S_800c76b0_u32 D_800c76b0;

    if (func_80032e74(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 0x50) == 0) {
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x01000000;
    } else {
        func_80032dbc(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 0x50);
    }
}

void func_8007d9e0(S7d9e0Obj *arg0) {
    extern void func_80077f30(s32, s32, S7d9e0Obj *);
    extern void func_80089d54(S7d9e0Obj *, s32, s32, s32);
    extern S7d9e0Tbl D_800b9c18;

    S7d9e0Tbl tbl = D_800b9c18;
    s32 flags;
    s32 v;

    switch (arg0->f06) {
    case 0:
        v = tbl.a[arg0->f1ed];
        arg0->f06 = 1;
        arg0->f1e0 = 0;
        arg0->f1e4 = 0;
        arg0->f1e8 = (v << 24) + 0x700;
    case 1:
        func_80089d54(arg0, arg0->f21c, arg0->f220, 0x200);
        flags = *arg0->f214;
        if (flags & 0x4000) {
            func_80077f30(0, (((u32)(flags & 0x2000) >> 13) * 3) + 4, arg0);
        }
        break;
    }
}

void func_8007dab0(void *arg0) {
    D_8011b274[*(u8 *)((s8 *)(arg0) + 6)](arg0);
}

void func_8007dae4(void *arg0) {
    func_8007db38(arg0, (*(s32 *)((s8 *)(arg0) + (0x21C))), (*(s32 *)((s8 *)(arg0) + (0x220))));
    if (((*(u8 *)((s8 *)(arg0) + (6))) != 0) || ((*(u8 *)((s8 *)(arg0) + (0x1EA))) == 0)) {
        func_80033680(arg0, 0, 1);
    }
}

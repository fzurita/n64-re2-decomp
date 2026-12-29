/* Merged Pure-C TU: ovl12/ovl12_mod_02 (11 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

typedef struct {
    u8 pad0[0x19A78];
    u16 f19A78;
    u16 f19A7A;
    u8 pad1[0x19C22 - 0x19A7C];
    u8 f19C22;
} S_800c76b0;
typedef struct {
    u8 pad0[2];
    u16 f02;
} ElemD78;
typedef struct {
    u8 pad0[0x28];
    s32 f28;
    s32 f2C;
    s32 f30;
} Target;
typedef struct {
    s32 f00;
    u8 pad04[1];
    s8 f05;
    union {
        s16 half;
        struct {
            u8 f06;
            u8 f07;
        } b;
    } state;
    u8 pad08[0x20];
    s32 f28;
    u8 pad2C[0x3A];
    u16 f66;
    u8 pad68[0x178];
    s16 f1E0;
    u8 pad1E2[2];
    s16 f1E4;
    u8 pad1E6[0x20];
    s8 f206;
    u8 pad207[0x55];
    u8 f25C;
    u8 pad25D[3];
    s16 f260;
    s16 f262;
    u8 pad264[0xB];
    u8 f26F;
    u8 pad270[0x1C];
    u32 f28C;
    u8 pad290[0x25];
    s8 f2B5;
    u8 pad2B6[5];
    u8 f2BB;
    u8 pad2BC[8];
    s16 f2C4;
    s16 f2C6;
    u8 pad2C8[1];
    s8 f2C9;
} EnemyWork;
typedef struct {
    u8 pad0[0x19A78];
    u16 f19A78;
    u16 f19A7A;
} GState;
typedef struct {
    u8 pad0[0x28];
    s32 f28;
    s32 f2C;
} Target_u6;
typedef struct {
    u8 f00;
    u8 pad01[0x16];
    u8 f17;
} SubWork;
typedef struct {
    u8 pad00[5];
    s8 f05;
    union {
        s16 half;
        struct {
            u8 f06;
            u8 f07;
        } b;
    } state;
    u8 pad08[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x32];
    s16 f66;
    u8 pad68[0x18E];
    s16 f1F6;
    u8 pad1F8[0xE];
    s8 f206;
    u8 pad207[0x59];
    s16 f260;
    s16 f262;
    u8 pad264[0x50];
    SubWork sub;
    u8 f2CC;
} EnemyWork_u6;
typedef struct {
    u8 pad0[0x38];
    s16 *f38;
} RoomData;
typedef struct {
    u8 pad0[0x1827C];
    RoomData *f1827C;
    u8 pad18280[0x1ABC];
    Target_u6 *f19D3C;
} GState_u6;
typedef struct {
    u8 pad0[0x19A78];
    u16 f_19A78;
} GlobalC76B0;

extern u8 ovl12_D_80166c80[];
extern ElemD78 ovl12_D_80166d78[];
extern s32 ovl12_D_80166d98;
extern u16 ovl12_D_80166da8[];
extern Target_u6 D_800e1130;
extern u8 ovl12_D_80166c90[];
extern s32 ovl12_D_80166db8;

extern s32 ovl12_801621a0();
extern s32 func_80032fac(void *, void *, s16, s16);
extern s32 func_80036ed8();
extern s32 ovl12_8016655c();
extern s32 func_80040bb4(s32);
extern void func_80077d18();
extern s32 func_80052bd0();
extern s32 func_80052c6c();
extern s32 ovl12_80163060();
void ovl12_80162f54(void *arg0, s16 arg1, s16 arg2);

void ovl12_801623cc(void *arg0) {
    extern void ovl12_80166ba0();
    extern S_800c76b0 D_800c76b0;

    s32 temp_a1;

    temp_a1 = ovl12_801621a0();
    if (D_800c76b0.f19C22 == (*(u8 *)((s8 *)(arg0) + (0x1A2)))) {
        if ((*(u32 *)((s8 *)(arg0) + (0x28C)) < 0xFA0U) || (temp_a1 == 1) || (D_800c76b0.f19A78 & 0x20)) {
            (*(s8 *)((s8 *)(arg0) + (5))) = 1;
            (*(s16 *)((s8 *)(arg0) + (6))) = 0;
        } else if (D_800c76b0.f19A7A & 1) {
            (*(s8 *)((s8 *)(arg0) + (5))) = 2;
            (*(s16 *)((s8 *)(arg0) + (6))) = 0;
        }
    }
    ovl12_80166ba0(arg0, temp_a1);
}

void ovl12_80162460(EnemyWork *arg0, s32 arg1, s32 arg2) {
    extern void func_80032b5c(void *, s32);
    extern s32 func_80032e74(void *, s16, s16, s32);
    extern u32 func_80033604(void);
    extern void func_800653d0(void *, s32 *, s32, s32);
    extern void func_80089d54(void *, s32, s32, s32);
    extern void ovl12_801664d8(void *);
    extern void ovl12_80166980(void *, s32, s32);
    extern void ovl12_80166b60(void *);
    extern void ovl12_80166ba0(void *);
    extern Target *ovl12_80166bd4(void *);
    extern GState D_800c76b0;

    s32 sp10[3];
    Target *tgt;

    if (arg0->state.b.f06 == 0) {
        arg0->state.b.f06 = 1;
        arg0->f1E0 = 0x1E;
        arg0->f1E4 = 0;
        arg0->f206 = 0;
        arg0->f2B5 = 0;
        arg0->f2C9 = 0;
        arg0->f25C &= 0xFD;
        arg0->f26F &= 0x7F;
        arg0->f00 = (arg0->f00 & 0xEFFFFFFF) | 0x04000000;
        arg0->f2C4 = ovl12_D_80166d78[func_80033604() & 7].f02;
        arg0->f2C6 = ovl12_D_80166d78[func_80033604() & 7].f02;
    }
    tgt = ovl12_80166bd4(arg0);
    sp10[0] = tgt->f28 + arg0->f2C4;
    sp10[1] = tgt->f2C;
    sp10[2] = tgt->f30 + arg0->f2C6;
    func_800653d0(arg0, sp10, 0, 0);
    arg0->f66 += func_80032e74(arg0, arg0->f260, arg0->f262, 0x10);
    func_80032b5c(arg0, 0);
    if (arg0->f28C < 0xBB8U) {
        arg0->f206++;
        if (D_800c76b0.f19A7A & 4) {
            arg0->f206 += 0x14;
        }
        if (func_80032fac(&arg0->f28, &tgt->f28, arg0->f66, 0x80) == 0 && arg0->f28C >= 0x259U) {
            arg0->f05 = 3;
            arg0->state.half = 0;
        }
    } else {
        if (arg0->f206 != 0) {
            arg0->f206--;
        }
        if (func_80032fac(&arg0->f28, &tgt->f28, arg0->f66, 0x80) == 0 && (D_800c76b0.f19A7A & 4)) {
            arg0->f206 += 0x14;
        }
    }
    if (arg0->f206 >= 0x41 || (D_800c76b0.f19A7A & 1) || (D_800c76b0.f19A78 & 0x20)) {
        arg0->f05 = 2;
        arg0->state.half = 0;
        arg0->f206 = 0;
    }
    func_80089d54(arg0, arg1, arg2, 0x100);
    ovl12_801664d8(arg0);
    if (arg0->f2BB == 0) {
        if (!(func_80033604() & 0x3F)) {
            arg0->f2BB = ovl12_D_80166c80[func_80033604() & 7];
        }
    }
    ovl12_80166980(arg0, 4, 6);
    ovl12_80166b60(arg0);
    ovl12_80166ba0(arg0);
}

void ovl12_80162748(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80089d54();
    extern s32 ovl12_801664d8();
    extern s32 ovl12_80166b60();
    extern s32 ovl12_80166ba0();

    ((s32 (*)(void *, s32, s32)) (&ovl12_D_80166d98)[(*(u8 *)((s8 *)(arg0) + (6)))])(arg0, arg1, arg2);
    func_80089d54(arg0, arg1, arg2, 0x100);
    ovl12_801664d8(arg0);
    ovl12_80166b60(arg0);
    ovl12_80166ba0(arg0);
}

void ovl12_801627c8(void *arg0) {
    extern s32 func_80033604();
    extern s32 func_80065628();

    void *temp_s0;

    temp_s0 = (unsigned char *)(arg0) + 0x2B4;
    (*(s8 *)((s8 *)(arg0) + (6))) = 1;
    (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x02000F00;
    (*(s8 *)((s8 *)(temp_s0) + (0x14))) = 0;
    (*(s8 *)((s8 *)(temp_s0) + (1))) = 0;
    (*(s8 *)((s8 *)(temp_s0) + (0x15))) = 0;
    (*(u8 *)((s8 *)(arg0) + (0x26F))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x26F))) & 0x7F);
    (*(u8 *)((s8 *)(arg0) + (0x25C))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x25C))) & 0xFD);
    (*(s32 *)(arg0)) = (s32) (((*(s32 *)(arg0)) & 0xEFFFFFFF) | 0x0C000000);
    (*(u16 *)((s8 *)(temp_s0) + (0xC))) = 0x60U;
    if (func_80036ed8(arg0, 0, 0x20, 0) != 0) {
        (*(u16 *)((s8 *)(temp_s0) + (0xC))) = ovl12_D_80166da8[func_80033604() & 7];
    }
    if ((*(u8 *)((s8 *)(temp_s0) + (0x16))) != 0) {
        (*(s16 *)((s8 *)(arg0) + (6))) = 0x300;
        (*(s8 *)((s8 *)(arg0) + (0x2B4))) = func_80065628();
        (*(s8 *)((s8 *)(temp_s0) + (0x14))) = 1;
        (*(s8 *)((s8 *)(temp_s0) + (0x18))) = 0;
        (*(s16 *)((s8 *)(arg0) + (0x1F6))) = 0;
    }
}

void ovl12_801628bc(void *arg0) {
    extern s32 func_80032b5c();
    extern s32 func_80032e74();
    extern s32 func_800653d0();
    extern s32 ovl12_80166528();
    extern s32 ovl12_80166590();
    extern s32 ovl12_801665e8();
    extern void *ovl12_80166bd4();

    s32 res;
    s32 var_s1;
    u8 *var_s3;
    u8 *p = (u8 *)arg0 + 0x2B4;

    ovl12_80166528(arg0, 0x28, 0xF0);
    var_s1 = 0;
    if (p[5] == 0) {
        var_s3 = ovl12_80166bd4(arg0);
        func_800653d0(arg0, var_s3 + 0x28, 0, 0);
        var_s1 = func_80032e74(arg0, *(s16 *)((u8 *)arg0 + 0x260), *(s16 *)((u8 *)arg0 + 0x262), *(s16 *)(p + 0xC));
        if (p[0x18] >= 0x10 && var_s1 == 0) {
            var_s1 = *(s16 *)(p + 0xC);
        }
        *(u16 *)((u8 *)arg0 + 0x66) += var_s1;
    } else {
        if (--p[5] == 0 || (*(s32 *)((u8 *)arg0 + 0x1AC) & 1)) {
            p[5] = 0;
            p[8] = 0;
        }
    }
    func_80032b5c(arg0, 0);
    ovl12_80166590(arg0, (s16)var_s1);
    res = ovl12_801665e8(arg0);
    if (res != 0) {
        if (res < 0) {
            *(u16 *)(p + 2) += 0xA;
            if (res == -2) {
                *(s8 *)((u8 *)arg0 + 5) = 8;
                *(s16 *)((u8 *)arg0 + 6) = 0;
                return;
            }
            if (res == -4) {
                p[4] = 1;
            }
        } else {
            *(s8 *)((u8 *)arg0 + 5) = 3;
            *(s16 *)((u8 *)arg0 + 6) = 0;
            return;
        }
    }
    if (*(s16 *)(p + 2) >= 0x1C3) {
        if (*(s16 *)(var_s3 + 0x1F2) >= 0x15) {
            *(u16 *)(p + 2) = 0;
        }
        p[4] = 1;
    }
    if (p[4] != 0) {
        p[4] = 0;
        *(s16 *)((u8 *)arg0 + 6) = 0x200;
    }
}

void ovl12_80162a4c(void *arg0) {
    extern s32 func_80032b5c();
    extern s32 func_80032e74();
    extern s32 func_800653d0();
    extern s32 ovl12_80166528();
    extern s32 ovl12_80166590();
    extern s32 ovl12_80166bd4();

    s16 temp_s0;
    s16 temp_v0;
    s32 var_a0;

    if ((*(u8 *)((s8 *)(arg0) + (7))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
        (*(s16 *)((s8 *)(arg0) + (0x1F4))) = 0;
    }
    func_800653d0(arg0, ovl12_80166bd4(arg0) + 0x28, 0, 0);
    temp_s0 = func_80032e74(arg0, (*(s16 *)((s8 *)(arg0) + (0x260))), (*(s16 *)((s8 *)(arg0) + (0x262))), 0x60);
    func_80032b5c(arg0, -(*(s16 *)((s8 *)(arg0) + (0x1F4))));
    ovl12_80166590(arg0, temp_s0);
    if ((*(u8 *)((s8 *)(arg0) + (7))) == 1) {
        ovl12_8016655c(arg0, 6, 0xA);
        if ((*(s16 *)((s8 *)(arg0) + (0x1E0))) < 0xB) {
            (*(u8 *)((s8 *)(arg0) + (7))) = (u8) ((*(u8 *)((s8 *)(arg0) + (7))) + 1);
        }
    } else {
        ovl12_80166528(arg0, 6, 0xF0);
    }
    temp_v0 = (u16) (*(s16 *)((s8 *)(arg0) + (0x1F4))) + temp_s0;
    var_a0 = temp_v0;
    (*(u16 *)((s8 *)(arg0) + (0x66))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x66))) + temp_s0);
    (*(s16 *)((s8 *)(arg0) + (0x1F4))) = temp_v0;
    if (var_a0 < 0) {
        var_a0 = -var_a0;
    }
    if ((var_a0 >= 0x800) || !(temp_s0 & 0xFFFF)) {
        (*(s8 *)((s8 *)(arg0) + (6))) = 1;
    }
}

void ovl12_80162b68(EnemyWork_u6 *arg0) {
    extern void func_80032b5c(EnemyWork_u6 *, s32);
    extern s32 func_80032e74(EnemyWork_u6 *, s32, s32, s32);
    extern u32 func_80033604(void);
    extern s32 func_800653d0(EnemyWork_u6 *, s32, s32, s32);
    extern u8 func_80065628(void);
    extern void ovl12_80166528(EnemyWork_u6 *, s32, s32);
    extern void ovl12_80166590(EnemyWork_u6 *, s16);
    extern s32 ovl12_801665e8(EnemyWork_u6 *);
    extern GState_u6 D_800c76b0;

    SubWork *sub;
    Target_u6 *tgt;
    s32 res;
    s32 turn;
    s32 turn2;
    s32 dx;
    s32 dz;

    sub = &arg0->sub;
    if (*((u8 *)arg0 + 0x2C3) != 0) {
        tgt = D_800c76b0.f19D3C;
    } else {
        tgt = &D_800e1130;
    }
    if (sub->f17 != 0) {
        sub->f17--;
    }
    ovl12_80166528(arg0, 0x28, 0xF0);
    res = func_800653d0(arg0, 0, sub->f00, 1) & 0xFF;
    turn = func_80032e74(arg0, arg0->f260, arg0->f262, 0x40);
    turn2 = func_80032e74(arg0, tgt->f28, tgt->f2C, 0x80);
    if (arg0->f1F6 != 0) {
        turn = arg0->f206;
        arg0->f1F6--;
    } else if (arg0->f2CC >= 0x10) {
        arg0->f1F6 = 0x1E;
        if (turn != 0) {
            arg0->f206 = -turn;
        } else {
            arg0->f206 = -(turn2 >> 1);
        }
    }
    arg0->f66 += turn;
    func_80032b5c(arg0, 0);
    ovl12_80166590(arg0, turn);
    if (arg0->state.b.f07 == 0 ||
        (res == 1 && (dx = arg0->f28 - arg0->f260, dz = arg0->f30 - arg0->f262,
                      func_80040bb4(dx * dx + dz * dz) < 1000))) {
        arg0->state.b.f07 = 1;
        res = sub->f00;
        sub->f00 = func_80065628();
        if (res == sub->f00) {
            sub->f00 = res + 1;
        }
        sub->f00 = (s32)sub->f00 % *D_800c76b0.f1827C->f38;
    }
    if (sub->f17 == 0 && (ovl12_801665e8(arg0) != 0 || turn2 == 0)) {
        arg0->f05 = 3;
        arg0->state.half = 0;
        sub->f17 = ovl12_D_80166c90[func_80033604() & 7] + 0x1E;
    }
}

void ovl12_80162dd4(void *arg0) {
    extern s32 ovl12_801664d8();
    extern s32 ovl12_80166980();

    ((s32 (*)()) (&ovl12_D_80166db8)[(*(u8 *)((s8 *)(arg0) + (6)))])();
    ovl12_801664d8(arg0);
    ovl12_80166980(arg0, 4, 0);
}

void ovl12_80162e2c(void *arg0, s32 arg1, s32 arg2) {
    extern void func_80032b5c();
    extern s32 func_80089d54();
    extern GlobalC76B0 D_800c76b0;

    if (*(u8 *)((u8 *)arg0 + 7) == 0) {
        *(u8 *)((u8 *)arg0 + 7) = 1;
        ovl12_80162f54(arg0, 0x41, -0x118);
        *(u8 *)((u8 *)arg0 + 0x25C) |= 2;
        if (*(u8 *)((u8 *)arg0 + 0x1E8) == 12) {
            *(u16 *)((u8 *)arg0 + 0x66) -= 0x20;
        } else if (*(u8 *)((u8 *)arg0 + 0x1E8) == 13) {
            *(u16 *)((u8 *)arg0 + 0x66) += 0x20;
        }
    }
    func_80032b5c(arg0, 0);
    func_80089d54(arg0, arg1, arg2, 0x200);
    if (--(*(s16 *)((u8 *)arg0 + 0x1F4)) == 0) {
        *(s16 *)((u8 *)arg0 + 6) = 0x100;
        *(s16 *)((u8 *)arg0 + 0x1E0) = 0x118;
        *(s8 *)((u8 *)arg0 + 0x2B5) = 1;
        *(s8 *)((u8 *)arg0 + 0x2BE) = 1;
        *(s32 *)arg0 = (*(s32 *)arg0 | 0x10000000) & 0xFBFFFFFF;
        func_80077d18(3, arg0);
        D_800c76b0.f_19A78 |= 0x20;
    }
}

void ovl12_80162f54(void *arg0, s16 arg1, s16 arg2) {
    (*(s16 *)((s8 *)(arg0) + (0x1F4))) = 8;
    (*(s16 *)((s8 *)(arg0) + (0x1E0))) = arg1;
    (*(s16 *)((s8 *)(arg0) + (0x1E2))) = arg2;
    (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x14000700;
    (*(s8 *)((s8 *)(arg0) + (0x2BA))) = 0;
    (*(s8 *)((s8 *)(arg0) + (0x2BB))) = 0;
    (*(s32 *)(arg0)) = (s32) (((*(s32 *)(arg0)) & 0xEFFFFFFF) | 0x04000000);
}

void ovl12_80162f98(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80089d54();

    s32 temp_v0;
    void *temp_s0;

    temp_s0 = (unsigned char *)(arg0) + 0x2B4;
    temp_v0 = ovl12_80163060();
    if (temp_v0 > 0) {
        func_80052bd0(5, 0);
        func_80052c6c(5, 0xC8, 0);
        return;
    }
    if (temp_v0 < 0) {
        if ((*(u8 *)((s8 *)(temp_s0) + (6))) == 2) {
            (*(s8 *)((s8 *)(arg0) + (5))) = 7;
            (*(s16 *)((s8 *)(arg0) + (6))) = 0;
            return;
        }
        (*(s16 *)((s8 *)(arg0) + (6))) = 0x200;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x15000F00;
        func_80089d54(arg0, arg1, arg2, 0x100);
        (*(s8 *)((s8 *)(temp_s0) + (0xA))) = 0;
        (*(u16 *)((s8 *)(temp_s0) + (2))) = (u16) ((*(u16 *)((s8 *)(temp_s0) + (2))) + 0x14);
    }
}

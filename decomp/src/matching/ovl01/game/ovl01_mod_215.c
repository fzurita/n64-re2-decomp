/* Merged Pure-C TU: ovl01/game/ovl01_mod_215 (27 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    u8 pad_0[0x5];
    u8 f_0x5;
    u8 pad_1[0x2];
    u8 f_0x8;
    u8 pad_2[0x19B];
    s32 f_0x1A4;
    u8 pad_3[0x2];
    u16 f_0x1AA;
    u8 pad_4[0x6C];
    s32 f_0x218;
    u8 pad_5[0x4C];
    u16 f_0x268;
    u8 pad_6[0xA];
    s16 f_0x274;
    s16 f_0x276;
} S_arg0;
typedef struct {
    s16 a[3];
} Arr6;
typedef struct {
    u8 f0;
    u8 f1;
} Pair2;
typedef struct {
    u8 pad0[5];
    u8 f5;
    u8 f6;
    u8 f7;
    u8 f8;
    u8 pad9[0x1D7];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    s16 f1E6;
    s32 f1E8;
    u8 pad1EC[0x30];
    s32 f21C;
    s32 f220;
    u8 pad224[0x43];
    u8 f267;
    u16 f268;
} WorkObj;
typedef struct {
    s16 a[3];
} S16_3;
typedef struct {
    u8 a[3];
} U8_3;
typedef struct {
    u8 a;
    u8 b;
} PairU8;
typedef struct {
    u8 pad0[5];
    s8 f5;
    u8 f6;
    u8 pad7;
    u8 f8;
    u8 pad9[0x1D7];
    s16 f1E0;
    u8 pad1E2[2];
    s16 f1E4;
    u8 pad1E6[2];
    s32 f1E8;
    u8 pad1EC[0x30];
    s32 f21C;
    s32 f220;
    u8 pad224[0x43];
    u8 f267;
    u16 f268;
} Obj811f4;
typedef struct {
    u16 v[3];
} S6_81378;
typedef struct {
    u8 pad0[6];
    u8 f6;
    u8 pad7[0x1E1];
    s32 f1E8;
    u8 pad1EC[0x30];
    s32 f21C;
    s32 f220;
} Arg81378;
typedef struct {
    u8 unk0;
    u8 unk1;
} S_11b5b0;
typedef struct {
    u8 pad0[5];
    s8 unk5;
    u8 unk6;
    u8 pad7;
    u8 unk8;
    u8 pad9[0x1D7];
    s16 unk1E0;
    u8 pad1E2[2];
    s16 unk1E4;
    u8 pad1E6[2];
    s32 unk1E8;
    u8 pad1EC[0x7B];
    u8 unk267;
    u16 unk268;
} S_arg0_u8;
typedef struct {
    u8 unk0;
    u8 unk1;
} S_11b630;
typedef struct {
    u8 pad0[5];
    s8 unk5;
    u8 unk6;
    u8 pad7;
    u8 unk8;
    u8 pad9[0x1D7];
    s16 unk1E0;
    s16 unk1E2;
    s16 unk1E4;
    u8 pad1E6[2];
    s32 unk1E8;
    u8 pad1EC[0x7B];
    u8 unk267;
    u16 unk268;
} S_arg0_u9;
typedef struct { s16 a[3]; } S6;
typedef struct {
    u8 pad0[5]; s8 f5; u8 f6; u8 pad7[0x1E1];
    s32 f1E8; u8 pad1EC[0x30];
    s32 f21C; s32 f220; u8 pad224[0x43];
    u8 f267; u16 f268;
} Obj_815e4;
typedef struct {
    u8 unk0;
    u8 unk1;
} S_11b570;
typedef struct {
    u8 pad0[5];
    s8 f05;
    u8 f06;
    u8 pad07;
    u8 f08;
    u8 pad09[0x1A3];
    u16 f1AC;
    u8 pad1AE[0x32];
    s16 f1E0;
    u8 pad1E2[2];
    s16 f1E4;
    u8 pad1E6[2];
    s32 f1E8;
    u8 pad1EC[0x30];
    s32 f21C;
    s32 f220;
    u8 pad224[0x43];
    u8 f267;
    u16 f268;
} Obj81754;
typedef struct {
    s16 a[3];
} Arr818d8;
typedef struct {
    u8 pad0[5];
    s8 f5;
    u8 f6;
    u8 pad7[0x1E1];
    s32 f1E8;
    u8 pad1EC[0x30];
    s32 f21C;
    s32 f220;
    u8 pad224[0x43];
    u8 f267;
    u16 f268;
} Arg818d8;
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
} S_arg0_u26;

extern void (*D_8011b6c0[])(S_arg0 *, s32, s32);
extern U8_3 D_800b9cf8;
extern PairU8 D_8011b670[];
extern S6_81378 D_800b9cfc;
extern S_11b5b0 D_8011b5b0[];
extern S_11b630 D_8011b630[];
extern s32 D_80112718;

extern void func_80033680(S_arg0 *, s32, s32);
extern void func_800653d0(S_arg0 *, s32 *, s32, s32);
extern s32 func_80081bf0();
extern s32 func_80082010();
extern s32 func_80069854(Obj81754 *, s32, s32);
extern u8 func_80081f4c(Arg818d8 *, s32, s32);
extern void func_8003331c(S_arg0_u26 *, s32, s32, s32);
extern u8 func_80033604(void);
extern void func_80037780(s32, s32, void *, SVECTOR *);

void func_80080ef0(S_arg0 *arg0, s32 arg1, s32 arg2) {
    s32 sp10[3];
    s32 var_s1 = arg1;
    s32 var_s2 = arg2;

    if (arg0->f_0x8 < 0x10U) {
        if (!(arg0->f_0x1AA & 0x4000)) {
            arg0->f_0x1AA |= 0x5000;
        }
        if (!(arg0->f_0x1AA & 0x1000)) {
            s32 z;
            sp10[0] = arg0->f_0x274;
            z = arg0->f_0x276;
            sp10[1] = 0;
            sp10[2] = z;
            func_800653d0(arg0, sp10, 0, 0);
        }
    }
    if ((u32)(arg0->f_0x8 - 0x10) < 0x10U) {
        var_s1 = arg0->f_0x1A4;
        var_s2 = arg0->f_0x218;
    }
    if (arg0->f_0x268 & 0x10) {
        if (arg0->f_0x268 & 0x20) {
            goto skip_call;
        }
    }
    D_8011b6c0[arg0->f_0x5](arg0, var_s1, var_s2);
skip_call:
    arg0->f_0x268 ^= 0x20;
    if (arg0->f_0x268 & 1) {
        func_80033680(arg0, 0, 0);
    }
    if (arg0->f_0x268 & 2) {
        func_80033680(arg0, 0, 1);
    }
}

void func_80081018(s32 arg0) {
    func_80081bf0(arg0, (*(s32 *)((s8 *)(arg0) + (0x22C))), (*(s32 *)((s8 *)(arg0) + (0x230))));
}

void func_8008103c(void) {
    func_80081bf0();
}

void func_80081058(s32 arg0) {
    func_80081bf0(arg0, (*(s32 *)((s8 *)(arg0) + (0x21C))), (*(s32 *)((s8 *)(arg0) + (0x220))));
}

void func_8008107c(s32 arg0) {
    func_80081bf0(arg0, (*(s32 *)((s8 *)(arg0) + (0x224))), (*(s32 *)((s8 *)(arg0) + (0x228))));
}

void func_800810a0(WorkObj *arg0) {
    extern void func_8004e774(WorkObj *);
    extern u8 func_80081d1c(WorkObj *, s32, s32);
    extern u8 func_80081de8(WorkObj *, s32, s32);
    extern void func_80083758(void *, u8);
    extern Arr6 D_800b9cf0;
    extern s32 D_800e8d00;
    extern Pair2 D_8011b570[];

    Arr6 s = D_800b9cf0;
    s32 idx;

    switch (arg0->f6) {
    case 0:
        if (arg0->f8 < 16) {
            arg0->f1E0 = D_8011b570[arg0->f8 + 16].f0;
        } else {
            arg0->f1E0 = D_8011b570[arg0->f8 - 64].f0;
        }
        arg0->f1E4 = 0;
        {
            s32 v = s.a[0];
            arg0->f6 = 1;
            arg0->f1E8 = (v << 24) + 0x700;
        }
    case 1:
        if (func_80081d1c(arg0, arg0->f21C, arg0->f220)) {
            arg0->f6 = 2;
        }
        break;
    case 2:
        func_8004e774(arg0);
        if (func_80081de8(arg0, arg0->f21C, arg0->f220)) {
            func_80083758(&D_800e8d00, arg0->f267);
            arg0->f5 = 6;
            arg0->f6 = 0;
            if (arg0->f268 & 4) {
                arg0->f5 = 4;
                arg0->f6 = 2;
            }
        }
        break;
    }
}

void func_800811f4(Obj811f4 *arg0) {
    extern void func_8004e774(Obj811f4 *);
    extern u8 func_80081d1c(Obj811f4 *, s32, s32);
    extern u8 func_80081de8(Obj811f4 *, s32, s32);
    extern void func_80083758(void *, u32);
    extern S16_3 D_800b9cf0;
    extern s32 D_800e8d00;

    S16_3 sp10 = D_800b9cf0;
    U8_3 sp18 = D_800b9cf8;
    s32 state = arg0->f6;

    switch (state) {
    case 0:
        if (arg0->f8 < 0x10) {
            arg0->f1E0 = D_8011b670[arg0->f8 + 0x10].a;
        } else {
            arg0->f1E0 = D_8011b670[arg0->f8 - 0x40].a;
        }
        arg0->f1E4 = 0;
        arg0->f1E8 = (sp10.a[0] << 24) + 0x700;
        arg0->f6 = 1;
    case 1:
        if (func_80081d1c(arg0, arg0->f21C, arg0->f220)) {
            arg0->f1E8 = (sp18.a[0] << 24) + 0x700;
            arg0->f6 = 2;
        }
        break;
    case 2:
        func_8004e774(arg0);
        if (func_80081de8(arg0, arg0->f21C, arg0->f220)) {
            func_80083758(&D_800e8d00, arg0->f267);
            arg0->f5 = 6;
            arg0->f6 = 0;
            if (arg0->f268 & 4) {
                arg0->f5 = 5;
                arg0->f6 = state;
            }
        }
        break;
    }
}

void func_80081378(Arg81378 *arg0) {
    extern void func_80089d54(void *, s32, s32, s32);

    S6_81378 sp10 = D_800b9cfc;

    switch (arg0->f6) {
    case 0:
        arg0->f1E8 = (sp10.v[0] << 24) + 0x700;
        arg0->f6 = 1;
    case 1:
        func_80089d54(arg0, arg0->f21C, arg0->f220, 0x200);
        break;
    }
}

void func_800813f0(S_arg0_u8 *arg0) {
    extern s32 func_80081de8(S_arg0_u8 *);
    extern void func_80083758(void *, u32);
    extern s32 D_800e8d00;

    switch (arg0->unk6) {
    case 0:
        if (arg0->unk8 < 0x10U) {
            arg0->unk1E0 = -D_8011b5b0[arg0->unk8 + 0x10].unk0;
        } else {
            arg0->unk1E0 = -D_8011b5b0[arg0->unk8 - 0x40].unk0;
        }
        arg0->unk1E8 = 0x700;
        arg0->unk1E4 = 0;
        arg0->unk6 = 1;
    case 1:
        if (func_80081de8(arg0) & 0xFF) {
            func_80083758(&D_800e8d00, arg0->unk267);
            arg0->unk5 = 6;
            arg0->unk6 = 0;
            if (arg0->unk268 & 4) {
                arg0->unk5 = 7;
                arg0->unk6 = 2;
            }
        }
        return;
    }
}

void func_800814cc(S_arg0_u9 *arg0) {
    extern s32 func_80081de8(S_arg0_u9 *);
    extern void func_80083758(void *, u32);
    extern s32 D_800e8d00;

    switch (arg0->unk6) {
    case 0:
        if (arg0->unk8 < 0x10U) {
            arg0->unk1E0 = -D_8011b630[arg0->unk8 + 0x10].unk0;
            arg0->unk1E2 = (-D_8011b630[arg0->unk8 + 0x10].unk0) >> 16;
        } else {
            arg0->unk1E0 = -D_8011b630[arg0->unk8 - 0x40].unk0;
            arg0->unk1E2 = (-D_8011b630[arg0->unk8 - 0x40].unk0) >> 16;
        }
        arg0->unk1E8 = 0x01000700;
        arg0->unk1E4 = 0;
        arg0->unk6 = 1;
    case 1:
        if (func_80081de8(arg0) & 0xFF) {
            func_80083758(&D_800e8d00, arg0->unk267);
            arg0->unk5 = 6;
            arg0->unk6 = 0;
            if (arg0->unk268 & 4) {
                arg0->unk5 = 8;
                arg0->unk6 = 2;
            }
        }
        return;
    }
}

void func_800815e4(Obj_815e4 *arg0) {
    extern u8 func_80081d1c(void *, s32, s32);
    extern void func_80083758(void *, u8);
    extern const S6 D_800b9cf0;
    extern u8 D_800e8d00[];

    S6 s = D_800b9cf0;
    switch (arg0->f6) {
    case 0:
        arg0->f1E8 = (s.a[0] << 24) + 0x700;
        arg0->f6 = 1;
    case 1:
        if (func_80081d1c(arg0, arg0->f21C, arg0->f220)) {
            func_80083758(D_800e8d00, arg0->f267);
            arg0->f5 = 6;
            arg0->f6 = 0;
            if (arg0->f268 & 4) {
                arg0->f5 = 9;
                arg0->f6 = 2;
            }
        }
        break;
    }
}

void func_800816ac(s32 arg0) {
    func_80082010(arg0, (*(s32 *)((s8 *)(arg0) + (0x22C))), (*(s32 *)((s8 *)(arg0) + (0x230))));
}

void func_800816d0(void) {
    func_80082010();
}

void func_800816ec(s32 arg0) {
    func_80082010(arg0, (*(s32 *)((s8 *)(arg0) + (0x21C))), (*(s32 *)((s8 *)(arg0) + (0x220))));
}

void func_80081710(s32 arg0) {
    func_80082010(arg0, (*(s32 *)((s8 *)(arg0) + (0x224))), (*(s32 *)((s8 *)(arg0) + (0x228))));
}

void func_80081734(void) {

}

void func_8008173c(void) {

}

void func_80081744(void) {

}

void func_8008174c(void) {

}

void func_80081754(Obj81754 *arg0) {
    extern u8 func_80081d1c(Obj81754 *, s32, s32);
    extern u8 func_80081de8(Obj81754 *, s32, s32);
    extern void func_80083758(void *, u8);
    extern const S6 D_800b9cf0;
    extern u8 D_800e8d00[];
    extern S_11b570 D_8011b570[];

    S6 s = D_800b9cf0;
    s32 st = arg0->f06;

    switch (st) {
    case 0:
        if (arg0->f08 < 0x10U) {
            arg0->f1E0 = D_8011b570[arg0->f08 + 0x10].unk0;
        } else {
            arg0->f1E0 = D_8011b570[arg0->f08 - 0x40].unk0;
        }
        arg0->f1E4 = 0;
        arg0->f1E8 = (s.a[0] << 24) + 0x700;
        arg0->f06 = 1;
    case 1:
        if (func_80081d1c(arg0, arg0->f21C, arg0->f220)) {
            arg0->f06 = 2;
        }
        break;
    case 2:
        if ((!(arg0->f1AC & 0x10) || func_80069854(arg0, 0x1C2, D_80112718) == 0) &&
            func_80081de8(arg0, arg0->f21C, arg0->f220)) {
            func_80083758(D_800e8d00, arg0->f267);
            arg0->f05 = 6;
            arg0->f06 = 0;
            if (arg0->f268 & 4) {
                arg0->f05 = 0x12;
                arg0->f06 = st;
            }
        }
        break;
    }
}

void func_800818c8(void) {

}

void func_800818d0(void) {

}

void func_800818d8(Arg818d8 *arg0) {
    extern void func_80083758(void *, u8);
    extern Arr818d8 D_800b9cf0;
    extern s32 D_800e8d00;

    Arr818d8 tbl = D_800b9cf0;

    switch (arg0->f6) {
    case 0: {
        s32 v = tbl.a[0];
        arg0->f6 = 1;
        arg0->f1E8 = (v << 24) + 0x700;
    }
    case 1:
        if (func_80081f4c(arg0, arg0->f21C, arg0->f220) != 0) {
            func_80083758(&D_800e8d00, arg0->f267);
            arg0->f5 = 6;
            arg0->f6 = 0;
            if (arg0->f268 & 4) {
                arg0->f5 = 0x15;
                arg0->f6 = 2;
            }
        }
        break;
    }
}

void func_800819a0(void) {

}

void func_800819a8(void) {

}

void func_800819b0(void) {

}

void func_800819b8(S_arg0_u26 *arg0) {
    extern u8 func_80089d54(S_arg0_u26 *, s32, s32, s32);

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

/* Merged Pure-C TU: ovl01/game/ovl01_mod_194 (19 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    u8 f0;
    s8 f1;
    s8 f2;
    s8 f3;
    s8 f4;
    u8 pad5[3];
    s8 f8;
    u8 pad9[0x16B];
} Elem6d0b0;
typedef struct {
    u8 a;
    u8 b;
} Pair2;
typedef struct {
    s32 f00;
    u8 pad04[0x292];
    s8 f296;
} Ent6d120;
typedef struct {
    u8 pad0[0x1828C];
    Ent6d120 **f1828C;
    u8 pad18290[0x8CDF];
    u8 f20F6F;
} GlobalC76B0;
typedef struct {
    u8 pad0[0x146C];
    union {
        u32 w;
        struct {
            u8 f146C;
            u8 f146D;
            u8 f146E;
            u8 f146F;
        } b;
    } u;
} Global113AD0;
typedef struct {
    u8 pad[0x21602];
    s16 unk21602;
} S_800c76b0;
typedef struct {
    u8 pad[0x1458];
    u32 unk1458;
} S_80113ad0;
typedef struct {
    s32 f0;
    u8 pad4[0x1DD];
    s8 f1E1;
    u8 pad1E2[0x186];
} Elem6d2c8;
typedef struct {
    u8 pad[2];
    u8 f2;
} Sub6d2c8;
typedef struct {
    u8 pad0[0x1827C];
    Sub6d2c8 *f1827C;
    u8 pad1[0x220];
    s32 f184A0;
    s32 f184A4;
    u8 pad2[0x1DA0];
    Elem6d2c8 f1A248[32];
} S_800c76b0_u6;
typedef struct {
    u8 pad0[0x19A64];
    s32 unk19A64;
    s32 unk19A68;
    s32 unk19A6C;
    s32 unk19A70;
    u8 pad1[0x215C8 - 0x19A74];
    s16 unk215C8;
    s16 unk215CA;
    s16 unk215CC;
    s16 unk215CE;
    u8 pad2[0x21654 - 0x215D0];
    s32 unk21654;
} S_800c76b0_u7;
typedef struct {
    u32 flags;
    u8 pad4[6];
    u16 fA;
    u8 padC[0x35C];
} Obj_368;
typedef struct {
    u8 pad0[2];
    u8 count;
} Sub_1827C;
typedef struct {
    u8 pad0[0x1827C];
    Sub_1827C *f1827C;
    u8 pad1[0xC];
    Obj_368 **f1828C;
} S_800c76b0_u8;
typedef struct {
    u8 f00;
    s8 f01;
    s8 f02;
    u8 f03;
    s8 f04;
    u8 pad05[3];
    s8 f08;
    u8 pad09[0x174 - 9];
} ScriptCtx;
typedef struct {
    ScriptCtx ctx[14];
    u8 pad1458[8];
    s32 f1460;
    u8 pad1464[2];
    u8 f1466;
    u8 f1467;
    u8 f1468;
    s8 f1469;
    s8 f146A;
    s8 f146B;
    s8 f146C;
    s8 f146D;
    u8 f146E;
} Global113AD0_u9;
typedef struct {
    u8 pad0[0x19A5C];
    s32 f19A5C;
    u8 pad19A60[0x18];
    s16 f19A78;
    s16 f19A7A;
    u8 pad19A7C[4];
    s32 f19A80;
    u8 pad19A84[0x1A6];
    u16 f19C2A;
    u8 pad19C2C[0x114];
    s32 f19D40;
    u8 pad19D44[0x78C6];
    s16 f2160A;
    s16 f2160C;
    u8 pad2160E[0x42];
    s32 f21650;
} GlobalC76B0_u9;
typedef struct {
    s8 f0;
    s8 f1;
    s8 f2;
    s8 f3;
    s8 f4;
    u8 pad0[3];
    s8 f8;
    u8 pad1[0x13];
    u8 *f1C;
    u8 pad2[0xA0];
    u8 fC0[4][0x20];
    u8 *f140;
} Arg0;
typedef struct {
    u8 f0; u8 f1; u8 f2; u8 pad3[0x155];
    s32 f158[6]; u8 pad170[4];
} Slot_174;
typedef struct {
    Slot_174 slots[14]; u8 pad[0xC]; u8 f1464;
} S_80113ad0_u12;
typedef struct {
    u8 f0;
    u8 pad[27];
} S6d718Elem;
typedef struct {
    S6d718Elem arr[30];
    u8 pad[2];
    u8 cnt;
} S6d718;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
} SVECTOR;
typedef struct {
    u8 pad0[2];
    u8 count;
} Header6d7ac;
typedef struct {
    u8 pad0[0x1827C];
    Header6d7ac *f1827C;
} GlobalC76B0_u15;
typedef struct {
    s32 f00;
    u8 pad04[0x10];
    s32 f14[3];
    u8 pad20[0x1C1];
    u8 f1E1;
    u8 pad1E2[0x186];
} Entry6d7ac;
typedef struct {
    u8 pad[0x19A5C];
    s32 f19a5c;
} S6d890;
typedef struct {
    u8 pad[0x48];
    s32 f48;
    s32 f4C;
} Sub;
typedef struct {
    u8 pad[0x1827C];
    Sub *f1827C;
} S_800c76b0_u17;
typedef struct {
    u8 pad[0x145C];
    s32 f145C;
    u8 pad2[4];
    s8 f1464;
} S_80113ad0_u17;
typedef struct {
    u8 pad[0x4C];
    s32 f4C;
} Sub1827C;
typedef struct {
    u8 pad0[0x1827C];
    Sub1827C *f1827C;
    u8 pad1[0x17E0];
    u32 f19A60;
} S_800c76b0_u18;
typedef struct {
    u8 pad0[0x145C];
    s32 f145C;
    u8 pad1[4];
    s8 f1464;
} S_80113ad0_u18;

extern s32 D_80114f28;
extern Ent6d120 *D_800e13ec[];
extern Pair2 D_80113800[];
extern u8 D_80114f3a;
extern u16 D_800e113a;
extern u8 D_80012888;
extern s32 D_800e8db4[64];
extern s32 D_800dfb60[];
extern u8 *D_80114f2c;
extern S6d718 D_8010bc34;

extern void func_8004fc34(s32, S6d718Elem *);
extern void func_8004fc3c(s32, S6d718Elem *);
extern void func_80037780(u32, s32, s32 *, SVECTOR *);
extern s32 func_800274f8();
extern s32 func_800275c0();
extern void func_8006da14(void);
void func_8006d5a8(void);

void func_8006d0b0(void) {
    extern Elem6d0b0 D_80113ad0[14];

    s32 i;
    Elem6d0b0 *p = D_80113ad0;

    i = 14;
    do {
        i--;
        p->f3 = i;
        p->f1 = 0;
        p->f2 = 0;
        p->f4 = -1;
        p->f8 = -1;
        p++;
    } while (i != 0);
    D_80114f28 = 0x138201C3;
}

void func_8006d0f8(void) {

}

void func_8006d100(void) {

}

s32 func_8006d108(s32 arg0) {
    if (arg0 == 0x10) {
        return 0x10;
    }
    return 0x80;
}

void func_8006d120(void) {
    extern GlobalC76B0 D_800c76b0;
    extern Global113AD0 D_80113ad0;

    s32 swap;
    Pair2 *p;
    s32 idx;
    u32 target;
    Ent6d120 **ep;

    if ((D_80113ad0.u.w & 0xFFFF0000U) == 0) {
        D_800c76b0.f20F6F = 0xFF;
        return;
    }
    swap = 0;
    p = D_80113800;
    target = D_80113ad0.u.b.f146C;
    for (idx = 0; p->a != 0xFF; p++, idx++) {
        if (p->a == target && (D_80113ad0.u.b.f146D == 0 || D_80113ad0.u.b.f146D == p->b)) {
            goto found;
        }
        if (p->b == target && (D_80113ad0.u.b.f146D == 0 || D_80113ad0.u.b.f146D == p->a)) {
            goto found_swap;
        }
    }
    D_800c76b0.f20F6F = 0xFF;
    return;
found_swap:
    swap = 1;
found:
    D_800c76b0.f20F6F = idx;
    for (ep = D_800e13ec; ep != D_800c76b0.f1828C; ep++) {
        Ent6d120 *e = *ep;
        if (e->f00 & 1) {
            if (e->f296 == D_80113ad0.u.b.f146C) {
                if (swap == 1) {
                    e->f00 |= 0x2000;
                }
            } else if (e->f296 == D_80113ad0.u.b.f146D && swap == 0) {
                e->f00 |= 0x2000;
            }
        }
    }
}

void func_8006d284(void) {
    extern S_800c76b0 D_800c76b0;
    extern S_80113ad0 D_80113ad0;

    u32 temp_v1;
    u32 temp_a0;

    temp_a0 = D_80113ad0.unk1458 * 2;
    temp_v1 = ((D_80113ad0.unk1458 + (temp_a0 >> 16)) & 0xFFFF) + (temp_a0 & 0xFFFF0000);
    D_80113ad0.unk1458 = temp_v1;
    D_800c76b0.unk21602 = (s16)temp_v1;
}

void func_8006d2c8(void) {
    extern S_800c76b0_u6 D_800c76b0;

    S_800c76b0_u6 *g = &D_800c76b0;
    Elem6d2c8 *p;
    s32 i;
    g->f184A0 = 0;
    g->f184A4 = 0;
    p = g->f1A248;
    for (i = 32; i != 0; i--) {
        p->f0 = 0;
        p->f1E1 = 0;
        p++;
    }
    for (i = g->f1827C->f2; i != 0; i--) {
    }
}

void func_8006d334(void) {
    extern S_800c76b0_u7 D_800c76b0;

    D_800c76b0.unk215C8 = -1;
    D_800c76b0.unk215CA = -1;
    D_800c76b0.unk215CC = -1;
    D_800c76b0.unk215CE = -1;
    D_800c76b0.unk21654 = 0;
    D_800c76b0.unk19A64 = 0;
    D_800c76b0.unk19A68 = 0;
    D_800c76b0.unk19A6C = 0;
    D_800c76b0.unk19A70 = 0;
    D_80114f3a = 0;
}

void func_8006d384(void) {
    extern S_800c76b0_u8 D_800c76b0;
    extern Obj_368 D_800e18f8[];

    Obj_368 **pp;
    Obj_368 *p;
    Obj_368 *end;
    D_800e113a = 0xFFFF;
    for (pp = (Obj_368 **)((u8 *)&D_800e113a + 0x2B6); pp != D_800c76b0.f1828C; pp++) {
        if ((*pp)->flags & 1) {
            (*pp)->fA = 0xFFFF;
        }
    }
    p = D_800e18f8;
    end = p + D_800c76b0.f1827C->count;
    for (; p < end; p++) {
        if (p->flags & 1) {
            p->fA = 0xFFFF;
        }
    }
}

void func_8006d458(void) {
    extern GlobalC76B0_u9 D_800c76b0;
    extern Global113AD0_u9 D_80113ad0;

    GlobalC76B0_u9 *g = &D_800c76b0;
    u32 i;
    s32 *p;
    ScriptCtx *q;

    q = D_80113ad0.ctx;
    i = 0;
    do {
        q->f03 = i;
        q->f01 = 0;
        q->f02 = 0;
        q->f04 = -1;
        q->f08 = -1;
        q++;
        i++;
    } while (i < 10U);
    func_8006d5a8();
    g->f21650 = 0;
    D_80113ad0.f1469 = 0;
    D_80113ad0.f146A = 0;
    D_80113ad0.f146B = 0;
    D_80012888 = 0x78;
    D_800c76b0.f19A5C &= ~0x800;
    D_800c76b0.f19A5C &= ~0x400;
    g->f19A78 = 0;
    g->f19A7A = 0;
    g->f2160A = -1;
    g->f2160C = -1;
    D_80113ad0.f1466 = 0xFF;
    D_80113ad0.f1467 = 0xFF;
    D_80113ad0.f1468 = 0xFF;
    D_80113ad0.f146C = 0;
    D_80113ad0.f146D = 0;
    D_80113ad0.f146E = 0xFF;
    D_80113ad0.f1460 = D_800c76b0.f19D40;
    p = D_800e8db4;
    i = 0x40;
    do {
        *p = -1;
        i--;
        p++;
    } while (i != 0);
    if (D_800c76b0.f19A80 & 0x400) {
        D_800c76b0.f19A80 &= ~0x400;
    }
    D_800c76b0.f19C2A &= 0xFFF;
}

void func_8006d5a8(void) {
    extern u8 D_800c76b0[];

    s32 *var_v0;
    s32 var_v1;

    var_v0 = D_800dfb60;
    var_v1 = 0x20;
    do {
        *var_v0 = 0;
        var_v1 -= 1;
        var_v0 += 1;
    } while (var_v1 != 0);
    D_800c76b0[0x20F54] = 0;
}

void func_8006d5dc(Arg0 *arg0, s32 arg1) {
    u8 *base = D_80114f2c;
    u32 off = ((u16 *)base)[arg1];

    arg0->f1C = base + off;
    arg0->f1 = 1;
    arg0->f140 = arg0->fC0[arg0->f2];
    arg0->f0 = 0;
    arg0->f4 = -1;
    arg0->f8 = -1;
}

void func_8006d628(u32 arg0, s32 arg1) {
    extern S_80113ad0_u12 D_80113ad0;

    S_80113ad0_u12 *g = &D_80113ad0;
    Slot_174 *p;
    s32 *q;
    s32 i;
    if (g->f1464 == 0) {
        if (arg0 >= 10) {
            arg0 = 2;
            while (g->slots[arg0].f1 != 0 && arg0 != 9) {
                arg0++;
                if (arg0 >= 10) return;
            }
        }
    } else {
        if (arg0 >= 14) {
            arg0 = 10;
            while (g->slots[arg0].f1 != 0 && arg0 != 13) {
                arg0++;
                if (arg0 >= 14) return;
            }
        }
    }
    p = &g->slots[arg0];
    p->f2 = 0;
    q = p->f158;
    i = 6;
    do {
        *q++ = 0;
    } while (--i != 0);
    if (((u32)arg1 << 1) & 1U) { g->slots[0].f158[0] = i; func_8006d5dc(q, arg1); } else { func_8006d5dc(p, arg1); }
}

void func_8006d718(void) {
    u32 i;
    S6d718Elem *p;
    u32 cnt = D_8010bc34.cnt;

    if (cnt != 0) {
        i = 0;
        p = D_8010bc34.arr;
        do {
            if (p->f0 & 0x80) {
                func_8004fc34(i, p);
            } else if (p->f0 & 0x40) {
                func_8004fc3c(i, p);
            }
            p++;
            i++;
        } while (i < cnt);
    }
}

void func_8006d7a4(void) {

}

void func_8006d7ac(void) {
    extern GlobalC76B0_u15 D_800c76b0;
    extern Entry6d7ac D_800e18f8[];

    SVECTOR sv;
    u32 count = D_800c76b0.f1827C->count;
    u32 i = 0;

    while (i < count) {
        Entry6d7ac *cur = &D_800e18f8[i++];
        if (cur->f00 & 1) {
            u32 v = cur->f1E1;
            if (v & 0x80) {
                v = (v & 0x60) >> 5;
                sv.vx = 0;
                sv.vy = -90;
                sv.vz = 0;
                if (v == 0) {
                    v = 1;
                }
                func_80037780((((v * 8) + 7) << 16) | 0x05002800, 0, cur->f14, &sv);
            }
        }
    }
}

void func_8006d890(void) {
    extern S6d890 D_800c76b0;

    if (D_800c76b0.f19a5c & 0x80000) {
        func_800274f8(0x102, -0x8000, 2, 7);
        func_800275c0(2, 0x1800, 0, 0);
    }
}

void func_8006d8f0(void) {
    extern S_800c76b0_u17 D_800c76b0;
    extern S_80113ad0_u17 D_80113ad0;

    func_8006d284();
    func_8006d334();
    func_8006d458();
    D_80113ad0.f1464 = 0;
    D_80113ad0.f145C = D_800c76b0.f1827C->f48;
    func_8006d628(0, 0);
    D_80113ad0.f145C = D_800c76b0.f1827C->f4C;
    func_8006d628(1, 0);
    func_8006da14();
    func_8006d120();
    func_8006d718();
    func_8006d7a4();
    func_8006d7ac();
}

void func_8006d998(void) {
    extern S_800c76b0_u18 D_800c76b0;
    extern S_80113ad0_u18 D_80113ad0;

    func_8006d890();
    if (!(D_800c76b0.f19A60 & 0x02000000)) {
        func_8006d284();
        D_80113ad0.f1464 = 0;
        D_80113ad0.f145C = D_800c76b0.f1827C->f4C;
        func_8006d628(0, 1);
        func_8006da14();
    }
}

/* Merged Pure-C TU: ovl01/game/ovl01_mod_008 (9 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    u8 pad0[0x18538];
    u8 f18538;
    u8 pad18539[0x19A3C - 0x18539];
    u32 f19A3C;
} GlobalC76B0;
typedef struct {
    u8 pad0[0xE];
    u8 f0E;
    u8 f0F;
} S_e9174;
typedef struct {
    u8 pad0[0x19A3C];
    s32 f19A3C;
} S_800c76b0;
typedef struct {
    s16 f0;
    s16 f2;
    u8 f4;
    u8 f5;
    u8 f6;
    u8 f7;
    u8 f8;
    u8 pad9[0x23];
} FadeSlot;
typedef struct { u8 pad0[0x18538]; u8 f18538; } S_800c76b0_u3;
typedef struct {
    s16 f0; u8 pad2[0xE]; u8 f10[3]; u8 f13;
    union { u16 h[4]; u32 w[2]; } f14; u8 pad1C[0x10];
} Slot275c0;
typedef struct M2cAutoElem_func_80027650_D_800e9174 { u8 pad_0[0x10]; s16 f_0x10; u8 pad_end[0x1A]; } M2cAutoElem_func_80027650_D_800e9174;
typedef struct M2cAutoElem_func_8002767c_D_800e9174 { u8 pad_0[0x10]; s16 f_0x10; u8 pad_end[0x1A]; } M2cAutoElem_func_8002767c_D_800e9174;
typedef struct {
    u8 pad0[4];
    u8 r;
    u8 g;
    u8 b;
    u8 a;
    u8 pad8[0x18];
} Prim276a8;
typedef struct {
    u16 f0;
    u16 f2;
    u8 f4;
    u8 f5;
    u8 f6;
    u8 f7;
    u8 pad8[4];
    Prim276a8 prim;
} Entry276a8;
typedef struct {
    u8 pad0[0x10];
    Entry276a8 entries[4];
    u8 padC0[8];
    u8 fC8;
    u8 fC9;
} S_e9174_u6;
typedef struct {
    u8 pad0[0x18208];
    s32 f18208;
    u8 pad1820C[0x1830];
    s32 f19A3C;
    u8 pad19A40[0x1C];
    s32 f19A5C;
} S_c76b0;
typedef struct {
    u8 pad0[0x208];
    s32 f208;
} S_df6b0;
typedef struct {
    u8 pad0[7];
    u8 f7;
    u8 pad8[0x18];
} S_e909c;
typedef struct {
    u8 pad0[0x1820C]; s32 f1820C; u8 pad18210[0x20]; s32 f18230;
    u8 pad18234[0x1808]; s32 f19A3C; u8 pad19A40[0x1C]; u8 f19A5C[0x1FC4];
    u8 pad1BA20[0x5A6E]; u8 f2148E; u8 pad2148F[0x16F]; s16 f215FE; s16 f21600;
    u8 pad21602[0x360]; u8 f21962;
} S_800c76b0_u7;
typedef struct { s16 f0; u8 pad2[0x2A]; } Entry2C;
typedef struct { u8 pad0[0x10]; Entry2C entries[4]; u8 padC0[0xA]; u8 fCA; } S_800e9174;

extern s32 D_800c4f60;
extern u8 D_800c56f4;
extern s32 D_800e9100;
extern s32 D_800e9104;
extern s32 D_800e9254;
extern s32 D_8010b6e4;
extern volatile u8 D_80112780;
extern s32 D_80112788;
extern volatile s32 D_801127e0;
extern u8 D_80112968[2];
extern s32 D_80112a1c;
extern s32 D_80112a24;
extern volatile s32 D_801344c0;
extern S_df6b0 D_800df6b0;
extern S_e909c D_800e909c[2];

extern s32 os_disable_interrupts(void);
extern void os_enable_interrupts(s32);
extern void func_8000cb60(void *, s32, s32);
extern void func_8000e350(s32);
extern void func_80025130(void);
extern void func_80025350(void);
extern void func_80025600(void);
extern void func_800267a4(s32, void (*)(void), s32);
extern void func_80026820(void);
extern void func_80026834(s32, s32);
extern void func_80026a88(void);
extern void func_800270a8(void);
extern void func_8004cc5c(s32);
extern void func_8006b3dc(s32, s32, s32);
extern void func_8006b6b4(void);
extern void func_8006bb0c(s32);
extern void func_8006bbbc(void);
extern void func_8006bc40(s32);
extern void func_8006bccc(s32);
extern void func_8006bd38(s32);
extern void func_8007849c(void);
extern void func_80043620(void);
extern s32 func_80046f98(s32, void *);
extern void func_80082498(void *, s32);
void func_800276a8(void);

void func_800271d4(void) {
    extern GlobalC76B0 D_800c76b0;
    extern S_e9174 D_800e9174;

    S_e9174 *p1 = &D_800e9174;
    GlobalC76B0 *g = &D_800c76b0;
    s32 mask;

    if (D_80112968[0] == 1) {
        func_800270a8();
    }
    { s32 z = 0; if (z) { func_80025130(); } else { mask = 0; } }
    if (!(g->f19A3C & 0x10000)) {
        func_800276a8();
    }
    func_8006b3dc(1, 0, 2);
    func_80025130();
    if (!(g->f19A3C & 0x200)) {
        p1->f0F = 0;
    }
    func_80026820();
    if (D_801127e0 != 0) {
        func_8006bccc(0);
        func_8006bd38(0);
    }
    mask = os_disable_interrupts();
    D_801127e0++;
    os_enable_interrupts(mask);
    func_80026834(1, 4);
    func_8006b6b4();
    func_8006b3dc(2, 0, 1);
    func_800267a4(2, func_80025350, 4);
    func_8006b3dc(2, 0, 2);
    func_8006b6b4();
    func_8006b3dc(3, 0, 1);
    func_800267a4(3, func_80025600, 3);
    func_8006b3dc(3, 0, 2);
    func_80026820();
    func_8006bc40(0);
    if (D_80112788 != 0) {
        func_8000cb60(&D_80112a24, 0, 0);
        D_80112788--;
    }
    func_8006bb0c(p1->f0E);
    func_8006bbbc();
    if (D_801344c0 == 1) {
        D_801344c0 = 2;
    }
    mask = os_disable_interrupts();
    if (D_801127e0 == 2) {
        func_8000e350(0);
    }
    D_800c56f4 = (D_800c56f4 == 0);
    os_enable_interrupts(mask);
    if (D_801344c0 == 2) {
        func_8004cc5c(0);
        func_80026a88();
        D_800c4f60 = 1;
        D_801344c0 = 0;
        D_800c56f4 = (D_800e9254 == D_8010b6e4);
    }
    func_80026834(3, 4);
    func_8006b6b4();
    func_8007849c();
    func_80026834(5, 8);
    func_80026834(6, 8);
    D_800e9104 = D_80112a1c - D_800e9100;
    D_800e9100 = D_80112a1c;
    mask = os_disable_interrupts();
    D_80112780 = 0;
    func_8006b3dc(0, 0, 1);
    D_80112968[D_80112780] = 1;
    D_80112968[1] = 1;
    os_enable_interrupts(mask);
    g->f18538 ^= 1;
}

void func_800274e4(s8 arg0, s16 arg1) {
    extern u8 D_800e9174[0x100];

    u8 *p = D_800e9174;
    *(s16 *)(p + 0xD6) = arg1;
    *(s8 *)(p + 0xC8) = arg0;
}

void func_800274f8(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    extern S_800c76b0 D_800c76b0;
    extern FadeSlot D_800e9184[];

    FadeSlot *slot;
    u16 speed;

    speed = arg1; if (D_800c76b0.f19A3C & 0x02000000) speed = arg1 * 2;
    slot = &D_800e9184[arg0 & 0xFF];
    slot->f4 = (u32)arg0 >> 8;
    slot->f2 = speed;
    slot->f8 = arg3;
    if (arg2 & 4) {
        slot->f5 = 0xFF;
    } else {
        slot->f5 = 0;
    }
    if (arg2 & 2) {
        slot->f6 = 0xFF;
    } else {
        slot->f6 = 0;
    }
    if (arg2 & 1) {
        slot->f7 = 0xFF;
    } else {
        slot->f7 = 0;
    }
    if ((s16)speed < 0) {
        slot->f0 = speed + 0x8000;
    } else {
        slot->f0 = 0;
    }
}

void func_800275c0(s32 arg0, s16 arg1, s32 arg2, u16 *arg3) {
    extern S_800c76b0_u3 D_800c76b0;
    extern Slot275c0 D_800e9184[];

    Slot275c0 *p;
    s32 val;
    u32 idx;
    p = &D_800e9184[arg0];
    val = ((unsigned int)(arg2 | (p->f13 << 24)) | (((unsigned int)(arg2 | (p->f13 << 24)) << 1) & 1U));
    p->f0 = arg1;
    idx = D_800c76b0.f18538;
    do { *(s32 *)((u8 *)p + 0x10 + idx * 0x10) = val; } while (0);
    if (arg3 != NULL) {
        p->f14.h[0] = arg3[0];
        p->f14.h[1] = arg3[1];
        p->f14.h[2] = arg3[2];
        p->f14.h[3] = arg3[3];
        return;
    }
    p->f14.w[0] = 0;
    p->f14.w[1] = 0x014000F0;
}

void func_80027650(s32 arg0) {
    extern s32 D_800e9174;

    ((M2cAutoElem_func_80027650_D_800e9174 *)&D_800e9174)[arg0].f_0x10 = -1;
}

u32 func_8002767c(s32 arg0) {
    extern s32 D_800e9174;

    return (u32) ((M2cAutoElem_func_8002767c_D_800e9174 *)&D_800e9174)[arg0].f_0x10 >> 0x1F;
}

void func_800276a8(void) {
    extern S_c76b0 D_800c76b0;
    extern S_e9174_u6 D_800e9174;

    Entry276a8 *p = D_800e9174.entries;
    s32 i;
    s32 v;

    func_80043620();
    i = 4;
    do {
        if ((s16)p->f0 >= 0) {
            v = (s16)p->f0 >> 7;
            if (p->f4 == 1) {
                p->prim.r = p->f5 & v;
                p->prim.g = p->f6 & v;
                p->prim.b = p->f7 & v;
            } else {
                p->prim.b = 0;
                p->prim.g = 0;
                p->prim.r = 0;
            }
            p->prim.a = p->f0 >> 7;
            p->f0 += p->f2;
            if (p->prim.a != 0 && D_800e9174.fC8 != 5) {
                D_800df6b0.f208 = func_80046f98(D_800df6b0.f208, &p->prim);
            }
        }
        { s32 da = i, db = (s32)p; da ^= db; db ^= da; da ^= db; db ^= da; }
        p++;
    } while (--i > 0);
    if (D_800c76b0.f19A5C & 0x10) {
        if (D_800e9174.fC9 < 0xF0) {
            D_800e9174.fC9 += 0x10;
        }
    } else {
        if (D_800e9174.fC9 >= 0x10) {
            D_800e9174.fC9 -= 0x10;
        }
    }
    D_800e909c[1].f7 = D_800e9174.fC9;
    D_800e909c[0].f7 = D_800e9174.fC9;
    if (!(D_800c76b0.f19A3C & 0x4000) && D_800e9174.fC9 != 0) {
        D_800c76b0.f18208 = func_80046f98(D_800c76b0.f18208, &D_800e909c[0]);
        D_800c76b0.f18208 = func_80046f98(D_800c76b0.f18208, &D_800e909c[1]);
    }
}

void func_80027874(void) {
    extern S_800c76b0_u7 D_800c76b0;
    extern S_800e9174 D_800e9174;

    S_800e9174 *e = &D_800e9174;
    S_800c76b0_u7 *g = &D_800c76b0;
    u8 saved = g->f21962;
    s16 *p;
    func_80082498(g->f19A5C, 0x1FC4);
    p = &e->entries[0].f0;
    *p = -1;
    *(s16 *)((u8 *)p + 0x2C) = -1;
    *(s16 *)((u8 *)p + 0x58) = -1;
    *(s16 *)((u8 *)p + 0x84) = -1;
    g->f21600 = -1;
    g->f215FE = -1;
    g->f1820C = 0xFFFF0000;
    g->f18230 = 0xFFFF0000;
    g->f21962 = saved;
    g->f19A3C &= 0xD9;
    g->f2148E = e->fCA;
}

void func_80027928(void) {

}

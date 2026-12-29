/* Merged Pure-C TU: ovl01/game/ovl01_mod_006 (6 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    u8 pad[0x1825C];
    s16 f1825c;
} S260d0;
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
typedef struct {
    u8 pad0[0x10];
    Gfx gfx0[1];
    u8 pad18[0x181E8];
    Gfx *f18200;
    Gfx *f18204;
    Gfx *f18208;
    u8 pad1820C[2];
    u8 f1820E;
    u8 f1820F;
    u8 pad18210[0x182C];
    u32 f19A3C;
    u8 pad19A40[0x1C];
    u32 f19A5C;
    u32 f19A60;
} S_c76b0;
typedef struct {
    u8 pad0[0xF];
    u8 fF;
    s16 f10;
    u8 pad12[0xA];
    u8 f1C[0xB0];
    u8 fCC;
    u8 padCD;
    u8 fCE;
    u8 padCF;
    u16 fD0;
    u16 fD2;
} S_e9174;
typedef struct {
    u8 pad0[0x18538];
    s8 f18538;
    s8 f18539;
    u8 pad1[0x1502];
    u32 f19A3C;
    u8 pad2[0x7F22];
    s8 f21962;
} S_800c76b0;
typedef struct {
    u8 pad0[0xC0];
    s32 fC0;
    s32 fC4;
    u8 padC8[2];
    s8 fCA;
} S_800e9174;
typedef struct {
    u8 pad0[8];
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} S_tile;
typedef struct {
    u8 pad0[0xC];
    S_tile sub[2];
} S_entry;
typedef struct {
    u8 pad0[0x10];
    S_entry arr[4];
    u8 padC0[0xD];
    u8 fCD;
} S_800e9174_u4;
typedef struct {
    u8 pad0[0x19A3C];
    u32 f_19a3c;
} S_800c76b0_u4;

extern volatile s32 D_80012820;
extern u8 D_800e923d;
extern s32 D_800b6a90;
extern Gfx D_800d0fe0[];
extern Gfx D_800de460[];
extern s32 D_800e90e4;
extern s32 D_800e90e8;
extern s32 D_800e90ec;
extern s32 D_800e90f0;
extern s32 D_800e90f4;
extern s32 D_800e90f8;
extern s32 D_800e90fc;
extern u32 D_800e9194;
extern u8 D_800e9242;
extern u8 D_80112974[2];
extern u8 D_80131780;
extern u8 D_80119e73;
extern u8 D_80119e74;
extern u8 *D_800c52dc;
extern s32 D_8010b2bc;
extern u8 D_80112780;
extern u8 D_80112968;

extern void func_800274e4(s32, s32);
extern void func_80027874(void);
extern void func_8004c9d4(void);
extern void func_8004cca8(s32, s32);
extern void func_8004ce14(s32);
extern void func_8006bb0c(s32);
extern void func_8006bc40(s32);
extern void func_80075c78(void);
extern void func_80075c9c(void);
extern void func_8008456c(void);
extern void func_80004a50(void);
extern void func_800271d4(void);
extern void func_800275c0(s32, s32, s32, s32);
extern s32 func_8002767c(s32);
extern void func_80043620(void);
extern Gfx *func_80046f98(Gfx *, void *);
extern void func_8004a7c8(s32, s32, s32, s32, void *);
extern void func_8004afbc(void);
extern void func_8004ca84(void);
extern void func_8005280c(void);
extern void func_8006ba18(s32);
extern void func_8006bbbc(void);
extern void func_800788ac(s32);
extern void func_800882d4(s32);
extern void func_80088334(s32);
extern s32 func_8008b028(void);
extern void func_80004a20(void);
extern void func_80042a24(void);
extern void func_8004c94c(void);
extern void func_8004ca18(void);
extern void func_800750b0(s32);
extern void func_80075f54(void);
extern void func_800850a4(void);
extern s32 func_8004cdd4();
extern void func_80027a80(void);
extern void func_80031ab0(void);
extern void func_8004789c(void *, s32, s32, s32);
extern void func_800479c8(void *, void *, s32, s32);
extern void func_8004cd08(s32);
extern void func_8004cd88(s32);
extern void func_800759d8(void);
extern void func_800823e0(s32, s32, s32, s32);
extern s32 os_disable_interrupts();
extern void os_enable_interrupts();
void func_80026610(void);

void func_800260d0(void) {
    extern S260d0 D_800c76b0;

    D_800c76b0.f1825c = 0;
    func_8006bc40(0);
    func_8006bb0c(0);
    func_800274e4(2, 1);
    func_8004ce14(0);
    func_8004ce14(1);
    func_80075c9c();
    func_80075c78();
    func_80027874();
    D_800e923d = 0;
    func_8004c9d4();
    func_8008456c();
    D_80012820 = 0;
    func_8004cca8(0, 1);
}

void func_8002616c(void) {
    extern S_c76b0 D_800c76b0;
    extern S_e9174 D_800e9174;

    S_c76b0 *g = &D_800c76b0;
    S_e9174 *e = &D_800e9174;
    Gfx *p0 = g->gfx0;
    Gfx *p1;
    Gfx *p2;
    s32 n;

    n = g->f18200 - p0;
    if (D_800e90e8 < n) {
        D_800e90e8 = n;
    }
    p1 = D_800d0fe0;
    n = g->f18204 - p1;
    if (D_800e90ec < n) {
        D_800e90ec = n;
    }
    p2 = D_800de460;
    n = g->f18208 - p2;
    if (D_800e90f0 < n) {
        D_800e90f0 = n;
    }
    g->f18200 = p0;
    g->f18204 = p1;
    g->f18208 = p2;

    if (g->f19A3C & 0x1000) {
        func_800260d0();
        return;
    }
    if ((g->f19A3C & 0x40000000) && e->fF == 0 && D_80131780 == 0 &&
        !(g->f19A60 & 0x01000000) && !(g->f19A3C & 0x02202200) &&
        !(g->f19A5C & 0x00100010) && e->fCE != 0) {
        if (e->fCC < 2) {
            if (e->fCC == 0) {
                func_8004a7c8(135, 107, 0, 0x4000, &D_800b6a90);
            }
            e->fCC++;
            if (e->fCE != 0) {
                func_800788ac(0);
            } else {
                goto do_5280c;
            }
        } else {
            u16 old = e->fD0;
            u16 cur;
            e->fD2 = old;
            cur = ~((g->f1820E << 8) | g->f1820F);
            e->fD0 = cur;
            e->fD2 = cur & (old ^ cur);
            if (e->fD2 & 0x800) {
                func_800788ac(1);
                e->fCE = 0;
            }
            D_80112974[1] = 0;
            D_80112974[0] = 0;
            func_8006bb0c(0);
            func_8006bbbc();
            return;
        }
    } else {
        e->fCC = 0;
        if (D_800e9242 == 0) {
        do_5280c:
            func_8005280c();
        }
        D_800e9242 = 0;
    }

    func_8008456c();
    func_8004c9d4();
    D_800e90e4 = func_8008b028();
    func_8004ca84();

    if (D_800e90f8 != 0) {
        func_80088334(0);
        D_800e90fc = 0;
        D_800e90f4 = 0;
        D_800e90f8 = 0;
    } else if (D_800e90f4 != 0) {
        if (D_800e90fc >= 61) {
            func_800882d4(0);
            D_800e90fc = 0;
        }
        D_800e90f4 = 0;
    }
    D_800e90fc++;
    g->f19A5C &= ~0x00300000;
    if (D_800c76b0.f19A3C & 0x10000) {
        if (func_8002767c(0) != 0) {
            func_800275c0(0, 31, 0x08080800, 0);
            D_800e9194 = 0x08080810;
            func_8006ba18(0);
        }
        func_80043620();
        D_800c76b0.f18208 = func_80046f98(D_800c76b0.f18208, e->f1C);
        e->f10 -= 2;
        if (e->f10 < 0) {
            D_800c76b0.f19A3C &= ~0x10000;
            func_8006ba18(1);
        }
        func_800271d4();
    } else {
        func_8004afbc();
        func_800271d4();
        func_80004a50();
    }
}

void func_80026524(void) {
    extern void func_8004cd54(s32, void (*)(void));
    extern S_800c76b0 D_800c76b0;
    extern S_800e9174 D_800e9174;

    S_800e9174 *e = &D_800e9174;
    S_800c76b0 *g = &D_800c76b0;
    u32 tmp_flags;

    func_80042a24();
    func_8004ca18();
    func_80004a20();
    tmp_flags = g->f19A3C | 0x40;
    g->f21962 = 0;
    g->f19A3C = tmp_flags;
    func_80027874();
    g->f18538 = 0;
    D_80119e73 = 100;
    D_80119e74 = 100;
    g->f18539 = 0;
    e->fCA = 0;
    e->fC0 = 0;
    e->fC4 = 0x014000F0;
    func_800750b0(1);
    func_80075f54();
    func_8004c94c();
    func_800850a4();
    func_8004cd54(0, func_80026610);
}

void func_800265f4(void) {
    func_8004cdd4();
}

void func_80026610(void) {
    extern void func_8004cd54(s32, void *);
    extern S_800c76b0_u4 D_800c76b0;
    extern S_800e9174_u4 D_800e9174;

    S_800e9174_u4 *p = &D_800e9174;
    s32 i;
    s32 j;

    func_800759d8();
    func_80042a24();
    func_800823e0(0, 0, 0x400, 0x200);
    func_800274e4(2, 1);
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 2; j++) {
            S_entry *e = &p->arr[i];
            p->arr[i].sub[j].x = 0;
            p->arr[i].sub[j].y = 0;
            p->arr[i].sub[j].w = 320;
            p->arr[i].sub[j].h = 240;
            func_8004789c(&e->sub[j], 0, 0, 0);
        }
    }
    func_80031ab0();
    func_8004cd88(1);
    func_800479c8(D_800c52dc + 0xF400, &D_8010b2bc, 5331, 0);
    D_800e9174.fCD = 0;
    func_8004cd54(1, func_80027a80);
    while (D_800e9174.fCD == 0) {
        func_8004cd88(1);
    }
    D_800c76b0.f_19a3c |= 2;
    func_8004cd08(1);
}

void func_800267a4(s32 arg0, s32 arg1, s32 arg2) {
    s32 temp_a0;
    s32 temp_a0_2;
    u8 *temp_s0;

    temp_a0 = os_disable_interrupts();
    D_80112780 = (u8) arg0;
    temp_s0 = &(&D_80112968)[arg0];
    *temp_s0 = 1;
    os_enable_interrupts(temp_a0);
    ((s32 (*)()) arg1)();
    temp_a0_2 = os_disable_interrupts();
    *temp_s0 = (u8) arg2;
    os_enable_interrupts(temp_a0_2);
}

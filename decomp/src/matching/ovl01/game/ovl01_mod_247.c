/* Merged Pure-C TU: ovl01/game/ovl01_mod_247 (6 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    s32 f00;
    s32 f04[3];
    s32 f10[4];
} InitVecs;
typedef struct {
    u8 pad0[0xC];
    u8 f0C;
    u8 f0D;
} DoorInfo;
typedef struct {
    u8 pad0[0x184A8];
    DoorInfo *f184A8;
    u8 pad184AC[0x1590];
    u32 f19A3C;
    u8 pad19A40[0x7BA0];
    s16 f215E0;
    s16 f215E2;
    s16 f215E4;
    s16 f215E6;
} GlobalC76B0;
typedef struct {
    u8 pad0[8];
    s32 f008;
    s32 f00C;
    s32 f010;
    u8 pad014[0x216];
    s16 f22A;
    u8 pad22C[0x18];
    s16 f244;
    u8 pad246[2];
    s32 f248;
    u8 pad24C[0x3C];
    s32 f288;
    s32 f28C;
    u8 pad290[4];
    u8 *f294;
    u8 pad298[0x14];
    s32 f2AC;
} MovieCtx;
typedef struct {
    u8 pad0[1];
    s8 f01;
    s8 f02;
    s8 f03;
    s8 f04;
    u8 pad5[3];
    s8 f08;
    u8 pad9[0x16B];
} Struct113AD0Elem;
typedef struct {
    Struct113AD0Elem arr[14];
    u8 pad1458[4];
    u8 *f145C;
} Global113AD0;
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
typedef struct {
    u8 pad0[0x19A3C];
    s32 f19A3C;
} S_c76b0;
typedef struct {
    u8 pad0[0x200];
    Gfx *gdl;
} S_df6b0;
typedef struct {
    u8 pad0[0x15E6];
    s16 f15E6;
} S_e76b0;
typedef struct {
    u8 pad0[0xE89];
    u8 fE89;
} S_113ad0;
typedef struct {
    u8 pad0[0x1E0];
    u16 f1E0;
} S_2118;
typedef struct {
    u8 pad0[0x22A];
    u16 f22A;
} S_a430;
typedef struct {
    u8 f00;
    u8 f01;
    s8 f02;
    u8 f03;
    s8 f04[4];
    u8 pad08[0x14];
    u8 *f1C;
    u8 pad20[0x120];
    u8 **f140;
    u8 pad144[0x30];
} ScriptCtx;
typedef struct {
    ScriptCtx ctx[14];
    u8 pad1458[4];
    u32 f145C;
    u8 pad1460[4];
    u8 f1464;
} Global113AD0_u3;
typedef struct { u8 pad[0x19A3C]; u32 f19a3c; } S_c76b0_u4;
typedef struct {
    s32 f0;
    u8 pad4[0x10];
    u8 f14[0x30];
    u8 f44[0x20];
    u8 f64[0xC];
    s32 f70;
    u8 pad74[4];
    u8 f78[0x68];
    u8 fE0[0x108];
} Obj1E8;
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
} S_80124830;

extern InitVecs D_800ba3ec;
extern s32 D_800ba40c;
extern s32 D_800ba418;
extern s32 D_800e90f8;
extern u8 *D_80114f2c;
extern s32 D_80131fa4;
extern u16 D_80131fa8[];
extern u16 D_80132018[];
extern u16 D_80132088[];
extern S_df6b0 D_800df6b0;
extern S_e76b0 D_800e76b0;
extern u8 D_80131f20[];
extern u16 D_80131f5c[];
extern s32 D_8013210c;
extern s32 D_80132110;
extern s32 (*D_80113898[])(ScriptCtx *);
extern s32 D_800ba424;
extern s32 D_800e1158;
extern s32 D_800ba42c;
extern s32 D_800c4eac;
extern u8 D_8011253c[5];
extern s32 D_8012483c;
extern s32 D_8012bafc;
extern s32 D_801320f8;
extern s32 D_80132114;

extern s32 func_80004cfc(u16, void *, s32, void *);
extern void func_80026980(s32);
extern void func_800274e4(s32, s32);
extern void func_800428e0(s32);
extern void func_8006d5dc(void *, s32);
extern void func_800824b8(void *);
extern void func_800828ac(void *, void *);
extern u8 *func_800874d4(void *, void *, void *, u16, void *);
extern void func_80087868(void *, u16);
extern void func_80042ad8(void);
extern void func_80042af4(s32);
extern void func_8004c21c(s32, s32, void *, s32);
extern void func_8007898c(void);
extern s32 func_800274f8();
extern s32 func_800275c0();
extern s32 func_8002767c();
extern void func_8004cdd4(void);
extern f32 func_80077adc();
extern s32 func_80085398();
extern void func_8000d3d0(char *, void *, s32, s32, s32, s32, s32, s32);
extern void func_80040e58(void *, void *);
extern void func_800411b8(void *, void *);
extern void func_800424ec(s32, void *, void *);
extern void func_8004a7a0(s32, s32, s32, s32, char *);
extern void func_800855d8(void *);
void func_8009b27c(void);
void func_8009b670(void);
void func_8009b880(void);
void func_8009b978(void);
void func_8009ba38(void);

void func_8009b250(void) {
    func_8009b27c();
    func_8009b670();
    func_8009b978();
}

void func_8009b27c(void) {
    extern void func_8004cd88(s32);
    extern u8 *D_800c52dc;
    extern GlobalC76B0 D_800c76b0;
    extern Global113AD0 D_80113ad0;
    extern u8 *D_801320fc;
    extern u8 *D_80132100;
    extern u8 *D_80132104;
    extern u8 *D_80132118[10];
    extern MovieCtx *D_8013a430;

    s32 i = 0;
    InitVecs vecs = D_800ba3ec;
    s16 *p;
    u16 id;

    D_801320fc = (u8 *)(((u32)D_800c52dc + 0x40807) & ~7);
    D_800c76b0.f19A3C |= 0x02000000;
    D_8013a430 = (MovieCtx *)D_801320fc;
    D_801320fc += 0x2F0;

    for (; i < 10; i++) {
        D_80132118[i] = D_801320fc;
        D_801320fc += 0x1E8;
    }

    for (p = (s16 *)D_80132118[0]; (u32)p <= (u32)(D_80132118[9] + 0x1E2); p++) {
        *p = 0;
    }

    D_8013a430->f294 = D_801320fc;
    D_801320fc += func_80004cfc(
        D_80132018[D_80131fa4 != -1 ? D_80131fa4 : D_800c76b0.f184A8->f0C],
        D_8013a430->f294, 0, &D_800ba40c);
    func_800824b8(D_8013a430->f294);

    id = D_80132088[D_80131fa4 != -1 ? D_80131fa4 : D_800c76b0.f184A8->f0C];
    func_80087868(&D_8013a430->f248, id);

    D_80132100 = D_801320fc;
    D_80132104 = func_800874d4(D_801320fc, &D_8013a430->f288, &D_8013a430->f28C, id, &D_8013a430->f248);
    D_801320fc = D_80132104;

    D_8013a430->f008 = 3;
    D_8013a430->f00C = 0x140;
    D_8013a430->f010 = 0xF0;
    D_8013a430->f22A = 0;

    for (i = 10; i < 14; i++) {
        D_80113ad0.arr[i].f03 = i;
        D_80113ad0.arr[i].f01 = 0;
        D_80113ad0.arr[i].f02 = 0;
        D_80113ad0.arr[i].f04 = -1;
        D_80113ad0.arr[i].f08 = -1;
    }

    D_80114f2c = D_800c52dc + 0x3B800;
    func_80004cfc(
        D_80131fa8[D_80131fa4 != -1 ? D_80131fa4 : D_800c76b0.f184A8->f0C],
        D_80113ad0.f145C, 0, &D_800ba418);
    func_8006d5dc(&D_80113ad0.arr[10], 0);
    func_800428e0(0x122);
    func_800828ac(vecs.f04, vecs.f10);
    D_8013a430->f2AC = -1;
    func_800274e4(4, 1);
    func_80026980(0xC);
    D_800e90f8 = 1;
    func_8004cd88(1);

    {
        u16 d = D_800c76b0.f184A8->f0D;
        D_800c76b0.f215E2 = 0;
        D_800c76b0.f215E0 = d & 0xFF7F;
    }
    D_800c76b0.f215E4 = D_800c76b0.f184A8->f0D & 0x80;
    D_800c76b0.f215E6 = (D_80131fa4 == -1) ? D_800c76b0.f184A8->f0C : *(u16 *)((u8 *)&D_80131fa4 + 2);
    D_8013a430->f244 = 0;
}

void func_8009b670(void) {
    extern void func_8004cd88(s32);
    extern S_c76b0 D_800c76b0;
    extern S_113ad0 D_80113ad0;
    extern S_2118 *D_80132118;
    extern S_a430 *D_8013a430;

    s32 tmp;
    s32 flag;

    while (D_800c76b0.f19A3C & 0x10000) {
        func_8004cd88(1);
    }
    func_8007898c();
    D_80132110 = 1;
    tmp = D_80132118->f1E0 & 0x8000;
    flag = (tmp == 0);
    while (1) {
        if (D_80113ad0.fE89 == 0) {
            break;
        }
        if (D_8013210c != 0) {
            func_8009b880();
            if (flag) {
                func_8009b880();
            }
        }
        func_80042af4(0);
        {
            Gfx *_g = D_800df6b0.gdl++;
            _g->w0 = 0xE3001801;
            _g->w1 = 0;
        }
        {
            Gfx *_g = D_800df6b0.gdl++;
            _g->w0 = 0xE3001A01;
            _g->w1 = 0x10;
        }
        func_8009ba38();
        if (D_8013a430->f22A > 40 && D_8013a430->f22A < 260) {
            if (D_800e76b0.f15E6 == 50) {
                func_8004c21c(32, 200, &D_80131f20[D_80131f5c[0]], 0x4000);
            }
            if (D_800e76b0.f15E6 == 52) {
                func_8004c21c(32, 184, &D_80131f20[D_80131f5c[1]], 0x4000);
                func_8004c21c(32, 200, &D_80131f20[D_80131f5c[2]], 0x4000);
            }
        }
        func_80042ad8();
        D_8013a430->f22A++;
        func_8004cd88(1);
    }
    D_80132110 = 0;
}

void func_8009b880(void) {
    extern u32 D_800c52dc;
    extern Global113AD0_u3 D_80113ad0;

    u32 i;

    D_80113ad0.f1464 = 1;
    D_80113ad0.f145C = D_800c52dc + 0x3B800;
    for (i = 10; i < 14U; i++) {
        ScriptCtx *p = &D_80113ad0.ctx[i];
        if (p->f01 != 0) {
            s32 ret;
        again:
            ret = D_80113898[*p->f1C](p);
            if (ret == 1) {
                goto again;
            }
            if (ret == 2) {
                continue;
            }
            if (p->f04[p->f02] >= 0) {
                p->f1C = *--p->f140;
                p->f04[p->f02]--;
                goto again;
            }
        }
    }
}

void func_8009b978(void) {
    extern s32 func_8004cd88();
    extern S_c76b0_u4 D_800c76b0;
    extern s32 D_80132100;
    extern s32 D_80132104;
    extern s32 D_8013a430;

    do {
        if (func_8002767c(0) != 0) break;
        func_8004cd88(1);
    } while (1);
    func_800274f8(0x200, 0, 7, 1);
    func_800275c0(0, 0x7FFF, 0xFFFF, 0);
    if ((*(u16 *)((s8 *)(D_8013a430) + (0x244))) != 0) {
        func_80077adc(0x10000, &D_800e1158);
    }
    func_80085398(D_80132100, D_80132104, &D_800ba424);
    D_800c76b0.f19a3c &= 0xFDFFFFFF;
    func_8004cdd4();
}

void func_8009ba38(void) {
    extern s32 D_801320fc;
    extern Obj1E8 *D_80132118;

    s32 pad[10];
    char buf[152];
    Obj1E8 *p;
    s32 diff;
    s32 i;
    s32 six;

    p = D_80132118;
    diff = D_801320fc - D_801320f8;
    if (D_80132114 < diff) {
        D_80132114 = diff;
    }
    if (D_800c4eac != 0) {
        func_8000d3d0(buf, &D_800ba42c, D_8012bafc, D_8011253c[0], D_8011253c[1], D_8011253c[2], D_8011253c[3], D_8011253c[4]);
        func_8004a7a0(0x32, 0x23, 0, 0, buf);
    }
    six = 6; D_8012483c = six;
    i = 0;
    do {
        if (p->f0 != 0) {
            func_80040e58(p->f64, p->f14);
            func_800424ec(p->f70, p->f14, p->f44);
            func_800411b8(p->f44, p->fE0);
            func_800855d8(p->f78);
        }
        i++;
        p++;
    } while (i < 10);
}

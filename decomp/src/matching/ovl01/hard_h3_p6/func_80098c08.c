typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef unsigned long long u64;
typedef long long s64;
typedef float f32;
typedef double f64;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    u8 pad0[0xA];
    s16 fA;
    void *fC;
    u8 pad10[4];
} S_spr;

typedef struct {
    u8 pad0[0x21944];
    u8 f21944[0x1F];
    u8 f21963[32];
} S_800c76b0;

typedef struct {
    u8 pad0[0x11];
    s8 f11;
    s8 f12;
    u8 pad13[0x49];
    s16 f5C;
    s16 f5E;
} S_8012bf98;

typedef struct {
    u16 f0;
    u16 f2;
} S_pair;

extern void func_8004786c(S_spr *, s32, s32, s32);
extern void func_800478ac(S_spr *, u16, u16);
extern void func_800479bc(S_spr *, u16, u16);
extern void func_800479c8(s32, void *, u16, s32);
extern void func_80047b04(S_spr *, s32);
extern void func_8006c070(s32);
extern u8 *D_800c52dc;
extern S_800c76b0 D_800c76b0;
extern S_8012bf98 D_8012bf98;
extern s8 D_8012bfaa;
extern s32 D_8012f584;
extern s32 D_8012f5bc;
extern u8 D_8012fe04;
extern S_pair D_801302d0[];
extern S_pair D_80130334[];
extern u16 D_80131080[];

void func_80098c08(s32 arg0) {
    S_spr *sp;
    u32 idx;
    u16 h;
    s32 i, j;

    func_8006c070(0);
    arg0 = (arg0 + 7) & ~7;
    sp = (S_spr *)(D_800c52dc + 0x3F900);
    i = 2;
    if (D_8012fe04 == 0) {
        idx = D_800c76b0.f21944[D_8012bf98.f11 * 8 + D_8012bf98.f12];
        h = D_801302d0[idx].f2;
    } else {
        s8 v = D_8012bfaa;
        s32 vv = v;
        s32 half = vv / 2;
        s32 twice = half << 1;
        vv = vv - twice;
        vv = vv & 0xFF;
        if (((u32)sp << 1) & 1U) {
            sp->fA = twice;
        }
        if (vv == 0) {
            idx = D_800c76b0.f21963[(u8)half] >> 4;
        } else {
            idx = D_800c76b0.f21963[(u8)half] & 0xF;
        }
        if (((u32)sp << 1) & 1U) {
            sp->fA = vv;
        }
        h = D_80130334[idx].f2;
        if (idx >= 11 && idx < 14) {
            idx = 1;
        }
    }
    func_800479c8(arg0, &D_8012f5bc, D_80131080[idx], 1);
    idx = 0x100 - h;
    do {
        func_80047b04(sp, 1);
        func_8004786c(sp, 0x80, 0x80, 0x80);
        func_800478ac(sp, 0, 0);
        func_800479bc(sp, 0x100, idx);
        sp->fA = 0;
        sp->fC = &D_8012f5bc;
        sp++;
    } while (--i != 0);
    i = 2;
    do {
        func_80047b04(sp, 1);
        func_8004786c(sp, 0x80, 0x80, 0x80);
        func_800478ac(sp, 0, 0x100 - h);
        func_800479bc(sp, 0x80, h);
        sp->fA = 0;
        sp->fC = &D_8012f5bc;
        sp++;
    } while (--i != 0);
    i = 2;
    do {
        i--;
        j = 2;
        do {
            func_80047b04(sp, 1);
            func_8004786c(sp, 0x80, 0x80, 0x80);
            func_800478ac(sp, i * 0xE + 0x1C, 0xC);
            func_800479bc(sp, 0xC, 0xD);
            sp->fC = &D_8012f584;
            sp->fA = 0x40;
            sp++;
        do { j--; } while (0); } while (j != 0);
    } while (i != 0);
    D_8012bf98.f5C = 0x19;
    D_8012bf98.f5E = 0x1E;
}

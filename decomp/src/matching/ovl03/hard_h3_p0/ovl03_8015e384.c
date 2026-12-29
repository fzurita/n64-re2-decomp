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
    u8 pad00[2];
    u16 f02;
    u8 pad04[8];
} ItemC;

typedef struct {
    u8 pad00[0x18];
    ItemC items[16];
} MenuTbl;

typedef struct {
    u8 f00;
    u8 f01;
    u8 f02;
    u8 pad03[3];
    u16 f06;
    u8 pad08[2];
    s16 f0A;
    u8 pad0C[8];
} HalfSpr;

typedef union {
    struct {
        u8 f00;
        u8 f01;
        u8 f02;
        u8 pad03[3];
        u16 f06;
        u8 pad08[0x20];
    } s;
    HalfSpr half[2];
} Spr40;

typedef struct {
    u8 pad00[7];
    u8 f07;
    u8 pad08;
    u8 f09;
    u8 f0A;
    u8 pad0B[0x11];
    Spr40 spr[16];
} Ovl03Dat;

typedef struct {
    u8 pad00[0x204];
    s32 f204;
    u8 pad208[0x538 - 0x208];
    u8 f538;
} S_800df6b0;

extern void func_80043620(void);
extern s32 func_80043988(s32, void *, s32, s32);
extern S_800df6b0 D_800df6b0;
extern Ovl03Dat ovl03_D_80160c1c;
extern MenuTbl *ovl03_D_801614d4;

void ovl03_8015e384(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    u32 i, j;
    s32 t;

    func_80043620();
    if (arg3 != 0) {
        t = ovl03_D_80160c1c.f09;
    } else {
        t = 8 - ovl03_D_80160c1c.f09;
    }
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 1; j++) {
            Spr40 *sp = &ovl03_D_80160c1c.spr[(i + 1) * 2 + j];
            MenuTbl *mt = ovl03_D_801614d4; u32 val = *(u16 *)((u8 *)mt + (i * 2 + j) * 12 + 0x1A);
            {
                u8 c80 = (u8)(0x80 | ((j << 1) & 1U));
                sp->s.f02 = c80;
                sp->s.f01 = c80;
                sp->s.f00 = c80;
            }
            sp->s.f06 = val;
            if (ovl03_D_80160c1c.f09 != 0) {
                if ((s32)i == arg1) {
                    if (arg3 != 0) {
                        { u32 vt = val | ((val << 1) & 1U); if ((vt << 1) & 1U) { sp->s.f06 = 0; } sp->s.f06 = vt - ((u32)(arg2 * t * t * t * t) >> 12); }
                    } else {
                        if (((u32)sp << 1) & 1U) { sp->s.f06 = 0; }
                        sp->s.f06 -= arg2 - ((u32)(arg2 * t * t * t * t) >> 12);
                    }
                } else {
                    u8 col = ovl03_D_80160c1c.f0A;
                    sp->s.f02 = col;
                    sp->s.f01 = col;
                    sp->s.f00 = col;
                }
            }
            if ((s32)i == arg0) {
                if (ovl03_D_80160c1c.f09 == 8) {
                    if (j == 0) {
                        ovl03_D_80160c1c.spr[i * 2 + 2].half[D_800df6b0.f538].f0A = 0;
                    } else {
                        { u32 k = j + 2; ovl03_D_80160c1c.spr[((i * 2) | (((u32)sp << 1) & 1U)) + k].half[D_800df6b0.f538].f0A = 0; }
                    }
                } else {
                    u8 col;
                    if (j == 0) {
                        ovl03_D_80160c1c.spr[i * 2 + 2].half[D_800df6b0.f538].f0A = 0;
                    } else {
                        { u32 k = j + 2; ovl03_D_80160c1c.spr[((i * 2) | (((u32)sp << 1) & 1U)) + k].half[D_800df6b0.f538].f0A = 0; }
                    }
                    col = ovl03_D_80160c1c.f07 + 0x80;
                    sp->s.f02 = col;
                    sp->s.f01 = col;
                    sp->s.f00 = col;
                }
            } else {
                { u32 k = j + 2; ovl03_D_80160c1c.spr[((i * 2) | (((u32)sp << 1) & 1U)) + k].half[D_800df6b0.f538].f0A = 0x100; }
            }
            D_800df6b0.f204 = func_80043988(D_800df6b0.f204, sp, 0, 0);
        }
    }
}

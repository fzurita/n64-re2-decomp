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
    s16 vx;
    s16 vy;
    s16 vz;
} SVECTOR;

typedef struct {
    u8 pad0[0x19A5C];
    u32 f19A5C;
    u8 pad19A60[0x1A];
    u16 f19A7A;
} S_c76b0;

typedef struct {
    u8 pad0[0x1060];
    u8 f1060[0x18];
    s32 f1078;
    u8 pad107C[0x44C];
    u8 f14C8[0x18];
    s32 f14E0;
} Sub57c54;

typedef struct {
    u8 pad0[6];
    u8 f6;
    u8 pad7[0x5F];
    s16 f66;
    u8 pad68[0x140];
    s16 f1A8;
    u8 pad1AA[0x36];
    s32 f1E0;
    s16 f1E4;
    u8 pad1E6[2];
    s32 f1E8;
    u8 pad1EC;
    s8 f1ED;
    u8 pad1EE[0x26];
    u32 *f214;
    u8 pad218[4];
    s32 f21C;
    s32 f220;
    u8 pad224[0x10];
    Sub57c54 *f234;
} Obj57c54;

typedef struct {
    u8 pad0[0x1E9];
    u8 f1E9;
} Obj57c54_b;

extern u8 func_80033604(void);
extern void func_80037780(u32, s32, void *, SVECTOR *);
extern void func_80077f30(s32, s32, Obj57c54 *);
extern void func_80089d54(Obj57c54 *, s32, s32, s32);
extern S_c76b0 D_800c76b0;
extern s16 D_8010dcb0[];

void func_80057c54(Obj57c54 *arg0) {
    SVECTOR sv;
    Sub57c54 *p;
    u32 bits;

    switch (arg0->f6) {
    case 0:
        {
            s32 v = D_8010dcb0[arg0->f1ED];
            arg0->f6 = 1;
            arg0->f1E0 = 0;
            arg0->f1E4 = 0;
            arg0->f1E8 = (v << 24) + 0x700;
            D_800c76b0.f19A5C &= ~0x80;
            D_800c76b0.f19A5C &= ~0x40;
        }
    case 1:
        func_80089d54(arg0, arg0->f21C, arg0->f220, 0x200);
        bits = *arg0->f214;
        if (bits & 0x4000) {
            func_80077f30(0, (((bits & 0x2000) >> 13) * 3) + 4, arg0);
            D_800c76b0.f19A7A |= 2;
        }
        if (arg0->f1A8 != 0 && (((Obj57c54_b *)arg0)->f1E9 & 1)) {
            p = arg0->f234;
            sv.vx = 0;
            sv.vy = 300;
            sv.vz = 0;
            if (arg0->f1A8 < p->f1078 + 300) {
                func_80037780((func_80033604() * 4 + 0x60C) | 0x1A000000, arg0->f66, p->f1060, &sv);
            }
            p = arg0->f234;
            if (arg0->f1A8 < p->f14E0 + 300) {
                func_80037780((func_80033604() * 4 + 0x60C) | 0x1A000000, arg0->f66, p->f14C8, &sv);
            }
        }
        break;
    }
}

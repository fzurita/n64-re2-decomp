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
    s16 pad;
} SVECTOR;

typedef struct {
    u8 pad0[0x19A5C];
    u32 f19A5C;
    u8 pad19A60[0x1A];
    u16 f19A7A;
} S_800c76b0;

typedef struct {
    u8 pad0[0x38];
    u8 f38[0x18];
    s32 f50;
    u8 pad54[0x124];
} S_part;

typedef struct {
    u8 pad0[6];
    u8 f6;
    u8 pad7[0x5F];
    s16 f66;
    u8 pad68[0x140];
    s16 f1A8;
    u8 pad1AA[0x36];
    s16 f1E0;
    u8 pad1E2[6];
    union {
        s32 w;
        struct {
            u8 b0;
            u8 b1;
            s8 b2;
            u8 b3;
        } b;
    } f1E8;
    u8 pad1EC;
    s8 f1ED;
    u8 pad1EE[0x26];
    u32 *f214;
    u8 pad218[4];
    s32 f21C;
    s32 f220;
    u8 pad224[0x10];
    S_part *f234;
    u8 pad238[0x26];
    s16 f25E;
} S_arg0;

extern void func_80032b5c(S_arg0 *, s32);
extern void func_800334c8(S_arg0 *, s32, s32, s32);
extern u8 func_80033604(void);
extern void func_80037780(u32, s16, void *, SVECTOR *);
extern void func_80077f30(s32, s32, S_arg0 *);
extern void func_80089d54(S_arg0 *, s32, s32, s32);
extern S_800c76b0 D_800c76b0;
extern s16 D_8010dca0[];

void func_800566ec(S_arg0 *arg0) {
    SVECTOR sv;
    u32 flags;
    S_part *p;

    switch (arg0->f6) {
    case 0:
        arg0->f1E8.w = (D_8010dca0[arg0->f1ED] << 24) + 0x700;
        arg0->f6 = 1;
        arg0->f1E8.b.b2 = 7;
        D_800c76b0.f19A5C &= ~0x80;
        D_800c76b0.f19A5C &= ~0x40;
        D_800c76b0.f19A7A |= 2;
    case 1:
        func_800334c8(arg0, arg0->f21C, arg0->f220, 0);
        func_80089d54(arg0, arg0->f21C, arg0->f220, 0x200);
        flags = *arg0->f214;
        if (flags & 0x4000) {
            func_80077f30(0, (((flags & 0x2000) >> 13) * 3) + 4, arg0);
            D_800c76b0.f19A7A |= 2;
        }
        if (arg0->f1A8 != 0 && (arg0->f1E8.b.b1 & 1)) {
            p = arg0->f234;
            sv.vx = 0;
            sv.vy = 300;
            sv.vz = 0;
            if (arg0->f1A8 < p[11].f50 + 300) {
                func_80037780(((func_80033604() * 4) + 0x60C) | 0x1A000000, arg0->f66, p[11].f38, &sv);
            }
            p = arg0->f234;
            if (arg0->f1A8 < p[14].f50 + 300) {
                func_80037780(((func_80033604() * 4) + 0x60C) | 0x1A000000, arg0->f66, p[14].f38, &sv);
            }
        }
        break;
    }
    if (arg0->f1A8 < arg0->f25E - 500) {
        arg0->f1E0 -= arg0->f1E0 / 3;
    }
    func_80032b5c(arg0, 0);
}

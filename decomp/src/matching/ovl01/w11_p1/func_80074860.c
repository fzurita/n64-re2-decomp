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
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
} Slot74860;

typedef struct {
    u16 f0;
    u16 f2;
    u8 pad4[2];
    u8 f6;
} Cmd74860;

typedef struct {
    u8 pad0[0xC];
    u16 fC;
    u16 fE;
} Script74860;

typedef struct {
    u32 f0;
    u8 pad4[0x364];
} Ent74860;

typedef struct {
    u8 pad0[0x184B0];
    u8 *f184B0[32];
    u8 *f18530;
    u8 pad18534[0x1528];
    u32 f19A5C;
    u8 pad19A60[0x7E8];
    Ent74860 f1A248[16];
    u8 pad1D8C8[0x368D];
    u8 f20F55;
    u8 pad20F56[0x17];
    u8 f20F6D;
    u8 pad20F6E[0x306];
    u32 f21274;
    u8 pad21278[0x388];
    s16 f21600;
    u8 pad21602[0x20E];
    u8 f21810[8];
    Slot74860 slots[10];
    u8 f21840;
} S_c76b0;

typedef struct {
    u8 pad0[0xD00C];
    u8 fD00C;
    u8 padD00D[2];
    u8 fD00F;
} S_fe288;

extern void func_8004ac04(s32, s32, s32, u32);
extern void func_80077adc(u32, s32);
extern void func_80083758(void *, u32);
extern void func_80083c14(s32);
extern s32 func_8008c51c(s32);
extern void func_8008c568(void);

typedef struct {
    u8 f0;
} S_12bfa8;

typedef struct {
    u8 f0;
} S_131780;

extern S_c76b0 D_800c76b0;
extern S_fe288 D_800fe288;
extern S_12bfa8 D_8012bfa8;
extern S_131780 D_80131780;
extern s32 D_8013a12c;
extern Cmd74860 *D_8013a130;
extern u8 *D_8013a134;

void func_80074860(void) {
    S_c76b0 *g = &D_800c76b0;
    u8 *cmd = g->f18530 + 12;

    switch (g->f20F6D) {
        case 0:
            break;
        case 1:
            if (g->f21840 == 48) {
                D_800fe288.fD00F = 48;
            } else {
                D_8013a12c = func_8008c51c(31);
                D_800fe288.fD00F = 31;
            }
            func_8004ac04(0, 0x100, 3, 0xFF000000);
            g->f20F6D = 2;
            break;
        case 2:
            if (D_800fe288.fD00C & 0x80) {
                break;
            }
            if (!(D_800fe288.fD00C & 1)) {
                func_80083758(g->f21810, *(u16 *)cmd);
                func_80077adc(0x02270000, 0);
                if (g->f21840 == 48) {
                    D_800fe288.fD00F = 48;
                } else {
                    D_800fe288.fD00F = 31;
                    g->slots[D_8013a12c].f1--;
                    if (g->slots[D_8013a12c].f1 == 0) {
                        g->slots[D_8013a12c].f2 = 0;
                        g->slots[D_8013a12c].f0 = 0;
                    }
                    func_8008c568();
                }
                func_8004ac04(0, 0x100, 5, 0xFF000000);
            }
            g->f21274 = 0;
            g->f20F6D = 0;
            break;
        case 4:
            if (D_800c76b0.f19A5C & 0x8000) {
                break;
            }
            func_80083c14(g->f21600);
            D_800c76b0.f19A5C &= ~0x100;
            g->f1A248[D_8013a130->f6].f0 &= ~0x11;
            g->f21274 = 0;
            g->f20F6D = 0;
            break;
        case 5:
            D_8013a134 = g->f18530;
            D_8013a130 = (Cmd74860 *)(g->f184B0[((u16 *)cmd)[1]] + 12);
            g->f18530 = g->f184B0[((u16 *)cmd)[1]];
            D_8012bfa8.f0 = 2;
            D_800c76b0.f19A5C = (D_800c76b0.f19A5C & ~0x40) | 0x8000;
            D_80131780.f0 = 1;
            D_800c76b0.f19A5C |= 0x100;
            g->f20F55 = D_800fe288.fD00F = ((u8 *)D_8013a130)[1];
            g->f20F6D--;
            break;
        default:
            g->f20F6D--;
            break;
    }
}

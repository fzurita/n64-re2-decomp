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
    s32 w[8];
} Chunk32;

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;

typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x2E0];
        void *f2E0;
        u8 pad2E4[0x19A3C - 0x182E4];
        u32 f1A3C;
    } s18000;
} GameState;

extern u32 func_80033604(void);
extern void func_800339dc(void *, s32, u32, s32, void *);
extern void func_80040e58(void *, void *);
extern s32 func_800837ac(void *, s32);
extern void func_8008a994(void *, s32, void *, s32);
extern void ovl14_8016257c(void);
extern void ovl14_801629c0(void *);
extern void ovl14_80162a30(void *);
extern void ovl14_80168448(void);

extern GameState D_800c76b0;
extern s32 D_800e1130;
extern s32 D_800e8ce0;
extern Chunk32 D_800e9028;
extern u16 ovl14_D_80168950[];
extern u16 ovl14_D_80168970[];
extern u8 ovl14_D_80168be4[];
extern u8 ovl14_D_80168be8[];
extern SVECTOR ovl14_D_80168d58;
extern s32 ovl14_D_80168d60;

void ovl14_8016496c(u8 *arg0, s32 arg1, u8 *arg2) {
    *(s16 *)(arg0 + 0x26C) = 0;
    *(s8 *)(arg0 + 0x26F) = 0;
    *(s16 *)(arg0 + 0x268) = 0;
    *(s16 *)(arg0 + 0x264) = 0;
    D_800c76b0.s18000.f2E0 = (void *)&ovl14_80168448;
    *(s32 *)(arg0 + 0x1E8) = 0x01000000;
    func_8008a994(arg0, arg1, arg2, 0x100);
    *(s8 *)(arg0 + 0x25D) = 8;
    *(s8 *)(arg0 + 0x25C) = 0;
    *(u32 *)(arg0) |= 0x02000000;

    arg2 = *(u8 **)(arg0 + 0x234) + 0xBC0;
    *(s16 *)(arg2 + 0x134) = 0x60;
    *(s16 *)(arg2 + 0x136) = 0x60;
    *(s16 *)(arg2 + 0x138) = 0x200;
    *(s16 *)(arg2 + 0x130) = 0;
    *(s16 *)(arg2 + 0x132) = 0;
    *(s16 *)(arg2 + 0x13A) = 0x138;

    arg2 = *(u8 **)(arg0 + 0x234) + 0x2050;
    *(s32 *)(arg2) = 0;
    *(void **)(arg2 + 0x64) = *(u8 **)(arg0 + 0x234) + 0xBF8;
    *(void **)(arg2 + 0x12C) = *(u8 **)(arg0 + 0x234) + 0xBC0;
    *(s32 *)(arg2 + 0x1C) = 0;
    *(s32 *)(arg2 + 0x20) = 0;
    *(s32 *)(arg2 + 0x24) = 0;
    *(s16 *)(arg2 + 0x58) = 0x400;
    *(s16 *)(arg2 + 0x5A) = 0;
    *(s16 *)(arg2 + 0x5C) = 0x400;
    func_80040e58(arg2 + 0x58, arg2 + 8);

    ovl14_D_80168d60 = 0;
    if (D_800c76b0.s18000.f1A3C & 0x20) {
        *(u16 *)(arg0 + 0x1F2) = ovl14_D_80168970[func_80033604() & 0xF];
        if (func_800837ac(&D_800e8ce0, 0xA4) != 0) {
            *(u16 *)(arg0 + 0x1F2) -= 0x14;
        }
    } else {
        *(u16 *)(arg0 + 0x1F2) = ovl14_D_80168950[func_80033604() & 0xF];
        if (func_800837ac(&D_800e8ce0, 0xA4) != 0) {
            *(u16 *)(arg0 + 0x1F2) -= 0xA;
        }
    }

    *(s16 *)(arg0 + 0x1DC) = 0;
    *(s16 *)(arg0 + 0x1DA) = 0;
    *(s16 *)(arg0 + 0x1D8) = 0;
    *(Chunk32 *)(arg0 + 0x1B8) = D_800e9028;
    *(void **)(arg0 + 0x2C4) = &D_800e1130;
    *(u16 *)(arg0 + 0x2B8) = 0x44C;
    *(u16 *)(arg0 + 0x2BA) = 0x352;
    *(s16 *)(arg0 + 0x2D6) = -0x1F4;
    *(s32 *)(arg0 + 4) = 0x01000000;
    *(s16 *)(arg0 + 0x1F6) = 0;
    *(s16 *)(arg0 + 0x1F4) = 0;
    *(s32 *)(arg0 + 0x2BC) = 0;
    *(s8 *)(arg0 + 0x2B5) = 0;
    *(s16 *)(arg0 + 0x2C8) = 0;
    *(s8 *)(arg0 + 0x2CA) = 0;
    *(s8 *)(arg0 + 0x2B6) = 0;
    *(s8 *)(arg0 + 0x2B7) = 0;
    *(s8 *)(arg0 + 0x2CF) = 0;
    *(s32 *)(arg0 + 0x2D8) = 0;
    *(u32 *)(arg0) &= ~0xA;

    if (*(u16 *)(arg0 + 0x1AA) & 0x4000) {
        *(u8 *)(arg0 + 5) = ovl14_D_80168be8[*(u16 *)(arg0 + 0x1AA) & 0xF];
    } else {
        *(u8 *)(arg0 + 5) = ovl14_D_80168be4[*(u16 *)(arg0 + 0x1AA) & 0xF];
    }

    ovl14_D_80168d58.vz = 0;
    ovl14_D_80168d58.vy = 0;
    ovl14_D_80168d58.vx = 0;

    switch ((*(u16 *)(arg0 + 0x1AA) >> 8) & 0xF) {
    case 0:
        ovl14_801629c0(arg0);
        break;
    case 1:
        ovl14_D_80168d58.vz = 0x400;
        *(s8 *)(arg0 + 0x207) = 0;
        *(u32 *)(arg0) |= 8;
        ovl14_80162a30(arg0);
        break;
    case 2:
        ovl14_D_80168d58.vz = -0x400;
        *(s8 *)(arg0 + 0x207) = 2;
        ovl14_80162a30(arg0);
        *(u32 *)(arg0) |= 8;
        break;
    case 3:
        ovl14_D_80168d58.vx = -0x400;
        *(s8 *)(arg0 + 0x207) = 3;
        ovl14_80162a30(arg0);
        *(u32 *)(arg0) |= 8;
        break;
    case 4:
        ovl14_D_80168d58.vx = 0x400;
        *(s8 *)(arg0 + 0x207) = 1;
        ovl14_80162a30(arg0);
        *(u32 *)(arg0) |= 8;
        break;
    case 5:
        ovl14_D_80168d58.vx = 0x800;
        ovl14_D_80168d58.vy = 0x800;
        ovl14_801629c0(arg0);
        break;
    }

    {
        u32 tmp = *(u16 *)(arg0 + 0x2B8) | (*(u16 *)(arg0 + 0x2BA) << 16);
        *(u32 *)(arg0) = (*(u32 *)(arg0) & 0xE3FFFFFF) | 0x0C000000;
        func_800339dc(arg0 + 0x208, 0, tmp, 0, *(u8 **)(arg0 + 0x234) + 0x33C);
    }
    **(s16 **)(arg0 + 0x208) = 0xFA;

    arg2 = *(u8 **)(arg0 + 0x234);
    *(s32 *)(arg2 + 0x4C) = *(s32 *)(arg0 + 0x28);
    *(s32 *)(arg2 + 0x50) = *(s32 *)(arg0 + 0x2C);
    *(s32 *)(arg2 + 0x54) = *(s32 *)(arg0 + 0x30);

    arg2 = *(u8 **)(arg0 + 0x234) + 0x178;
    *(s32 *)(arg2 + 0x4C) = *(s32 *)(arg0 + 0x28);
    *(s32 *)(arg2 + 0x50) = *(s32 *)(arg0 + 0x2C);
    *(s32 *)(arg2 + 0x54) = *(s32 *)(arg0 + 0x30);

    *(void **)(arg0 + 0x2A0) = (void *)&ovl14_8016257c;
}

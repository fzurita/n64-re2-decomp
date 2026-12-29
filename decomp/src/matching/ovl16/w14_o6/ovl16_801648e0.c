typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;

typedef struct {
    s32 w[8];
} Chunk32;

typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x2E8];
        void (*f2E8)(void *);
        u8 pad2EC[0x1750];
        u32 f1A3C;
    } s18000;
} GameState;

extern u32 func_80033604(void);
extern void func_800339dc(void *, u32, u32, s32, void *);
extern void func_80040e58(void *, void *);
extern s32 func_800837ac(void *, u32);
extern s32 func_80089d54(void *, s32, s32, s32);
extern void ovl16_8016257c(void *);
extern s32 ovl16_801629c0(void *);
extern void ovl16_80162a30(void *);
extern void ovl16_80166d84(void *);
extern GameState D_800c76b0;
extern s32 D_800e1130;
extern s32 D_800e8ce0;
extern Chunk32 D_800e9028;
extern u16 ovl16_D_80167154[];
extern u16 ovl16_D_80167174[];
extern u8 ovl16_D_801671c0[];
extern SVECTOR ovl16_D_80167538;
extern s32 ovl16_D_80167540;

void ovl16_801648e0(u8 *arg0, s32 arg1, s32 arg2) {
    u8 *p;
    u8 *q;

    *(s32 *)(arg0 + 0x1E8) = 0x01000000;
    func_80089d54(arg0, arg1, arg2, 0x1000);
    D_800c76b0.s18000.f2E8 = ovl16_80166d84;
    *(s16 *)(arg0 + 0x26C) = 0;
    *(s8 *)(arg0 + 0x26F) = 0;
    *(s16 *)(arg0 + 0x268) = 0;
    *(s16 *)(arg0 + 0x264) = 0;
    *(u32 *)arg0 |= 0x1C000000;
    if (D_800c76b0.s18000.f1A3C & 0x20) {
        *(u16 *)(arg0 + 0x1F2) = ovl16_D_80167154[func_80033604() & 0xF];
        if (func_800837ac(&D_800e8ce0, 0xA4U) != 0) {
            *(u16 *)(arg0 + 0x1F2) -= 0x28;
        }
    } else {
        *(u16 *)(arg0 + 0x1F2) = ovl16_D_80167174[func_80033604() & 0xF];
        if (func_800837ac(&D_800e8ce0, 0xA4U) != 0) {
            *(u16 *)(arg0 + 0x1F2) -= 0x1E;
        }
    }
    *(s8 *)(arg0 + 0x25D) = 8;
    *(s8 *)(arg0 + 0x25C) = 0;
    p = *(u8 **)(arg0 + 0x234) + 0xBC0;
    *(u32 *)arg0 |= 0x02000000;
    *(s16 *)(p + 0x134) = 0x60;
    *(s16 *)(p + 0x136) = 0x60;
    *(s16 *)(p + 0x138) = 0x200;
    *(s16 *)(p + 0x130) = 0;
    *(s16 *)(p + 0x132) = 0;
    *(s16 *)(p + 0x13A) = 0x138;
    q = *(u8 **)(arg0 + 0x234);
    p = q + 0x2050;
    *(s32 *)(q + 0x2050) = 0;
    *(s32 *)(p + 0x64) = (s32)(*(u8 **)(arg0 + 0x234) + 0xBF8);
    {
        u8 *tmp = *(u8 **)(arg0 + 0x234);
        *(s32 *)(p + 0x1C) = 0;
        *(s32 *)(p + 0x20) = 0;
        *(s32 *)(p + 0x24) = 0;
        *(s16 *)(p + 0x58) = 0x400;
        *(s16 *)(p + 0x5A) = 0;
        *(s16 *)(p + 0x5C) = 0x400;
        *(s32 *)(p + 0x12C) = (s32)(tmp + 0xBC0);
    }
    func_80040e58(q + 0x20A8, q + 0x2058);
    ovl16_D_80167540 = 0;
    *(s16 *)(arg0 + 0x1DC) = 0;
    *(s16 *)(arg0 + 0x1DA) = 0;
    *(s16 *)(arg0 + 0x1D8) = 0;
    *(Chunk32 *)(arg0 + 0x1B8) = D_800e9028;
    *(void **)(arg0 + 0x2C4) = &D_800e1130;
    *(u16 *)(arg0 + 0x2B8) = 0x44C;
    *(u16 *)(arg0 + 0x2BA) = 0x352;
    *(s16 *)(arg0 + 0x2D6) = -0x1F4;
    *(s32 *)(arg0 + 4) = 0x01000000;
    *(s16 *)(arg0 + 0x270) = 0;
    *(s16 *)(arg0 + 0x272) = 0;
    *(s16 *)(arg0 + 0x274) = 0;
    *(s16 *)(arg0 + 0x276) = 0;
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
    *(u32 *)arg0 &= ~0xA;
    *(u8 *)(arg0 + 5) = ovl16_D_801671c0[*(u16 *)(arg0 + 0x1AA) & 0xF];
    ovl16_D_80167538.vz = 0;
    ovl16_D_80167538.vy = 0;
    ovl16_D_80167538.vx = 0;
    switch ((*(u16 *)(arg0 + 0x1AA) >> 8) & 0xF) {
    case 0:
        ovl16_801629c0(arg0);
        break;
    case 1:
        ovl16_D_80167538.vz = 0x400;
        *(s8 *)(arg0 + 0x207) = 0;
        *(u32 *)arg0 |= 8;
        ovl16_80162a30(arg0);
        break;
    case 2:
        ovl16_D_80167538.vz = -0x400;
        *(s8 *)(arg0 + 0x207) = 2;
        ovl16_80162a30(arg0);
        *(u32 *)arg0 |= 8;
        break;
    case 3:
        ovl16_D_80167538.vx = -0x400;
        *(s8 *)(arg0 + 0x207) = 3;
        ovl16_80162a30(arg0);
        *(u32 *)arg0 |= 8;
        break;
    case 4:
        ovl16_D_80167538.vx = 0x400;
        *(s8 *)(arg0 + 0x207) = 1;
        ovl16_80162a30(arg0);
        *(u32 *)arg0 |= 8;
        break;
    case 5:
        ovl16_D_80167538.vx = 0x800;
        ovl16_D_80167538.vy = 0x800;
        ovl16_801629c0(arg0);
        break;
    }
    *(u32 *)arg0 = (*(u32 *)arg0 & 0xE3FFFFFF) | 0x0C000000;
    func_800339dc(arg0 + 0x208, 0U, *(u16 *)(arg0 + 0x2B8) | (*(u16 *)(arg0 + 0x2BA) << 16), 0, *(u8 **)(arg0 + 0x234) + 0x33C);
    **(s16 **)(arg0 + 0x208) = 0xFA;
    p = *(u8 **)(arg0 + 0x234);
    *(s32 *)(p + 0x4C) = *(s32 *)(arg0 + 0x28);
    *(s32 *)(p + 0x50) = *(s32 *)(arg0 + 0x2C);
    *(s32 *)(p + 0x54) = *(s32 *)(arg0 + 0x30);
    p = *(u8 **)(arg0 + 0x234) + 0x178;
    *(s32 *)(p + 0x4C) = *(s32 *)(arg0 + 0x28);
    *(s32 *)(p + 0x50) = *(s32 *)(arg0 + 0x2C);
    *(s32 *)(p + 0x54) = *(s32 *)(arg0 + 0x30);
    *(void (**)(void *))(arg0 + 0x2A0) = ovl16_8016257c;
}

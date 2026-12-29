typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    u8 pad0[0x19A3C];
    u32 f19A3C;
} GlobalC76B0;

typedef struct {
    u32 f00;
    u32 f04;
    u8 pad08[0x5E];
    s16 f66;
    u8 pad68[0x1BC];
    u32 f224;
    u32 f228;
    u8 pad22C[0x24];
    void *f250;
    u8 pad254[0x1B];
    u8 f26F;
} PlayerE1130;

typedef struct {
    u8 pad0[0x60];
    u32 f60;
    u8 pad64[0x114];
} Part178;

extern void func_80032b5c(void *, s32);
extern void func_800331fc(void *, s32, s32, s32);
extern s32 func_800334c8();
extern u32 func_80033604(void);
extern void func_80033648(void *);
extern s32 func_80089d54();
extern void ovl30_80167374(void *, s32, u8);
extern GlobalC76B0 D_800c76b0;
extern PlayerE1130 D_800e1130;

void ovl30_8016410c(u8 *arg0, s32 arg1, s32 arg2) {
    u32 flags;
    u32 i;

    if (*(u8 *)(arg0 + 7) == 0) {
        *(u32 *)arg0 |= 2;
        *(u8 *)(arg0 + 0x26F) |= 0x80;
        *(u8 *)(arg0 + 7) = 1;
        D_800e1130.f250 = arg0;
        D_800e1130.f224 = *(u32 *)(arg0 + 0x224);
        D_800e1130.f04 = 0x06000000;
        D_800e1130.f228 = *(u32 *)(arg0 + 0x228);
        D_800e1130.f26F |= 0x80;
        func_800331fc(&D_800e1130, arg1, arg2, 0);
        D_800e1130.f66 = *(u16 *)(arg0 + 0x66) + 0x800;
        D_800e1130.f00 |= 0x4A;
        *(s8 *)(arg0 + 0x2C4) = 1;
        *(s8 *)(arg0 + 0x2C5) = 1;
        *(u32 *)(*(u8 **)(arg0 + 0x234) + 0x930) = 0xF0F3F;
        D_800c76b0.f19A3C |= 0x04000100;
    }
    func_800334c8(arg0, arg1, arg2, 0);
    if (func_80089d54(arg0, arg1, arg2, 0x100) != 0) {
        *(s16 *)(arg0 + 6) = 0x200;
    }
    func_80032b5c(arg0, 0);
    func_80033648(arg0);
    flags = *(*(u32 **)(arg0 + 0x214));
    if (flags & 0x100000) {
        if ((0x5FFA >> (func_80033604() & 0xF)) & 1) {
            ovl30_80167374(arg0, 6, func_80033604() & 1);
        }
        if ((0x17E4 >> (func_80033604() & 0xF)) & 1) {
            ovl30_80167374(arg0, 6, 9);
        }
    }
    if (flags & 0x400000) {
        for (i = 0xE; i < 0x11; i++) {
            u32 off = i * 0x178;
            *(u32 *)((*(u8 **)(arg0 + 0x234)) + off + 0x60) = 0xF0F3F;
        }
        for (i = 0x14; i < 0x17; i++) {
            u32 off = i * 0x178;
            *(u32 *)((*(u8 **)(arg0 + 0x234)) + off + 0x60) = 0xF0F3F;
        }
    }
    if (flags & 0x200000) {
        ovl30_80167374(arg0, 0xF, 1);
        ovl30_80167374(arg0, 0x15, 1);
        if ((0x17E4 >> (func_80033604() & 0xF)) & 1) {
            ovl30_80167374(arg0, 0xE, 0);
            ovl30_80167374(arg0, 0x10, 0);
            ovl30_80167374(arg0, 0x14, 0);
            ovl30_80167374(arg0, 0x16, 0);
        }
    }
}

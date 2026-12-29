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
    u32 w[16];
} Blk64;

typedef struct {
    u8 pad0[0x10];
    u32 f10;
    u32 f14;
    u32 f18;
    u32 f1C;
    u32 f20;
    u32 f24;
    u8 pad28[0x18];
    u32 f40;
    u32 f44;
    u32 f48;
    u32 f4C;
    u32 f50;
    u32 f54;
} S_134298;

extern Blk64 D_80133150;
extern Blk64 D_80133190;
extern S_134298 D_80134298;
extern u32 D_80134420;
extern Blk64 D_80134428;

void func_8009e9b0(u32 arg0, u32 arg1, u32 arg2, u32 arg3, s32 arg4) {
    switch (arg4) {
        case 0:
            D_80134298.f18 = 4;
            D_80134298.f1C = arg1 / D_80134298.f18;
            D_80134298.f10 = arg0;
            D_80134298.f14 = arg1;
            {
                u32 t = ((arg2 - arg0) << 21) | 0x3000;
                D_80134298.f20 = t | (arg0 * 2 - 1);
            }
            D_80134298.f24 = arg2 << 3;
            D_80134298.f40 = 0xB3755B69;
            D_80134298.f44 = 0x2C0DE2D1;
            D_80134298.f48 = 0x950B1000;
            D_80134298.f4C = 0x02000080;
            D_80134298.f50 = 0x40007C00;
            D_80134298.f54 = 0x00017F80;
            D_80134420 = (((arg3 - arg1) >> 1) * arg2 + ((arg2 - arg0) >> 1)) * 2;
            D_80134428 = D_80133150;
            break;
        case 1:
            D_80134298.f18 = 2;
            D_80134298.f1C = arg1 / D_80134298.f18;
            D_80134298.f10 = arg0;
            D_80134298.f14 = arg1;
            {
                u32 t = ((arg2 - arg0) << 22) | 0x1000;
                D_80134298.f20 = t | (arg0 * 4 - 1);
            }
            D_80134298.f24 = arg2 << 3;
            D_80134298.f40 = 0xB3755B69;
            D_80134298.f44 = 0x2C0DE2D1;
            D_80134298.f48 = 0x950B1000;
            D_80134298.f4C = 0x02000080;
            D_80134298.f50 = 0x40007C00;
            D_80134298.f54 = 0x00017F80;
            D_80134420 = (((arg3 - arg1) >> 1) * arg2 + ((arg2 - arg0) >> 1)) * 4;
            D_80134428 = D_80133190;
            break;
    }
}

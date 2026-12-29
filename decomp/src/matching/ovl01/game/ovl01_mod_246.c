/* Merged Pure-C TU: ovl01/game/ovl01_mod_246 (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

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
typedef struct {
    s32 f00;
    s32 f04;
    s32 f08;
    s32 f0c;
} S9ec1c;
typedef struct {
    u32 pad0[2];
    u32 f8;
    u32 fC;
    u32 f10;
    u32 f14;
    u32 f18;
    u32 f1C;
    u32 f20;
    u32 f24;
    u32 f28;
    u32 f2C;
} S_80134318;
typedef struct {
    s32 w[16];
} S_64;

extern Blk64 D_80133150;
extern Blk64 D_80133190;
extern S_64 D_801331d0;
extern S_64 D_80133210;

extern void func_8000f020(void);
extern void func_8006c044(void *, s32);
extern void func_8000efa0(void *, s32);

void func_8009e9b0(u32 arg0, u32 arg1, u32 arg2, u32 arg3, s32 arg4) {
    extern S_134298 D_80134298;
    extern u32 D_80134420;
    extern Blk64 D_80134428;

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

void func_8009ec1c(S9ec1c *arg0, s32 arg1) {
    extern s32 D_801344f4[1];

    extern S9ec1c D_80134298;
    extern s32 D_80134420;
    extern s32 D_80134428;

    D_80134298.f00 = arg0->f00 & 0x0FFFFFFF;
    D_801344f4[0] = 1;
    D_80134298.f04 = arg0->f04 & 0x0FFFFFFF;
    D_80134298.f08 = arg0->f08 & 0x0FFFFFFF;
    D_80134298.f0c = (arg1 + D_80134420) & 0x0FFFFFFF;
    func_8000f020();
    func_8006c044(&D_80134428, 0);
}

s32 func_8009ec98(u32 arg0, u32 arg1, u32 arg2, s32 arg3, s32 arg4) {
    extern S_80134318 D_80134318;
    extern S_64 D_80134468;

    u32 lines;
    u32 q;
    u32 rem;

    switch (arg4) {
    case 0: {
        u32 stride;
        u32 line_bytes;
        stride = arg0 * 2;
        lines = 0x800U / stride;
        q = arg1 / lines;
        D_80134318.fC = lines;
        D_80134318.f10 = q;
        rem = arg1 - q * lines;
        D_80134318.f14 = rem;
        D_80134318.f18 = ((arg2 - arg0) << 21) | (stride - 1);
        D_80134318.f20 = 0xF80007C0;
        D_80134318.f24 = 0x003E0001;
        D_80134318.f28 = 0x80000800;
        D_80134318.f2C = 0x00400002;
        line_bytes = lines * 2;
        D_80134318.f8 = arg0 * line_bytes;
        D_80134318.f1C = arg2 * line_bytes;
        D_80134468 = D_801331d0;
        return rem;
    }
    case 1: {
        u32 stride;
        u32 line_bytes;
        stride = arg0 * 4;
        lines = 0x800U / stride;
        q = arg1 / lines;
        D_80134318.fC = lines;
        D_80134318.f10 = q;
        rem = arg1 - q * lines;
        D_80134318.f14 = rem;
        D_80134318.f18 = ((arg2 - arg0) << 22) | (stride - 1);
        D_80134318.f20 = 0xF80007C0;
        D_80134318.f24 = 0x003E0001;
        D_80134318.f28 = 0x80000800;
        D_80134318.f2C = 0x00400002;
        line_bytes = lines * 4;
        D_80134318.f8 = arg0 * line_bytes;
        D_80134318.f1C = arg2 * line_bytes;
        D_80134468 = D_80133210;
        return rem;
    }
    default:
        return 1;
    }
}

void func_8009eee0(s32 arg0, s32 arg1) {
    extern s32 D_80134318[];
    extern s32 D_80134420;
    extern s32 D_80134468;
    extern volatile s32 D_801344f4;

    D_80134318[0] = (arg0 + D_80134420) & 0x0FFFFFFF;
    D_80134318[1] = (arg1 + D_80134420) & 0x0FFFFFFF;
    func_8000efa0(D_80134318, 0x80);
    D_801344f4 = 4;
    func_8006c044(&D_80134468, 0);
}

#include "types.h"
#include "re2_debug.h"

typedef struct ZStreamCtx {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
    u8 * unk_0c;
    s32 unk_10;
    s32 unk_14;
    u8 pad_18[0x20];
    s32 unk_38;
    s32 unk_3c;
    u32 unk_40;
    s32 unk_44;
    s32 unk_48;
    s32 unk_4c;
    u8 * unk_50;
} ZStreamCtx;

extern u8 D_80011860;
extern s32 D_80132110;
extern u32 D_80112a18;

extern s32 func_8000319c(ZStreamCtx *, u8 *, s32);
extern void func_8004cd88(s32);
extern s32 func_8000472c(ZStreamCtx *);
extern u32 func_800031c4(ZStreamCtx *, s32);
extern s32 func_800048b0(ZStreamCtx *);
extern void func_80002fe8(ZStreamCtx *);

s32 func_800045dc(ZStreamCtx *arg0, s32 arg1, u8 * arg2, s32 arg3) {
    
    arg0->unk_44 = arg1;
    arg0->unk_50 = arg2;
    arg0->unk_10 = 0x8000;
    arg0->unk_40 = 0;
    arg0->unk_04 = 0;
    arg0->unk_38 = 0;
    arg0->unk_3c = arg3;
    arg0->unk_48 = arg3;
    arg0->unk_0c = arg0->unk_50;
    func_8000319c(arg0, &D_80011860, 0x38);
    while (1) {
        s32 cond = (D_80132110 != 0 && D_80112a18 != 0);
        if (cond) {
            func_8004cd88(1);
            D_80112a18 = 0;
        }
        if (arg0->unk_38 != 0) {
            break;
        }
        if (func_8000472c(arg0) == 0) {
            break;
        }
        arg0->unk_40 = func_800031c4(arg0, 0);
        func_800048b0(arg0);
        if (arg0->unk_40 != 0) {
            break;
        }
    }
    while (arg0->unk_38 == 0) {
        arg0->unk_40 = func_800031c4(arg0, 4);
        if (func_800048b0(arg0) == 0) {
            break;
        }
        if (arg0->unk_40 != 0) {
            break;
        }
    }
    func_80002fe8(arg0);
    if (arg0->unk_38 == 0 && arg0->unk_40 < 2U) {
        arg0->unk_40 = 0;
    }
    if (arg0->unk_40 != 0) {
        RE2_BREAK0();
    }
    return arg0->unk_14;

}

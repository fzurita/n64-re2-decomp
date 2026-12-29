typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

extern void func_80032b5c(void *, s32);
extern s32 func_80032e74(void *, s32, s32, s32);
extern s32 func_80033144(void *, void *);
extern s32 func_800334c8();
extern s32 func_80059e00(s32, s32);
extern s32 func_80077d18();
extern s32 func_80089d54();
extern void ovl30_80163824(void *);
extern void ovl30_80167374(void *, s32, u8);
extern void ovl30_80167598(s32);
extern void ovl30_801675ec(void);
extern s32 ovl30_8016760c(void *, s32);
extern s32 D_800e1130;

void ovl30_80163dd0(u8 *arg0, s32 arg1, s32 arg2) {
    u8 *pl = (u8 *)&D_800e1130;

    switch (*(u8 *)(arg0 + 7)) {
    case 0:
        *(u8 *)(arg0 + 7) = 1;
        *(s32 *)(arg0 + 0x1E8) = 0x06000F00;
        func_800334c8(arg0, arg1, arg2, 0);
        func_80089d54(arg0, arg1, arg2, 0x100);
        func_80032b5c(arg0, 0);
        *(u8 *)(arg0 + 0x25C) |= 1;
        break;
    case 1:
        func_800334c8(arg0, arg1, arg2, 0);
        func_80089d54(arg0, arg1, arg2, 0x100);
        func_80032b5c(arg0, 0);
        if (*(*(u32 **)(arg0 + 0x214)) & 0x10000) {
            *(u8 *)(arg0 + 7) = 2;
            *(u16 *)(arg0 + 0x2B6) = 0;
            if (func_80032e74(arg0, *(s32 *)(pl + 0x28), *(s32 *)(pl + 0x30), 0x40) != 0) {
                *(u16 *)(arg0 + 0x2B6) = func_80032e74(arg0, *(s32 *)(pl + 0x28), *(s32 *)(pl + 0x30), 0x10);
            }
        }
        break;
    case 2:
        *(u8 *)(arg0 + 7) = 3;
        *(s32 *)(arg0 + 0x1E8) = 0x0B000F00;
        func_800334c8(arg0, arg1, arg2, 0);
        func_80089d54(arg0, arg1, arg2, 0x100);
        break;
    case 3:
        *(u16 *)(arg0 + 0x66) += *(u16 *)(arg0 + 0x2B6);
        func_800334c8(arg0, arg1, arg2, 0);
        func_80089d54(arg0, arg1, arg2, 0x100);
        func_80032b5c(arg0, 0);
        if ((*(*(u32 **)(arg0 + 0x214)) & 0x10000) && (ovl30_8016760c(arg0, 4) != 0)) {
            if (*(s16 *)(pl + 0x1F2) < 0x14) {
                if (!(func_80033144(arg0, pl) & 0xFF)) {
                    *(s16 *)(arg0 + 6) = 0x100;
                    func_80077d18(4, arg0);
                    return;
                }
            }
            if (func_80059e00(0xA, 0) != 2) {
                ovl30_80167598(func_80033144(arg0, &D_800e1130) & 0xFF);
            } else {
                ovl30_801675ec();
            }
            func_80077d18(0xD, arg0);
            ovl30_80167374(arg0, 6, 1);
        }
        if (*(*(u32 **)(arg0 + 0x214)) & 0x20000) {
            *(u8 *)(arg0 + 7) = 4;
        }
        break;
    case 4:
        *(u8 *)(arg0 + 7) = 5;
        *(s32 *)(arg0 + 0x1E8) = 0x0C000F00;
        func_800334c8(arg0, arg1, arg2, 0);
        func_80089d54(arg0, arg1, arg2, 0x100);
        break;
    case 5:
        func_800334c8(arg0, arg1, arg2, 0);
        if (func_80089d54(arg0, arg1, arg2, 0x100) != 0) {
            *(s8 *)(arg0 + 5) = 2;
            *(s16 *)(arg0 + 6) = 0;
            *(s8 *)(arg0 + 0x2B4) = 0;
            *(s8 *)(arg0 + 0x2B8) = 0x3C;
            func_80077d18(0xA, arg0);
            ovl30_80163824(arg0);
        }
        func_80032b5c(arg0, 0);
        break;
    }
}

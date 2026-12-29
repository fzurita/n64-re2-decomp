typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

extern s32 func_80032b5c();
extern s32 func_800334c8();
extern s32 func_80089d54();

void ovl31_801662ec(u8 *arg0, s32 arg1, s32 arg2) {
    switch (*(u8 *)(arg0 + 6)) {
    case 0:
        *(s32 *)(arg0 + 0x1E8) = 0x17000000;
        func_80089d54(arg0, arg1, arg2, 0x100);
        if (*(u16 *)(arg0 + 0x270) & 1) {
            *(u8 *)(arg0 + 6) = 1;
            *(*(u8 **)(arg0 + 0x208) + 0xE) = 7;
            *(u16 *)(arg0 + 0x1AA) &= 0xBFFF;
        }
        *(s16 *)(arg0 + 0x1E0) = 0;
        *(s16 *)(arg0 + 0x1E2) = 0;
        *(s16 *)(arg0 + 0x1E4) = 0;
        *(s16 *)(arg0 + 0x1F4) = 0;
        *(u8 *)(arg0 + 0x1A2) = 0;
        break;
    case 1:
        *(u8 *)(arg0 + 6) += func_80089d54(arg0, arg1, arg2, 0x100);
    case 2:
        *(s16 *)(arg0 + 0x1E2) = (s16)((*(u16 *)(arg0 + 0x1E2) + 0x1E) - *(u16 *)(arg0 + 0x1F4));
        *(s32 *)(arg0 + 0x2C) += *(s16 *)(arg0 + 0x1E2);
        *(s16 *)(arg0 + 0x1F4) -= 1;
        if (*(s16 *)(arg0 + 0x25E) < *(s32 *)(arg0 + 0x2C)) {
            *(s32 *)(arg0 + 0x2C) = *(s16 *)(arg0 + 0x25E);
            *(u8 *)(arg0 + 6) = 3;
            *(s32 *)(arg0 + 0x1E8) = 0x19050300;
            func_800334c8(arg0, arg1, arg2, 0);
        }
        break;
    case 3:
        func_800334c8(arg0, arg1, arg2, 0);
        *(u8 *)(arg0 + 6) += func_80089d54(arg0, arg1, arg2, 0x400);
        func_80032b5c(arg0, 0);
        break;
    case 4:
        *(s32 *)(arg0 + 0x1E8) = 0x09000700;
        *(u8 *)(arg0 + 6) = 5;
    case 5:
        func_800334c8(arg0, arg1, arg2, 0);
        *(u8 *)(arg0 + 6) += func_80089d54(arg0, arg1, arg2, 0x200);
        func_80032b5c(arg0, 0);
        break;
    case 6:
        *(s32 *)(arg0 + 4) = 0x01010000;
        *(u8 *)(arg0 + 0x2BA) = 0x1E;
        break;
    }
}

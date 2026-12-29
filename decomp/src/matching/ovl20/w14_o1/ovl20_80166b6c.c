typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

extern s32 func_80032b5c();
extern s32 func_800334c8();
extern u32 func_80033604(void);
extern s32 func_80037780();
extern s32 func_80089d54();
extern s32 ovl20_80164e20();
extern s32 ovl20_8016524c();
extern s8 ovl20_D_80167fca;
extern s8 ovl20_D_80167fcb;

void ovl20_80166b6c(u8 *arg0, s32 arg1, s32 arg2) {
    s32 pad[2];

    *(u8 *)(arg0 + 0x2BE) |= 0x82;
    switch (*(u8 *)(arg0 + 6)) {
    case 0: {
        u8 *p = *(u8 **)(arg0 + 0x234);
        *(u8 *)(arg0 + 6) = 1;
        *(s32 *)(arg0 + 0x1E8) = 0x06000700;
        *(u8 *)(arg0 + 0x25C) &= 0xFD;
        *(u16 *)(arg0 + 0x66) += *(u16 *)(p + 0x5A);
        *(u16 *)(p + 0x5A) = 0;
        if (*(u8 *)(arg0 + 5) == 0x11) {
            ovl20_80164e20(arg0);
        }
        *(u16 *)(arg0 + 0x2BA) |= 0x1000;
    }
    case 1:
        if (*(u8 *)(arg0 + 5) == 0xE) {
            if (!(*(u8 *)(arg0 + 0x1E9) & 3)) {
                ovl20_8016524c(arg0, 0);
            }
        }
        func_800334c8(arg0, arg1, arg2, 0);
        if (func_80089d54(arg0, arg1, arg2, 0x200) != 0) {
            u8 *p1, *p2, *p3, *p4;
            *(s32 *)(arg0 + 0x1E8) = 0x0A003F00;
            *(u8 *)(arg0 + 6) = 2;
            *(u8 *)(arg0 + 0x25C) &= 0xFD;
            p1 = *(u8 **)(arg0 + 0x234);
            func_80037780((((func_80033604() & 0xFF) * 4) + 0x17D0) | 0x040F0000, *(s16 *)(arg0 + 0x66), p1 + 0xD70, 0);
            p2 = *(u8 **)(arg0 + 0x234);
            func_80037780((((func_80033604() & 0xFF) * 4) + 0x1FA0) | 0x040F0000, *(s16 *)(arg0 + 0x66), p2 + 0x1350, 0);
            p3 = *(u8 **)(arg0 + 0x234);
            func_80037780((((func_80033604() & 0xFF) * 4) + 0x1000) | 0x040F0000, *(s16 *)(arg0 + 0x66), p3 + 0x4A0, 0);
            p4 = *(u8 **)(arg0 + 0x234);
            func_80037780((((func_80033604() & 0xFF) * 4) + 0x1000) | 0x040F0000, *(s16 *)(arg0 + 0x66), p4 + 0x1B0, 0);
            if (*(u8 *)(arg0 + 5) == 0xE) {
                ovl20_8016524c(arg0, 1);
            }
        }
        func_80032b5c(arg0, 0);
        break;
    case 2:
        func_800334c8(arg0, arg1, arg2, 0);
        if (func_80089d54(arg0, arg1, arg2, 0x40) != 0) {
            *(s32 *)(arg0 + 4) = 0x01010000;
            *(u8 *)(arg0 + 0x2BE) &= 0x7F;
        }
        func_80032b5c(arg0, 0);
        break;
    }
    if (!(*(u8 *)(arg0 + 0x1E9) & 3)) {
        ovl20_D_80167fca = 3 - ((func_80033604() & 0xFF) % 6U);
        ovl20_D_80167fcb = 0xF - ((func_80033604() & 0xFF) % 30U);
    }
}

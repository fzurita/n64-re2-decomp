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

extern s32 func_80032b5c();
extern s32 func_800334c8();
extern u32 func_80033604(void);
extern s32 func_80037780();
extern s32 func_8004226c();
extern s32 func_80052c6c();
extern s32 func_80089d54();
extern s8 ovl20_D_80167fca;
extern s8 ovl20_D_80167fcb;

void ovl20_80165e1c(u8 *arg0, s32 arg1, s32 arg2) {
    SVECTOR sp10;

    *(u8 *)(arg0 + 0x2BE) |= 0x52;
    switch (*(u8 *)(arg0 + 6)) {
    case 0: {
        u8 *p = *(u8 **)(arg0 + 0x234);
        *(s32 *)(arg0 + 0x1E8) = 0x02001F00;
        *(u8 *)(arg0 + 6) = 1;
        *(u16 *)(arg0 + 0x2BA) |= 1;
        *(s32 *)(p + 0xD38) |= 0x40;
        *(u8 *)(arg0 + 0x25C) &= 0xFD;
        *(u16 *)(arg0 + 0x2BA) |= 0x200;
    }
    case 1:
        if (*(u8 *)(arg0 + 0x1E9) == 0x23) {
            func_80052c6c(8, 0x96, 0);
        }
        func_800334c8(arg0, arg1, arg2, 0);
        if (func_80089d54(arg0, arg1, arg2, 0x80) != 0) {
            u8 *p = *(u8 **)(arg0 + 0x234);
            *(u8 *)(arg0 + 6) = 2;
            *(s32 *)(p + 0xEB0) |= 0x200;
            *(s32 *)(p + 0x1028) |= 0x200;
            *(s32 *)(p + 0x11A0) |= 0x200;
            *(s32 *)(arg0 + 0x1E8) = 0x09001F00;
            *(u16 *)(arg0 + 0x1F4) = 0xB4;
            *(u8 *)(arg0 + 0x207) = 0;
        }
        func_80032b5c(arg0, 0);
        {
            u8 *p = *(u8 **)(arg0 + 0x234);
            func_8004226c(p + 0x1B0, p + 0xD40, p + 0xD70);
        }
        break;
    case 2:
        if ((s8)(--*(s8 *)(arg0 + 0x207)) == -1) {
            *(u8 *)(arg0 + 0x207) = (func_80033604() & 1) + 1;
            *(s16 *)(arg0 + 0x1F6) = 0x20 - (func_80033604() & 0x3F);
            *(s16 *)(arg0 + 0x1E0) = 0x10 - (func_80033604() & 0x1F);
            *(s16 *)(arg0 + 0x1E4) = 0x10 - (func_80033604() & 0x1F);
        }
        *(u16 *)(arg0 + 0x66) += *(u16 *)(arg0 + 0x1F6);
        *(s32 *)(arg0 + 0x28) += *(s16 *)(arg0 + 0x1E0);
        *(s32 *)(arg0 + 0x30) += *(s16 *)(arg0 + 0x1E4);
        func_80089d54(arg0, arg1, arg2, 0x80);
        if ((s16)(--*(s16 *)(arg0 + 0x1F4)) == -1) {
            *(u8 *)(arg0 + 6) = 3;
            *(s16 *)(*(u8 **)(arg0 + 0x234) + 0xE54) = 0xFF;
        }
        if (!(*(u16 *)(arg0 + 0x1F4) & 3)) {
            u8 *p = *(u8 **)(arg0 + 0x234);
            u8 *q = p + 0xD38;
            s32 r;
            r = (func_80033604() & 0x7F) - 0x40;
            sp10.vx = *(u16 *)(q + 0x1E) - r;
            r = (func_80033604() & 0x7F) - 0x40;
            sp10.vy = *(u16 *)(q + 0x22) - r;
            r = (func_80033604() & 0x7F) - 0x40;
            sp10.vz = *(u16 *)(q + 0x26) - r;
            func_80037780(((func_80033604() & 0xFF) * 8) | 0x91000, (s16)(*(u16 *)(arg0 + 0x66) - 0x400), p + 0x1B0, &sp10);
        }
        break;
    case 3:
        *(s32 *)(arg0 + 0x1E8) = 0x0B001F00;
        *(u8 *)(arg0 + 6) = 4;
    case 4:
        if (func_80089d54(arg0, arg1, arg2, 0x80) != 0) {
            *(u8 *)(arg0 + 6) = 5;
            *(s32 *)(arg0 + 0x1E8) = 0x03001F00;
        }
        break;
    case 5:
        if (func_80089d54(arg0, arg1, arg2, 0x80) != 0) {
            *(s32 *)(arg0 + 4) = 0x01010000;
            *(s8 *)(arg0 + 0x2BC) = 6;
            *(u8 *)(arg0 + 0x2BE) &= 0x7F;
            *(u16 *)(arg0 + 0x2BA) &= 0xFDFF;
        }
        break;
    }
    if (!(*(u8 *)(arg0 + 0x1E9) & 0xF)) {
        ovl20_D_80167fca = 3 - ((func_80033604() & 0xFF) % 6U);
        ovl20_D_80167fcb = 0xF - ((func_80033604() & 0xFF) % 30U);
    }
}

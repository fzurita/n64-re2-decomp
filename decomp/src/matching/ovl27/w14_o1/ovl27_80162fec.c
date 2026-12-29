typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

extern s32 func_80033648();
extern s32 func_80089d54();
extern s32 ovl27_80163a30();

void ovl27_80162fec(u8 *arg0, s32 arg1, s32 arg2) {
    s32 tmp;

    switch (*(u8 *)(arg0 + 7)) {
    case 0:
        *(u8 *)(arg0 + 7) = 1;
        *(s32 *)(arg0 + 0x1E8) = 0x04000700;
        *(s8 *)(arg0 + 0x206) = 0;
        *(s8 *)(arg0 + 0x207) = 0;
        *(u8 *)(arg0 + 0x2C5) = 0;
        *(u16 *)(arg0 + 0x1F4) = *(u16 *)(arg0 + 0x2BC);
        *(s16 *)(arg0 + 0x1F6) = *(s16 *)(arg0 + 0x2C2);
        *(s16 *)(arg0 + 0x2C2) &= 0xFFF;
    case 1: {
        s16 diff;
        s32 abs_diff;
        u16 cur = *(u16 *)(arg0 + 0x2C2);
        diff = 0x800 - cur;
        abs_diff = (diff < 0) ? -diff : diff;
        if (abs_diff > 0x100) {
            s32 val = (s16)cur;
            s32 out;
            if (diff > 0) {
                out = val + 0x100;
            } else {
                out = val - 0x100;
            }
            *(s16 *)(arg0 + 0x2C2) = out;
            *(s8 *)(arg0 + 0x206) += 1;
        }
    }
        func_80089d54(arg0, arg1, arg2, 0x200);
        func_80033648(arg0);
        tmp = *(*(s32 **)(arg0 + 0x214));
        if ((tmp & 0x20000) && (*(u8 *)(arg0 + 0x2C5) == 0)) {
            *(u8 *)(arg0 + 0x2C5) = ovl27_80163a30(arg0, 5);
        }
        if (tmp & 0x10000) {
            *(u8 *)(arg0 + 7) = 2;
        }
        break;
    case 2:
        if ((*(s8 *)(arg0 + 0x207) == 0) && (func_80089d54(arg0, arg1, arg2, 0x200) != 0)) {
            *(s8 *)(arg0 + 0x207) = 1;
        }
        if (*(s8 *)(arg0 + 0x206) != 0) {
            *(s16 *)(arg0 + 0x2C2) += (*(s16 *)(arg0 + 0x1F6) > 0) ? -0x100 : 0x100;
            *(s8 *)(arg0 + 0x206) -= 1;
        } else {
            *(u8 *)(arg0 + 7) = 3;
            *(s32 *)(arg0 + 0x1E8) = 0x033C0700;
            *(s16 *)(arg0 + 0x2C2) = *(s16 *)(arg0 + 0x1F6);
        }
        break;
    case 3:
        func_80089d54(arg0, arg1, arg2, 0x200);
        if (*(u8 *)(arg0 + 0x1EA) == 0) {
            u8 val = (*(u8 *)(arg0 + 0x2C5) != 0) ? 0 : (*(u8 *)(arg0 + 0x2CB) - 1);
            *(u8 *)(arg0 + 0x2CB) = val;
            if (val != 0) {
                *(s16 *)(arg0 + 6) = 0;
                *(s8 *)(arg0 + 0x2BE) = 0x3C;
            } else {
                *(s16 *)(arg0 + 6) = 0x200;
            }
        }
        break;
    }
}

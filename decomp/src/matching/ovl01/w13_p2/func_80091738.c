typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    u8 pad_0[0x19A5C];
    s32 f_0x19A5C;
    u8 pad_19A60[0x1C2];
    u8 f_0x19C22;
    u8 pad_19C23[0x79DB];
    s16 f_0x215FE;
} SysC76B0;

extern s32 func_800837ac(void *, s32);
extern SysC76B0 D_800c76b0;
extern s32 D_800e8ce0;
extern u8 D_8012f528;

s32 func_80091738(u32 arg0, u32 arg1) {
    u32 stage = D_800c76b0.f_0x19C22;

    switch (arg0) {
    case 0:
        if (arg1 == 0x11 || arg1 == 0x17 || (arg1 == 0x12 && stage == 3)) {
            return 4;
        }
        if (arg1 < 4) {
            return 0;
        }
        if (arg1 < 8) {
            return 1;
        }
        if (arg1 < 0x16) {
            return 3;
        }
        if (arg1 == 0x16) {
            if (stage == 4) {
                return 3;
            }
            return 2;
        }
        return 0;
    case 1:
        if (arg1 == 0x1B) {
            return 3;
        }
        if (arg1 >= 0x11) {
            return 5;
        }
        return 2;
    case 2:
        if (arg1 < 2 || arg1 == 8) {
            return 5;
        }
        return 6;
    case 3:
        if (arg1 == 0 && stage >= 4) {
            return 7;
        }
        if (arg1 == 1 && stage >= 4) {
            return 7;
        }
        if (arg1 == 3 && stage >= 4) {
            return 7;
        }
        if (arg1 == 11 || arg1 == 2 || arg1 == 9) {
            return 7;
        }
        return 8;
    case 4:
        if (arg1 < 3 || arg1 == 8) {
            return 9;
        }
        if ((D_800c76b0.f_0x19A5C & 0x40000000) && arg1 == 3) {
            if (func_800837ac(&D_800e8ce0, 0x62) != 0) {
                return 0xA;
            }
            return 0xB;
        }
        if (arg1 == 5) {
            if (D_800c76b0.f_0x19A5C & 0x40000000) {
                if (func_800837ac(&D_800e8ce0, 0xBE) != 0) {
                    return 0xD;
                }
            } else {
                if (func_800837ac(&D_800e8ce0, 0xBE) != 0) {
                    return 0x10;
                }
            }
            if (func_800837ac(&D_800e8ce0, 0x63) != 0) {
                return 0xC;
            }
        }
        if (arg1 < 6) {
            return 0xA;
        }
        if (arg1 == 9) {
            return 0xC;
        }
        return 0xB;
    case 5:
        if (arg1 == 1) {
            if (D_800c76b0.f_0x215FE == 0x602) {
                return 0xD;
            }
            return 0x10;
        }
        if (arg1 == 3 && stage < 3) {
            return 0xE;
        }
        if (arg1 == 0xE && D_8012f528 == 1) {
            return 0x11;
        }
        if (arg1 < 5) {
            return 0xD;
        }
        if (arg1 == 5) {
            return 0xF;
        }
        if (arg1 < 0x12) {
            return 0x10;
        }
        return 0x11;
    case 6:
        if (func_800837ac(&D_800e8ce0, 0x89) != 0) {
            return 0x13;
        }
        return 0x12;
    default:
        return 0;
    }
}

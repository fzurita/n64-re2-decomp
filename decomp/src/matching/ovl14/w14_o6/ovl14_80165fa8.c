typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

extern s32 func_80032d14();
extern u32 func_80033604(void);
extern s32 func_80036ea0();
extern void (*ovl14_D_80168cb4[])(void *, s32, s32);

void ovl14_80165fa8(u8 *arg0, s32 arg1, s32 arg2) {
    s32 a_zone;
    u32 d_zone;

    if (*(s16 *)(*(u8 **)(arg0 + 0x2C4) + 0x1F2) < 0 || *(u8 *)(arg0 + 4) == 7) {
        *(s32 *)(arg0 + 4) = 0x010E0000;
    } else if ((*(u16 *)(arg0 + 0x1AA) & 0x10) && *(s16 *)(arg0 + 0x1F2) < 0x32 && !(func_80033604() & 3)) {
        *(s32 *)(arg0 + 4) = 0x01010000;
    } else {
        u8 *tgt = *(u8 **)(arg0 + 0x2C4);
        s16 ang = (func_80032d14(*(s16 *)(arg0 + 0x2A), *(s16 *)(arg0 + 0x32), *(s16 *)(tgt + 0x2A), *(s16 *)(tgt + 0x32)) - *(u16 *)(arg0 + 0x66)) & 0xFFF;

        if (ang >= 0x801) {
            ang = 0x1000 - ang;
        }
        a_zone = func_80036ea0(ang, 0x100, 0x200, 0x600);
        d_zone = func_80036ea0(*(s32 *)(arg0 + 0x28C), 0x9C4, 0x1194, 0x1964);
        switch (d_zone) {
        case 0:
            switch ((s16)a_zone) {
            case 0:
                if (*(u8 *)(arg0 + 0x2CA) != 0) {
                    *(s32 *)(arg0 + 4) = 0x01060000;
                } else if (func_80033604() & 3) {
                    *(s32 *)(arg0 + 4) = 0x01060000;
                } else {
                    *(s32 *)(arg0 + 4) = 0x01090000;
                }
                break;
            case 1:
                if (*(u8 *)(arg0 + 0x2CA) != 0) {
                    *(s32 *)(arg0 + 4) = 0x01060000;
                } else if (func_80033604() & 3) {
                    *(s32 *)(arg0 + 4) = 0x01060000;
                } else {
                    *(s32 *)(arg0 + 4) = 0x01090000;
                }
                break;
            case 2:
            case 3:
                if (*(u8 *)(arg0 + 0x2CA) != 0) {
                    *(s32 *)(arg0 + 4) = 0x01060000;
                } else if (func_80033604() & 3) {
                    *(s32 *)(arg0 + 4) = 0x01020000;
                } else {
                    *(s32 *)(arg0 + 4) = 0x01090000;
                }
                break;
            }
            break;
        case 1:
            switch ((s16)a_zone) {
            case 0:
                if (*(u8 *)(arg0 + 0x2CA) != 0) {
                    *(s32 *)(arg0 + 4) = 0x01130000;
                } else {
                    if (*(s16 *)(*(u8 **)(arg0 + 0x2C4) + 0x1F2) >= 0x64) {
                        if ((func_80033604() & 7) < 3U) {
                            *(s32 *)(arg0 + 4) = 0x010A0000;
                        } else if (func_80033604() & 2) {
                            *(s32 *)(arg0 + 4) = 0x01130000;
                        } else {
                            *(s32 *)(arg0 + 4) = 0x01080000;
                        }
                    }
                    if (*(s16 *)(*(u8 **)(arg0 + 0x2C4) + 0x1F2) < 0x64) {
                        if ((func_80033604() & 7) < 2U) {
                            *(s32 *)(arg0 + 4) = 0x010A0000;
                        } else {
                            *(s32 *)(arg0 + 4) = 0x01080000;
                        }
                    }
                }
                break;
            case 1:
                if (*(u8 *)(arg0 + 0x2CA) == 0) {
                    *(s32 *)(arg0 + 4) = 0x01080000;
                } else if (func_80033604() & 1) {
                    *(s32 *)(arg0 + 4) = 0x01060000;
                } else {
                    *(s32 *)(arg0 + 4) = 0x01130000;
                }
                break;
            case 2:
            case 3:
                *(s32 *)(arg0 + 4) = 0x01020000;
                break;
            }
            break;
        case 2:
            switch ((s16)a_zone) {
            case 0:
                if (*(u16 *)(arg0 + 0x2C8) & 1) {
                    *(s32 *)(arg0 + 4) = 0x01130000;
                } else {
                    if (*(s16 *)(*(u8 **)(arg0 + 0x2C4) + 0x1F2) >= 0x64) {
                        if ((func_80033604() & 7) < 5U) {
                            *(s32 *)(arg0 + 4) = 0x010A0000;
                        } else {
                            *(s32 *)(arg0 + 4) = 0x01130000;
                        }
                    }
                    if (*(s16 *)(*(u8 **)(arg0 + 0x2C4) + 0x1F2) < 0x64) {
                        if ((func_80033604() & 7) < 2U) {
                            *(s32 *)(arg0 + 4) = 0x010A0000;
                        } else {
                            *(s32 *)(arg0 + 4) = 0x01130000;
                        }
                    }
                }
                break;
            case 1:
                if (func_80033604() & 3) {
                    *(s32 *)(arg0 + 4) = 0x01130000;
                } else {
                    *(s32 *)(arg0 + 4) = 0x01020000;
                }
                break;
            case 2:
            case 3:
                *(s32 *)(arg0 + 4) = 0x01140000;
                break;
            }
            break;
        case 3:
            if (*(u32 *)(arg0 + 0x28C) < 0x2710U || *(u8 *)(arg0 + 0x2B5) != 2) {
                *(u8 *)(arg0 + 0x2B5) = 2;
                switch ((s16)a_zone) {
                case 0:
                case 1:
                case 2:
                    if (*(s16 *)(*(u8 **)(arg0 + 0x2C4) + 0x1F2) >= 0x64) {
                        if ((func_80033604() & 7) < 5U) {
                            *(s32 *)(arg0 + 4) = 0x010A0000;
                        } else {
                            *(s32 *)(arg0 + 4) = 0x01140000;
                        }
                    }
                    if (*(s16 *)(*(u8 **)(arg0 + 0x2C4) + 0x1F2) < 0x64) {
                        if ((func_80033604() & 7) < 2U) {
                            *(s32 *)(arg0 + 4) = 0x010A0000;
                        } else {
                            *(s32 *)(arg0 + 4) = 0x01140000;
                        }
                    }
                    break;
                case 3:
                    *(s32 *)(arg0 + 4) = 0x010C0000;
                    break;
                }
            } else {
                *(s32 *)(arg0 + 4) = 0x010C0000;
            }
            break;
        }
    }
    if (*(u8 *)(arg0 + 5) != 0xF) {
        ovl14_D_80168cb4[*(u8 *)(arg0 + 5)](arg0, arg1, arg2);
    }
    *(u16 *)(arg0 + 0x2C8) &= 0xFFFE;
}

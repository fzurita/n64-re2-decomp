typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;

typedef struct {
    u8 pad00[0xD00C];
    u8 fD00C;
    u8 fD00D;
    u8 fD00E;
    u8 fD00F;
    u8 fD010;
    s8 fD011;
    u8 fD012;
    u8 fD013;
    u8 *fD014;
    u8 *fD018;
    u8 *fD01C;
    u8 padD020[6];
    u16 fD026;
    u16 fD028;
    u8 fD02A;
    u8 padD02B;
    u32 fD02C;
    u32 fD030;
} MsgWork;

typedef struct {
    u8 pad00[0x18264];
    u32 f18264;
    u32 f18268;
    u8 pad1826C[0x17D0];
    u32 f19A3C;
    u8 pad19A40[0x1C];
    u32 f19A5C;
    u32 f19A60;
} GlobalC76B0;

typedef struct {
    u8 f00[6];
} ChoiceInfo;

extern GlobalC76B0 D_800c76b0;
extern u8 D_800e9182;
extern ChoiceInfo D_800f9f70[];
extern ChoiceInfo D_800f9f9c[];

u8 *func_8004bad8(u32);
void func_8004a7c8(s32, s32, s32, s32, char *, s32);
void func_8004b728(MsgWork *, ChoiceInfo *, u32, s32);
void func_8004bbf4(MsgWork *);

void func_8004b0a8(MsgWork *arg0) {
    u8 *s0 = arg0->fD018;
    s32 s3 = (D_800e9182 == 0);
    s32 s2;

    switch (arg0->fD00D) {
    case 0:
        arg0->fD00D = 1;
        arg0->fD010 = arg0->fD011 = 1 << s3;
        arg0->fD012 = 0;
        arg0->fD013 = 0;
        s0 = arg0->fD014;
        D_800c76b0.f19A5C &= ~0x40;
        D_800c76b0.f19A60 |= arg0->fD030;

    case 1:
        s2 = 1;
        arg0->fD011--;
        if (arg0->fD00E != 0 && (D_800c76b0.f18264 & 0x3000)) {
            arg0->fD011 -= 3;
            if (arg0->fD011 > 0) {
                break;
            }
            switch (arg0->fD010) {
            case 0:
            case 1:
                s2 = 4;
                break;
            case 2:
                s2 = 2;
                break;
            case 3:
                s2 = 2;
                break;
            default:
                s2 = 1;
                break;
            }
        }
        if (arg0->fD011 > 0) {
            break;
        }
    next_char:
        while ((u8)(*s0 - 1) >= 0xED) {
                switch (*s0) {
                case 0xFE:
                    s0++;
                    if (*s0 != 0) {
                        arg0->fD00D = 6;
                        arg0->fD011 = (*s0) << s3;
                        goto done;
                    }
                    arg0->fD00D = 5;
                    goto done;

                case 0xFD:
                    s0++;
                    if (*s0 != 0) {
                        arg0->fD00D = 3;
                        arg0->fD011 = (*s0) << s3;
                    } else {
                        arg0->fD00D = 2;
                    }
                    s0++;
                    goto done;

                case 0xFB:
                    arg0->fD00D = 4;
                    arg0->fD02A = 8 << s3;
                    goto done;

                case 0xFA:
                    {
                        u8 v;
                        s0++;
                        v = *s0;
                        if (v == 0) {
                            s0++;
                            while (*s0 != 0xFA) {
                                switch (*s0) {
                                case 0xEE:
                                case 0xEF:
                                case 0xF0:
                                case 0xF8:
                                case 0xF9:
                                    s0++;
                                    break;
                                }
                                s0++;
                            }
                            s0++;
                            v = *s0;
                        }
                        if (v >= 2) {
                            arg0->fD010 = (*s0 >> 1) << s3;
                        } else {
                            arg0->fD010 = 1 << s3;
                        }
                        s0++;
                    }
                    break;

                case 0xF9:
                    s0++;
                    arg0->fD013 = *s0++;
                    break;

                case 0xF8:
                    arg0->fD01C = s0;
                    s0++;
                    s0 = func_8004bad8((*s0 != 0) ? *s0 : arg0->fD00F);
                    break;

                case 0xF7:
                    s0 = arg0->fD01C + 2;
                    break;

                case 0xF5:
                case 0xFC:
                case 0x00:
                    s0++;
                    break;

                case 0xEE:
                case 0xEF:
                case 0xF0:
                    s0++;
                    goto after_ctrl;
                }
            }
        after_ctrl:
            if (*s0 != 0) {
                arg0->fD00C |= 0x40;
            }
            s0++;
            if (arg0->fD00C & 0x40) {
                s2--;
            }
        if (s2 != 0) {
            goto next_char;
        }
        arg0->fD011 = arg0->fD010;
        break;

    case 2:
        if (D_800c76b0.f18268 & 0x1000) {
            D_800c76b0.f18264 = 0xFFFF;
            arg0->fD00D = 1;
            arg0->fD014 = s0;
            arg0->fD011 = 1 << s3;
            arg0->fD012 = arg0->fD013;
        } else {
            arg0->fD011--;
            if (arg0->fD011 & (0x18 << s3)) {
                if (arg0->fD028 & 0x400) {
                    func_8004a7c8(0x6B, arg0->fD026 + 0x2A, 0, 3, "/", 0);
                } else {
                    func_8004a7c8(0x99, arg0->fD026 + 0x1C, 0, 3, "/", 0);
                }
            }
        }
        break;

    case 3:
        if (--arg0->fD011 == 0) {
            arg0->fD00D = 1;
            arg0->fD014 = s0;
            arg0->fD011 = arg0->fD010 << s3;
            arg0->fD012 = arg0->fD013;
        }
        break;

    case 4:
        {
            u32 b = s0[1];
            if (D_800c76b0.f19A3C & 0x40) {
                func_8004b728(arg0, &D_800f9f9c[b & 0xF], b, 1);
            } else {
                func_8004b728(arg0, &D_800f9f70[b & 0xF], b, 0);
            }
        }
        break;

    case 5:
        if (D_800c76b0.f18268 & 0x3000) {
            D_800c76b0.f18264 = 0xFFFF;
            arg0->fD00C &= 0x7F;
            D_800c76b0.f19A60 = arg0->fD02C;
            return;
        }
        break;

    case 6:
        if (--arg0->fD011 == 0) {
            arg0->fD00C &= 0x7F;
            if (D_800c76b0.f19A60 != 0) {
                D_800c76b0.f19A60 = arg0->fD02C;
            }
            return;
        }
        break;
    }

done:
    arg0->fD018 = s0;
    func_8004bbf4(arg0);
}

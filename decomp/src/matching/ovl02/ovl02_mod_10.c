/* Merged Pure-C TU: ovl02/ovl02_mod_10 (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

typedef struct {
    u8 pad0[0x41C];
    s32 MPEG2_Flag;
    s32 scalable_mode;
} LayerBase;
typedef struct {
    u8 pad0[4];
    u16 f4;
    u16 f6;
    u16 f8;
    u8 padA[0x108];
} S_80134510;
typedef struct {
    u16 f0;
    u16 f2;
    u8 pad4[0x10E];
} S_80134510_u1;

extern s32 ovl02_D_80185600[];
extern u8 *ovl02_D_8018571c[3];
extern u8 *ovl02_D_80185728[3];
extern u8 *ovl02_D_80185740;
extern s32 ovl02_D_80185744;
extern s32 ovl02_D_80185748;
extern s32 ovl02_D_8018574c;
extern s32 ovl02_D_80185750;
extern s32 ovl02_D_80185754;
extern s32 ovl02_D_80185758;
extern s32 ovl02_D_8018575c;
extern s32 ovl02_D_80185760;
extern s32 ovl02_D_80185764;
extern s32 ovl02_D_80185768;
extern s32 ovl02_D_80185788;
extern s32 ovl02_D_801857a0;
extern s32 ovl02_D_801857a8;
extern s32 ovl02_D_801857b8;
extern s32 ovl02_D_801857c4;
extern s32 ovl02_D_801857c8;
extern s32 ovl02_D_801857d4;
extern s32 ovl02_D_801857d8;
extern u8 *ovl02_D_801857f0[3];
extern u8 *ovl02_D_801857fc[3];
extern s16 *ovl02_D_80185808;
extern s32 ovl02_D_80185818;
extern LayerBase ovl02_D_80185824;
extern s32 ovl02_D_80186c98;
extern volatile s32 D_801344b0;
extern volatile s32 D_801344c4;
extern s32 D_801344c8;
extern volatile s32 D_801344d0;
extern volatile s32 D_801344d8;
extern s32 D_801344dc;
extern volatile s32 D_801344fc;
extern s32 ovl02_D_80184b30[];
extern volatile u8 ovl02_D_80184b38;
extern s32 ovl02_D_80184b3c;
extern volatile s32 ovl02_D_8018547c;
extern s32 ovl02_D_80185490[];
extern s32 ovl02_D_80185828;
extern u8 *ovl02_D_80185734[3];
extern s32 ovl02_D_8018576c;
extern s32 ovl02_D_801857bc;

extern void *ovl02_80180070(s32);
extern void ovl02_80180014(void);
extern s32 ovl02_8017d0f0(void);
extern s32 ovl02_8017ddb0();
extern s32 func_8000c9e0(void *, void *, s32);
extern void func_8000ec60(s32);
extern s32 func_8009ec1c(void *, s32);
extern void ovl02_8017b598(s32);
extern void ovl02_8017b5e8(void *);
extern void ovl02_8017b7a8(void);
extern void ovl02_801806f4(void);
extern void ovl02_80180b10(void);
extern s32 ovl02_80180c10(void);
extern void ovl02_8018046c(s32 (*)[2], s32 *, s32, s32);
void ovl02_801822e4(s32 *arg0, s32 arg1, s32 *arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, s32 arg11, s32 arg12);
void ovl02_801824c0(u8 *src, u8 *dst, s32 lx, s32 lx2, s32 w, s32 h, s32 x, s32 y, s32 dx, s32 dy, s32 average_flag);
void ovl02_801826c0(u8 *src, u8 *dst, s32 lx, s32 h);
void ovl02_8018277c(u8 *arg0, u8 *arg1, s32 arg2, s32 arg3);
void ovl02_801827f8(u8 *s, u8 *d, s32 lx, s32 h);
void ovl02_801829b4(u8 *s, u8 *d, s32 lx, s32 h);
void ovl02_80182ab0(u8 *s, u8 *d, s32 lx, s32 h);
void ovl02_80182c28(u8 *s, u8 *d, s32 lx, s32 h);
void ovl02_80182d00(u8 *s, u8 *d, s32 lx, s32 h);
void ovl02_80182f78(u8 *s, u8 *d, s32 lx, s32 h);
void ovl02_801830d0(u8 *s, u8 *d, s32 lx2, s32 lx, s32 h);
void ovl02_80183298(u8 *s, u8 *d, s32 lx2, s32 lx, s32 h);
void ovl02_801833a0(u8 *s, u8 *d, s32 lx2, s32 lx, s32 h);
void ovl02_80183668(u8 *s, u8 *d, s32 lx2, s32 lx, s32 h);
void ovl02_801837f0(u8 *s, u8 *d, s32 lx2, s32 lx, s32 h);
void ovl02_80183a40(u8 *s, u8 *d, s32 lx2, s32 lx, s32 h);
void ovl02_80183b90(u8 *s, u8 *d, s32 lx2, s32 lx, s32 h);
void ovl02_80183ea4(u8 *s, u8 *d, s32 lx2, s32 lx, s32 h);

void ovl02_80181020(void) {
    extern u8 *ovl02_D_80185710[3];

    s32 i;
    s32 cc;
    s32 size;

    do {
        ovl02_D_80185740 = (u8 *)ovl02_80180070(1024) + 384;
    } while (0);
    for (i = -384; i < 640; i++) {
        ovl02_D_80185740[i] = (i < 0) ? 0 : ((i > 255) ? 255 : i);
    }

    if (!ovl02_D_80185824.MPEG2_Flag) {
        ovl02_D_80185788 = 1;
        ovl02_D_801857b8 = 1;
        ovl02_D_801857a0 = 3;
        ovl02_D_801857a8 = 1;
        ovl02_D_8018575c = 1;
        ovl02_D_80185818 = 5;
    }

    ovl02_D_8018574c = (ovl02_D_80185744 + 15) / 16;
    ovl02_D_80185750 = (ovl02_D_80185824.MPEG2_Flag && !ovl02_D_80185788)
        ? 2 * ((ovl02_D_80185748 + 31) / 32)
        : (ovl02_D_80185748 + 15) / 16;

    ovl02_D_80185754 = 16 * ovl02_D_8018574c;
    ovl02_D_80185758 = 16 * ovl02_D_80185750;

    ovl02_D_80185760 = (ovl02_D_8018575c == 3) ? ovl02_D_80185754 : ovl02_D_80185754 >> 1;
    ovl02_D_80185764 = (ovl02_D_8018575c != 1) ? ovl02_D_80185758 : ovl02_D_80185758 >> 1;

    ovl02_D_80185768 = ovl02_D_80185600[ovl02_D_8018575c - 1];

    for (cc = 0; cc < 3; cc++) {
        if (cc == 0) {
            size = ovl02_D_80185754 * ovl02_D_80185758;
        } else {
            size = ovl02_D_80185760 * ovl02_D_80185764;
        }

        ovl02_D_80185710[cc] = (u8 *)ovl02_80180070(size);
        ovl02_D_8018571c[cc] = (u8 *)ovl02_80180070(size);
        ovl02_D_80185728[cc] = (u8 *)ovl02_80180070(size);

        if (ovl02_D_80185824.scalable_mode == 2) {
            ovl02_D_801857f0[cc] = (u8 *)ovl02_80180070(
                (ovl02_D_801857c4 * ovl02_D_801857c8) / (cc ? 4 : 1));
            ovl02_D_801857fc[cc] = (u8 *)ovl02_80180070(
                (ovl02_D_801857c4 * ovl02_D_801857c8) / (cc ? 4 : 1));
        }
    }

    if (ovl02_D_80185824.scalable_mode == 2) {
        ovl02_D_80185808 = (s16 *)ovl02_80180070(
            ovl02_D_801857c4 * ((ovl02_D_801857c8 * ovl02_D_801857d8) / ovl02_D_801857d4) * 2);
    }

    ovl02_80180014();
}

void ovl02_801813c8(void) {

}

void ovl02_801813d0(void) {

}

s32 ovl02_801813d8(void) {
    ovl02_8017ddb0(*(s32 *)((s32)&ovl02_D_80186c98));
    *(s32 *)((s32)&ovl02_D_80186c98) += 1;
    return ovl02_8017d0f0();
}

void ovl02_80181414(u32 *arg0) {
    extern S_80134510 D_80134510[];

    u32 x, y;
    s32 w = (D_80134510[D_801344b0].f8 - D_80134510[D_801344b0].f4) >> 1;

    y = 0;
    while (1) {
        if (y >= D_80134510[D_801344b0].f6) {
            break;
        }
        for (x = 0; x < (u32)w; x++) {
            arg0[x] = 0;
            arg0[x + w + D_80134510[D_801344b0].f4] = 0;
        }
        y++;
        arg0 += D_80134510[D_801344b0].f8;
    }
}

void ovl02_8018152c(s32 arg0, s32 arg1, u8 arg2) {
    extern S_80134510_u1 D_80134510[];

    extern s32 ovl02_D_80185710;

    ovl02_8017b7a8();
    if (ovl02_8017d0f0() != 0) {
        ovl02_80181020();
        ovl02_D_80186c98 = 0;
        ovl02_801813d8();
        if (arg0 == 1) {
            ovl02_801813d8();
            D_801344d0 = 1;
            D_801344fc = ovl02_D_80184b38 ^ 1;
            func_8009ec1c(&ovl02_D_80184b3c, ovl02_D_80184b30[ovl02_D_80184b38 ^ 1]);
            func_8000c9e0(&D_801344dc, NULL, 1);
            if (ovl02_D_80185490[D_801344fc] == 0) {
                ovl02_80181414(ovl02_D_80184b30[D_801344fc]);
                ovl02_D_80185490[D_801344fc] = 1;
            }
            ovl02_80180b10();
            func_8000ec60(ovl02_D_80184b30[ovl02_D_80184b38 ^ 1]);
        }
        while (ovl02_801813d8() != 0) {
            ovl02_801806f4();
            D_801344d0 = 1;
            if (D_801344c4 == 0) {
                D_801344c8 = 4;
            }
            {
                s32 stop = (!(D_80134510[D_801344b0].f2 & 0x8000) && ovl02_80180c10());
                if (stop) {
                    ovl02_D_8018547c = 1;
                    while (D_801344c4 != 3) {
                    }
                    goto exit_movie;
                }
            }
            func_8000c9e0(&D_801344dc, NULL, 1);
            if (ovl02_D_80185490[D_801344fc] == 0) {
                ovl02_80181414(ovl02_D_80184b30[D_801344fc]);
                ovl02_D_80185490[D_801344fc] = 1;
            }
            if (arg2 != 0xFF) {
                arg2 -= 2;
                if (arg2 == 0) {
                    goto after_loop;
                }
            }
        }
        D_801344d0 = 1;
        ovl02_8017b5e8(&ovl02_D_80185710);
        func_8000c9e0(&D_801344dc, NULL, 1);
        if (arg0 == 4 && arg1 == 0) {
            while (D_801344c4 != 3) {
            }
        }
after_loop:
        if (arg1 != 0) {
            D_801344d8 = arg1 * 2;
            while (D_801344c4 != 3) {
            }
            while (D_801344c4 == 3) {
                ovl02_801806f4();
            }
        }
    }
exit_movie:
    ovl02_8017b598(ovl02_D_80185828);
}

void ovl02_801818a0(s32 bx, s32 by, s32 macroblock_type, s32 motion_type,
                    s32 PMV[2][2][2], s32 motion_vertical_field_select[2][2],
                    s32 dmvector[2], s32 stwtype) {
    extern u8 *ovl02_D_80185710[3];

    s32 currentfield;
    u8 **predframe;
    s32 DMV[2][2];
    s32 stwtop, stwbot;

    stwtop = stwtype % 3;
    stwbot = stwtype / 3;

    if ((macroblock_type & 8) || (ovl02_D_8018576c == 2)) {
        if (ovl02_D_801857a0 == 3) {
            if ((motion_type == 2) || !(macroblock_type & 8)) {
                if (stwtop < 2) {
                    ovl02_801822e4(ovl02_D_8018571c, 0, ovl02_D_80185734, 0,
                                   ovl02_D_80185754, ovl02_D_80185754 << 1, 16, 8,
                                   bx, by, PMV[0][0][0], PMV[0][0][1], stwtop);
                }
                if (stwbot < 2) {
                    ovl02_801822e4(ovl02_D_8018571c, 1, ovl02_D_80185734, 1,
                                   ovl02_D_80185754, ovl02_D_80185754 << 1, 16, 8,
                                   bx, by, PMV[0][0][0], PMV[0][0][1], stwbot);
                }
            } else if (motion_type == 1) {
                if (stwtop < 2) {
                    ovl02_801822e4(ovl02_D_8018571c, motion_vertical_field_select[0][0],
                                   ovl02_D_80185734, 0, ovl02_D_80185754 << 1, ovl02_D_80185754 << 1,
                                   16, 8, bx, by >> 1, PMV[0][0][0], PMV[0][0][1] >> 1, stwtop);
                }
                if (stwbot < 2) {
                    ovl02_801822e4(ovl02_D_8018571c, motion_vertical_field_select[1][0],
                                   ovl02_D_80185734, 1, ovl02_D_80185754 << 1, ovl02_D_80185754 << 1,
                                   16, 8, bx, by >> 1, PMV[1][0][0], PMV[1][0][1] >> 1, stwbot);
                }
            } else if (motion_type == 3) {
                ovl02_8018046c(DMV, dmvector, PMV[0][0][0], PMV[0][0][1] >> 1);

                if (stwtop < 2) {
                    ovl02_801822e4(ovl02_D_8018571c, 0, ovl02_D_80185734, 0,
                                   ovl02_D_80185754 << 1, ovl02_D_80185754 << 1, 16, 8,
                                   bx, by >> 1, PMV[0][0][0], PMV[0][0][1] >> 1, 0);
                    ovl02_801822e4(ovl02_D_8018571c, 1, ovl02_D_80185734, 0,
                                   ovl02_D_80185754 << 1, ovl02_D_80185754 << 1, 16, 8,
                                   bx, by >> 1, DMV[0][0], DMV[0][1], 1);
                }
                if (stwbot < 2) {
                    ovl02_801822e4(ovl02_D_8018571c, 1, ovl02_D_80185734, 1,
                                   ovl02_D_80185754 << 1, ovl02_D_80185754 << 1, 16, 8,
                                   bx, by >> 1, PMV[0][0][0], PMV[0][0][1] >> 1, 0);
                    ovl02_801822e4(ovl02_D_8018571c, 0, ovl02_D_80185734, 1,
                                   ovl02_D_80185754 << 1, ovl02_D_80185754 << 1, 16, 8,
                                   bx, by >> 1, DMV[1][0], DMV[1][1], 1);
                }
            }
        } else {
            currentfield = (ovl02_D_801857a0 == 2);

            if ((ovl02_D_8018576c == 2) && ovl02_D_801857bc && (currentfield != motion_vertical_field_select[0][0])) {
                predframe = ovl02_D_80185710;
            } else {
                predframe = ovl02_D_8018571c;
            }

            if ((motion_type == 1) || !(macroblock_type & 8)) {
                if (stwtop < 2) {
                    ovl02_801822e4(predframe, motion_vertical_field_select[0][0],
                                   ovl02_D_80185734, 0, ovl02_D_80185754 << 1, ovl02_D_80185754 << 1,
                                   16, 16, bx, by, PMV[0][0][0], PMV[0][0][1], stwtop);
                }
            } else if (motion_type == 2) {
                if (stwtop < 2) {
                    ovl02_801822e4(predframe, motion_vertical_field_select[0][0],
                                   ovl02_D_80185734, 0, ovl02_D_80185754 << 1, ovl02_D_80185754 << 1,
                                   16, 8, bx, by, PMV[0][0][0], PMV[0][0][1], stwtop);

                    if ((ovl02_D_8018576c == 2) && ovl02_D_801857bc && (currentfield != motion_vertical_field_select[1][0])) {
                        predframe = ovl02_D_80185710;
                    } else {
                        predframe = ovl02_D_8018571c;
                    }

                    ovl02_801822e4(predframe, motion_vertical_field_select[1][0],
                                   ovl02_D_80185734, 0, ovl02_D_80185754 << 1, ovl02_D_80185754 << 1,
                                   16, 8, bx, by + 8, PMV[1][0][0], PMV[1][0][1], stwtop);
                }
            } else if (motion_type == 3) {
                if (ovl02_D_801857bc) {
                    predframe = ovl02_D_80185710;
                } else {
                    predframe = ovl02_D_8018571c;
                }

                ovl02_8018046c(DMV, dmvector, PMV[0][0][0], PMV[0][0][1]);

                ovl02_801822e4(ovl02_D_8018571c, currentfield, ovl02_D_80185734, 0,
                               ovl02_D_80185754 << 1, ovl02_D_80185754 << 1, 16, 16,
                               bx, by, PMV[0][0][0], PMV[0][0][1], 0);

                ovl02_801822e4(predframe, !currentfield, ovl02_D_80185734, 0,
                               ovl02_D_80185754 << 1, ovl02_D_80185754 << 1, 16, 16,
                               bx, by, DMV[0][0], DMV[0][1], 1);
            }
        }
        stwtop = stwbot = 1;
    }

    if (macroblock_type & 4) {
        if (ovl02_D_801857a0 == 3) {
            if (motion_type == 2) {
                if (stwtop < 2) {
                    ovl02_801822e4(ovl02_D_80185710, 0, ovl02_D_80185734, 0,
                                   ovl02_D_80185754, ovl02_D_80185754 << 1, 16, 8,
                                   bx, by, PMV[0][1][0], PMV[0][1][1], stwtop);
                }
                if (stwbot < 2) {
                    ovl02_801822e4(ovl02_D_80185710, 1, ovl02_D_80185734, 1,
                                   ovl02_D_80185754, ovl02_D_80185754 << 1, 16, 8,
                                   bx, by, PMV[0][1][0], PMV[0][1][1], stwbot);
                }
            } else {
                if (stwtop < 2) {
                    ovl02_801822e4(ovl02_D_80185710, motion_vertical_field_select[0][1],
                                   ovl02_D_80185734, 0, ovl02_D_80185754 << 1, ovl02_D_80185754 << 1,
                                   16, 8, bx, by >> 1, PMV[0][1][0], PMV[0][1][1] >> 1, stwtop);
                }
                if (stwbot < 2) {
                    ovl02_801822e4(ovl02_D_80185710, motion_vertical_field_select[1][1],
                                   ovl02_D_80185734, 1, ovl02_D_80185754 << 1, ovl02_D_80185754 << 1,
                                   16, 8, bx, by >> 1, PMV[1][1][0], PMV[1][1][1] >> 1, stwbot);
                }
            }
        } else {
            if (motion_type == 1) {
                ovl02_801822e4(ovl02_D_80185710, motion_vertical_field_select[0][1],
                               ovl02_D_80185734, 0, ovl02_D_80185754 << 1, ovl02_D_80185754 << 1,
                               16, 16, bx, by, PMV[0][1][0], PMV[0][1][1], stwtop);
            } else if (motion_type == 2) {
                ovl02_801822e4(ovl02_D_80185710, motion_vertical_field_select[0][1],
                               ovl02_D_80185734, 0, ovl02_D_80185754 << 1, ovl02_D_80185754 << 1,
                               16, 8, bx, by, PMV[0][1][0], PMV[0][1][1], stwtop);
                ovl02_801822e4(ovl02_D_80185710, motion_vertical_field_select[1][1],
                               ovl02_D_80185734, 0, ovl02_D_80185754 << 1, ovl02_D_80185754 << 1,
                               16, 8, bx, by + 8, PMV[1][1][0], PMV[1][1][1], stwtop);
            }
        }
    }
}

void ovl02_801822e4(s32 *arg0, s32 arg1, s32 *arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, s32 arg11, s32 arg12) {
    s32 var_a0;
    s32 var_a1;

    var_a0 = arg0[0];
    if (arg1 != 0) {
        var_a0 += arg5 >> 1;
    }
    var_a1 = arg2[0];
    if (arg3 != 0) {
        var_a1 += arg5 >> 1;
    }
    ovl02_801824c0(var_a0, var_a1, arg4, arg5, arg6, arg7, arg8, arg9, arg10, arg11, arg12);
    if (ovl02_D_8018575c != 3) {
        arg4 >>= 1;
        arg5 >>= 1;
        arg6 >>= 1;
        arg8 >>= 1;
        arg10 /= 2;
    }
    if (ovl02_D_8018575c == 1) {
        arg7 >>= 1;
        arg9 >>= 1;
        arg11 /= 2;
    }
    var_a0 = arg0[1];
    if (arg1 != 0) {
        var_a0 += arg5 >> 1;
    }
    var_a1 = arg2[1];
    if (arg3 != 0) {
        var_a1 += arg5 >> 1;
    }
    ovl02_801824c0(var_a0, var_a1, arg4, arg5, arg6, arg7, arg8, arg9, arg10, arg11, arg12);
    var_a0 = arg0[2];
    if (arg1 != 0) {
        var_a0 += arg5 >> 1;
    }
    var_a1 = arg2[2];
    if (arg3 != 0) {
        var_a1 += arg5 >> 1;
    }
    ovl02_801824c0(var_a0, var_a1, arg4, arg5, arg6, arg7, arg8, arg9, arg10, arg11, arg12);
}

void ovl02_801824c0(u8 *src, u8 *dst, s32 lx, s32 lx2, s32 w, s32 h, s32 x, s32 y, s32 dx, s32 dy, s32 average_flag) {
    s32 xint, xh, yint, yh;
    u8 *s, *d;

    xint = dx >> 1;
    xh = dx & 1;
    yint = dy >> 1;
    yh = dy & 1;

    s = src + lx * (y + yint) + x + xint;
    d = dst + lx * y + x;

    if (!xh && !yh) {
        if (average_flag) {
            if (w != 8) {
                ovl02_801827f8(s, d, lx2, h);
            } else {
                ovl02_801829b4(s, d, lx2, h);
            }
        } else {
            if (w != 8) {
                ovl02_801826c0(s, d, lx2, h);
            } else {
                ovl02_8018277c(s, d, lx2, h);
            }
        }
    } else if (!xh && yh) {
        if (average_flag) {
            if (w != 8) {
                ovl02_801833a0(s, d, lx, lx2, h);
            } else {
                ovl02_80183668(s, d, lx, lx2, h);
            }
        } else {
            if (w != 8) {
                ovl02_801830d0(s, d, lx, lx2, h);
            } else {
                ovl02_80183298(s, d, lx, lx2, h);
            }
        }
    } else if (xh && !yh) {
        if (average_flag) {
            if (w != 8) {
                ovl02_80182d00(s, d, lx2, h);
            } else {
                ovl02_80182f78(s, d, lx2, h);
            }
        } else {
            if (w != 8) {
                ovl02_80182ab0(s, d, lx2, h);
            } else {
                ovl02_80182c28(s, d, lx2, h);
            }
        }
    } else {
        if (average_flag) {
            if (w != 8) {
                ovl02_80183b90(s, d, lx, lx2, h);
            } else {
                ovl02_80183ea4(s, d, lx, lx2, h);
            }
        } else {
            if (w != 8) {
                ovl02_801837f0(s, d, lx, lx2, h);
            } else {
                ovl02_80183a40(s, d, lx, lx2, h);
            }
        }
    }
}

void ovl02_801826c0(u8 *src, u8 *dst, s32 lx, s32 h) {
    s32 j;

    for (j = 0; j < h; j++) {
        dst[0] = src[0];
        dst[1] = src[1];
        dst[2] = src[2];
        dst[3] = src[3];
        dst[4] = src[4];
        dst[5] = src[5];
        dst[6] = src[6];
        dst[7] = src[7];
        dst[8] = src[8];
        dst[9] = src[9];
        dst[10] = src[10];
        dst[11] = src[11];
        dst[12] = src[12];
        dst[13] = src[13];
        dst[14] = src[14];
        dst[15] = src[15];
        src += lx;
        dst += lx;
    }
}

void ovl02_8018277c(u8 *arg0, u8 *arg1, s32 arg2, s32 arg3) {
    s32 i;

    for (i = 0; i < arg3; i++) {
        arg1[0] = arg0[0];
        arg1[1] = arg0[1];
        arg1[2] = arg0[2];
        arg1[3] = arg0[3];
        arg1[4] = arg0[4];
        arg1[5] = arg0[5];
        arg1[6] = arg0[6];
        arg1[7] = arg0[7];
        arg0 += arg2;
        arg1 += arg2;
    }
}

void ovl02_801827f8(u8 *s, u8 *d, s32 lx, s32 h) {
    s32 j;

    for (j = 0; j < h; j++) {
        d[0] = (u32)(d[0] + s[0] + 1) >> 1;
        d[1] = (u32)(d[1] + s[1] + 1) >> 1;
        d[2] = (u32)(d[2] + s[2] + 1) >> 1;
        d[3] = (u32)(d[3] + s[3] + 1) >> 1;
        d[4] = (u32)(d[4] + s[4] + 1) >> 1;
        d[5] = (u32)(d[5] + s[5] + 1) >> 1;
        d[6] = (u32)(d[6] + s[6] + 1) >> 1;
        d[7] = (u32)(d[7] + s[7] + 1) >> 1;
        d[8] = (u32)(d[8] + s[8] + 1) >> 1;
        d[9] = (u32)(d[9] + s[9] + 1) >> 1;
        d[10] = (u32)(d[10] + s[10] + 1) >> 1;
        d[11] = (u32)(d[11] + s[11] + 1) >> 1;
        d[12] = (u32)(d[12] + s[12] + 1) >> 1;
        d[13] = (u32)(d[13] + s[13] + 1) >> 1;
        d[14] = (u32)(d[14] + s[14] + 1) >> 1;
        d[15] = (u32)(d[15] + s[15] + 1) >> 1;
        s += lx;
        d += lx;
    }
}

void ovl02_801829b4(u8 *s, u8 *d, s32 lx, s32 h) {
    s32 j;

    for (j = 0; j < h; j++) {
        d[0] = (u32)(d[0] + s[0] + 1) >> 1;
        d[1] = (u32)(d[1] + s[1] + 1) >> 1;
        d[2] = (u32)(d[2] + s[2] + 1) >> 1;
        d[3] = (u32)(d[3] + s[3] + 1) >> 1;
        d[4] = (u32)(d[4] + s[4] + 1) >> 1;
        d[5] = (u32)(d[5] + s[5] + 1) >> 1;
        d[6] = (u32)(d[6] + s[6] + 1) >> 1;
        d[7] = (u32)(d[7] + s[7] + 1) >> 1;
        s += lx;
        d += lx;
    }
}

void ovl02_80182ab0(u8 *s, u8 *d, s32 lx, s32 h) {
    s32 j;
    u32 a, b;
    u8 *p0 = s;
    u8 *p1 = d;

    for (j = 0; j < h; j++) {
        a = p0[0]; b = p0[1]; p1[0] = (u32)(a + b + 1) >> 1;
        a = p0[2]; p1[1] = (u32)(b + a + 1) >> 1;
        b = p0[3]; p1[2] = (u32)(a + b + 1) >> 1;
        a = p0[4]; p1[3] = (u32)(b + a + 1) >> 1;
        b = p0[5]; p1[4] = (u32)(a + b + 1) >> 1;
        a = p0[6]; p1[5] = (u32)(b + a + 1) >> 1;
        b = p0[7]; p1[6] = (u32)(a + b + 1) >> 1;
        a = p0[8]; p1[7] = (u32)(b + a + 1) >> 1;
        b = p0[9]; p1[8] = (u32)(a + b + 1) >> 1;
        a = p0[10]; p1[9] = (u32)(b + a + 1) >> 1;
        b = p0[11]; p1[10] = (u32)(a + b + 1) >> 1;
        a = p0[12]; p1[11] = (u32)(b + a + 1) >> 1;
        b = p0[13]; p1[12] = (u32)(a + b + 1) >> 1;
        a = p0[14]; p1[13] = (u32)(b + a + 1) >> 1;
        b = p0[15]; p1[14] = (u32)(a + b + 1) >> 1;
        p1[15] = (u32)(b + p0[16] + 1) >> 1;
        p0 += lx;
        p1 += lx;
    }
}

void ovl02_80182c28(u8 *s, u8 *d, s32 lx, s32 h) {
    s32 j;
    u32 a, b;
    u8 *p0 = s;
    u8 *p1 = d;

    for (j = 0; j < h; j++) {
        a = p0[0]; b = p0[1]; p1[0] = (u32)(a + b + 1) >> 1;
        a = p0[2]; p1[1] = (u32)(b + a + 1) >> 1;
        b = p0[3]; p1[2] = (u32)(a + b + 1) >> 1;
        a = p0[4]; p1[3] = (u32)(b + a + 1) >> 1;
        b = p0[5]; p1[4] = (u32)(a + b + 1) >> 1;
        a = p0[6]; p1[5] = (u32)(b + a + 1) >> 1;
        b = p0[7]; p1[6] = (u32)(a + b + 1) >> 1;
        p1[7] = (u32)(b + p0[8] + 1) >> 1;
        p0 += lx;
        p1 += lx;
    }
}

void ovl02_80182d00(u8 *s, u8 *d, s32 lx, s32 h) {
    s32 j;
    u32 a, b;
    u8 *p0 = s;
    u8 *p1 = d;

    for (j = 0; j < h; j++) {
        a = p0[0];
        b = p0[1];
        p1[0] = (u32)(p1[0] + ((u32)(a + b + 1) >> 1) + 1) >> 1;
        a = p0[2];
        p1[1] = (u32)(p1[1] + ((u32)(b + a + 1) >> 1) + 1) >> 1;
        b = p0[3];
        p1[2] = (u32)(p1[2] + ((u32)(a + b + 1) >> 1) + 1) >> 1;
        a = p0[4];
        p1[3] = (u32)(p1[3] + ((u32)(b + a + 1) >> 1) + 1) >> 1;
        b = p0[5];
        p1[4] = (u32)(p1[4] + ((u32)(a + b + 1) >> 1) + 1) >> 1;
        a = p0[6];
        p1[5] = (u32)(p1[5] + ((u32)(b + a + 1) >> 1) + 1) >> 1;
        b = p0[7];
        p1[6] = (u32)(p1[6] + ((u32)(a + b + 1) >> 1) + 1) >> 1;
        a = p0[8];
        p1[7] = (u32)(p1[7] + ((u32)(b + a + 1) >> 1) + 1) >> 1;
        b = p0[9];
        p1[8] = (u32)(p1[8] + ((u32)(a + b + 1) >> 1) + 1) >> 1;
        a = p0[10];
        p1[9] = (u32)(p1[9] + ((u32)(b + a + 1) >> 1) + 1) >> 1;
        b = p0[11];
        p1[10] = (u32)(p1[10] + ((u32)(a + b + 1) >> 1) + 1) >> 1;
        a = p0[12];
        p1[11] = (u32)(p1[11] + ((u32)(b + a + 1) >> 1) + 1) >> 1;
        b = p0[13];
        p1[12] = (u32)(p1[12] + ((u32)(a + b + 1) >> 1) + 1) >> 1;
        a = p0[14];
        p1[13] = (u32)(p1[13] + ((u32)(b + a + 1) >> 1) + 1) >> 1;
        b = p0[15];
        p1[14] = (u32)(p1[14] + ((u32)(a + b + 1) >> 1) + 1) >> 1;
        p1[15] = (u32)(p1[15] + ((u32)(b + p0[16] + 1) >> 1) + 1) >> 1;
        p0 += lx;
        p1 += lx;
    }
}

void ovl02_80182f78(u8 *s, u8 *d, s32 lx, s32 h) {
    s32 j;
    u32 a, b;
    u8 *p0 = s;
    u8 *p1 = d;

    for (j = 0; j < h; j++) {
        a = p0[0];
        b = p0[1];
        p1[0] = (u32)(p1[0] + ((u32)(a + b + 1) >> 1) + 1) >> 1;
        a = p0[2];
        p1[1] = (u32)(p1[1] + ((u32)(b + a + 1) >> 1) + 1) >> 1;
        b = p0[3];
        p1[2] = (u32)(p1[2] + ((u32)(a + b + 1) >> 1) + 1) >> 1;
        a = p0[4];
        p1[3] = (u32)(p1[3] + ((u32)(b + a + 1) >> 1) + 1) >> 1;
        b = p0[5];
        p1[4] = (u32)(p1[4] + ((u32)(a + b + 1) >> 1) + 1) >> 1;
        a = p0[6];
        p1[5] = (u32)(p1[5] + ((u32)(b + a + 1) >> 1) + 1) >> 1;
        b = p0[7];
        p1[6] = (u32)(p1[6] + ((u32)(a + b + 1) >> 1) + 1) >> 1;
        p1[7] = (u32)(p1[7] + ((u32)(b + p0[8] + 1) >> 1) + 1) >> 1;
        p0 += lx;
        p1 += lx;
    }
}

void ovl02_801830d0(u8 *s, u8 *d, s32 lx2, s32 lx, s32 h) {
    s32 j;
    u8 *s2 = s + lx2;
    u8 *p0 = s;
    u8 *p1 = d;

    for (j = 0; j < h; j++) {
        p1[0] = (u32)(p0[0] + s2[0] + 1) >> 1;
        p1[1] = (u32)(p0[1] + s2[1] + 1) >> 1;
        p1[2] = (u32)(p0[2] + s2[2] + 1) >> 1;
        p1[3] = (u32)(p0[3] + s2[3] + 1) >> 1;
        p1[4] = (u32)(p0[4] + s2[4] + 1) >> 1;
        p1[5] = (u32)(p0[5] + s2[5] + 1) >> 1;
        p1[6] = (u32)(p0[6] + s2[6] + 1) >> 1;
        p1[7] = (u32)(p0[7] + s2[7] + 1) >> 1;
        p1[8] = (u32)(p0[8] + s2[8] + 1) >> 1;
        p1[9] = (u32)(p0[9] + s2[9] + 1) >> 1;
        p1[10] = (u32)(p0[10] + s2[10] + 1) >> 1;
        p1[11] = (u32)(p0[11] + s2[11] + 1) >> 1;
        p1[12] = (u32)(p0[12] + s2[12] + 1) >> 1;
        p1[13] = (u32)(p0[13] + s2[13] + 1) >> 1;
        p1[14] = (u32)(p0[14] + s2[14] + 1) >> 1;
        p1[15] = (u32)(p0[15] + s2[15] + 1) >> 1;
        p0 += lx;
        s2 += lx;
        p1 += lx;
    }
}

void ovl02_80183298(u8 *s, u8 *d, s32 lx2, s32 lx, s32 h) {
    s32 j;
    u8 *s2 = s + lx2;
    u8 *p0 = s;
    u8 *p1 = d;
    for (j = 0; j < h; j++) {
        p1[0] = (u32)(p0[0] + s2[0] + 1) >> 1;
        p1[1] = (u32)(p0[1] + s2[1] + 1) >> 1;
        p1[2] = (u32)(p0[2] + s2[2] + 1) >> 1;
        p1[3] = (u32)(p0[3] + s2[3] + 1) >> 1;
        p1[4] = (u32)(p0[4] + s2[4] + 1) >> 1;
        p1[5] = (u32)(p0[5] + s2[5] + 1) >> 1;
        p1[6] = (u32)(p0[6] + s2[6] + 1) >> 1;
        p1[7] = (u32)(p0[7] + s2[7] + 1) >> 1;
        p0 += lx;
        s2 += lx;
        p1 += lx;
    }
}

void ovl02_801833a0(u8 *s, u8 *d, s32 lx2, s32 lx, s32 h) {
    s32 j;
    u8 *s2 = s + lx2;
    u8 *p0 = s;
    u8 *p1 = d;
    for (j = 0; j < h; j++) {
        p1[0] = (u32)(p1[0] + ((u32)(p0[0] + s2[0] + 1) >> 1) + 1) >> 1;
        p1[1] = (u32)(p1[1] + ((u32)(p0[1] + s2[1] + 1) >> 1) + 1) >> 1;
        p1[2] = (u32)(p1[2] + ((u32)(p0[2] + s2[2] + 1) >> 1) + 1) >> 1;
        p1[3] = (u32)(p1[3] + ((u32)(p0[3] + s2[3] + 1) >> 1) + 1) >> 1;
        p1[4] = (u32)(p1[4] + ((u32)(p0[4] + s2[4] + 1) >> 1) + 1) >> 1;
        p1[5] = (u32)(p1[5] + ((u32)(p0[5] + s2[5] + 1) >> 1) + 1) >> 1;
        p1[6] = (u32)(p1[6] + ((u32)(p0[6] + s2[6] + 1) >> 1) + 1) >> 1;
        p1[7] = (u32)(p1[7] + ((u32)(p0[7] + s2[7] + 1) >> 1) + 1) >> 1;
        p1[8] = (u32)(p1[8] + ((u32)(p0[8] + s2[8] + 1) >> 1) + 1) >> 1;
        p1[9] = (u32)(p1[9] + ((u32)(p0[9] + s2[9] + 1) >> 1) + 1) >> 1;
        p1[10] = (u32)(p1[10] + ((u32)(p0[10] + s2[10] + 1) >> 1) + 1) >> 1;
        p1[11] = (u32)(p1[11] + ((u32)(p0[11] + s2[11] + 1) >> 1) + 1) >> 1;
        p1[12] = (u32)(p1[12] + ((u32)(p0[12] + s2[12] + 1) >> 1) + 1) >> 1;
        p1[13] = (u32)(p1[13] + ((u32)(p0[13] + s2[13] + 1) >> 1) + 1) >> 1;
        p1[14] = (u32)(p1[14] + ((u32)(p0[14] + s2[14] + 1) >> 1) + 1) >> 1;
        p1[15] = (u32)(p1[15] + ((u32)(p0[15] + s2[15] + 1) >> 1) + 1) >> 1;
        p0 += lx;
        s2 += lx;
        p1 += lx;
    }
}

void ovl02_80183668(u8 *s, u8 *d, s32 lx2, s32 lx, s32 h) {
    s32 j;
    u8 *s2 = s + lx2;
    u8 *p0 = s;
    u8 *p1 = d;
    for (j = 0; j < h; j++) {
        p1[0] = (u32)(p1[0] + ((u32)(p0[0] + s2[0] + 1) >> 1) + 1) >> 1;
        p1[1] = (u32)(p1[1] + ((u32)(p0[1] + s2[1] + 1) >> 1) + 1) >> 1;
        p1[2] = (u32)(p1[2] + ((u32)(p0[2] + s2[2] + 1) >> 1) + 1) >> 1;
        p1[3] = (u32)(p1[3] + ((u32)(p0[3] + s2[3] + 1) >> 1) + 1) >> 1;
        p1[4] = (u32)(p1[4] + ((u32)(p0[4] + s2[4] + 1) >> 1) + 1) >> 1;
        p1[5] = (u32)(p1[5] + ((u32)(p0[5] + s2[5] + 1) >> 1) + 1) >> 1;
        p1[6] = (u32)(p1[6] + ((u32)(p0[6] + s2[6] + 1) >> 1) + 1) >> 1;
        p1[7] = (u32)(p1[7] + ((u32)(p0[7] + s2[7] + 1) >> 1) + 1) >> 1;
        p0 += lx;
        s2 += lx;
        p1 += lx;
    }
}

void ovl02_801837f0(u8 *s, u8 *d, s32 lx2, s32 lx, s32 h) {
    s32 j;
    u8 *s2 = s + lx2;
    u8 *p0 = s;
    u8 *p1 = d;
    u32 a0, a1, b0, b1;

    for (j = 0; j < h; j++) {
        a0 = p0[0]; b0 = s2[0];
        a1 = p0[1]; b1 = s2[1];
        p1[0] = (u32)(a0 + a1 + b0 + b1 + 2) >> 2;
        a0 = p0[2]; b0 = s2[2];
        p1[1] = (u32)(a1 + a0 + b1 + b0 + 2) >> 2;
        a1 = p0[3]; b1 = s2[3];
        p1[2] = (u32)(a0 + a1 + b0 + b1 + 2) >> 2;
        a0 = p0[4]; b0 = s2[4];
        p1[3] = (u32)(a1 + a0 + b1 + b0 + 2) >> 2;
        a1 = p0[5]; b1 = s2[5];
        p1[4] = (u32)(a0 + a1 + b0 + b1 + 2) >> 2;
        a0 = p0[6]; b0 = s2[6];
        p1[5] = (u32)(a1 + a0 + b1 + b0 + 2) >> 2;
        a1 = p0[7]; b1 = s2[7];
        p1[6] = (u32)(a0 + a1 + b0 + b1 + 2) >> 2;
        a0 = p0[8]; b0 = s2[8];
        p1[7] = (u32)(a1 + a0 + b1 + b0 + 2) >> 2;
        a1 = p0[9]; b1 = s2[9];
        p1[8] = (u32)(a0 + a1 + b0 + b1 + 2) >> 2;
        a0 = p0[10]; b0 = s2[10];
        p1[9] = (u32)(a1 + a0 + b1 + b0 + 2) >> 2;
        a1 = p0[11]; b1 = s2[11];
        p1[10] = (u32)(a0 + a1 + b0 + b1 + 2) >> 2;
        a0 = p0[12]; b0 = s2[12];
        p1[11] = (u32)(a1 + a0 + b1 + b0 + 2) >> 2;
        a1 = p0[13]; b1 = s2[13];
        p1[12] = (u32)(a0 + a1 + b0 + b1 + 2) >> 2;
        a0 = p0[14]; b0 = s2[14];
        p1[13] = (u32)(a1 + a0 + b1 + b0 + 2) >> 2;
        a1 = p0[15]; b1 = s2[15];
        p1[14] = (u32)(a0 + a1 + b0 + b1 + 2) >> 2;
        p1[15] = (u32)(a1 + p0[16] + b1 + s2[16] + 2) >> 2;
        p0 += lx;
        s2 += lx;
        p1 += lx;
    }
}

void ovl02_80183a40(u8 *s, u8 *d, s32 lx2, s32 lx, s32 h) {
    s32 j;
    u8 *s2 = s + lx2;
    u8 *p0 = s;
    u8 *p1 = d;
    u32 a0, a1, b0, b1;

    for (j = 0; j < h; j++) {
        a0 = p0[0]; b0 = s2[0];
        a1 = p0[1]; b1 = s2[1];
        p1[0] = (u32)(a0 + a1 + b0 + b1 + 2) >> 2;
        a0 = p0[2]; b0 = s2[2];
        p1[1] = (u32)(a1 + a0 + b1 + b0 + 2) >> 2;
        a1 = p0[3]; b1 = s2[3];
        p1[2] = (u32)(a0 + a1 + b0 + b1 + 2) >> 2;
        a0 = p0[4]; b0 = s2[4];
        p1[3] = (u32)(a1 + a0 + b1 + b0 + 2) >> 2;
        a1 = p0[5]; b1 = s2[5];
        p1[4] = (u32)(a0 + a1 + b0 + b1 + 2) >> 2;
        a0 = p0[6]; b0 = s2[6];
        p1[5] = (u32)(a1 + a0 + b1 + b0 + 2) >> 2;
        a1 = p0[7]; b1 = s2[7];
        p1[6] = (u32)(a0 + a1 + b0 + b1 + 2) >> 2;
        p1[7] = (u32)(a1 + p0[8] + b1 + s2[8] + 2) >> 2;
        p0 += lx;
        s2 += lx;
        p1 += lx;
    }
}

void ovl02_80183b90(u8 *s, u8 *d, s32 lx2, s32 lx, s32 h) {
    s32 j;
    u8 *s2 = s + lx2;
    u8 *p1 = d;
    u32 x0, x1, a, s0, s1, b0, b1;

    if (((u32)lx << 1) & 1U) {
        u32 t1 = s[0];
        u32 t2 = s[1];
        u32 t3 = p1[0];
        *p1 = (u8)((t1 ^ t2) + t3);
    }
    for (j = 0; j < h; j++) {
        s0 = s[0]; b0 = s2[0]; x0 = s0 + b0;
        s1 = s[1]; b1 = s2[1]; x1 = s1 + b1 + 2;
        p1[0] = (u32)(p1[0] + ((u32)(x0 + x1) >> 2) + 1) >> 1;
        s0 = s[2]; b0 = s2[2]; a = s0 + b0;
        p1[1] = (u32)(p1[1] + ((u32)(a + x1) >> 2) + 1) >> 1;
        x1 = a + 2;
        s1 = s[3]; b1 = s2[3]; a = s1 + b1;
        p1[2] = (u32)(p1[2] + ((u32)(a + x1) >> 2) + 1) >> 1;
        x1 = a + 2;
        s0 = s[4]; b0 = s2[4]; a = s0 + b0;
        p1[3] = (u32)(p1[3] + ((u32)(a + x1) >> 2) + 1) >> 1;
        x1 = a + 2;
        s1 = s[5]; b1 = s2[5]; a = s1 + b1;
        p1[4] = (u32)(p1[4] + ((u32)(a + x1) >> 2) + 1) >> 1;
        x1 = a + 2;
        s0 = s[6]; b0 = s2[6]; a = s0 + b0;
        p1[5] = (u32)(p1[5] + ((u32)(a + x1) >> 2) + 1) >> 1;
        x1 = a + 2;
        s1 = s[7]; b1 = s2[7]; a = s1 + b1;
        p1[6] = (u32)(p1[6] + ((u32)(a + x1) >> 2) + 1) >> 1;
        x1 = a + 2;
        s0 = s[8]; b0 = s2[8]; a = s0 + b0;
        p1[7] = (u32)(p1[7] + ((u32)(a + x1) >> 2) + 1) >> 1;
        x1 = a + 2;
        s1 = s[9]; b1 = s2[9]; a = s1 + b1;
        p1[8] = (u32)(p1[8] + ((u32)(a + x1) >> 2) + 1) >> 1;
        x1 = a + 2;
        s0 = s[10]; b0 = s2[10]; a = s0 + b0;
        p1[9] = (u32)(p1[9] + ((u32)(a + x1) >> 2) + 1) >> 1;
        x1 = a + 2;
        s1 = s[11]; b1 = s2[11]; a = s1 + b1;
        p1[10] = (u32)(p1[10] + ((u32)(a + x1) >> 2) + 1) >> 1;
        x1 = a + 2;
        s0 = s[12]; b0 = s2[12]; a = s0 + b0;
        p1[11] = (u32)(p1[11] + ((u32)(a + x1) >> 2) + 1) >> 1;
        x1 = a + 2;
        s1 = s[13]; b1 = s2[13]; a = s1 + b1;
        p1[12] = (u32)(p1[12] + ((u32)(a + x1) >> 2) + 1) >> 1;
        x1 = a + 2;
        s0 = s[14]; b0 = s2[14]; a = s0 + b0;
        p1[13] = (u32)(p1[13] + ((u32)(a + x1) >> 2) + 1) >> 1;
        x1 = a + 2;
        {
            u32 t;
            s1 = s[15]; b1 = s2[15]; t = s1 + b1;
            p1[14] = (u32)(p1[14] + ((u32)(t + x1) >> 2) + 1) >> 1;
            x1 = t + 2;
        }
        p1[15] = (u32)(p1[15] + ((u32)(x1 + s[16] + s2[16]) >> 2) + 1) >> 1;
        s += lx;
        s2 += lx;
        p1 += lx;
    }
    if (((u32)lx << 1) & 1U) {
        u32 z = (u32)p1;
        do { z = (z ^ (u32)p1) + 1; z = (z ^ (u32)p1) + 2; z = (z ^ (u32)p1) + 3; z = (z ^ (u32)p1) + 4; z = (z ^ (u32)p1) + 5; z = (z ^ (u32)p1) + 6; z = (z ^ (u32)p1) + 7; z = (z ^ (u32)p1) + 8; z = (z ^ (u32)p1) + 9; z = (z ^ (u32)p1) + 10; z = (z ^ (u32)p1) + 11; z = (z ^ (u32)p1) + 12; } while (0);
        a = z; a = (a ^ 1) + (a | 2); a = (a ^ 2) + (a | 3); a = (a ^ 3) + (a | 4); a = (a ^ 4) + (a | 5); a = (a ^ 5) + (a | 6); a = (a ^ 6) + (a | 7); a = (a ^ 7) + (a | 8); a = (a ^ 8) + (a | 9); a = (a ^ 9) + (a | 10); a = (a ^ 10) + (a | 11); a = (a ^ 11) + (a | 12); a = (a ^ 12) + (a | 13); a = (a ^ 13) + (a | 14); a = (a ^ 14) + (a | 15); a = (a ^ 15) + (a | 16); a = (a ^ 16) + (a | 17); a = (a ^ 17) + (a | 18); a = (a ^ 18) + (a | 19); a = (a ^ 19) + (a | 20); a = (a ^ 20) + (a | 21); a = (a ^ 21) + (a | 22); a = (a ^ 22) + (a | 23); a = (a ^ 23) + (a | 24); a = (a ^ 24) + (a | 25); a = (a ^ 25) + (a | 26); a = (a ^ 26) + (a | 27); a = (a ^ 27) + (a | 28); a = (a ^ 28) + (a | 29); a = (a ^ 29) + (a | 30); a = (a ^ 30) + (a | 31); a = (a ^ 31) + (a | 32); a = (a ^ 32) + (a | 33); a = (a ^ 33) + (a | 34); a = (a ^ 34) + (a | 35); a = (a ^ 35) + (a | 36); a = (a ^ 36) + (a | 37); a = (a ^ 37) + (a | 38); a = (a ^ 38) + (a | 39); a = (a ^ 39) + (a | 40); a = (a ^ 40) + (a | 41); a = (a ^ 41) + (a | 42); a = (a ^ 42) + (a | 43); a = (a ^ 43) + (a | 44); a = (a ^ 44) + (a | 45); a = (a ^ 45) + (a | 46); a = (a ^ 46) + (a | 47); a = (a ^ 47) + (a | 48); a = (a ^ 48) + (a | 49); a = (a ^ 49) + (a | 50); a = (a ^ 50) + (a | 51); a = (a ^ 51) + (a | 52); a = (a ^ 52) + (a | 53); a = (a ^ 53) + (a | 54); a = (a ^ 54) + (a | 55); a = (a ^ 55) + (a | 56); a = (a ^ 56) + (a | 57); a = (a ^ 57) + (a | 58); a = (a ^ 58) + (a | 59); a = (a ^ 59) + (a | 60); a = (a ^ 60) + (a | 61); a = (a ^ 61) + (a | 62); a = (a ^ 62) + (a | 63); a = (a ^ 63) + (a | 64); a = (a ^ 64) + (a | 65); a = (a ^ 65) + (a | 66); a = (a ^ 66) + (a | 67); a = (a ^ 67) + (a | 68); a = (a ^ 68) + (a | 69); a = (a ^ 69) + (a | 70); a = (a ^ 70) + (a | 71); a = (a ^ 71) + (a | 72); a = (a ^ 72) + (a | 73); a = (a ^ 73) + (a | 74); a = (a ^ 74) + (a | 75); a = (a ^ 75) + (a | 76); a = (a ^ 76) + (a | 77); a = (a ^ 77) + (a | 78); a = (a ^ 78) + (a | 79); a = (a ^ 79) + (a | 80); a = (a ^ 80) + (a | 81); *p1 = (u8)a;
    }
}

void ovl02_80183ea4(u8 *s, u8 *d, s32 lx2, s32 lx, s32 h) {
    s32 j;
    u8 *s2 = s + lx2;
    u8 *p1 = d;
    u32 x0, x1, a, s0, s1, b0, b1;

    if (((u32)lx << 1) & 1U) {
        u32 t1 = s[0];
        u32 t2 = s[1];
        u32 t3 = p1[0];
        *p1 = (u8)((t1 ^ t2) + t3);
    }
    for (j = 0; j < h; j++) {
        s0 = s[0]; b0 = s2[0]; x0 = s0 + b0;
        s1 = s[1]; b1 = s2[1]; x1 = s1 + b1 + 2;
        p1[0] = (u32)(p1[0] + ((u32)(x0 + x1) >> 2) + 1) >> 1;
        s0 = s[2]; b0 = s2[2]; a = s0 + b0;
        p1[1] = (u32)(p1[1] + ((u32)(a + x1) >> 2) + 1) >> 1;
        x1 = a + 2;
        s1 = s[3]; b1 = s2[3]; a = s1 + b1;
        p1[2] = (u32)(p1[2] + ((u32)(a + x1) >> 2) + 1) >> 1;
        x1 = a + 2;
        s0 = s[4]; b0 = s2[4]; a = s0 + b0;
        p1[3] = (u32)(p1[3] + ((u32)(a + x1) >> 2) + 1) >> 1;
        x1 = a + 2;
        s1 = s[5]; b1 = s2[5]; a = s1 + b1;
        p1[4] = (u32)(p1[4] + ((u32)(a + x1) >> 2) + 1) >> 1;
        x1 = a + 2;
        s0 = s[6]; b0 = s2[6]; a = s0 + b0;
        p1[5] = (u32)(p1[5] + ((u32)(a + x1) >> 2) + 1) >> 1;
        x1 = a + 2;
        {
            u32 t;
            s1 = s[7]; b1 = s2[7]; t = s1 + b1;
            p1[6] = (u32)(p1[6] + ((u32)(t + x1) >> 2) + 1) >> 1;
            x1 = t + 2;
        }
        p1[7] = (u32)(p1[7] + ((u32)(s[8] + s2[8] + x1) >> 2) + 1) >> 1;
        s += lx;
        s2 += lx;
        p1 += lx;
    }
    if (((u32)lx << 1) & 1U) {
        a = (u32)p1;
        do { a = (a ^ (u32)p1) + 1; a = (a ^ (u32)p1) + 2; a = (a ^ (u32)p1) + 3; a = (a ^ (u32)p1) + 4; a = (a ^ (u32)p1) + 5; a = (a ^ (u32)p1) + 6; a = (a ^ (u32)p1) + 7; a = (a ^ (u32)p1) + 8; a = (a ^ (u32)p1) + 9; a = (a ^ (u32)p1) + 10; a = (a ^ (u32)p1) + 11; a = (a ^ (u32)p1) + 12; } while (0);
        *p1 = (u8)a;
    }
}

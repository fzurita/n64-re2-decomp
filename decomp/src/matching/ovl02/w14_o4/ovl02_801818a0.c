typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef unsigned long long u64;
typedef long long s64;
typedef float f32;
typedef double f64;
#ifndef NULL
#define NULL ((void *)0)
#endif

extern void ovl02_8018046c(s32 (*)[2], s32 *, s32, s32);
extern void ovl02_801822e4(u8 **, s32, u8 **, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);

extern u8 *ovl02_D_80185710[3];
extern u8 *ovl02_D_8018571c[3];
extern u8 *ovl02_D_80185734[3];
extern s32 ovl02_D_80185754;
extern s32 ovl02_D_8018576c;
extern s32 ovl02_D_801857a0;
extern s32 ovl02_D_801857bc;

void ovl02_801818a0(s32 bx, s32 by, s32 macroblock_type, s32 motion_type,
                    s32 PMV[2][2][2], s32 motion_vertical_field_select[2][2],
                    s32 dmvector[2], s32 stwtype) {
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

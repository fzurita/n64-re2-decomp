/* Merged Pure-C TU: ovl14/ovl14_mod_05 (3 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;
typedef struct Work Work;
struct Work {
    u8 pad00[4];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f04;
    u8 pad08[0x24];
    s32 f2C;
    u8 pad30[0x36];
    s16 f66;
    u8 pad68[8];
    s32 f70;
    u8 pad74[0x16E];
    s16 f1E2;
    u8 pad1E4[4];
    s32 f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    u8 pad1F6[0xBF];
    u8 f2B5;
    u8 pad2B6[6];
    s32 f2BC;
    u8 pad2C0[4];
    s32 f2C4;
    u16 f2C8;
    u8 pad2CA[4];
    s8 f2CE;
};
typedef struct {
    u8 pad00[0x18288];
    Work *f18288;
} GState;
typedef struct {
    s16 x, y, z, pad;
} SVec;
typedef struct {
    u32 f00;
    u32 f04;
    u8 pad08[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x32];
    s16 f66;
    u8 pad68[0x17A];
    s16 f1E2;
    u8 pad1E4[4];
    u32 f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    s16 f1F6;
    u8 pad1F8[0xE];
    u8 f206;
    u8 f207;
    u8 pad208[0x56];
    s16 f25E;
    u8 pad260[0xF];
    u8 f26F;
    u8 pad270[0x4C];
    s32 f2BC;
    u8 pad2C0[8];
    u16 f2C8;
    u8 pad2CA[4];
    s8 f2CE;
} EnemyWork;

extern GState g_game_state;
extern SVECTOR k_licker_ceiling_drop_vec;
extern SVec k_licker_wall_descend_vec;
extern void (*k_licker_ai_state_tbl[])(void *, s32, s32);

extern void camutil_rotate_vec_y_mtx(s16, s32, SVECTOR *, SVECTOR *);
extern s32 licker_sense_target_floor(Work *);
extern void actor_apply_surface_vel(void *, s32, s32);
extern void actor_extract_anim_root_delta(void *, s32, s32, s32);
extern void em_util_step_anim_sec_move_xz(void *, s32, s32, s32);
extern void camutil_rotate_vec_y(s16, SVec *, SVec *);
extern void licker_set_floor_hitboxes(void *);
extern u32 actor_rand_u8(void);
extern s32 em_util_classify_range_4();

void licker_state_ceiling_drop(Work *arg0, s32 arg1, s32 arg2) {
    extern s16 actor_atan2_xz(s16, s16, s16, s16);
    extern void em_util_reset_local_rot_mtx(Work *);
    extern s32 skelanim_step_mtx_keyframe(Work *, s32, s32, s32);

    switch (arg0->f04.b.b2) {
    case 0:
        arg0->f1E8 = 0x03000000;
        arg0->f2BC = 0;
        arg0->f2CE = 0;
        arg0->f1E2 = 0;
        arg0->f2C8 |= 2;
        arg0->f04.b.b2++;
    case 1:
        skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x1000);
        if (arg0->f2B5 == 2 || (arg0->f2C4 = licker_sense_target_floor(arg0)) != 0) {
            arg0->f2CE = 5;
            arg0->f1E8 = 0x12000000;
            arg0->f1F4 = -1;
            arg0->f04.b.b2++;
        }
        break;
    case 2:
        arg0->f1E2 += 0x48;
        arg0->f2C += arg0->f1E2;
        if (skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x1000) != 0) {
            arg0->f1E8 = 0x13000000;
            arg0->f04.b.b2++;
        }
        break;
    case 3:
        {
            SVECTOR sv = k_licker_ceiling_drop_vec;
            arg0->f2C += 0xA8C;
            camutil_rotate_vec_y_mtx(arg0->f66, arg0->f70, &sv, &sv);
            g_game_state.f18288->f66 = (actor_atan2_xz(0, 0, sv.vx, sv.vz) + 0x100) & 0xC00;
            em_util_reset_local_rot_mtx(arg0);
            arg0->f04.b.b2++;
        }
    case 4:
        arg0->f1E8 = 0x13000000;
        arg0->f1E2 += 0x48;
        arg0->f2C += arg0->f1E2;
        skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x1000);
        if (arg0->f2C + arg0->f1E2 + 0x48 >= 0) {
            arg0->f1E8 = 0x13000000;
            arg0->f04.b.b2++;
        }
        break;
    case 5:
        arg0->f2CE = 4;
        arg0->f2C = 0;
        if (skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x1000) != 0) {
            arg0->f04.w = 0x01000000;
        }
        break;
    }
    arg0->f1F4++;
}

void licker_state_wall_descend(EnemyWork *arg0, s32 arg1, s32 arg2) {
    extern void em_util_reset_local_rot_mtx(void *);
    extern s32 skelanim_step_mtx_keyframe(void *, s32, s32, s32);

    s32 diff;
    s32 abs_diff;

    switch (*((u8 *)arg0 + 6)) {
    case 0:
        arg0->f1F4 = 0;
        arg0->f1F6 = 0;
        arg0->f00 |= 0xC;
        arg0->f26F |= 0x80;
        diff = arg0->f207 - arg0->f206;
        abs_diff = diff < 0 ? -diff : diff;
        if (abs_diff >= 2) {
            diff /= -3;
        }
        if (arg0->f2C >= arg0->f25E - 0x903) {
            if (arg0->f2C > arg0->f25E - 0x631 || arg0->f2C < arg0->f25E - 0x66D) {
                s32 tmp = (u16)arg0->f2C + 0x64F;
                arg0->f1F6 = arg0->f25E - tmp;
                arg0->f1E2 = arg0->f1F6 / 22;
            } else {
                arg0->f1E2 = 0;
                arg0->f2C = arg0->f25E - 0x64F;
            }
            arg0->f1E8 = (diff < 0 ? 0x1A000000 : 0x0C000000) | 0xF00;
            *((u8 *)arg0 + 6) += 1;
        } else {
            arg0->f1E8 = 0x1B000F00;
            if (diff < 0) {
                arg0->f1F6 = 1;
            }
            *((u8 *)arg0 + 6) = 3;
            licker_set_floor_hitboxes(arg0);
            goto case_3;
        }
    case 1:
        if ((u16)(arg0->f1F6 + 0x14) >= 0x29U) {
            arg0->f1F6 -= arg0->f1E2;
            arg0->f2C += arg0->f1E2;
        }
        if (skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x100) != 0) {
            SVec sp10 = k_licker_wall_descend_vec;
            camutil_rotate_vec_y(arg0->f207 << 10, &sp10, &sp10);
            arg0->f28 += sp10.x;
            arg0->f30 += sp10.z;
            arg0->f2C = 0;
            em_util_reset_local_rot_mtx(arg0);
            arg0->f2BC = 0;
            arg0->f66 = arg0->f206 << 10;
            *((u8 *)arg0 + 6) += 1;
        }
        break;
    case 2:
        *((s8 *)arg0 + 0x1E9) = 0;
        em_util_step_anim_sec_move_xz(arg0, 3, 3, 0);
        arg0->f2CE = 4;
        arg0->f2C8 |= 2;
        arg0->f1F4++;
        arg0->f00 &= ~0xC;
        arg0->f26F &= 0x7F;
        if (arg0->f1F4 >= 4) {
            arg0->f04 = 0x010E0000;
        }
        break;
    case 3:
    case_3:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        if (skelanim_step_mtx_keyframe(arg0, arg1, arg2, (arg0->f1F6 << 16) | 0x100) != 0) {
            *((u8 *)arg0 + 6) = 0;
        }
        if (arg0->f1F6 != 0) {
            actor_apply_surface_vel(arg0, 0x800, 0);
        } else {
            actor_apply_surface_vel(arg0, 0, 0);
        }
        break;
    }
}

void licker_state_combat_select(u8 *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_atan2_xz();

    s32 a_zone;
    u32 d_zone;

    if (*(s16 *)(*(u8 **)(arg0 + 0x2C4) + 0x1F2) < 0 || *(u8 *)(arg0 + 4) == 7) {
        *(s32 *)(arg0 + 4) = 0x010E0000;
    } else if ((*(u16 *)(arg0 + 0x1AA) & 0x10) && *(s16 *)(arg0 + 0x1F2) < 0x32 && !(actor_rand_u8() & 3)) {
        *(s32 *)(arg0 + 4) = 0x01010000;
    } else {
        u8 *tgt = *(u8 **)(arg0 + 0x2C4);
        s16 ang = (actor_atan2_xz(*(s16 *)(arg0 + 0x2A), *(s16 *)(arg0 + 0x32), *(s16 *)(tgt + 0x2A), *(s16 *)(tgt + 0x32)) - *(u16 *)(arg0 + 0x66)) & 0xFFF;

        if (ang >= 0x801) {
            ang = 0x1000 - ang;
        }
        a_zone = em_util_classify_range_4(ang, 0x100, 0x200, 0x600);
        d_zone = em_util_classify_range_4(*(s32 *)(arg0 + 0x28C), 0x9C4, 0x1194, 0x1964);
        switch (d_zone) {
        case 0:
            switch ((s16)a_zone) {
            case 0:
                if (*(u8 *)(arg0 + 0x2CA) != 0) {
                    *(s32 *)(arg0 + 4) = 0x01060000;
                } else if (actor_rand_u8() & 3) {
                    *(s32 *)(arg0 + 4) = 0x01060000;
                } else {
                    *(s32 *)(arg0 + 4) = 0x01090000;
                }
                break;
            case 1:
                if (*(u8 *)(arg0 + 0x2CA) != 0) {
                    *(s32 *)(arg0 + 4) = 0x01060000;
                } else if (actor_rand_u8() & 3) {
                    *(s32 *)(arg0 + 4) = 0x01060000;
                } else {
                    *(s32 *)(arg0 + 4) = 0x01090000;
                }
                break;
            case 2:
            case 3:
                if (*(u8 *)(arg0 + 0x2CA) != 0) {
                    *(s32 *)(arg0 + 4) = 0x01060000;
                } else if (actor_rand_u8() & 3) {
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
                        if ((actor_rand_u8() & 7) < 3U) {
                            *(s32 *)(arg0 + 4) = 0x010A0000;
                        } else if (actor_rand_u8() & 2) {
                            *(s32 *)(arg0 + 4) = 0x01130000;
                        } else {
                            *(s32 *)(arg0 + 4) = 0x01080000;
                        }
                    }
                    if (*(s16 *)(*(u8 **)(arg0 + 0x2C4) + 0x1F2) < 0x64) {
                        if ((actor_rand_u8() & 7) < 2U) {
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
                } else if (actor_rand_u8() & 1) {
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
                        if ((actor_rand_u8() & 7) < 5U) {
                            *(s32 *)(arg0 + 4) = 0x010A0000;
                        } else {
                            *(s32 *)(arg0 + 4) = 0x01130000;
                        }
                    }
                    if (*(s16 *)(*(u8 **)(arg0 + 0x2C4) + 0x1F2) < 0x64) {
                        if ((actor_rand_u8() & 7) < 2U) {
                            *(s32 *)(arg0 + 4) = 0x010A0000;
                        } else {
                            *(s32 *)(arg0 + 4) = 0x01130000;
                        }
                    }
                }
                break;
            case 1:
                if (actor_rand_u8() & 3) {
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
                        if ((actor_rand_u8() & 7) < 5U) {
                            *(s32 *)(arg0 + 4) = 0x010A0000;
                        } else {
                            *(s32 *)(arg0 + 4) = 0x01140000;
                        }
                    }
                    if (*(s16 *)(*(u8 **)(arg0 + 0x2C4) + 0x1F2) < 0x64) {
                        if ((actor_rand_u8() & 7) < 2U) {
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
        k_licker_ai_state_tbl[*(u8 *)(arg0 + 5)](arg0, arg1, arg2);
    }
    *(u16 *)(arg0 + 0x2C8) &= 0xFFFE;
}

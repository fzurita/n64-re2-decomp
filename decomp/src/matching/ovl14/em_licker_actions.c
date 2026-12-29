/* Merged Pure-C TU: ovl14/ovl14_mod_02 (12 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

typedef struct {
    u8 pad00[4];
    union {
        s32 w;
        struct {
            u16 h0;
            u16 h2;
        } h;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f04;
    u8 pad08[0x1E0];
    s32 f1E8;
    u8 pad1EC[0xC9];
    u8 f2B5;
    u8 pad2B6[0xE];
    s32 f2C4;
    u16 f2C8;
    u8 pad2CA[2];
    s8 f2CC;
    u8 pad2CD;
    s8 f2CE;
} Work;
typedef union {
    u32 w;
    struct {
        u8 f0;
        u8 f1;
        u8 f2;
        u8 f3;
    } b;
} U32Parts;
typedef struct SubWork {
    u8 pad0[0x28];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x1BE];
    s16 f1F2;
} SubWork;
typedef struct {
    /* 0x000 */ u32 f00;
    /* 0x004 */ U32Parts f04;
    /* 0x008 */ u8 pad08[0x1E0];
    /* 0x1E8 */ U32Parts f1E8;
    /* 0x1EC */ u8 pad1EC[0xA0];
    /* 0x28C */ u32 f28C;
    /* 0x290 */ u8 pad290[0x34];
    /* 0x2C4 */ SubWork *f2C4;
    /* 0x2C8 */ u16 f2C8;
    /* 0x2CA */ u8 f2CA;
    /* 0x2CB */ u8 pad2CB[0x3];
    /* 0x2CE */ u8 f2CE;
} Work_u5;
typedef struct {
    s16 x, y, z, pad;
} SVec;
typedef struct EnemyWork EnemyWork;
struct EnemyWork {
    u32 f00;
    union {
        u32 word;
        struct {
            u8 f04;
            u8 f05;
            union {
                s16 half;
                struct {
                    u8 f06;
                    u8 f07;
                } b;
            } s;
        } p;
    } f04;
    u8 pad08[4];
    u8 f0C;
    u8 pad0D[0x1B];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x1B4];
    u32 f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    u8 pad1F6[0x3E];
    u8 *f234;
    u8 pad238[0x18];
    EnemyWork *f250;
    u8 pad254[0x1B];
    u8 f26F;
    u8 pad270[0x1C];
    u32 f28C;
    u8 pad290[0x26];
    u8 f2B6;
    u8 pad2B7[0xD];
    EnemyWork *f2C4;
    u16 f2C8;
    s8 f2CA;
    u8 pad2CB[3];
    s8 f2CE;
};
typedef struct {
    u8 pad0[4];
    union {
        u32 word;
        struct {
            u8 f04;
            u8 f05;
            union {
                s16 half;
                struct {
                    u8 f06;
                    u8 f07;
                } b;
            } s;
        } p;
    } f04;
    u8 pad08[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
} PlayerWork;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;
typedef struct {
    u8 pad00[0x4E];
    u16 f4E;
    u8 pad50[2];
    u16 f52;
    u8 pad54[2];
    u16 f56;
} Part;
typedef struct Work_u7 Work_u7;
struct Work_u7 {
    u8 pad00[4];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f04;
    u8 pad08[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x1B4];
    s32 f1E8;
    u8 pad1EC[6];
    s16 f1F2;
    s16 f1F4;
    u8 pad1F6[0x3E];
    u8 *f234;
    u8 pad238[0x18];
    Work_u7 *f250;
    u8 pad254[0x1B];
    u8 f26F;
    u8 pad270[0x1C];
    u32 f28C;
    u8 pad290[0x34];
    Work_u7 *f2C4;
    u16 f2C8;
    s8 f2CA;
    u8 pad2CB[3];
    s8 f2CE;
};

extern SVec k_licker_tongue_offset_vec;
extern u16 k_licker_tongue_range_tbl[];
extern s32 g_licker_active_tongue_id[1];
extern s32 k_gte_identity_mtx;

extern s32 actor_rand_u8(void);
extern s32 gte_sqrt_u32();
extern void pad_rumble_add_small(s32, s32);
extern void pad_rumble_add_ramp(s32, s32, s32, s32);
extern void sndmgr_queue_actor_sfx(s32, void *);
extern s32 licker_sense_target_alert();

void licker_state_patrol_crawl(Work *arg0, s32 arg1, s32 arg2) {
    extern void actor_apply_local_vel_xz(Work *, s32);
    extern void actor_apply_surface_vel(Work *, s32, s32);
    extern void actor_extract_anim_root_delta(Work *, s32, s32, s32);
    extern s32 skelanim_step_mtx_keyframe(Work *, s32, s32, s32);
    extern s32 licker_sense_target_floor(Work *);
    extern void licker_avoid_wall_obstacle(Work *, s32, s32);

    arg0->f2CE = 4;
    arg0->f2C4 = licker_sense_target_floor(arg0);
    if (arg0->f2C4 != 0) {
        switch (arg0->f2B5) {
        case 1:
            arg0->f04.w = 0x010E0000;
            break;
        case 2:
            arg0->f04.w = 0x010F0000;
            break;
        }
        return;
    }

    switch (arg0->f04.b.b2) {
    case 0:
    case 3:
        arg0->f1E8 = 0x03002F00;
        arg0->f2CC = 0;
        arg0->f2C8 |= 2;
        if (++arg0->f04.b.b3 >= 2) {
            arg0->f04.h.h2 = 0x400;
            goto L_to_4;
        }
        arg0->f04.b.b2 = 1;
    case 1:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        if (skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x55) != 0) {
            arg0->f04.b.b2 = 3;
        }
        actor_apply_local_vel_xz(arg0, 0);
        break;
    case 2:
        arg0->f04.b.b2 += skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x10400);
        break;
    L_to_4:
        arg0->f1E8 = 0x01001F00;
    case 4:
        licker_avoid_wall_obstacle(arg0, 0xC, 0);
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        if (skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x80) != 0) {
            if ((actor_rand_u8() & 3) == 0) {
                arg0->f04.h.h2 = 0;
            }
        }
        actor_apply_surface_vel(arg0, 0, 0);
        break;
    }
}

void licker_state_turn_to_target(void *arg0, s32 arg1, s32 arg2) {
    extern void actor_apply_surface_vel();
    extern void actor_turn_toward_xz();
    extern void actor_extract_anim_root_delta();
    extern s32 skelanim_step_mtx_keyframe();

    SubWork *target;

    switch (*(u8 *)((u8 *)arg0 + 6)) {
    case 0:
        *(s32 *)((u8 *)arg0 + 0x1E8) = 0x02000F00;
        *(s8 *)((u8 *)arg0 + 0x2CE) = 3;
        *(u8 *)((u8 *)arg0 + 6) = 1;
        *(u16 *)((u8 *)arg0 + 0x2C8) &= ~2;
    case 1:
        target = *(SubWork **)((u8 *)arg0 + 0x2C4);
        actor_turn_toward_xz(arg0, target->f28, target->f30, 0x60);
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        *(s16 *)((u8 *)arg0 + 0x1E0) /= 4;
        *(s16 *)((u8 *)arg0 + 0x1E4) /= 4;
        *(u8 *)((u8 *)arg0 + 6) += skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x100);
        actor_apply_surface_vel(arg0, 0, 0);
        break;
    case 2:
        *(s32 *)((u8 *)arg0 + 0x1E8) = 0x04000F00;
        *(s16 *)((u8 *)arg0 + 6) = 0x300;
    case 3:
        *(u8 *)((u8 *)arg0 + 7) += 1;
        skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x100);
        if (*(u8 *)((u8 *)arg0 + 7) >= 5) {
            *(s32 *)((u8 *)arg0 + 4) = 0x010F0000;
        }
        break;
    }
}

void licker_state_crouch_ready(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_turn_toward_xz();
    extern s32 skelanim_step_mtx_keyframe();

    u8 temp_v1;
    void *temp_v0;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {                              
    case 0:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x06000F00;
        (*(s8 *)((s8 *)(arg0) + (0x2CE))) = 4;
        (*(u16 *)((s8 *)(arg0) + (0x2C8))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x2C8))) | 2);
        (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + 1);
        
    case 1:
        temp_v0 = (*(s32 **)((s8 *)(arg0) + (0x2C4)));
        if (temp_v0 != NULL) {
            actor_turn_toward_xz(arg0, (*(s32 *)((s8 *)(temp_v0) + (0x28))), (*(s32 *)((s8 *)(temp_v0) + (0x30))), 0x20);
        }
        if (skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x10100) != 0) {
            (*(s8 *)((s8 *)(arg0) + (0x2CE))) = 3;
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x01050000;
            (*(u16 *)((s8 *)(arg0) + (0x2C8))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x2C8))) & 0xFFFD);
        }
        return;
    }
}

void licker_state_relax_to_patrol(void *arg0, s32 arg1, s32 arg2) {
    extern s32 skelanim_step_mtx_keyframe();

    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {                              
    case 0:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x05000F00;
        (*(s8 *)((s8 *)(arg0) + (0x2CE))) = 4;
        (*(u16 *)((s8 *)(arg0) + (0x2C8))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x2C8))) | 2);
        (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + 1);
        
    case 1:
        if (skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x100) != 0) {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x01000000;
        }
        return;
    }
}

void licker_state_rush_chase(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_apply_local_vel_xz();
    extern s32 actor_calc_turn_step_xz();
    extern s32 skelanim_step_mtx_keyframe();
    extern s32 licker_sense_target_floor();

    s32 temp_lo;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 var_s1;
    u8 temp_v1;
    void *temp_a0;
    void *temp_v0;
    void *temp_v0_4;
    void *temp_v0_5;

    ; 
    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {                              
    case 0:
        if ((*(s32 **)((s8 *)(arg0) + (0x2C4))) != NULL) {
            (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x02000F00;
            (*(s8 *)((s8 *)(arg0) + (0x2CE))) = 3;
            (*(u8 *)((s8 *)(arg0) + (6))) = 2U;
            (*(u16 *)((s8 *)(arg0) + (0x2C8))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x2C8))) & 0xFFFD);
            goto chase_active;
        }
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x04000F00;
        (*(s8 *)((s8 *)(arg0) + (0x2CE))) = 3;
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(u16 *)((s8 *)(arg0) + (0x2C8))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x2C8))) & 0xFFFD);
search_target:
        (*(s32 **)((s8 *)(arg0) + (0x2C4))) = licker_sense_target_floor(arg0);
        (*(u8 *)((s8 *)(arg0) + (7))) = (u8) ((*(u8 *)((s8 *)(arg0) + (7))) + 1);
        skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x100);
        if ((*(s32 **)((s8 *)(arg0) + (0x2C4))) == NULL) {
            if ((u8) (*(u8 *)((s8 *)(arg0) + (7))) >= 0x79U) {
                (*(s32 *)((s8 *)(arg0) + (4))) = 0x01040000;
                (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x02000F00;
                return;
            }
        } else {
            (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x02000F00;
            (*(u8 *)((s8 *)(arg0) + (6))) = 2U;
chase_active:
            temp_v0 = (*(s32 **)((s8 *)(arg0) + (0x2C4)));
            if (actor_calc_turn_step_xz(arg0, (*(s32 *)((s8 *)(temp_v0) + (0x28))), (*(s32 *)((s8 *)(temp_v0) + (0x30))), 0x200) == 0) {
                temp_a0 = (*(s32 **)((s8 *)(arg0) + (0x2C4)));
                temp_v0_2 = (*(s32 *)((s8 *)(temp_a0) + (0x28))) - (*(s32 *)((s8 *)(arg0) + (0x28)));
                temp_lo = temp_v0_2 * temp_v0_2;
                temp_v0_3 = (*(s32 *)((s8 *)(temp_a0) + (0x30))) - (*(s32 *)((s8 *)(arg0) + (0x30)));
                if (gte_sqrt_u32(temp_lo + (temp_v0_3 * temp_v0_3)) < 0xFA0) {
                    temp_v0_4 = (*(s32 **)((s8 *)(arg0) + (0x2C4)));
                    var_s1 = actor_calc_turn_step_xz(arg0, (*(s32 *)((s8 *)(temp_v0_4) + (0x28))), (*(s32 *)((s8 *)(temp_v0_4) + (0x30))), 0x40);
                } else {
                    temp_v0_5 = (*(s32 **)((s8 *)(arg0) + (0x2C4)));
                    var_s1 = actor_calc_turn_step_xz(arg0, (*(s32 *)((s8 *)(temp_v0_5) + (0x28))), (*(s32 *)((s8 *)(temp_v0_5) + (0x30))), 0x10);
                    (*(u8 *)((s8 *)(arg0) + (7))) = (u8) ((*(u8 *)((s8 *)(arg0) + (7))) + 1);
                }
                (*(s16 *)((s8 *)(arg0) + (0x1E0))) = -0x28;
                (*(s16 *)((s8 *)(arg0) + (0x1E4))) = 0;
                (*(u16 *)((s8 *)(arg0) + (0x66))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x66))) + var_s1);
                actor_apply_local_vel_xz(arg0, 0);
            } else {
                (*(s32 *)((s8 *)(arg0) + (4))) = 0x01130000;
            }
            skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x100);
            if ((var_s1 << 0x10) == 0) {
                (*(s32 *)((s8 *)(arg0) + (4))) = 0x01020000;
            }
            if ((u8) (*(u8 *)((s8 *)(arg0) + (7))) >= 0x21U) {
                (*(s32 *)((s8 *)(arg0) + (4))) = 0x01050000;
            }
            return;
        }
        break;
    case 1:
        goto search_target;
    case 2:
        goto chase_active;
    }
}

void licker_state_stalk_approach(Work_u5 *arg0, s32 arg1, s32 arg2) {
    extern void actor_apply_local_vel_xz(Work_u5 *, s32);
    extern s32 actor_calc_turn_step_xz(Work_u5 *, s32, s32, s32);
    extern void actor_extract_anim_root_delta(Work_u5 *, s32, s32, s32);
    extern void skelanim_step_mtx_keyframe(Work_u5 *, s32, s32, s32);

    switch (arg0->f04.b.f2) {
    case 0:
        arg0->f1E8.w = 0x01000F00;
        arg0->f2CE = 4;
        arg0->f2C8 |= 2;
        arg0->f04.b.f2++;
    case 1:
        if (arg0->f2CA == 0 && arg0->f28C < 0x7D0U) {
            if (actor_calc_turn_step_xz(arg0, arg0->f2C4->f28, arg0->f2C4->f30, 0x300) == 0) {
                arg0->f04.w = 0x01090000;
            } else {
                arg0->f04.w = 0x01020000;
            }
            break;
        }
        if (arg0->f28C >= 0xFA1U) {
            if (arg0->f2C4->f1F2 >= 0x64) {
                if ((u32)(actor_rand_u8() & 7) < 3U) {
                    arg0->f04.w = 0x010A0000;
                } else if (actor_rand_u8() & 2) {
                    arg0->f04.w = 0x01140000;
                } else {
                    arg0->f04.w = 0x01080000;
                }
            }
            if (arg0->f2C4->f1F2 < 0x64) {
                if ((u32)(actor_rand_u8() & 7) < 2U) {
                    arg0->f04.w = 0x010A0000;
                } else {
                    arg0->f04.w = 0x01140000;
                }
            }
        }
        actor_extract_anim_root_delta(arg0, arg1, arg2, 1);
        actor_apply_local_vel_xz(arg0, 0);
        skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x10100);
        if (arg0->f1E8.b.f1 == 0x2E) {
            arg0->f04.w = 0x010F0000;
        }
        break;
    }
}

void licker_state_tongue_attack(EnemyWork *arg0, s32 arg1, s32 arg2) {
    extern void actor_apply_local_vel_xz(void *, s32);
    extern void actor_turn_toward_xz(void *, s32, s32, s32);
    extern s16 actor_calc_turn_step_xz(void *, s32, s32, s32);
    extern u32 actor_same_facing_hemi(void *, void *);
    extern void actor_extract_anim_root_delta(void *, s32, s32, s32);
    extern u32 em_util_step_anim_secondary(void *, s32, s32, s32);
    extern void esp_spawn_basic(s32, s32, void *, SVec *);
    extern u32 pl_apply_damage(s32, s32);
    extern s32 skelanim_step_mtx_keyframe(void *, s32, s32, s32);
    extern PlayerWork g_player_actor;

    SVec sp10 = k_licker_tongue_offset_vec;
    u8 *p234 = arg0->f234 + 0xD38;
    u8 cnt;
    u32 c8;
    u32 e8;

    switch (*((u8 *)arg0 + 6)) {
    case 0:
        *((u8 *)arg0 + 7) = 0;
        if (arg0->f2C8 & 2) {
            actor_turn_toward_xz(arg0, arg0->f2C4->f28, arg0->f2C4->f30, 0x10);
            *((u8 *)arg0 + 6) += em_util_step_anim_secondary(arg0, 6, 0xF, 1);
            break;
        }
        *((u8 *)arg0 + 6) += 1;
    case 1:
        if (g_licker_active_tongue_id[0] == 0) {
            e8 = 0x07000300;
            arg0->f1F4 = 0;
            g_licker_active_tongue_id[0] = arg0->f0C;
            c8 = arg0->f2C8;
            arg0->f2B6 = 1;
            arg0->f2CE = 3;
            arg0->f1E8 = e8;
            arg0->f04.p.s.half = 0x200;
            c8 &= 0xFFFD;
            arg0->f2C8 = c8;
        } else {
            arg0->f04.word = 0x010F0000;
            break;
        }
    case 2:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        actor_turn_toward_xz(arg0, arg0->f2C4->f28, arg0->f2C4->f30, 8);
        if (skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x400) != 0) {
            *((u8 *)arg0 + 6) += 1;
        }
        actor_apply_local_vel_xz(arg0, 0);
        if (*((u8 *)arg0 + 0x1E9) == 0x11) {
            esp_spawn_basic(0x141800, 0, p234 + 0x38, &sp10);
            sndmgr_queue_actor_sfx(5, arg0);
        }
        break;
    case 3:
        if (arg0->f2B6 == 0) {
            arg0->f04.word = 0x010F0000;
        }
        break;
    }

    cnt = (*((u8 *)arg0 + 7))++;
    if ((u8)(cnt - 0x11) < 8 && arg0->f1F4 == 0 && arg0->f2C4->f26F == 0 &&
        actor_calc_turn_step_xz(arg0, arg0->f2C4->f28, arg0->f2C4->f30, 0x100) == 0 &&
        arg0->f28C < k_licker_tongue_range_tbl[*((u8 *)arg0 + 7) - 0x11]) {
        arg0->f2C4->f250 = arg0;
        arg0->f2C4->f04.word = 0x02000000;
        *((u8 *)arg0->f2C4 + 5) += actor_same_facing_hemi(arg0, &g_player_actor);
        pad_rumble_add_small(3, 0);
        pad_rumble_add_ramp(4, 0xFF, 0x32, 2);
        pad_rumble_add_ramp(0xA, 0x8C, 0x32, 2);
        if (pl_apply_damage(0x19, 0) & 2) {
            g_player_actor.f04.word = 0x03000000;
        }
        arg0->f2CA = 0x28;
        arg0->f1F4 = 1;
    }
    if (((u32)arg0 << 1) & 1U) {
        c8 = arg0->f2C8;
        arg0->f2C8 = c8;
    }
    if (((u32)arg0 << 1) & 1U) {
        e8 = arg0->f1E8;
        arg0->f1E8 = e8;
    }

}

void licker_state_claw_slash(Work_u7 *arg0, s32 arg1, s32 arg2) {
    extern void actor_apply_local_vel_xz(Work_u7 *, s32);
    extern void actor_turn_toward_xz(Work_u7 *, s32, s32, s32);
    extern s16 actor_calc_turn_step_xz(Work_u7 *, s32, s32, s32);
    extern s32 actor_same_facing_hemi(Work_u7 *, Work_u7 *);
    extern void actor_extract_anim_root_delta(Work_u7 *, s32, s32, s32);
    extern s32 em_util_step_anim_secondary(Work_u7 *, s32, s32, s32);
    extern void esp_spawn_basic(s32, s32, void *, SVECTOR *);
    extern s32 pl_apply_damage(s32, s32);
    extern s32 skelanim_step_mtx_keyframe(Work_u7 *, s32, s32, s32);
    extern Work_u7 g_player_actor;

    SVECTOR sv;
    Part *part = (Part *)(arg0->f234 + 0x1318);
    u8 t;
    Work_u7 *tgt;

    switch (arg0->f04.b.b2) {
    case 0:
        arg0->f04.b.b3 = 0;
        if (!(arg0->f2C8 & 2)) {
            arg0->f04.b.b2 += em_util_step_anim_secondary(arg0, 6, 0xF, 0);
            break;
        }
        arg0->f04.b.b2++;
    case 1:
        arg0->f1E8 = 0x15000300;
        arg0->f2CE = 4;
        arg0->f1F4 = 0;
        arg0->f2C8 |= 2;
        arg0->f04.b.b2++;
    case 2:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        actor_turn_toward_xz(arg0, arg0->f2C4->f28, arg0->f2C4->f30, 8);
        if (skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x400) != 0) {
            arg0->f04.w = 0x010F0000;
        }
        actor_apply_local_vel_xz(arg0, 0);
        t = arg0->f04.b.b3++;
        tgt = arg0->f2C4;
        if (tgt->f26F == 0 && arg0->f1F4 == 0 && (u8)(t - 1) < 5 &&
            actor_calc_turn_step_xz(arg0, tgt->f28, tgt->f30, 0x154) == 0 &&
            arg0->f28C < 0xAF0U) {
            if (arg0->f2C4->f1F2 >= 0) {
                arg0->f2C4->f250 = arg0;
                arg0->f2C4->f04.w = 0x02000000;
                arg0->f2C4->f04.b.b1 += actor_same_facing_hemi(arg0, &g_player_actor);
                sv.vx = part->f4E;
                sv.vy = part->f52 + 0xC8;
                sv.vz = part->f56;
                esp_spawn_basic(0x2400, 0, &k_gte_identity_mtx, &sv);
                pad_rumble_add_small(5, 0);
                pad_rumble_add_ramp(0xB, 0xC8, 0x28, 3);
                if (pl_apply_damage(0xF, 0) & 2) {
                    g_player_actor.f04.w = 0x03000000;
                }
                arg0->f2CA = 0x28;
                arg0->f1F4 = 1;
            }
        }
        break;
    }
}

void licker_state_circle_strafe(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_apply_surface_vel();
    extern s32 actor_turn_toward_xz();
    extern s32 actor_extract_anim_root_delta();
    extern s32 skelanim_step_mtx_keyframe();

    void *v0;
    u32 dist;

    switch (*(u8 *)((s8 *)arg0 + 6)) {
    case 0:
        *(s32 *)((s8 *)arg0 + 0x1E8) = 0x06050300;
        *(s8 *)((s8 *)arg0 + 0x2CE) = 4;
        *(s16 *)((s8 *)arg0 + 6) = 0x100;
        *(u16 *)((s8 *)arg0 + 0x2C8) |= 2;
    case 1:
        if (skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x400) != 0) {
            *(s32 *)((s8 *)arg0 + 0x1E8) = 0;
            *(s16 *)((s8 *)arg0 + 6) = 0x200;
        }
        v0 = *(void **)((s8 *)arg0 + 0x2C4);
        actor_turn_toward_xz(arg0, *(s32 *)((s8 *)v0 + 0x28), *(s32 *)((s8 *)v0 + 0x30), 0x40);
        break;
    case 2:
        if (*(u32 *)((s8 *)arg0 + 0x28C) < 0x9C4U) {
            *(s32 *)((s8 *)arg0 + 4) = 0x010F0000;
        }
        v0 = *(void **)((s8 *)arg0 + 0x2C4);
        actor_turn_toward_xz(arg0, *(s32 *)((s8 *)v0 + 0x28), *(s32 *)((s8 *)v0 + 0x30), 0x40);
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        if (skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x1000) != 0) {
            dist = *(u32 *)((s8 *)arg0 + 0x28C);
            if (dist >= 0x1F41U) {
                *(s8 *)((s8 *)arg0 + 0x2B5) = 1;
                *(s32 *)((s8 *)arg0 + 4) = 0x01000000;
                return;
            }
            if (dist < 0x7D0U) {
                *(s32 *)((s8 *)arg0 + 4) = 0x010F0000;
            } else {
                if (actor_rand_u8() & 3) {
                    *(s16 *)((s8 *)arg0 + 6) = 0x200;
                } else {
                    *(s32 *)((s8 *)arg0 + 0x1E8) = 0;
                    *(s16 *)((s8 *)arg0 + 6) = 0x200;
                }
            }
        }
        actor_apply_surface_vel(arg0, 0, 0);
        break;
    case 3:
        *(u8 *)((s8 *)arg0 + 7) += 1;
        if (*(u8 *)((s8 *)arg0 + 7) >= 6U) {
            *(s32 *)((s8 *)arg0 + 0x1E8) = 0;
            *(s16 *)((s8 *)arg0 + 6) = 0x200;
        }
        break;
    }
}

void licker_state_listen_alert(s32 arg0, s32 arg1, s32 arg2) {
    extern s32 skelanim_step_mtx_keyframe();

    s32 var_v0;
    u8 temp_v0;
    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {
    case 0:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x04000F00;
        (*(s8 *)((s8 *)(arg0) + (0x2CE))) = 3;
        (*(s16 *)((s8 *)(arg0) + (6))) = 0x100;
        (*(s16 *)((s8 *)(arg0) + (0x1F4))) = 0;
        (*(u16 *)((s8 *)(arg0) + (0x2C8))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x2C8))) & 0xFFFD);
    case 1:
        if (skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x100) != 0) {
            (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x04000300;
            (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + 1);
        }
        break;
    case 2:
        if (skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x400) != 0) {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x01040000;
        }
        break;
    }
    temp_v0 = (*(u8 *)((s8 *)(arg0) + (7))) + 1;
    (*(u8 *)((s8 *)(arg0) + (7))) = temp_v0;
    if ((u32) temp_v0 >= 0xBU) {
        var_v0 = licker_sense_target_alert(arg0);
        (*(s32 *)((s8 *)(arg0) + (0x2C4))) = var_v0;
        if (var_v0 != 0) {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x010F0000;
        }
    }
}

void licker_state_reposition_crawl(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_apply_local_vel_xz();
    extern s32 actor_turn_toward_xz();
    extern s32 actor_extract_anim_root_delta();
    extern s32 skelanim_step_mtx_keyframe();

    s32 var_v0;
    u32 temp_v1_2;
    u8 temp_v1;
    void *temp_v0;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {                              
    case 0:
        (*(s8 *)((s8 *)(arg0) + (0x2CE))) = 4;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x01000F00;
        (*(u16 *)((s8 *)(arg0) + (0x2C8))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x2C8))) | 2);
        (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + 1);
        
    case 1:
        temp_v0 = (*(s32 **)((s8 *)(arg0) + (0x2C4)));
        actor_turn_toward_xz(arg0, (*(s32 *)((s8 *)(temp_v0) + (0x28))), (*(s32 *)((s8 *)(temp_v0) + (0x30))), 0x10);
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        actor_apply_local_vel_xz(arg0, 0);
        if (skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x100) != 0) {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x010F0000;
        }
        temp_v1_2 = (*(u32 *)((s8 *)(arg0) + (0x28C)));
        if (temp_v1_2 > 0xFA0U) {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x01140000;
        } else if (((*(u8 *)((s8 *)(arg0) + (0x2CA))) == 0) && (temp_v1_2 < 0x7D0U)) {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x01090000;
        }
        return;
    }
}

void licker_state_evade_retreat(void *arg0, s32 arg1, s32 arg2) {
    extern void actor_apply_local_vel_xz();
    extern void actor_turn_toward_xz();
    extern void actor_extract_anim_root_delta();
    extern void skelanim_step_mtx_keyframe();
    extern void licker_avoid_wall_obstacle();

    SubWork *target;

    switch (*(u8 *)((u8 *)arg0 + 6)) {
    case 0:
        *(s8 *)((u8 *)arg0 + 0x2CE) = 4;
        *(s32 *)((u8 *)arg0 + 0x1E8) = 0x1E000F00;
        *(s16 *)((u8 *)arg0 + 0x1F4) = 0;
        *(s16 *)((u8 *)arg0 + 0x1F6) = 0;
        *(s8 *)((u8 *)arg0 + 0x2CC) = 0;
        *(u16 *)((u8 *)arg0 + 0x2C8) |= 2;
        *(u8 *)((u8 *)arg0 + 6) += 1;
    case 1:
        if (*(s32 *)((u8 *)arg0 + 0x1AC) & 1) {
            *(s16 *)((u8 *)arg0 + 0x1F6) += 1;
        } else {
            *(s16 *)((u8 *)arg0 + 0x1F6) = 0;
        }
        if (*(s16 *)((u8 *)arg0 + 0x1F6) >= 6) {
            *(s16 *)((u8 *)arg0 + 0x1F4) += 1;
            if (*(s16 *)((u8 *)arg0 + 0x1F6) >= 0x15) {
                if (*(s16 *)((u8 *)arg0 + 0x1F6) == 0x15) {
                    *(s8 *)((u8 *)arg0 + 0x2CC) = 0;
                }
                licker_avoid_wall_obstacle(arg0, 0x32, 0);
            } else {
                actor_turn_toward_xz(arg0, *(s16 *)((u8 *)arg0 + 0x260), *(s16 *)((u8 *)arg0 + 0x262), 0x32);
            }
        } else {
            if (actor_rand_u8() & 2) {
                target = *(SubWork **)((u8 *)arg0 + 0x2C4);
                actor_turn_toward_xz(arg0, target->f28, target->f30, 0x32);
            } else {
                actor_turn_toward_xz(arg0, *(s16 *)((u8 *)arg0 + 0x260), *(s16 *)((u8 *)arg0 + 0x262), 0x32);
            }
        }
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x100);
        actor_apply_local_vel_xz(arg0, 0);
        if (++(*(s16 *)((u8 *)arg0 + 0x1F4)) >= 0xB4) {
            *(s32 *)((u8 *)arg0 + 4) = 0x01000000;
        } else if (*(u32 *)((u8 *)arg0 + 0x28C) < 0x898U) {
            *(s32 *)((u8 *)arg0 + 4) = 0x010F0000;
        }
        break;
    }
}

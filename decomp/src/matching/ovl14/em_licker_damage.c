/* Merged Pure-C TU: ovl14/ovl14_mod_06 (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;
typedef struct {
    u32 f00;
    union {
        u32 w;
        struct {
            u8 f04;
            u8 f05;
            u8 f06;
            u8 f07;
        } b;
    } st;
    u8 pad08[0x24];
    s32 f2C;
    u8 pad30[0x36];
    s16 f66;
    u8 pad68[0x8];
    s32 f70;
    u8 pad74[0x136];
    u16 f1AA;
    u8 pad1AC[0x36];
    s16 f1E2;
    u8 pad1E4[0x4];
    union {
        u32 w;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } f1E8;
    u8 pad1EC[0x84];
    s16 f270;
    u8 pad272[0x56];
    u16 f2C8;
    u8 pad2CA[0x4];
    u8 f2CE;
} Work;
typedef struct {
    u8 pad00[0x66];
    s16 f66;
} Player;
typedef struct {
    u8 pad[0x18288];
    Player *f18288;
} S_c76b0;
typedef struct {
    u8 pad0[6];
    u8 f6;
    u8 pad7[0x1E1];
    u8 f1E8;
    s8 f1E9;
    u8 pad1EA[0x86];
    s16 f270;
    u8 pad272[0x56];
    u16 f2C8;
} Obj_ovl14_80166810;
typedef struct {
    u32 f0;
    u8 f4;
    u8 f5;
    u8 pad6[6];
    u8 fC;
    u8 padD[0x261];
    u8 f26E;
    u8 pad26F[0x46];
    s8 f2B5;
    u8 pad2B6[0xE];
    void *f2C4;
    u16 f2C8;
    u8 f2CA;
    u8 f2CB;
} Enemy33;
typedef struct {
    u8 pad00[0x2C];
    s32 f2C;
    u8 pad30[0x22E];
    s16 f25E;
    u8 pad260[0xC];
    u16 f26C;
    s8 f26E;
    u8 pad26F[0x4D];
    s32 f2BC;
    u8 pad2C0[4];
    void *f2C4;
    u16 f2C8;
    u8 pad2CA;
    u8 f2CB;
} Work_u6;
typedef struct {
    u8 b[8];
} Entry8;
typedef struct Work_u9 Work_u9;
struct Work_u9 {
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
    u8 pad34[0x32];
    s16 f66;
    u8 pad68[0x178];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    s16 f1E6;
    s32 f1E8;
    u8 pad1EC[6];
    s16 f1F2;
    u8 pad1F4[0x78];
    u16 f26C;
    u8 pad26E[0x56];
    Work_u9 *f2C4;
    u16 f2C8;
    u8 pad2CA;
    u8 f2CB;
};
typedef struct {
    u8 raw[8];
} Entry8_u10;
typedef struct {
    u32 f00;
    u8 pad04[0x2];
    u8 f06;
    u8 f07;
    u8 pad08[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x32];
    s16 f66;
    u8 pad68[0x178];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    s16 f1E6;
    s32 f1E8;
    u8 pad1EC[0x6];
    s16 f1F2;
    s16 f1F4;
    u8 pad1F6[0x10];
    u8 f206;
    u8 f207;
    u8 pad208[0x67];
    u8 f26F;
    u8 pad270[0x4C];
    s32 f2BC;
    u8 pad2C0[0x8];
    u16 f2C8;
    u8 pad2CA[0x1];
    u8 f2CB;
    u8 pad2CC[0x2];
    s8 f2CE;
} Work_u10;
typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR_u11;
typedef struct {
    u8 raw[8];
} Entry8_u11;
typedef struct {
    u8 pad0[0x66];
    s16 f66;
} Target;
typedef struct {
    u8 pad0[0x6];
    u8 f06;
    u8 f07;
    u8 pad8[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x13C];
    s16 f170;
    s16 f172;
    u8 pad174[0x6C];
    SVECTOR_u11 f1E0;
    s32 f1E8;
    u8 pad1EC[0x6];
    s16 f1F2;
    s16 f1F4;
    u8 pad1F6[0x79];
    u8 f26F;
    u8 pad270[0x54];
    Target *f2C4;
    u16 f2C8;
    u8 pad2CA[0x1];
    u8 f2CB;
    u8 pad2CC[0x2];
    u8 f2CE;
    u8 pad2CF[0x7];
    s16 f2D6;
} Work_u11;
typedef struct {
    u32 f00;
    u8 f04;
    u8 f05;
    u8 f06;
    u8 f07;
    u8 pad08[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x3C];
    s32 f70;
    u8 pad74[0x16C];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    u8 pad1E6[2];
    s32 f1E8;
    u8 pad1EC[6];
    s16 f1F2;
    s16 f1F4;
    u8 pad1F6[0x68];
    s16 f25E;
    u8 pad260[0xF];
    u8 f26F;
    u8 pad270[0x4C];
    s32 f2BC;
    u8 pad2C0[8];
    u16 f2C8;
    u8 pad2CA;
    u8 f2CB;
    u8 pad2CC[2];
    s8 f2CE;
} Work14;
typedef struct {
    u8 pad0[0x1E9];
    u8 f1E9;
} Work14Alt;
typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR_u14;
typedef struct {
    s32 a, b;
} Entry8_u14;
typedef struct Work_u14_2 Work_u14_2;
struct Work_u14_2 {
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
    u8 pad34[0x32];
    s16 f66;
    u8 pad68[0x178];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    u8 pad1E6[2];
    s32 f1E8;
    u8 pad1EC[6];
    s16 f1F2;
    u8 pad1F4[0x78];
    u16 f26C;
    u8 pad26E[0x56];
    Work_u14_2 *f2C4;
    u16 f2C8;
    u8 pad2CA;
    u8 f2CB;
};
typedef struct {
    u32 f00;
    u8 pad04[2];
    u8 f06;
    u8 f07;
    u8 pad08[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x1AC];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    u8 pad1E6[2];
    s32 f1E8;
    u8 pad1EC[6];
    s16 f1F2;
    u8 pad1F4[0x7B];
    u8 f26F;
    u8 pad270[0x4C];
    s32 f2BC;
    u8 pad2C0[8];
    u16 f2C8;
    u8 pad2CA;
    u8 f2CB;
    u8 pad2CC[2];
    s8 f2CE;
    u8 pad2CF[0x11];
    s16 f2E0;
} Work_u15;
typedef struct {
    s32 f0;
    s32 f4;
} Table8;
typedef struct {
    u8 pad[0x2A];
    s16 unk2A;
    u8 pad2[6];
    s16 unk32;
} Global1130;
typedef struct {
    u8 pad_head[0x38];
    u8 world_mtx[0x16];
    s16 world_x;
    u8 pad_x[2];
    s16 world_y;
    u8 pad_y[2];
    s16 world_z;
    u8 pad_tail[0x120];
} LickerModelPart;
typedef struct {
    u8 pad_head[0x234];
    LickerModelPart *parts;
} LickerEspActor;

extern S_c76b0 g_game_state;
extern SVECTOR k_licker_ceiling_drop_vec;
extern s32 k_licker_damage_state_tbl;
extern s32 g_licker_active_tongue_id;
extern s32 k_licker_ai_state_tbl;
extern s32 k_licker_die_state_tbl;
extern s32 k_licker_pl_attack_state_tbl;
extern s32 k_gte_identity_mtx;

extern void camutil_rotate_vec_y_mtx(s32, s32, SVECTOR *, SVECTOR *);
extern s32 em_util_turn_surface_to_pos();
extern s32 em_util_approach_s32();
extern s32 actor_calc_turn_step_xz();
extern void actor_apply_local_vel_xz(Work_u11 *, s32);
extern void actor_extract_anim_root_delta(Work_u11 *, s32, s32, s32);
extern u32 sca_get_dominant_face(s32);
extern s32 actor_set_defeated_flag();
extern s32 licker_disable_part_hitboxes();
extern s32 esp_spawn_basic();
extern s32 gte_apply_matrix_sv_asm();
void licker_select_damage_reaction(Work_u6 *arg0);

void licker_state_scripted_drop(Work *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_atan2_xz(s32, s32, s32, s32);

    extern s32 em_util_step_anim_secondary(Work *, s32, s32, s32);
    extern void em_util_step_anim_sec_move_xz(Work *, s32, s32, s32);
    extern void em_util_reset_local_rot_mtx(Work *);
    extern void skelanim_step_mtx_keyframe(Work *, s32, s32, s32);
    extern void licker_set_floor_hitboxes(Work *);

    SVECTOR vec;

    switch (arg0->st.b.f06) {
    case 0:
        arg0->f1E8.b.b1 = 0;
        em_util_step_anim_sec_move_xz(arg0, 3, 0, 0);
        if (arg0->f270 != 0) {
            arg0->f270 = 0;
            arg0->f1E2 = 0;
            arg0->f1AA &= 0xBFFF;
            arg0->st.b.f06++;
        }
        break;
    case 1:
        arg0->f1E2 += 0x48;
        arg0->f2C += arg0->f1E2;
        arg0->st.b.f06 += em_util_step_anim_secondary(arg0, 0x12, 0, 0);
        break;
    case 2:
        vec = k_licker_ceiling_drop_vec;
        arg0->f2C += 0xA8C;
        camutil_rotate_vec_y_mtx(arg0->f66, arg0->f70, &vec, &vec);
        g_game_state.f18288->f66 = (actor_atan2_xz(0, 0, vec.vx, vec.vz) + 0x100) & 0xC00;
        em_util_reset_local_rot_mtx(arg0);
        arg0->f1E8.w = 0x13000000;
        arg0->st.b.f06++;
    case 3:
        arg0->f1E8.b.b1 = 0;
        arg0->f1E2 += 0x48;
        arg0->f2C += arg0->f1E2;
        skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x100);
        if (arg0->f2C + arg0->f1E2 + 0x48 >= 0) {
            arg0->f2CE = 3;
            licker_set_floor_hitboxes(arg0);
            arg0->f1E8.b.b0 = 0;
            arg0->f00 &= ~8;
            arg0->st.b.f06++;
        }
        break;
    case 4:
        arg0->f2C = 0;
        arg0->st.b.f06 += em_util_step_anim_secondary(arg0, 0x13, 0, 0);
        break;
    case 5:
        em_util_step_anim_sec_move_xz(arg0, 3, 3, 0);
        arg0->f2CE = 4;
        arg0->f2C8 |= 2;
        if (arg0->f270 != 0) {
            arg0->st.w = 0x010E0000;
        }
        break;
    }
}

void licker_state_glass_ambush(void *arg0, s32 arg1, s32 arg2) {
    extern s32 em_util_step_anim_secondary();
    extern s32 em_util_step_anim_sec_move_xz();
    extern f32 sndmgr_queue_actor_sfx();
    extern s32 skelanim_step_mtx_keyframe();
    extern s32 licker_set_floor_hitboxes();

    u16 temp_v0;
    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {                              
    case 0:
        (*(s8 *)((s8 *)(arg0) + (0x1E9))) = 0;
        em_util_step_anim_sec_move_xz(arg0, 3, 0, 0);
        if ((*(s16 *)((s8 *)(arg0) + (0x270))) != 0) {
            (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x13000F00;
            (*(s16 *)((s8 *)(arg0) + (0x270))) = 0;
            (*(u16 *)((s8 *)(arg0) + (0x1E2))) = 0U;
            (*(u16 *)((s8 *)(arg0) + (0x1AA))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0xBFFF);
            (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + 1);
            return;
        }
        return;
    case 1:
        (*(s8 *)((s8 *)(arg0) + (0x1E9))) = 0;
        temp_v0 = (*(u16 *)((s8 *)(arg0) + (0x1E2))) + 0x48;
        (*(u16 *)((s8 *)(arg0) + (0x1E2))) = temp_v0;
        (*(s32 *)((s8 *)(arg0) + (0x2C))) = (s32) ((*(s32 *)((s8 *)(arg0) + (0x2C))) + (s16) temp_v0);
        skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x100);
        if (((*(s32 *)((s8 *)(arg0) + (0x2C))) + (s16) (*(u16 *)((s8 *)(arg0) + (0x1E2))) + 0x48) >= 0) {
            (*(s8 *)((s8 *)(arg0) + (0x2CE))) = 3;
            sndmgr_queue_actor_sfx(2, arg0);
            licker_set_floor_hitboxes(arg0);
            (*(s8 *)((s8 *)(arg0) + (0x1E8))) = 0;
            (*(s32 *)(arg0)) = (s32) ((*(s32 *)(arg0)) & ~8);
            (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + 1);
            return;
        }
        break;
    case 2:
        (*(s32 *)((s8 *)(arg0) + (0x2C))) = 0;
        (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + em_util_step_anim_secondary(arg0, 0x13, 0, 0));
        return;
    case 3:
        em_util_step_anim_sec_move_xz(arg0, 3, 3, 0);
        (*(s8 *)((s8 *)(arg0) + (0x2CE))) = 4;
        (*(u16 *)((s8 *)(arg0) + (0x2C8))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x2C8))) | 2);
        if ((*(s16 *)((s8 *)(arg0) + (0x270))) != 0) {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x010E0000;
        }
        break;
    }
}

void licker_state_scripted_crawl(Obj_ovl14_80166810 *arg0) {
    extern void em_util_step_anim_secondary(void *, s32, s32, s32);
    extern void em_util_step_anim_move_surface(void *, s32, s32, s32);

    switch (arg0->f6) {
    case 0:
        arg0->f1E9 = 0;
        arg0->f2C8 |= 4;
        em_util_step_anim_secondary(arg0, 0, 0, 0);
        if (arg0->f270 != 0) {
            arg0->f270 = 0;
            arg0->f1E8 = 0xFF;
            arg0->f6++;
        }
        break;
    case 1:
        em_util_step_anim_move_surface(arg0, 0, 0, 0);
        if (arg0->f270 != 0) {
            arg0->f6++;
        }
        break;
    case 2:
        break;
    }
}

void licker_state_ceiling_stalk(void *arg0) {
    extern s32 em_util_step_anim_move_surface();

    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {                              
    case 0:
        (*(s8 *)((s8 *)(arg0) + (0x1E8))) = 1;
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = 0U;
        (*(s8 *)((s8 *)(arg0) + (0x2CC))) = 0;
        (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + 1);
        
    case 1:
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x1F4))) + 1);
        em_util_turn_surface_to_pos(arg0, (*(s32 *)((s8 *)(arg0) + (0x2C4))) + 0x28, 0x40);
        em_util_step_anim_move_surface(arg0, 0, 0xF, 0);
        if (((u32) (*(u32 *)((s8 *)(arg0) + (0x28C))) < 0x9C4U) || ((s16) (*(u16 *)((s8 *)(arg0) + (0x1F4))) >= 0x100)) {
            (*(s8 *)((s8 *)(arg0) + (0x2B5))) = 2;
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x010B0000;
        }
        return;
    }
}

void licker_state_vent_emerge(void *arg0) {
    extern s32 em_util_step_anim_secondary();
    extern s32 em_util_step_anim_move_surface();

    switch (*(u8 *)((u8 *)arg0 + 6)) {
    case 0:
        *(s32 *)arg0 |= 8;
        em_util_step_anim_secondary(arg0, 0xE, 0, 0);
        *(s8 *)((u8 *)arg0 + 0x1E8) = 0;
        *(u8 *)((u8 *)arg0 + 0x1E9) = 0;
        if (*(s16 *)((u8 *)arg0 + 0x270) != 0) {
            *(u8 *)((u8 *)arg0 + 6) += 1;
        }
        break;
    case 1:
        if (*(u8 *)((u8 *)arg0 + 0x1E9) >= 5) {
            em_util_approach_s32((u8 *)arg0 + 0x2C, 0, 0x64);
        }
        if (em_util_step_anim_move_surface(arg0, 0xE, 0, 0) != 0) {
            *(s32 *)((u8 *)arg0 + 4) = 0x01050000;
            *(s32 *)arg0 &= ~8;
            *(u16 *)((u8 *)arg0 + 0x1AA) &= 0xFFF;
        }
        break;
    case 2:
        break;
    }
}

void licker_damage_dispatch(Enemy33 *arg0, s32 arg1, s32 arg2) {
    extern s32 g_player_actor;

    if (arg0->f5 != 0xFF) {
        if (((u32)arg1 << 1) & 1U) {
            arg0->f5 = 0;
        }
        arg0->f2CB = arg0->f5;
        arg0->f2C4 = &g_player_actor;
        if (g_licker_active_tongue_id == arg0->fC) {
            g_licker_active_tongue_id = 0;
        }
        arg0->f2B5 = 2;
        arg0->f5 = 0xFF;
        licker_select_damage_reaction(arg0);
        if (arg0->f26E != 0) {
            arg0->f0 &= ~0xE;
            arg0->f2C8 &= 0xFD0F;
        }
    }
    ((s32 (*)(Enemy33 *, s32, s32)) (&k_licker_damage_state_tbl)[arg0->f26E])(arg0, arg1, arg2);
}

void licker_select_damage_reaction(Work_u6 *arg0) {
    extern s32 actor_same_facing_hemi(Work_u6 *, void *);
    extern u32 actor_rand_u8(void);

    s32 dir;

    if (arg0->f2C8 & 0x40) {
        arg0->f26E = 0;
        return;
    }
    if (arg0->f2C8 & 0x200) {
        arg0->f26E = 7;
        return;
    }
    if (arg0->f2BC != 0 || arg0->f2C < arg0->f25E) {
        if (arg0->f2C8 & 0x80) {
            arg0->f26E = 5;
        } else {
            arg0->f26E = 2;
        }
        return;
    }
    dir = actor_same_facing_hemi(arg0, arg0->f2C4) & 0xFF;
    switch (arg0->f2CB) {
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
        if ((actor_rand_u8() & 0xFU) < 5U) {
            arg0->f26E = 1;
        } else if (dir != 0) {
            arg0->f26E = 4;
        } else {
            arg0->f26E = 3;
        }
        break;
    case 10:
        if (dir != 0) {
            arg0->f26C |= 0x20;
        } else {
            arg0->f26C &= ~0x20;
        }
        arg0->f26E = 6;
        break;
    case 11:
        if ((actor_rand_u8() & 0xFU) < 5U) {
            arg0->f26E = 1;
        } else if (dir != 0) {
            arg0->f26E = 4;
        } else {
            arg0->f26E = 3;
        }
        break;
    case 4:
    case 12:
    case 14:
    case 15:
        arg0->f26E = 1;
        break;
    case 17:
        if (dir != 0) {
            arg0->f26C |= 0x20;
        } else {
            arg0->f26C &= ~0x20;
        }
        arg0->f26E = 6;
        break;
    case 1:
    case 2:
    case 3:
    case 13:
    case 16:
    case 18:
    case 19:
        arg0->f26E = 0;
        break;
    }
}

void licker_damage_recover_select(void *arg0) {
    extern s32 actor_rand_u8();

    if (*(u32 *)((u8 *)arg0 + 0x28C) < 0x9C4U) {
        if (actor_calc_turn_step_xz(*(s32 *)((u8 *)arg0 + 0x2C4), *(s32 *)((u8 *)arg0 + 0x28), *(s32 *)((u8 *)arg0 + 0x30), 0x140) == 0) {
            *(s32 *)((u8 *)arg0 + 4) = 0x01130000;
            *(u16 *)((u8 *)arg0 + 0x2C8) |= 1;
        } else if (actor_rand_u8() & 1) {
            *(s32 *)((u8 *)arg0 + 4) = 0x010C0000;
        } else {
            *(s32 *)((u8 *)arg0 + 4) = 0x010F0000;
        }
    } else {
        if (actor_calc_turn_step_xz(*(s32 *)((u8 *)arg0 + 0x2C4), *(s32 *)((u8 *)arg0 + 0x28), *(s32 *)((u8 *)arg0 + 0x30), 0x1E0) == 0) {
            *(s32 *)((u8 *)arg0 + 4) = 0x01140000;
        } else {
            *(s32 *)((u8 *)arg0 + 4) = 0x010C0000;
        }
    }
}

void licker_damage_super_armor(void *arg0, s32 arg1, s32 arg2) {
    extern s32 sndmgr_queue_actor_sfx();
    extern s32 licker_spawn_damage_fx();
    extern s32 k_licker_hit_fx_param_tbl;

    if ((*(s16 *)((s8 *)(arg0) + (0x1F2))) >= 0) {
        (*(s32 *)((s8 *)(arg0) + (4))) = (s32) (*(s32 *)((s8 *)(arg0) + (0x298)));
        sndmgr_queue_actor_sfx(7, arg0);
        licker_spawn_damage_fx(arg0, (s32 *)((unsigned char *)&k_licker_hit_fx_param_tbl + ((*(u8 *)((s8 *)(arg0) + (0x2CB))) * 8)), 0);
        if ((*(u8 *)((s8 *)(arg0) + (5))) != 0xFF) {
            (*(u16 *)((s8 *)(arg0) + (0x2C8))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x2C8))) | 1);
            ((s32 (*)(void *, s32, s32)) (&k_licker_ai_state_tbl)[(*(u8 *)((s8 *)(arg0) + (5)))])(arg0, arg1, arg2);
            (*(u16 *)((s8 *)(arg0) + (0x2C8))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x2C8))) & 0xFFFE);
        }
    } else {
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x03000000;
    }
}

void licker_damage_flinch_light(Work_u9 *arg0, s32 arg1, s32 arg2) {
    extern void actor_turn_toward_yaw(Work_u9 *, s16, s32);
    extern void sndmgr_queue_actor_sfx(s32, Work_u9 *);
    extern void camutil_rotate_vec_y(s16, s16 *, SVECTOR *);
    extern s32 skelanim_step_mtx_keyframe(Work_u9 *, s32, s32, s32);
    extern void licker_spawn_damage_fx(Work_u9 *, Entry8 *, s32);
    extern Entry8 k_licker_hit_fx_param_tbl[];

    SVECTOR sv;

    if (arg0->f26C & 0x20) {
        switch (arg0->f04.b.b3) {
        case 0:
            sndmgr_queue_actor_sfx(7, arg0);
            licker_spawn_damage_fx(arg0, &k_licker_hit_fx_param_tbl[arg0->f2CB], 1);
            arg0->f1E0 = 0x64;
            arg0->f1E4 = 0;
            arg0->f1E2 = 0;
            actor_turn_toward_yaw(arg0, arg0->f2C4->f66, 0x80);
            arg0->f1E8 = 0x08000300;
            arg0->f04.b.b3 = 1;
            arg0->f2C8 &= ~2;
        case 1:
            if (arg0->f1E0 > 0) {
                arg0->f1E0 -= 6;
            }
            camutil_rotate_vec_y(arg0->f2C4->f66, &arg0->f1E0, &sv);
            arg0->f28 += sv.vx;
            arg0->f30 += sv.vz;
            arg0->f04.b.b3 += skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x400);
            break;
        case 2:
            if (arg0->f1F2 >= 0) {
                licker_damage_recover_select(arg0);
            } else {
                arg0->f04.w = 0x03000000;
            }
            break;
        }
    } else {
        switch (arg0->f04.b.b3) {
        case 0:
            sndmgr_queue_actor_sfx(7, arg0);
            licker_spawn_damage_fx(arg0, &k_licker_hit_fx_param_tbl[arg0->f2CB], 0);
            arg0->f1E0 = 0x64;
            arg0->f1E4 = 0;
            arg0->f1E2 = 0;
            actor_turn_toward_yaw(arg0, (s16)(arg0->f2C4->f66 + 0x800), 0x80);
            arg0->f1E8 = 0x08000300;
            arg0->f04.b.b3 = 1;
            arg0->f2C8 &= ~2;
        case 1:
            if (arg0->f1E0 > 0) {
                arg0->f1E0 -= 6;
            }
            camutil_rotate_vec_y(arg0->f2C4->f66, &arg0->f1E0, &sv);
            arg0->f28 += sv.vx;
            arg0->f30 += sv.vz;
            arg0->f04.b.b3 += skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x400);
            break;
        case 2:
            if (arg0->f1F2 >= 0) {
                licker_damage_recover_select(arg0);
            } else {
                arg0->f04.w = 0x03000000;
            }
            break;
        }
    }
}

void licker_damage_fall_from_wall(Work_u10 *arg0, s32 arg1, s32 arg2) {
    extern void em_util_reset_local_rot_mtx(Work_u10 *);
    extern void sndmgr_queue_actor_sfx(s32, Work_u10 *);
    extern s32 skelanim_step_mtx_keyframe(Work_u10 *, s32, s32, s32);
    extern void licker_set_floor_hitboxes(Work_u10 *);
    extern void licker_spawn_damage_fx(Work_u10 *, Entry8_u10 *, s32);
    extern Entry8_u10 k_licker_hit_fx_param_tbl[];

    s32 pad[2];
    u8 dir;

    switch (arg0->f07) {
    case 0:
        arg0->f26F |= 0x80;
        sndmgr_queue_actor_sfx(7, arg0);
        licker_spawn_damage_fx(arg0, &k_licker_hit_fx_param_tbl[arg0->f2CB], 0);
        arg0->f1E4 = 0;
        arg0->f1E0 = 0;
        arg0->f1E2 = 0;
        switch (arg0->f207) {
        case 0:
            arg0->f1E0 = 0x96;
            break;
        case 1:
            arg0->f1E4 = -0x96;
            break;
        case 2:
            arg0->f1E0 = -0x96;
            break;
        case 3:
            arg0->f1E4 = 0x96;
            break;
        }
        dir = 4;
        if (arg0->f206 != 0) {
            dir = arg0->f206;
        }
        if ((s32)arg0->f207 - (s32)dir < 0) {
            arg0->f1E8 = 0x17000000;
        } else {
            arg0->f1E8 = 0x18000000;
        }
        arg0->f07 = 1;
        arg0->f1F4 = 4;
        arg0->f2C8 |= 2;
        goto do_anim;
    case 2:
        arg0->f2C += 0x4F5;
        arg0->f66 = (arg0->f206 << 10) - 0x800;
        em_util_reset_local_rot_mtx(arg0);
        arg0->f07++;
    case 3:
        arg0->f1E8 = 0x19000000;
        skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x400);
        if (arg0->f2C >= 0) {
            arg0->f2BC = 0;
            licker_set_floor_hitboxes(arg0);
            arg0->f1E8 = 0x19000000;
            arg0->f00 &= ~8;
            arg0->f07++;
            goto do_anim;
        }
        break;
    case 5:
        if (arg0->f1F2 < 0) {
            arg0->f2CE = 3;
            arg0->f26F &= ~0x80;
            arg0->f00 &= ~0xC;
            arg0->f06++;
        } else {
            arg0->f1E8 = 0x16000000;
            arg0->f07++;
            goto do_anim;
        }
        break;
    case 1:
    case 4:
    case 6:
    do_anim:
        arg0->f07 += skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x1000);
        break;
    case 7:
        arg0->f2CE = 3;
        arg0->f26F &= ~0x80;
        arg0->f00 &= ~0xC;
        licker_damage_recover_select(arg0);
        break;
    }
    if (arg0->f2C + arg0->f1E2 + 0x48 < 0) {
        arg0->f1E2 += 0x30;
        arg0->f2C += arg0->f1E2;
        arg0->f28 += arg0->f1E0;
        arg0->f30 += arg0->f1E4;
    } else {
        arg0->f2C = 0;
    }
}

void licker_damage_knockdown_front(Work_u11 *arg0, s32 arg1, s32 arg2) {
    extern void actor_turn_toward_yaw(Work_u11 *, s16, s32);
    extern u32 actor_rand_u8(void);
    extern void sndmgr_queue_actor_sfx(s32, Work_u11 *);
    extern void camutil_rotate_vec_y(s16, SVECTOR_u11 *, SVECTOR_u11 *);
    extern s32 skelanim_step_mtx_keyframe(Work_u11 *, s32, s32, s32);
    extern void licker_spawn_damage_fx(Work_u11 *, Entry8_u11 *, s32);
    extern Entry8_u11 k_licker_hit_fx_param_tbl[];

    s32 pad[8];
    switch (arg0->f07) {
    case 0:
        arg0->f26F |= 0x80;
        sndmgr_queue_actor_sfx(7, arg0);
        licker_spawn_damage_fx(arg0, &k_licker_hit_fx_param_tbl[arg0->f2CB], 0);
        arg0->f1E0.vx = 0x32;
        arg0->f1E0.vz = 0;
        arg0->f1E0.vy = 0;
        camutil_rotate_vec_y(arg0->f2C4->f66, &arg0->f1E0, &arg0->f1E0);
        actor_turn_toward_yaw(arg0, arg0->f2C4->f66 + 0x800, 0x80);
        arg0->f1F4 = actor_rand_u8() & 0x11;
        arg0->f170 = -0x2A0;
        arg0->f172 = 0;
        arg0->f1E8 = 0x09000000;
        arg0->f07 = 1;
        arg0->f2C8 |= 2;
    case 1:
        arg0->f07 += skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x1000);
        if (arg0->f2D6 >= -0x31F) {
            arg0->f2D6 -= 0x28;
        }
        arg0->f2CE = 3;
        arg0->f28 += arg0->f1E0.vx;
        arg0->f30 += arg0->f1E0.vz;
        break;
    case 2:
        if (arg0->f1F2 < 0) {
            arg0->f07 = 0;
            arg0->f06++;
            return;
        }
        if (--arg0->f1F4 <= 0) {
            arg0->f1E8 = 0x16000300;
            arg0->f1F4 = 0;
            arg0->f07 = 3;
        }
        break;
    case 3:
        arg0->f1F4++;
        if (arg0->f2D6 < -0x1F4) {
            arg0->f2D6 += 0x50;
        }
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        if (skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x400) != 0) {
            arg0->f2D6 = -0x1F4;
            arg0->f2CE = 3;
            arg0->f26F &= ~0x80;
            licker_damage_recover_select(arg0);
        }
        actor_apply_local_vel_xz(arg0, 0);
        break;
    }
}

void licker_damage_knockdown_back(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_turn_toward_yaw();
    extern f32 sndmgr_queue_actor_sfx();
    extern void camutil_rotate_vec_y();
    extern s32 skelanim_step_mtx_keyframe();
    extern s32 licker_spawn_damage_fx();
    extern s32 k_licker_hit_fx_param_tbl;

    u8 temp_v1;
    void *temp_a1;
    void *temp_a1_2;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (7)));
    switch (temp_v1) {
    case 0:
        (*(u8 *)((s8 *)(arg0) + (0x26F))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x26F))) | 0x80);
        sndmgr_queue_actor_sfx(7, arg0);
        licker_spawn_damage_fx(arg0, (s32 *)((unsigned char *)&k_licker_hit_fx_param_tbl + ((*(u8 *)((s8 *)(arg0) + (0x2CB))) * 8)), 1);
        temp_a1 = (unsigned char *)(arg0) + 0x1E0;
        (*(s16 *)((s8 *)(arg0) + (0x1E0))) = 0x64;
        (*(s16 *)((s8 *)(arg0) + (0x1E4))) = 0;
        (*(s16 *)((s8 *)(arg0) + (0x1E2))) = 0;
        camutil_rotate_vec_y((*(s16 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (0x2C4)))) + (0x66))), temp_a1, temp_a1);
        actor_turn_toward_yaw(arg0, (*(s16 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (0x2C4)))) + (0x66))), 0x80);
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = 0U;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x0A000300;
        (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
        (*(u16 *)((s8 *)(arg0) + (0x2C8))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x2C8))) | 2);
    case 1:
        (*(u8 *)((s8 *)(arg0) + (7))) += skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x400);
        (*(s16 *)((s8 *)(arg0) + (0x1F4))) += 1;
        if ((*(s16 *)((s8 *)(arg0) + (0x1F4))) == 4) {
            temp_a1_2 = (unsigned char *)(arg0) + 0x1E0;
            (*(s16 *)((s8 *)(arg0) + (0x1E0))) = 0x32;
            (*(s16 *)((s8 *)(arg0) + (0x1E4))) = 0;
            (*(s16 *)((s8 *)(arg0) + (0x1E2))) = 0;
            camutil_rotate_vec_y((*(s16 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (0x2C4)))) + (0x66))), temp_a1_2, temp_a1_2);
        }
        (*(s32 *)((s8 *)(arg0) + (0x28))) = (s32) ((*(s32 *)((s8 *)(arg0) + (0x28))) + (*(s16 *)((s8 *)(arg0) + (0x1E0))));
        (*(s32 *)((s8 *)(arg0) + (0x30))) = (s32) ((*(s32 *)((s8 *)(arg0) + (0x30))) + (*(s16 *)((s8 *)(arg0) + (0x1E4))));
        return;
    case 2:
        if ((*(s16 *)((s8 *)(arg0) + (0x1F2))) < 0) {
            (*(u8 *)((s8 *)(arg0) + (7))) = 0U;
            (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + 1);
            return;
        }
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x05000F00;
        (*(u8 *)((s8 *)(arg0) + (7))) = 3U;
        (*(u16 *)((s8 *)(arg0) + (0x2C8))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x2C8))) | 2);
    case 3:
        if (skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x10100) != 0) {
            (*(s8 *)((s8 *)(arg0) + (0x2CE))) = 3;
            (*(u8 *)((s8 *)(arg0) + (0x26F))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x26F))) & 0x7F);
            licker_damage_recover_select(arg0);
        }
        return;
    }
}

void licker_damage_fall_climb(Work14 *arg0, s32 arg1, s32 arg2) {
    extern void em_util_reset_local_rot_mtx(void *);
    extern void sndmgr_queue_actor_sfx(s32, void *);
    extern s32 skelanim_step_mtx_keyframe(void *, s32, s32, s32);
    extern void licker_set_floor_hitboxes(void *);
    extern void licker_spawn_damage_fx(void *, void *, s32);
    extern s32 k_licker_hit_fx_param_tbl[][2];

    s32 pad[2];
    s32 y;

    switch (arg0->f07) {
    case 0:
        arg0->f26F |= 0x80;
        sndmgr_queue_actor_sfx(7, arg0);
        licker_spawn_damage_fx(arg0, k_licker_hit_fx_param_tbl[arg0->f2CB], 0);
        arg0->f1E8 = 0x22000000;
        arg0->f07 = 1;
        arg0->f1E4 = 0;
        arg0->f1E0 = 0;
        arg0->f1E2 = 0;
        arg0->f1F4 = 4;
        arg0->f2C8 |= 2;
    case 1:
        arg0->f07 += skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x1000);
        if (((Work14Alt *)arg0)->f1E9 < 6) {
            arg0->f1E2 = 0;
        }
        break;
    case 2:
        arg0->f2C += 0x4F5;
        switch (sca_get_dominant_face(arg0->f70)) {
        case 0:
        case 1:
            break;
        case 2:
            arg0->f28 -= 0x258;
            break;
        case 3:
            arg0->f28 += 0x258;
            break;
        case 4:
            arg0->f30 -= 0x258;
            break;
        case 5:
            arg0->f30 += 0x258;
            break;
        }
        em_util_reset_local_rot_mtx(arg0);
        arg0->f07++;
    case 3:
        arg0->f1E8 = 0x19000000;
        skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x400);
        if (arg0->f2C >= 0) {
            arg0->f2BC = 0;
            licker_set_floor_hitboxes(arg0);
            arg0->f1E8 = 0x19000000;
            arg0->f00 &= ~8;
            arg0->f07++;
            goto do_anim;
        }
        break;
    case 5:
        if (arg0->f1F2 < 0) {
            arg0->f2CE = 3;
            arg0->f26F &= 0x7F;
            arg0->f00 &= ~0xC;
            arg0->f06++;
            break;
        } else {
            arg0->f1E8 = 0x16000000;
            arg0->f07++;
        }
    case 4:
    case 6:
    do_anim:
        arg0->f07 += skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x1000);
        break;
    case 7:
        arg0->f2CE = 3;
        arg0->f26F &= 0x7F;
        arg0->f00 &= ~0xC;
        licker_damage_recover_select(arg0);
        break;
    }
    y = arg0->f2C + arg0->f1E2;
    if (y + 0x48 < 0) {
        arg0->f2C = y;
        arg0->f28 += arg0->f1E0;
        arg0->f30 += arg0->f1E4;
        arg0->f1E2 += 0x30;
    } else {
        arg0->f2C = arg0->f25E;
    }
}

void licker_damage_flinch_heavy(Work_u14_2 *arg0, s32 arg1, s32 arg2) {
    extern void actor_turn_toward_yaw(Work_u14_2 *, s32, s32);
    extern void sndmgr_queue_actor_sfx(s32, Work_u14_2 *);
    extern void camutil_rotate_vec_y(s32, s16 *, SVECTOR_u14 *);
    extern s32 skelanim_step_mtx_keyframe(Work_u14_2 *, s32, s32, s32);
    extern void licker_spawn_damage_fx(Work_u14_2 *, Entry8_u14 *, s32);
    extern Entry8_u14 k_licker_hit_fx_param_tbl[];

    SVECTOR_u14 sv;

    if (arg0->f26C & 0x20) {
        switch (arg0->f04.b.b3) {
        case 0:
            sndmgr_queue_actor_sfx(7, arg0);
            licker_spawn_damage_fx(arg0, &k_licker_hit_fx_param_tbl[arg0->f2CB], 1);
            arg0->f1E0 = 0x64;
            arg0->f1E4 = 0;
            arg0->f1E2 = 0;
            actor_turn_toward_yaw(arg0, arg0->f2C4->f66, 0x80);
            arg0->f1E8 = 0x08000300;
            arg0->f04.b.b3 = 1;
            arg0->f2C8 &= ~2;
        case 1:
            if (arg0->f1E0 > 0) {
                arg0->f1E0 -= 6;
            }
            camutil_rotate_vec_y(arg0->f2C4->f66, &arg0->f1E0, &sv);
            arg0->f28 += sv.vx;
            arg0->f30 += sv.vz;
            arg0->f04.b.b3 += skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x400);
            break;
        case 2:
            if (arg0->f1F2 >= 0) {
                licker_damage_recover_select(arg0);
            } else {
                arg0->f04.w = 0x03000000;
            }
            break;
        }
    } else {
        switch (arg0->f04.b.b3) {
        case 0:
            sndmgr_queue_actor_sfx(7, arg0);
            licker_spawn_damage_fx(arg0, &k_licker_hit_fx_param_tbl[arg0->f2CB], 0);
            arg0->f1E0 = 0x64;
            arg0->f1E4 = 0;
            arg0->f1E2 = 0;
            actor_turn_toward_yaw(arg0, (s16)(arg0->f2C4->f66 + 0x800), 0x80);
            arg0->f1E8 = 0x08000300;
            arg0->f04.b.b3 = 1;
            arg0->f2C8 &= ~2;
        case 1:
            if (arg0->f1E0 > 0) {
                arg0->f1E0 -= 6;
            }
            camutil_rotate_vec_y(arg0->f2C4->f66, &arg0->f1E0, &sv);
            arg0->f28 += sv.vx;
            arg0->f30 += sv.vz;
            arg0->f04.b.b3 += skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x400);
            break;
        case 2:
            if (arg0->f1F2 >= 0) {
                licker_damage_recover_select(arg0);
            } else {
                arg0->f04.w = 0x03000000;
            }
            break;
        }
    }
}

void licker_damage_fall_ceiling(Work_u15 *arg0, s32 arg1, s32 arg2) {
    extern void sndmgr_queue_actor_sfx(s32, Work_u15 *);
    extern s32 skelanim_step_mtx_keyframe(Work_u15 *, s32, s32, s32);
    extern void licker_set_floor_hitboxes(Work_u15 *);
    extern void licker_spawn_damage_fx(Work_u15 *, Table8 *, s32);
    extern Table8 k_licker_hit_fx_param_tbl[];

    s32 pad[2];

    switch (arg0->f07) {
    case 0:
        arg0->f26F |= 0x80;
        sndmgr_queue_actor_sfx(7, arg0);
        licker_spawn_damage_fx(arg0, &k_licker_hit_fx_param_tbl[arg0->f2CB], 0);
        arg0->f1E4 = 0;
        arg0->f1E0 = 0;
        arg0->f1E2 = 0;
        arg0->f2C8 |= 2;
        arg0->f1E8 = 0x19000000;
        arg0->f2C += 0x546;
        arg0->f07++;
    case 1:
        skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x1000);
        *((s8 *)&arg0->f1E8 + 1) = 0;
        if (arg0->f2C < arg0->f2E0) {
            break;
        }
        arg0->f2BC = 0;
        licker_set_floor_hitboxes(arg0);
        arg0->f1E8 = 0x19000000;
        arg0->f00 &= ~8;
        arg0->f07++;
    case 2:
        arg0->f07 += skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x400);
        break;
    case 3:
        if (arg0->f1F2 < 0) {
            arg0->f2CE = 3;
            arg0->f26F &= ~0x80;
            arg0->f00 &= ~0xC;
            arg0->f06++;
            break;
        }
        arg0->f1E8 = 0x16000000;
        arg0->f07++;
    case 4:
        arg0->f07 += skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x1000);
        break;
    case 5:
        arg0->f2CE = 3;
        arg0->f26F &= ~0x80;
        arg0->f00 &= ~0xC;
        licker_damage_recover_select(arg0);
        break;
    }

    if (arg0->f2C + arg0->f1E2 + 0x48 < arg0->f2E0) {
        arg0->f1E2 += 0x30;
        arg0->f2C += arg0->f1E2;
        arg0->f28 += arg0->f1E0;
        arg0->f30 += arg0->f1E4;
    } else {
        arg0->f2C = arg0->f2E0;
    }
}

void licker_select_death_reaction(void *arg0) {
    extern s32 g_player_actor;

    extern s32 actor_same_facing_hemi();

    u16 temp_a0;

    temp_a0 = (*(u16 *)((s8 *)(arg0) + (0x2C8)));
    if (temp_a0 & 0x40) {
        (*(s8 *)((s8 *)(arg0) + (0x26E))) = 3;
        return;
    }
    if (temp_a0 & 0x200) {
        (*(s8 *)((s8 *)(arg0) + (0x26E))) = 5;
        return;
    }
    if (((*(s32 *)((s8 *)(arg0) + (0x2BC))) != 0) || ((*(s32 *)((s8 *)(arg0) + (0x2C))) < (*(s16 *)((s8 *)(arg0) + (0x25E))))) {
        if (temp_a0 & 0x80) {
            (*(s8 *)((s8 *)(arg0) + (0x26E))) = 4;
            return;
        }
        (*(s8 *)((s8 *)(arg0) + (0x26E))) = 2;
        return;
    }
    if (actor_same_facing_hemi(arg0, &g_player_actor) & 0xFF) {
        (*(s8 *)((s8 *)(arg0) + (0x26E))) = 1;
        return;
    }
    (*(s8 *)((s8 *)(arg0) + (0x26E))) = 0;
}

void licker_die_dispatch(void *arg0, s32 arg1, s32 arg2) {
    extern s32 g_player_actor;

    u8 temp_v0;

    temp_v0 = (*(u8 *)((s8 *)(arg0) + (5)));
    if (temp_v0 != 0xFF) {
        (*(u8 *)((s8 *)(arg0) + (0x2CB))) = temp_v0;
        (*(u8 *)((s8 *)(arg0) + (5))) = 0xFFU;
        (*(s32 **)((s8 *)(arg0) + (0x2C4))) = &g_player_actor;
        actor_set_defeated_flag();
        licker_disable_part_hitboxes(arg0);
        licker_select_death_reaction(arg0);
    }
    ((s32 (*)(void *, s32, s32)) (&k_licker_die_state_tbl)[(*(u8 *)((s8 *)(arg0) + (0x26E)))])(arg0, arg1, arg2);
}

void licker_die_front(void *arg0) {
    extern s32 em_util_step_anim_secondary();
    extern s32 em_util_step_anim_move_surface();
    extern f32 sndmgr_queue_actor_sfx();
    extern s32 licker_spawn_damage_fx();
    extern s32 k_licker_hit_fx_param_tbl;

    switch (*(u8 *)((s8 *)(arg0) + (6))) {
    case 0:
        sndmgr_queue_actor_sfx(8, arg0);
        licker_spawn_damage_fx(arg0, (s32 *)((unsigned char *)&k_licker_hit_fx_param_tbl + ((*(u8 *)((s8 *)(arg0) + (0x2CB))) * 8)), 0);
        (*(s32 *)(arg0)) |= 2;
        (*(u8 *)((s8 *)(arg0) + (6))) += 1;

    case 1:
        (*(u8 *)((s8 *)(arg0) + (6))) += em_util_step_anim_move_surface(arg0, 0x1C, 0, 0);
        if ((*(s16 *)((s8 *)(arg0) + (0x2D6))) >= -0x3E7) {
            (*(s16 *)((s8 *)(arg0) + (0x2D6))) -= 0x32;
            return;
        }
        return;
    case 2:
        (*(u8 *)((s8 *)(arg0) + (6))) += 1;

    case 3:
        if (em_util_step_anim_secondary(arg0, 0xB, 0xF, 0) != 0) {
            (*(s8 *)((s8 *)(arg0) + (0x2B7))) = 1;
            (*(u8 *)((s8 *)(arg0) + (6))) += 1;
        }
        break;
    case 4:
    case 5:
        break;
    }
}

void licker_die_back(void *arg0) {
    extern s32 em_util_step_anim_move_surface();
    extern s32 sndmgr_queue_actor_sfx();
    extern s32 licker_spawn_damage_fx();
    extern s32 k_licker_hit_fx_param_tbl;

    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {                              
    case 0:
        sndmgr_queue_actor_sfx(8, arg0);
        licker_spawn_damage_fx(arg0, (s32 *)((unsigned char *)&k_licker_hit_fx_param_tbl + ((*(u8 *)((s8 *)(arg0) + (0x2CB))) * 8)), 1);
        (*(s32 *)(arg0)) = (s32) ((*(s32 *)(arg0)) | 2);
        (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + 1);
        
    case 1:
        (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + em_util_step_anim_move_surface(arg0, 0x1D, 0xF, 0));
        if ((*(s16 *)((s8 *)(arg0) + (0x2D6))) < -0x64) {
            (*(s16 *)((s8 *)(arg0) + (0x2D6))) = (s16) ((u16) (*(s16 *)((s8 *)(arg0) + (0x2D6))) + 0x19);
            return;
        }
        return;
    case 2:
        (*(s8 *)((s8 *)(arg0) + (0x2B7))) = 1;
        (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + 1);
        break;
    }
}

void licker_die_from_wall(void *arg0, s32 arg1, s32 arg2) {
    extern s32 em_util_step_anim_secondary();
    extern f32 sndmgr_queue_actor_sfx();

    switch (*(u8 *)((u8 *)arg0 + 6)) {
    case 0:
        licker_damage_fall_from_wall(arg0, arg1, arg2);
        break;
    case 1:
        sndmgr_queue_actor_sfx(8, arg0);
        (*(u8 *)((u8 *)arg0 + 6))++;
        break;
    case 2:
        if (em_util_step_anim_secondary(arg0, 0xB, 0xF, 0) != 0) {
            *(s8 *)((u8 *)arg0 + 0x2B7) = 1;
            (*(u8 *)((u8 *)arg0 + 6))++;
        }
        break;
    }
}

void licker_die_in_air(void *arg0) {
    extern s32 k_licker_hit_fx_param_tbl;
    extern s32 em_util_step_anim_secondary();
    extern f32 sndmgr_queue_actor_sfx();
    extern s32 em_util_reset_local_rot_mtx();
    extern s32 licker_spawn_damage_fx();

    switch ((*(u8 *)((s8 *)(arg0) + (6)))) {
    case 0:
        em_util_reset_local_rot_mtx(arg0);
        sndmgr_queue_actor_sfx(8, arg0);
        licker_spawn_damage_fx(arg0, (s32 *)((unsigned char *)&k_licker_hit_fx_param_tbl + ((*(u8 *)((s8 *)(arg0) + (0x2CB))) * 8)), 0);
        (*(s8 *)((s8 *)(arg0) + (0x1E8))) = 0;
        (*(u8 *)((s8 *)(arg0) + (6)))++;
    case 1:
        (*(u8 *)((s8 *)(arg0) + (6))) += em_util_step_anim_secondary(arg0, 9, 0, 0);
        break;
    case 2:
        (*(u8 *)((s8 *)(arg0) + (6)))++;
        break;
    case 3:
        if (em_util_step_anim_secondary(arg0, 0xB, 0xF, 0) != 0) {
            (*(s8 *)((s8 *)(arg0) + (0x2B7))) = 1;
            (*(u8 *)((s8 *)(arg0) + (6)))++;
        }
        break;
    }
}

void licker_die_from_climb(void *arg0, s32 arg1, s32 arg2) {
    extern s32 em_util_step_anim_secondary();
    extern f32 sndmgr_queue_actor_sfx();

    switch (*(u8 *)((s8 *)(arg0) + (6))) {
    case 0:
        licker_damage_fall_climb(arg0, arg1, arg2);
        break;
    case 1:
        sndmgr_queue_actor_sfx(8, arg0);
        (*(u8 *)((s8 *)(arg0) + (6)))++;
        break;
    case 2:
        if (em_util_step_anim_secondary(arg0, 0xB, 0xF, 0) != 0) {
            (*(s8 *)((s8 *)(arg0) + (0x2B7))) = 1;
            (*(u8 *)((s8 *)(arg0) + (6)))++;
        }
        break;
    }
}

void licker_noop_a(void) {

}

void licker_noop_b(void) {

}

void licker_pl_attack_dispatch(void *arg0) {
    ((s32 (*)()) (&k_licker_pl_attack_state_tbl)[(*(u8 *)((s8 *)(arg0) + (5)))])();
}

void licker_die_from_ceiling(void *arg0, s32 arg1, s32 arg2) {
    extern s32 em_util_step_anim_secondary();
    extern f32 sndmgr_queue_actor_sfx();

    switch ((*(u8 *)((s8 *)(arg0) + (6)))) {
    case 0:
        licker_damage_fall_ceiling(arg0, arg1, arg2);
        break;
    case 1:
        sndmgr_queue_actor_sfx(8, arg0);
        (*(u8 *)((s8 *)(arg0) + (6))) += 1;
        break;
    case 2:
        if (em_util_step_anim_secondary(arg0, 0xB, 0xF, 0) != 0) {
            (*(s8 *)((s8 *)(arg0) + (0x2B7))) = 1;
            (*(u8 *)((s8 *)(arg0) + (6))) += 1;
        }
        break;
    }
}

void licker_spawn_esp_world(LickerEspActor *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    SVECTOR sv;
    LickerModelPart *part;

    part = &arg0->parts[arg5];
    gte_apply_matrix_sv_asm(part->world_mtx, arg6, &sv);
    sv.vx += part->world_x;
    sv.vy += part->world_y;
    sv.vz += part->world_z;
    esp_spawn_basic((arg1 << 0x18) | (arg2 << 0x10) | arg3, (s16) arg4, &k_gte_identity_mtx, &sv);
}

void licker_spawn_esp_part(void *arg0, s32 arg1, s32 arg2, s32 arg3, s16 arg4, s32 arg5, s32 arg6) {
    esp_spawn_basic((arg1 << 0x18) | (arg2 << 0x10) | arg3, arg4, (*(s32 *)((s8 *)(arg0) + (0x234))) + (arg5 * 0x178) + 0x38, arg6);
}

s16 licker_calc_signed_angle_to_player(void *arg0) {
    extern Global1130 g_player_actor;
    extern s32 actor_atan2_xz();

    s16 var_v1;
    s16 temp_a0;
    s32 res;
    Global1130 *g = &g_player_actor;

    temp_a0 = (actor_atan2_xz((*(s16 *)((s8 *)(arg0) + (0x2A))), (*(s16 *)((s8 *)(arg0) + (0x32))), g->unk2A, g->unk32) - (*(u16 *)((s8 *)(arg0) + (0x66)))) & 0xFFF;
    var_v1 = temp_a0;
    if (temp_a0 >= 0x801) {
        var_v1 = temp_a0 | 0xF000;
    }
    do {
        do {
            res = (s32)var_v1 << 16;
        } while (0);
    } while (0);
    return res >> 16;
}

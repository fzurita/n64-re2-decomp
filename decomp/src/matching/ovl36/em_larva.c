/* Merged Pure-C TU: ovl36/ovl36_mod_01 (25 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    u8 pad[0x19A60];
    u32 f19A60;
} S_800c76b0;
typedef struct {
    u8 pad[0x19AAC];
    s32 f19AAC;
} S_800c76b0_u2;
typedef struct {
    u8 pad[0x19A78];
    u16 f19A78;
} S_800c76b0_u3;
typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
} VECTOR;
typedef struct {
    u8 pad0[4];
    u8 f4;
} Sub2B4;
typedef union {
    s32 words[12];
    struct {
        u8 pad0[2];
        s8 active_count;
        s8 recount_timer;
        s8 spit_cooldown;
        u8 pad5[5];
        u8 spawn_limit;
        u8 padB;
        s8 wall_mode;
    } fields;
} LarvaInitSub;
typedef struct {
    u32 flags;
    s32 routine_state;
    u8 pad08[8];
    s32 mtx_words[6];
    s32 pos_x;
    s32 pos_y;
    u8 pad30[4];
    u16 rot_save_x;
    u8 pad36[2];
    u16 rot_save_z;
    u8 pad3A[0x2A];
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
    u8 pad6A[0xC2];
    s16 col_w;
    s16 col_d;
    s16 col_off_x;
    s16 col_off_z;
    s16 col_y_min;
    s16 col_rad_a;
    s16 col_rad_b;
    s16 col_y_max;
    u8 pad13C[0x66];
    s8 floor_id;
    u8 pad1A3[7];
    u16 spawn_type;
    u8 pad1AC[0x34];
    u16 vel_x;
    s16 vel_y;
    u16 vel_z;
    u8 pad1E6[2];
    s32 anim_state;
    u8 pad1EC[1];
    s8 hit_zone_a;
    s8 hit_zone_b;
    s8 hit_zone_c;
    u8 pad1F0[2];
    s16 hp;
    u8 pad1F4[0x14];
    u8 shadow_slot[0x48];
    s32 *target_actor;
    u8 pad254[8];
    s8 col_flag_a;
    s8 col_flag_b;
    u8 pad25E[6];
    s16 dmg_timer_a;
    u8 pad266[2];
    s16 dmg_timer_b;
    u8 pad26A[2];
    s16 dmg_flags;
    u8 pad26E[0x16];
    s32 col_layer;
    u8 pad288[2];
    s16 col_radius;
    u8 pad28C[0x28];
    LarvaInitSub sub;
} LarvaInitActor;
typedef struct {
    u8 pad0[0x4E];
    s16 world_x;
    u8 pad50[2];
    s16 world_y;
    u8 pad54[2];
    s16 world_z;
    u8 pad58[0x120];
} LarvaSplatterPart;
typedef struct {
    u8 pad0[0x2A];
    s16 pos_x;
    u8 pad2C[6];
    s16 pos_z;
    u8 pad34[0x200];
    LarvaSplatterPart *parts;
} LarvaSplatterActor;
typedef struct {
    u8 pad0[6];
    union {
        u16 pair;
        struct {
            u8 sub;
            u8 step;
        } bytes;
    } sub_state;
    u8 pad8[0x20];
    s32 f28;
    u8 pad2C[4];
    s32 f30;
    u8 pad34[0x32];
    s16 f66;
    u8 pad68[0x178];
    s16 f1E0;
    u8 pad1E2[0x12];
    s16 f1F4;
    u8 pad1F6[0x10];
    s8 f206;
    u8 pad207[0x59];
    s16 f260;
    s16 f262;
    u8 pad264[0x28];
    u32 f28C;
    u8 pad290[0x24];
    Sub2B4 f2B4;
} Work;
typedef struct {
    u8 pad0[0x19A78];
    u16 f19A78;
    u8 pad19A7A[0x2E];
    s32 f19AA8;
    u8 pad19AAC[4];
    s32 f19AB0;
} GlobalC76B0;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;
typedef struct {
    u8 pad0[5];
    s8 f5;
    u16 f6;
    u16 f8;
} SubWork;
typedef struct {
    u8 pad0[4];
    u32 f4;
    u8 pad8[0x22];
    u16 f2A;
    u8 pad2C[6];
    u16 f32;
    u8 pad34[0x1BE];
    s16 f1F2;
    s16 f1F4;
    u8 pad1F6[0x7A];
    s16 f270;
    u8 pad272[0x42];
    SubWork sub;
} Work_u9;
typedef struct {
    u8 pad0[5];
    u8 f5;
    s16 f6;
    s16 f8;
} Sub2B4_u10;
typedef struct {
    u8 pad0[0x1E0];
    u16 f1E0;
    u16 pad1E2;
    u16 f1E4;
} SpawnedObj;
typedef struct {
    u8 pad0[6];
    u8 f6;
    u8 f7;
    u8 pad8[0x1EC];
    s16 f1F4;
    u8 pad1F6[0xBE];
    Sub2B4_u10 sub;
} Obj_ovl36_801627c8;
typedef struct {
    u8 pad0[6];
    s16 f6;
} Sub2B4_u14;
typedef struct {
    u8 pad0[6];
    u8 f6;
    u8 pad7[0x27];
    s16 f2E;
    u8 pad30[0x36];
    u16 f66;
    u8 pad68[0xCC];
    s16 f134;
    u8 pad136[4];
    s16 f13A;
    u8 pad13C[0xA4];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    u8 pad1E6[0xE];
    s16 f1F4;
    u8 pad1F6[0xBE];
    Sub2B4_u14 f2B4;
} Work_u14;
typedef struct {
    u8 pad0[0x19C2A];
    u16 f19C2A;
} GlobalC76B0_u14;
typedef struct {
    u32 f0;
    u8 pad4[0x120];
    s16 f124;
    s16 f126;
    s16 f128;
    u8 pad12A[6];
    s32 f130;
    s32 f134;
    u8 pad138[0x40];
} Part;
typedef struct {
    u8 pad0[4];
    u16 f4;
    u16 f6;
} Sub208;
typedef struct {
    u8 pad0[4];
    s32 f4;
    u8 pad8[0x1E0];
    s32 f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    u8 pad1F6[0x12];
    Sub208 *f208;
    u8 pad20C[0x28];
    Part *f234;
    u8 pad238[0x88];
    u8 f2C0;
} Work_u19;
typedef struct {
    u8 pad0[0x19A60];
    s32 f19A60;
    u8 pad19A64[0x14];
    u16 f19A78;
} S_800c76b0_u21;
typedef struct {
    u8 pad0[0x124];
    s16 f124;
    s16 f126;
    s16 f128;
    u8 pad12A[0x4E];
} Part_u21;
typedef struct {
    u8 pad0[4];
    s16 f4;
    s16 f6;
    u8 pad8[6];
    s8 fE;
} Sub208_u21;
typedef struct {
    u8 pad0[5];
    u8 f5;
    u8 f6;
    u8 pad7[0x1ED];
    s16 f1F4;
    u8 pad1F6[0x12];
    Sub208_u21 *f208;
    u8 pad20C[0x28];
    u8 *f234;
    u8 pad238[0x80];
    u8 f2B8;
} Work_u21;
typedef struct {
    u8 pad0[0x2A];
    s16 x;
    u8 pad1[6];
    s16 z;
} PosWork;
typedef struct {
    u8 b0;
    u8 b1;
    u16 h2;
    u16 h4;
} Ovl36Tbl;
typedef struct {
    u8 pad[0x19D3C];
    s32 *unk19D3C;
} S_800c76b0_u23;

extern void (*k_larva_main_state_tbl[])();
extern u8 k_larva_init_substate_tbl[];
extern u8 k_larva_spawn_limit_tbl[];
extern void (*k_larva_ai_state_tbl[])();
extern s32 g_room_flags;
extern s32 k_larva_spawner_ceil_tbl;
extern u8 k_larva_emit_delay_tbl[];
extern s32 k_larva_spawner_trig_tbl;
extern u8 k_larva_squash_fx_id_tbl[];
extern u8 k_larva_corpse_fade_delay_tbl[];
extern s32 k_gte_identity_mtx;
extern Ovl36Tbl k_larva_splatter_esp_tbl[];

extern void col_resolve_actor_all();
extern void col_check_actor_bg();
extern s32 shadow_alloc_slot();
extern s32 em_util_find_active_by_type();
extern s32 bitflag_test();
extern void actor_apply_local_vel_xz(void *, s32);
extern s32 actor_calc_turn_step_xz(void *, s32, s32, s32);
extern void blk_path_update_enemy_route(void *, void *, s32, s32);
extern s32 esp_spawn_with_rot();
extern f32 sndmgr_queue_actor_sfx();
extern s32 actor_apply_local_vel_yz();
extern void shadow_set_slot_color(void *, u32);
extern void actor_set_defeated_flag(void *);
extern void em_mgr_free_enemy(void *);
extern s32 actor_atan2_xz();
extern void esp_spawn_basic();
extern s32 em_mgr_spawn_enemy();
void larva_init_wall_pose(void *arg0, s32 arg1, s32 arg2, s32 arg3);
void larva_crawl_chase(Work *arg0, s32 arg1, s32 arg2);
void larva_spit_acid(void *arg0, s32 arg1, s32 arg2);
void larva_count_active(void *arg0);
void larva_spawn_splatter_fx(void *arg0, u8 arg1, u8 arg2);
void *larva_spawn_child(void *arg0, s16 arg1, s32 arg2, s32 arg3);

void larva_main(void *arg0) {
    extern S_800c76b0 g_game_state;

    u8 temp_v1;

    if (!(g_game_state.f19A60 & 0x20000000)) {
        temp_v1 = (*(u8 *)((s8 *)(arg0) + (0x26F)));
        if (temp_v1 & 0x7F) {
            (*(u8 *)((s8 *)(arg0) + (0x26F))) = (u8) (temp_v1 - 1);
        }
        k_larva_main_state_tbl[(*(u8 *)((s8 *)(arg0) + (4)))](arg0, (*(s32 *)((s8 *)(arg0) + (0x1A4))), (*(s32 *)((s8 *)(arg0) + (0x218))));
        col_resolve_actor_all(arg0);
        col_check_actor_bg(arg0, 0x400);
    }
}

void larva_init(LarvaInitActor *actor, s32 arg1, s32 arg2) {
    extern u32 actor_rand_u8(void);
    extern void skelanim_step_euler_keyframe();
    extern s32 g_player_actor;

    u32 i;
    LarvaInitSub *p;

    p = &actor->sub;
    actor->routine_state = (k_larva_init_substate_tbl[actor->spawn_type & 0xF] << 16) + 0x01000000;
    actor->dmg_flags = 0;
    actor->dmg_timer_b = 0;
    actor->dmg_timer_a = 0;
    for (i = 0; i < 12; i++) {
        actor->sub.words[i] = 0;
    }
    actor->hp = 1;
    actor->hit_zone_a = 0xD;
    actor->hit_zone_b = 0xD;
    actor->hit_zone_c = 0xD;
    actor->flags |= 0x04400002;
    shadow_alloc_slot(actor->shadow_slot, 0, 0xC801F4, 0, &actor->pos_x);
    actor->target_actor = &g_player_actor;
    actor->col_layer = 1;
    actor->col_y_min = -0xC8;
    actor->col_rad_a = 0x64;
    actor->col_rad_b = 0x64;
    actor->col_y_max = 0xC8;
    actor->col_w = 0xC8;
    actor->col_d = 0xC8;
    actor->col_radius = 0xC8;
    actor->col_flag_a = 1;
    actor->col_flag_b = 0;
    actor->col_off_x = 0;
    actor->col_off_z = 0;
    actor->floor_id = 0;
    p->fields.active_count = 0;
    p->fields.recount_timer = 0xF;
    p->fields.spit_cooldown = 0;
    actor->anim_state = (actor_rand_u8() & 0xF) << 16;
    skelanim_step_euler_keyframe(actor, arg1, arg2, 0x80);
    {
        u32 flags = actor->flags | 0x400000;
        s32 sw_id;
        if (((u32)actor << 1) & 1U) {
            s32 t0 = actor->mtx_words[0];
            s32 t1 = actor->mtx_words[1];
            s32 t2 = actor->mtx_words[2];
            s32 t3 = actor->mtx_words[3];
            s32 t4 = actor->mtx_words[4];
            s32 t5 = actor->mtx_words[5];
            s32 t6 = actor->pos_x;
            flags = t6;
            actor->pos_y = t0 + t1 + t2 + t3 + t4 + t5;
        }
        sw_id = actor->spawn_type;
        actor->flags = flags;
        switch (sw_id) {
    case 0x6001:
        {
            u16 a = actor->vel_x;
            u16 b = actor->vel_z;
            actor->flags = flags | 0x400;
            actor->rot_z = 0;
            actor->rot_x = 0;
            actor->rot_save_x = a;
            actor->rot_save_z = b;
            if (((u32)actor << 2) & 1U) actor->rot_save_z = b;
        }
        goto set_y;
    case 0x6002:
        actor->flags = flags | 0x80400;
        p->fields.spawn_limit = k_larva_spawn_limit_tbl[em_util_find_active_by_type(actor, 0, 0x3A, 0)];
        break;
    case 0x2003:
        larva_init_wall_pose(actor, (actor_rand_u8() & 0xFF) * 0x10, 0, 0x400);
        break;
    case 0x2004:
        larva_init_wall_pose(actor, 0x400, ((actor_rand_u8() & 0xFF) * 0x10) + 0x400, 0);
        break;
    case 0x2005:
        larva_init_wall_pose(actor, (actor_rand_u8() & 0xFF) * 0x10, 0, -0x400);
        break;
    case 0x2006:
        larva_init_wall_pose(actor, -0x400, ((actor_rand_u8() & 0xFF) * 0x10) + 0x400, 0);
        break;
    case 0x2008:
        actor->sub.fields.wall_mode = 1;
    default:
    set_y:
        actor->rot_y = (actor_rand_u8() & 0xFF) * 0x10;
        break;
    }
    }
    actor->vel_x = 0;
    actor->vel_y = 0;
    actor->vel_z = 0;
}

void larva_init_wall_pose(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    extern S_800c76b0_u2 g_game_state;

    (*(s16 *)((s8 *)(arg0) + (0x28A))) = 0x190;
    (*(s32 *)(arg0)) |= 0x0800040C;
    (*(s16 *)((s8 *)(arg0) + (0x64))) = (s16) arg1;
    (*(s16 *)((s8 *)(arg0) + (0x66))) = (s16) arg2;
    (*(s16 *)((s8 *)(arg0) + (0x68))) = (s16) arg3;
    (*(s16 *)((s8 *)(arg0) + (0x134))) = 0;
    (*(s8 *)((s8 *)(arg0) + (0x2C0))) = 1;
    if ((g_game_state.f19AAC - 0xE10) < (*(s32 *)((s8 *)(arg0) + (0x2C)))) {
        (*(s32 *)(arg0)) |= 0x04000000;
    }
}

void larva_ai_dispatch(void *arg0, s32 arg1, s32 arg2) {
    extern S_800c76b0_u3 g_game_state;

    u8 *p;

    p = (u8 *)arg0 + 0x2B4;
    if (p[4] != 0) {
        p[4]--;
        if (p[4] == 0) {
            g_game_state.f19A78 &= 0xFFEF;
        }
    }
    if (p[1] != 0) {
        p[1]--;
    }
    k_larva_ai_state_tbl[(*(u8 *)((s8 *)(arg0) + (5)))](arg0, arg1, arg2);
}

void larva_crawl_or_spit(void *arg0, s32 arg1, s32 arg2) {
    if (bitflag_test(&g_room_flags, 0x1F) == 0) {
        if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
            larva_crawl_chase(arg0, arg1, arg2);
            return;
        }
        larva_spit_acid(arg0, arg1, arg2);
    }
}

void larva_crawl_chase(Work *arg0, s32 arg1, s32 arg2) {
    extern u32 actor_rand_u8(void);
    extern void skelanim_step_euler_keyframe(void *, s32, s32, s32);
    extern GlobalC76B0 g_game_state;
    extern Work g_player_actor;

    VECTOR pos;
    Sub2B4 *s2 = &arg0->f2B4;
    s16 turn;

    pos.vx = g_player_actor.f28;
    pos.vz = g_player_actor.f30;
    switch (arg0->sub_state.bytes.step) {
    case 0:
        arg0->sub_state.bytes.step = 1;
        arg0->f1E0 = 2;
        arg0->f206 = (actor_rand_u8() + 1) & 7;
    case 1:
        if (arg0->f206 == 0) {
            turn = actor_calc_turn_step_xz(arg0, pos.vx, pos.vz, 2);
            arg0->f206 = 4;
        } else {
            turn = 0;
        }
        break;
    case 2:
        pos.vy = 0;
        blk_path_update_enemy_route(arg0, &pos, 0, 0);
        turn = actor_calc_turn_step_xz(arg0, arg0->f260, arg0->f262, 2);
        if (--arg0->f1F4 == 0) {
            arg0->sub_state.bytes.step = 1;
        }
        break;
    }
    arg0->f206--;
    arg0->f66 += (s2->f4 == 0) ? turn : -turn;
    actor_apply_local_vel_xz(arg0, 0);
    if (arg0->f2B4.f4 == 0) {
        if (!(g_game_state.f19A78 & 0x10)) {
            if (actor_calc_turn_step_xz(arg0, g_game_state.f19AA8, g_game_state.f19AB0, 0x100) == 0 && arg0->f28C < 1800) {
                if ((0x27E4 >> (actor_rand_u8() & 0xF)) & 1) {
                    g_game_state.f19A78 |= 0x10;
                    s2->f4 = 90;
                    arg0->sub_state.pair = 0x100;
                }
            }
        }
    }
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80);
}

void larva_spit_acid(void *arg0, s32 arg1, s32 arg2) {
    extern s32 skelanim_step_euler_keyframe();

    SVECTOR sv1;
    SVECTOR sv2;
    u16 temp_v0;
    u8 temp_v1;
    s32 p;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (7)));
    switch (temp_v1) {
    case 0:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x01003F00;
        (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = 0x1EU;

    case 1:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x40);
        temp_v0 = (*(u16 *)((s8 *)(arg0) + (0x1F4))) - 1;
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = temp_v0;
        if ((temp_v0 << 0x10) == 0) {
            (*(u8 *)((s8 *)(arg0) + (7))) = 2U;
            return;
        }
        return;
    case 2:
        p = (*(s32 *)((s8 *)(arg0) + (0x234)));
        (*(u8 *)((s8 *)(arg0) + (7))) = 3U;
        sv1.vx = 0;
        sv1.vy = 0;
        sv1.vz = 0;
        sv2.vx = 0;
        sv2.vy = 0;
        sv2.vz = 0;
        esp_spawn_with_rot(0x2B001000, (*(s16 *)((s8 *)(arg0) + (0x66))), p + 0x328, &sv1, &sv2);
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x3F00;
        sndmgr_queue_actor_sfx(0, arg0);

    case 3:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x40);
        if ((*(u8 *)((s8 *)(arg0) + (0x1EA))) == 0) {
            (*(s16 *)((s8 *)(arg0) + (6))) = 0;
        }
        break;
    }
}

void larva_drop_from_ceiling(void *arg0, s32 arg1, s32 arg2) {
    extern s32 skelanim_step_euler_keyframe();

    s16 temp_v1;

    if (bitflag_test(&g_room_flags, 0x1F) == 0) {
        if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
            (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
            (*(s16 *)((s8 *)(arg0) + (0x1E2))) = 0x28;
            (*(s16 *)((s8 *)(arg0) + (0x68))) = 0x200;
            (*(s16 *)((s8 *)(arg0) + (0x1E4))) = 0;
            (*(s16 *)((s8 *)(arg0) + (0x1E0))) = 0;
            (*(u8 *)((s8 *)(arg0) + (0x26F))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x26F))) | 0x80);
            (*(u16 *)((s8 *)(arg0) + (0x1AA))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0xBFFF);
        }
        if ((*(s16 *)((s8 *)(arg0) + (0x1E2))) < 0x258) {
            (*(s16 *)((s8 *)(arg0) + (0x1E2))) = (s16) ((u16) (*(s16 *)((s8 *)(arg0) + (0x1E2))) + 0x28);
        }
        actor_apply_local_vel_yz(arg0, 0, -(*(s16 *)((s8 *)(arg0) + (0x68))));
        temp_v1 = (*(s16 *)((s8 *)(arg0) + (0x25E)));
        if ((*(s32 *)((s8 *)(arg0) + (0x2C))) >= temp_v1) {
            (*(s32 *)((s8 *)(arg0) + (0x2C))) = (s32) temp_v1;
            (*(s16 *)((s8 *)(arg0) + (0x68))) = 0;
            (*(s8 *)((s8 *)(arg0) + (5))) = 0;
            (*(u16 *)((s8 *)(arg0) + (6))) = 0;
            (*(u8 *)((s8 *)(arg0) + (0x26F))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x26F))) & 0x7F);
            sndmgr_queue_actor_sfx(1, arg0);
        }
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80);
    }
}

void larva_spawner_ceiling(void *arg0) {
    ((s32 (*)()) (&k_larva_spawner_ceil_tbl)[(*(u8 *)((s8 *)(arg0) + (6)))])();
    larva_count_active(arg0);
}

void larva_spawner_wait_player(Work_u9 *arg0) {
    extern u32 actor_rand_u8(void);
    extern Work_u9 g_player_actor;

    Work_u9 *pl = &g_player_actor;
    SubWork *sub = &arg0->sub;
    u32 st;

    if (*((u8 *)arg0 + 7) == 0) {
        *((u8 *)arg0 + 7) = 1;
        arg0->f1F4 = 300 - (actor_rand_u8() & 0x1F);
    }
    if (arg0->f270 != 0) {
        st = pl->f4 & 0xFFFF0000;
        if (st == 0x01010000 || st == 0x01030000) {
            arg0->f1F4 -= 10;
        } else if (st == 0x01020000) {
            arg0->f1F4 -= 15;
        }
        if (--arg0->f1F4 <= 0 || pl->f1F2 < 0) {
            if ((0x5335 >> (actor_rand_u8() & 0xF)) & 1) {
                sub->f5 = ((0x990 >> (actor_rand_u8() & 0xF)) & 1) ? 5 : 2;
                sub->f6 = pl->f2A;
                sub->f8 = pl->f32;
                *(s16 *)((u8 *)arg0 + 6) = 0x100;
            }
            arg0->f1F4 = 0;
        }
    }
}

void larva_spawner_emit(Obj_ovl36_801627c8 *arg0) {
    extern s32 actor_rand_u8(void);

    Sub2B4_u10 *sub = &arg0->sub;

    if (arg0->f7 == 0) {
        while (--sub->f5 != 0xFF) {
            s32 x = sub->f6 + (((actor_rand_u8() & 0xF) - 7) * 0x10);
            s32 z = sub->f8 + (((actor_rand_u8() & 0xF) - 7) * 0x10);
            SpawnedObj *o = larva_spawn_child(arg0, 0x6001, x, z);
            if (o == NULL) {
                break;
            }
            o->f1E0 = sub->f6;
            o->f1E4 = sub->f8;
            if ((arg0->f1F4 = k_larva_emit_delay_tbl[actor_rand_u8() & 7]) != 0) {
                arg0->f7 = 1;
                return;
            }
        }
        arg0->f7 = 0;
        arg0->f6++;
        return;
    }
    if (--arg0->f1F4 == 0) {
        arg0->f7 = 0;
    }
}

void larva_spawner_reset(void *arg0) {
    (*(s16 *)((s8 *)(arg0) + (6))) = 0;
}

void larva_count_active(void *arg0) {
    u8 *temp_s0;

    temp_s0 = (u8 *)arg0 + 0x2B4;
    if (temp_s0[3] == 0) {
        temp_s0[2] = em_util_find_active_by_type(arg0, 0, 0x3B, 0);
        temp_s0[3] = 0xF;
    } else {
        temp_s0[3]--;
    }
}

void larva_idle_wriggle(s32 arg0, s32 arg1, s32 arg2) {
    extern s32 skelanim_step_euler_keyframe();

    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80);
}

void larva_circle_patrol(Work_u14 *arg0, s32 arg1, s32 arg2) {
    extern u32 actor_rand_u8(void);
    extern s32 skelanim_step_euler_keyframe(void *, s32, s32, s32);
    extern GlobalC76B0_u14 g_game_state;

    Sub2B4_u14 *s1 = &arg0->f2B4;

    if (arg0->f6 == 0) {
        arg0->f6 = 1;
        arg0->f1E0 = 2;
        arg0->f1E4 = 0;
        arg0->f1E2 = 0;
        s1->f6 = (actor_rand_u8() & 1) ? 2 : -2;
        arg0->f1F4 = 0x1000;
    }
    arg0->f66 += s1->f6;
    actor_apply_local_vel_xz(arg0, 0);
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80);
    arg0->f1F4 -= 2;
    if (arg0->f1F4 < 0) {
        s1->f6 *= -1;
        arg0->f1F4 = 0x1000;
    }
    if (g_game_state.f19C2A == 0x11) {
        arg0->f134 = arg0->f2E;
        arg0->f13A = -arg0->f2E;
    } else {
        arg0->f134 = -200;
        arg0->f13A = 200;
    }
}

void larva_spawner_trigger(void *arg0) {
    ((s32 (*)()) (&k_larva_spawner_trig_tbl)[(*(u8 *)((s8 *)(arg0) + (6)))])();
    larva_count_active(arg0);
}

void larva_spawner_check_event(void *arg0) {
    void *temp_v1;

    temp_v1 = (unsigned char *)(arg0) + 0x2B4;
    if ((*(s16 *)((s8 *)(arg0) + (0x270))) != 0) {
        (*(s16 *)((s8 *)(arg0) + (0x270))) = 0;
        (*(s8 *)((s8 *)(temp_v1) + (5))) = 5;
        (*(u16 *)((s8 *)(temp_v1) + (6))) = (u16) (*(u16 *)((s8 *)(arg0) + (0x2A)));
        (*(u16 *)((s8 *)(temp_v1) + (8))) = (u16) (*(u16 *)((s8 *)(arg0) + (0x32)));
        (*(s16 *)((s8 *)(arg0) + (6))) = 0x100;
    }
}

void larva_spawner_trigger_reset(void *arg0) {
    (*(s16 *)((s8 *)(arg0) + (6))) = 0;
}

void larva_damage_noop(void) {

}

void larva_death_squash(Work_u19 *arg0, s32 arg1, s32 arg2) {
    extern void skelanim_step_euler_keyframe(void *, s32, s32, s32);

    Sub208 *p208 = arg0->f208;
    u32 i;
    Part *p;

    if (*((u8 *)arg0 + 6) == 0) {
        *((u8 *)arg0 + 6) = 1;
        arg0->f1E8 = 0;
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80);
        larva_spawn_splatter_fx(arg0, 0, k_larva_squash_fx_id_tbl[*((u8 *)arg0 + 5) - 1]);
        shadow_set_slot_color(p208, 0xAF4FAF00);
        if (arg0->f2C0 != 0) {
            actor_set_defeated_flag(arg0);
        }
        arg0->f1F4 = 0x1000;
        for (i = 0; i < 3; i++) {
            p = &arg0->f234[i];
            p->f124 = 0x1000;
            p->f126 = 0x1000;
            p->f128 = 0x1000;
            p->f130 = 0x400000;
            p->f134 = 0x10101000;
            p->f0 |= 0x480;
        }
    } else {
        for (i = 0; i < 3; i++) {
            p = &arg0->f234[i];
            p->f126 = arg0->f1F4;
        }
        arg0->f1F4 -= 0x200;
        p208->f6 += 0x20;
        p208->f4 += 0x10;
        if (arg0->f1F4 < 0x100) {
            arg0->f1F4 = 0x1000;
            arg0->f4 = (*((u8 *)arg0 + 5) << 16) + 0x07000000;
        }
    }
}

void larva_attack_noop(void) {

}

void larva_corpse_fade(Work_u21 *arg0) {
    extern S_800c76b0_u21 g_game_state;

    Sub208_u21 *p208 = arg0->f208;
    u32 i;

    switch (arg0->f6) {
    case 0:
        arg0->f6 = 1;
        arg0->f1F4 = k_larva_corpse_fade_delay_tbl[arg0->f5 - 1];
    case 1:
        if (g_game_state.f19A60 >= 0) {
            if (--arg0->f1F4 == 0) {
                arg0->f6 = 2;
                arg0->f1F4 = 0x1000;
            }
        }
        break;
    case 2:
        if (g_game_state.f19A60 >= 0) {
            for (i = 0; i < 3; i++) {
                Part_u21 *p = (Part_u21 *)(arg0->f234 + i * 0x178);
                s16 v = arg0->f1F4;
                p->f128 = v;
                p->f124 = v;
            }
            arg0->f1F4 -= 0x80;
            if (arg0->f1F4 < 0) {
                arg0->f1F4 = 0;
            }
            if (p208->f6 != 0) {
                p208->f6 -= 4;
                if (p208->f6 <= 0) {
                    p208->f6 = 0;
                }
            }
            if (p208->f4 != 0) {
                p208->f4 -= 12;
                if (p208->f4 <= 0) {
                    if (arg0->f2B8 != 0) {
                        g_game_state.f19A78 &= 0xFFEF;
                    }
                    p208->fE = 0;
                    em_mgr_free_enemy(arg0);
                }
            }
        }
        break;
    }
}

void larva_spawn_splatter_fx(void *arg0, u8 arg1, u8 arg2) {
    extern PosWork g_player_actor;

    LarvaSplatterActor *actor = (LarvaSplatterActor *)arg0;
    SVECTOR sv;
    Ovl36Tbl *tbl;
    s16 ang;
    LarvaSplatterPart *p;
    u32 id;

    tbl = &k_larva_splatter_esp_tbl[arg2];
    ang = actor_atan2_xz(actor->pos_x, actor->pos_z, g_player_actor.x, g_player_actor.z);
    p = &actor->parts[arg1];
    id = (tbl->b0 & 0x7F) << 24;
    sv.vx = p->world_x;
    sv.vy = p->world_y;
    sv.vz = p->world_z;
    id |= (tbl->b1 + tbl->h2) << 16;
    id |= tbl->h4;
    esp_spawn_basic(id, ang, &k_gte_identity_mtx, &sv);
}

void larva_set_target_damage(s32 arg0, s32 arg1) {
    extern S_800c76b0_u23 g_game_state;
    extern s32 g_player_actor;

    s32 *var_a0;

    if (arg0 != 0) {
        var_a0 = g_game_state.unk19D3C;
    } else {
        var_a0 = &g_player_actor;
    }
    (*(s8 *)((s8 *)(var_a0) + (4))) = 2;
    (*(s8 *)((s8 *)(var_a0) + (5))) = (s8) arg1;
    (*(s8 *)((s8 *)(var_a0) + (6))) = 0;
    (*(s8 *)((s8 *)(var_a0) + (7))) = 0;
    (*(u8 *)((s8 *)(var_a0) + (0x26F))) |= 0x80;
}

void *larva_spawn_child(void *arg0, s16 arg1, s32 arg2, s32 arg3) {
    void *temp_s0;
    void *temp_v0;

    temp_s0 = (unsigned char *)(arg0) + 0x2B4;
    if ((u8) (*(u8 *)((s8 *)(temp_s0) + (2))) < (u8) (*(u8 *)((s8 *)(temp_s0) + (0xA)))) {
        temp_v0 = em_mgr_spawn_enemy(0x3B);
        if (temp_v0 != NULL) {
            if ((*(s32 *)(arg0)) & 0x2000) {
                (*(s32 *)(temp_v0)) = (s32) ((*(s32 *)(temp_v0)) | 0x2000);
            }
            (*(s16 *)((s8 *)(temp_v0) + (0x1AA))) = arg1;
            (*(s32 *)((s8 *)(temp_v0) + (0x28))) = arg2;
            {
                s32 t2c = (*(s32 *)((s8 *)(arg0) + (0x2C)));
                (*(s32 *)((s8 *)(temp_v0) + (0x30))) = arg3;
                (*(s32 *)((s8 *)(temp_v0) + (0x2C))) = t2c;
            }
            (*(u8 *)((s8 *)(temp_s0) + (2))) = (u8) ((*(u8 *)((s8 *)(temp_s0) + (2))) + 1);
            return temp_v0;
        }
        return NULL;
    }
    return NULL;
}

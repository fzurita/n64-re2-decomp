/* Merged Pure-C TU: ovl20/ovl20_mod_01 (4 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

typedef struct {
    u8 pad0[0x1828C];
    u8 **f1828C;
    u8 pad18290[0x17D0];
    s32 f19A60;
} GlobalC76B0;
typedef struct {
    u8 pad0[8];
    u8 f08[0x44];
    s32 f4C;
    s32 f50;
    s32 f54;
    u8 f58[2];
    s16 f5A;
    u8 pad5C[0xC4];
    u8 *f120;
    u8 pad124[0x54];
} Part178;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x284];
        s32 f284;
        u8 pad288[0x298 - 0x288];
        void (*f298[0x40])(void *);
        void (*f398[0x40])(void *);
        u8 pad498[0x19A3C - 0x18498];
        u32 f1A3C;
    } s18000;
} GameState;
typedef struct {
    u32 f00;
    u8 pad04[0x5C];
    s32 f60;
    u8 pad64[0x120 - 0x64];
    u8 *f120;
    s16 f124;
    s16 f126;
    s16 f128;
    u8 pad12A[6];
    s16 f130;
    s16 f132;
    s16 f134;
    s16 f136;
    s16 f138;
    s16 f13A;
    u8 pad13C[0x178 - 0x13C];
} Part178_u2;
typedef struct {
    u8 pad[0x19AA8];
    s32 unk19AA8;
    s32 unk19AAC;
    s32 unk19AB0;
} S_800c76b0;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
} SVECTOR;
typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
} VECTOR;
typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;
typedef struct {
    u32 f00;
    s32 f04;
    u8 pad08[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x30];
    SVECTOR rot;
    u8 pad6A[0x1F4];
    s16 f25E;
    u8 pad260[0x2C];
    u32 f28C;
    u8 pad290[0x24];
    u16 f2B4;
    u16 f2B6;
    u8 f2B8;
    u8 f2B9;
} Work;
typedef struct {
    u8 pad0[0x19A76];
    u8 f19A76;
    u8 pad19A77[0x31];
    s32 f19AA8;
    s32 pad19AAC;
    s32 f19AB0;
    u8 pad19AB4[0x23B];
    u8 f19CEF;
} GState;
typedef struct {
    u8 pad[0x18290];
    s32 f18290;
} S_800c76b0_u9;
typedef struct {
    u8 pad00[4];
    s32 f04;
    u8 pad08[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
} PlayerWork;
typedef struct {
    u8 pad00[0x18000];
    struct {
        u8 pad00[0x1A85];
        u8 f1A85;
        u8 pad1A86[0x22];
        union {
            s32 w;
            struct { s16 hi, lo; } h;
        } f1AA8;
        s32 f1AAC;
        union {
            s32 w;
            struct { s16 hi, lo; } h;
        } f1AB0;
        u8 pad1AB4[0x32];
        s16 f1AE6;
        u8 pad1AE8[0x1BC];
        s32 f1CA4;
        s32 f1CA8;
        u8 pad1CAC[0x24];
        void *f1CD0;
        u8 pad1CD4[0x1B];
        u8 f1CEF;
    } s18000;
} GameState_u13;
typedef struct {
    u8 pad00[4];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f04;
    u8 pad08[0x20];
    s16 f28;
    s16 f2A;
    s32 f2C;
    s16 f30;
    s16 f32;
    u8 pad34[0x32];
    u16 f66;
    u8 pad68[0x180];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    s16 f1F6;
    u8 pad1F8[0x2C];
    s32 f224;
    s32 f228;
    u8 pad22C[8];
    u8 *f234;
    u8 pad238[0x24];
    u8 f25C;
    u8 pad25D[0x2F];
    u32 f28C;
    u8 pad290[0x28];
    s8 f2B8;
    s8 f2B9;
    u8 pad2BA[2];
    s8 f2BC;
    u8 pad2BD[1];
    s8 f2BE;
} Work_u13;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR_u19;
typedef struct {
    u8 pad00[0x38];
    u8 f38[0x14];
    s32 f4C;
    s32 f50;
    s32 f54;
    u8 pad58[0x120];
} Part;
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
    u8 pad08[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x32];
    s16 f66;
    u8 pad68[0x142];
    s16 f1AA;
    u8 pad1AC[0x3C];
    union {
        u32 w;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } f1E8;
    u8 pad1EC[0x8];
    s16 f1F4;
    u8 pad1F6[0x3E];
    Part *f234;
    u8 pad238[0x24];
    u8 f25C;
    u8 pad25D[0x2F];
    u32 f28C;
    u8 pad290[0x24];
    u16 f2B4;
    u8 pad2B6[0x4];
    u16 f2BA;
    s8 f2BC;
    u8 pad2BD;
    s8 f2BE;
} Work_u19;
typedef struct {
    u8 pad0[0x19A76];
    u8 f19A76;
    u8 pad1[0x19CEF - 0x19A77];
    u8 f19CEF;
    u8 pad2[0x19D44 - 0x19CF0];
    u32 *f19D44;
} S_c76b0;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR_u23;
typedef struct {
    u8 pad0[4];
    s32 f4;
    u8 pad8[0x1EC];
    s16 f1F4;
    u8 pad1F6[0x96];
    u32 f28C;
    u8 pad290[0x26];
    u16 f2B6;
    u8 pad2B8[1];
    u8 f2B9;
} Work_u24;
typedef struct {
    u8 pad0[0x19AA8];
    s32 f19AA8;
    u8 pad19AAC[4];
    s32 f19AB0;
    u8 pad19AB4[0x23B];
    u8 f19CEF;
} GlobalC76B0_u24;
typedef struct {
    u8 pad[0x19AA8];
    s32 f19AA8;
    s32 pad2;
    s32 f19AB0;
} S_c76b0_u25;
typedef struct {
    s16 x, y, z;
} SVec;
typedef struct {
    u8 pad0[0x66];
    s16 f66;
    u8 pad68[0x1CC];
    u8 *f234;
} EnemyWork;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR_u31;
typedef struct {
    s32 m[8];
} MATRIX_u31;
typedef struct {
    u8 pad00[0x50];
    s32 f50;
} Part_u31;
typedef struct {
    u8 pad00[0x28];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x200];
    Part_u31 *f234;
    u8 pad238[0x87];
    u8 f2BF;
    s8 f2C0;
    u8 pad2C1;
    s16 f2C2;
} Work_u31;
typedef struct {
    u8 pad0[0x19AA8];
    s32 f19AA8;
    s32 pad1;
    s32 f19AB0;
} S_c76b0_u31;
typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR_u1_2;
typedef struct {
    u8 pad00[0x18000];
    struct {
        u8 pad00[0x1AA8];
        union {
            s32 w;
            struct { s16 hi, lo; } h;
        } f1AA8;
        s32 f1AAC;
        union {
            s32 w;
            struct { s16 hi, lo; } h;
        } f1AB0;
    } s18000;
} GameState_u1;
typedef struct {
    u8 pad00[4];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f04;
    u8 pad08[0x22];
    s16 f2A;
    s32 f2C;
    u8 pad30[2];
    s16 f32;
    u8 pad34[0x32];
    u16 f66;
    u8 pad68[0x1CC];
    u8 *f234;
    u8 pad238[0x36];
    u8 f26E;
    u8 pad26F[0x29];
    s32 f298;
    u8 pad29C[0x1E];
    u16 f2BA;
    s8 f2BC;
    u8 pad2BD[1];
    s8 f2BE;
    u8 f2BF;
    u8 pad2C0[4];
    u8 f2C4;
} Work_u1;
typedef struct {
    u8 b0;
    u8 b1;
} DmgEntry;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR_u2;
typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR_u1;
typedef struct {
    u32 f00;
    u32 f04;
    u8 pad08[0x16];
    s16 f1E;
    u8 pad20[2];
    s16 f22;
    u8 pad24[2];
    s16 f26;
    u8 pad28[0x10];
    MATRIX f38;
    u8 pad58[8];
    union {
        s32 w;
        struct { u8 b0, b1, b2, b3; } b;
    } f60;
    u8 pad64[0xAD];
    s8 f111;
    s8 f112;
    u8 pad113[9];
    s16 f11C;
    s16 f11E;
    u8 pad120[4];
    s16 f124;
    s16 f126;
    s16 f128;
    u8 pad12A[6];
    u8 f130;
    u8 pad131[0x47];
} Part_u2_2;
typedef struct {
    u8 pad00[0x66];
    s16 f66;
    u8 pad68[0x19F];
    s8 f207;
    u8 pad208[0x2C];
    Part_u2_2 *f234;
    u8 pad238[0x26];
    s16 f25E;
    u8 pad260[0x5A];
    u16 f2BA;
} Work_u2_2;
typedef struct {
    u32 f0;
    u8 pad4[0x56];
    u16 f5A;
    u8 pad5C[0x11C];
} Part_u2;
typedef struct {
    u8 pad0[4];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f4;
    u8 pad8[0x5E];
    u16 f66;
    u8 pad68[0x180];
    s32 f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    u8 pad1F6[0x3E];
    Part_u2 *f234;
    u8 pad238[0x24];
    u8 f25C;
    u8 pad25D[0x5D];
    u16 f2BA;
    u8 pad2BC[2];
    u8 f2BE;
} Work_u2;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR_u3;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x1A76];
        u8 f1A76;
    } s18000;
} GameState_u3;
typedef struct {
    u8 pad[0x19A5C];
    s32 unk19A5C;
} S_800c76b0_u3;
typedef struct {
    u8 pad0[4];
    s32 f4;
    u8 pad8[0x1D8];
    s16 f1E0;
    u8 pad1E2[2];
    s16 f1E4;
    u8 pad1E6[2];
    s32 f1E8;
    u8 pad1EC[0x70];
    s8 f25C;
    u8 pad25D[0x12];
    u8 f26F;
} Work_u3;
typedef struct {
    u8 pad0[0x19A5C];
    u32 f19A5C;
} GlobalC76B0_u3;

extern u8 g_player_actor[];
extern u8 *g_actor_ptr_list[];
extern void (*k_g_adult_main_state_tbl[])(u8 *, s32, s32);
extern s8 k_g_adult_body_pulse_curve[];
extern s8 g_g_adult_eye_uv_target_x;
extern s8 g_g_adult_eye_uv_target_y;
extern s8 g_g_adult_eye_uv_x;
extern s8 g_g_adult_eye_uv_y;
extern s16 g_g_adult_eye_uv_vel_x;
extern s16 g_g_adult_eye_uv_vel_y;
extern s32 k_g_adult_move_think_tbl;
extern s32 k_g_adult_move_exec_tbl;
extern s32 g_player_state_word;
extern s32 k_gte_identity_mtx;
extern DmgEntry k_g_adult_weapon_dmg_tbl[];
extern s32 k_g_adult_event_grab_tbl;
extern s32 k_g_adult_pl_death_tbl;
extern s32 g_em_eyeball_tex_slot;

extern void actor_trigger_anim_sfx();
extern void ik_calc_head_yaw_offset();
extern void col_actor_vs_actor();
extern void col_update_actor_cylinders();
extern void col_check_actor_bg();
extern void blk_path_update_enemy_route();
extern s32 skin_update_and_draw_part();
extern void shadow_alloc_slot(void *, s32, u32, s32, void *);
extern s32 skin_init_single_joint_part(void *, s32);
extern void gte_apply_matrix_asm(MATRIX *, SVECTOR *, VECTOR *);
extern s32 sca_check_actor_collision(VECTOR *, s32, s32, s32);
extern s32 geom2d_point_in_quad();
extern s32 actor_atan2_xz(s32, s32, s32, s32);
extern s32 actor_within_xz_dist(void *, void *, s32);
extern void pad_rumble_add_small(s32, s32);
extern s32 pl_apply_damage(s32, s32);
extern s32 gte_mul_matrix0_asm();
extern void mirror_post_pass_noop(void *, s32);
extern s32 actor_set_defeated_flag(void *);
extern s32 skelanim_step_mtx_keyframe();
extern f32 sndmgr_queue_sfx_3d();
extern void actor_scroll_part_tex_uv(s32, s16, s16, s32);
typedef struct {
    u8 pad00[0x0C];
    union {
        s16 s;
        u16 u;
    } pulse_weight;
    u8 pad0E[2];
    union {
        s16 s;
        u16 u;
    } melt_weight;
} GAdultMorphCtrl;

typedef struct {
    u8 pad00[4];
    u16 radius_x;
    u16 radius_z;
    u8 pad08[0x10];
    u32 color_rgba;
} GAdultShadowSlot;

typedef struct {
    union {
        s16 s;
        u16 u;
    } radius_x;
    union {
        s16 s;
        u16 u;
    } radius_z;
    s16 off_x;
    s16 off_z;
    s16 off_y;
    union {
        s16 s;
        u16 u;
    } width_x;
    union {
        s16 s;
        u16 u;
    } width_z;
    s16 height;
    s32 pad10;
    s32 world_x;
    s32 world_y;
    s32 world_z;
} GAdultColCyl;

typedef struct {
    union {
        u32 u;
        s32 s;
    } flags;
    u8 pad04[4];
    union {
        u8 raw[0x20];
        struct {
            s16 m[3][3];
            s16 pad;
            union {
                s32 full;
                struct {
                    s16 hi;
                    u16 lo;
                } half;
            } tx;
            union {
                s32 full;
                struct {
                    s16 hi;
                    u16 lo;
                } half;
            } ty;
            union {
                s32 full;
                struct {
                    s16 hi;
                    u16 lo;
                } half;
            } tz;
        } mtx;
    } local;
    u8 pad28[0x10];
    u8 world_mtx[0x14];
    union {
        s32 full;
        struct {
            s16 hi;
            s16 lo;
        } half;
    } world_x;
    union {
        s32 full;
        struct {
            s16 hi;
            s16 lo;
        } half;
    } world_y;
    union {
        s32 full;
        struct {
            s16 hi;
            s16 lo;
        } half;
    } world_z;
    union {
        s16 arr[3];
        struct {
            s16 x;
            union {
                s16 s;
                u16 u;
            } y;
            s16 z;
        } axis;
    } rot;
    u8 pad5E[2];
    union {
        s32 s;
        u32 u;
    } tint_rgb;
    u8 pad64[0xB8];
    s16 blood_drip_timer;
    u8 pad11E[2];
    GAdultMorphCtrl *morph;
    union {
        s16 s;
        u16 u;
    } scale_x;
    union {
        s16 s;
        u16 u;
    } scale_y;
    union {
        s16 s;
        u16 u;
    } scale_z;
    u8 pad12A[6];
    s16 spring_rot_x;
    s16 spring_rot_y;
    s16 spring_vel_x;
    s16 spring_vel_y;
    s16 spring_limit_x;
    s16 spring_limit_y;
    u8 pad13C[0x3C];
} GAdultPart;

typedef struct {
    u32 flags;
    union {
        s32 word;
        struct {
            u8 main;
            union {
                s8 s;
                u8 u;
            } sub;
            u8 step;
            u8 substep;
        } bytes;
    } state;
    u8 enemy_id;
    u8 pad09[4];
    u8 col_mask;
    u8 pad0E[0x1A];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x32];
    union {
        s16 s;
        u16 u;
    } rot_y;
    u8 pad68[0xC4];
    GAdultColCyl col_cyl[3];
    u8 pad18C[0x18];
    s32 anim_bank_a;
    u8 pad1A8[2];
    union {
        u16 u;
        s16 s;
    } status_flags;
    u8 pad1AC[0x34];
    s16 vel_x;
    s16 vel_y;
    s16 vel_z;
    u8 pad1E6[2];
    union {
        s32 word;
        struct {
            u8 anim_id;
            u8 frame;
            s8 flags;
            u8 mode;
        } bytes;
    } anim_cmd;
    u8 pad1EC;
    s8 anim_rate_a;
    s8 anim_rate_b;
    s8 anim_rate_c;
    u8 pad1F0[2];
    s16 hp;
    union {
        s16 s;
        u16 u;
    } timer_a;
    union {
        s16 s;
        u16 u;
    } timer_b;
    u8 pad1F8[0x0E];
    union {
        s8 s;
        u8 u;
    } step_cnt_a;
    union {
        s8 s;
        u8 u;
    } step_cnt_b;
    GAdultShadowSlot *shadow_slot;
    u8 pad20C[8];
    s32 *anim_event_ptr;
    s32 anim_bank_b;
    u8 pad21C[0x18];
    GAdultPart *parts;
    u8 pad238[0x18];
    u8 *target_actor;
    u8 pad254[8];
    u8 col_flags;
    s8 sound_bank;
    u8 pad25E[6];
    s16 hit_off_x;
    u8 pad266[2];
    s16 hit_off_y;
    u8 pad26A[2];
    s16 hit_off_z;
    u8 pad26E;
    union {
        s8 s;
        u8 u;
    } invuln_timer;
    u16 spawn_flags;
    u8 pad272[0x12];
    s32 col_cyl_count;
    u8 pad288[2];
    s16 col_radius;
    u8 pad28C[0x18];
    void *render_cb;
    u8 pad2A8[0x0C];
    union {
        s16 s;
        u16 u;
    } attack_cooldown;
    s16 phase_timer;
    u8 idle_timer;
    union {
        s8 s;
        u8 u;
    } grab_cooldown;
    u16 ai_flags;
    s8 arm_hp;
    union {
        s8 s;
        u8 u;
    } pulse_phase;
    union {
        s8 s;
        u8 u;
    } flinch_timer;
    union {
        s8 s;
        u8 u;
    } acid_flag;
    u8 pad2C0[4];
    union {
        s8 s;
        u8 u;
    } fire_fx_timer;
} GAdultWork;

void g_adult_update_blood_spray(Work_u31 *arg0);
void g_adult_arm_sever_react(GAdultWork *arg0, s32 arg1, s32 arg2);
void g_adult_update_severed_arm(Work_u2_2 *arg0, Part_u2_2 *arg1);
void g_adult_die_melt(GAdultWork *arg0, s32 arg1, s32 arg2);
void g_adult_player_grab_update(void *arg0);
void g_adult_player_death_update(void *arg0);
void g_adult_update_eyeball_uv(s32 arg0, s32 arg1);

void g_adult_update(GAdultWork *arg0) {
    extern u32 actor_rand_u8(void);
    extern void gte_rot_matrix_yxz();
    extern void morph_anim_eval_part_and_bones();
    extern void morph_anim_eval_bones_only();
    extern GlobalC76B0 g_game_state;
    extern u8 g_player_pos[];

    s32 pad[2];
    s16 sp18;
    GAdultPart *part;
    u8 **p;

    blk_path_update_enemy_route(arg0, g_player_pos, 0, 0);
    if (g_game_state.f19A60 & 0x20000000) {
        return;
    }
    if (arg0->invuln_timer.u & 0x7F) {
        arg0->invuln_timer.u -= 1;
    }
    if (arg0->flinch_timer.u & 0x7F) {
        arg0->flinch_timer.u -= 1;
    }
    k_g_adult_main_state_tbl[arg0->state.bytes.main](arg0, arg0->anim_bank_a, arg0->anim_bank_b);
    if (arg0->attack_cooldown.u != 0) {
        arg0->attack_cooldown.u -= 1;
    }
    if (arg0->grab_cooldown.u != 0) {
        arg0->grab_cooldown.u -= 1;
    }
    if (arg0->fire_fx_timer.u != 0) {
        arg0->fire_fx_timer.u -= 1;
    }
    if (*arg0->anim_event_ptr & 0x08000000) {
        g_g_adult_eye_uv_target_x = 3 - ((actor_rand_u8() & 0xFF) % 6);
        g_g_adult_eye_uv_target_y = 7 - ((actor_rand_u8() & 0xFF) % 14);
    }
    g_adult_update_eyeball_uv((s32)arg0, (s32)&arg0->parts[1]);
    if (arg0->ai_flags & 0x100) {
        s16 saved;
        part = &arg0->parts[1];
        saved = part->morph->pulse_weight.s;
        part->morph->pulse_weight.s = saved - k_g_adult_body_pulse_curve[arg0->pulse_phase.u] * 5;
        arg0->pulse_phase.u = (arg0->pulse_phase.u + 1) & 0x3F;
        morph_anim_eval_part_and_bones(arg0, part);
        morph_anim_eval_bones_only(arg0, part);
        part->morph->pulse_weight.s = saved;
    }
    g_adult_update_blood_spray((Work_u31 *)arg0);
    g_adult_update_severed_arm((Work_u2_2 *)arg0, (Part_u2_2 *)&arg0->parts[9]);
    arg0->target_actor = g_player_actor;
    if (!(arg0->ai_flags & 0x4000)) {
        GAdultPart *parts;
        ik_calc_head_yaw_offset(arg0, arg0->rot_y.s, &sp18);
        sp18 &= 0xFFF;
        if (sp18 > 0x800) {
            sp18 -= 0xFFF;
        }
        parts = arg0->parts;
        part = &parts[2];
        sp18 /= 3;
        part->rot.axis.y.s += sp18;
        gte_rot_matrix_yxz(parts[2].rot.arr, parts[2].local.raw);
        part->rot.axis.y.s -= sp18;
        part = &parts[3];
        part->rot.axis.y.s += sp18;
        gte_rot_matrix_yxz(parts[3].rot.arr, parts[3].local.raw);
        part->rot.axis.y.s -= sp18;
        part = &parts[4];
        part->rot.axis.y.s += sp18;
        gte_rot_matrix_yxz(parts[4].rot.arr, parts[4].local.raw);
        part->rot.axis.y.s -= sp18;
    }
    actor_trigger_anim_sfx(arg0);
    col_update_actor_cylinders(arg0, &arg0->pos_x);
    part = &arg0->parts[3];
    arg0->col_cyl[0].world_x = part->world_x.full;
    arg0->col_cyl[0].world_z = part->world_z.full;
    part = &arg0->parts[18];
    arg0->col_cyl[1].world_x = part->world_x.full;
    arg0->col_cyl[1].world_z = part->world_z.full;
    arg0->col_mask = 0xFF;
    for (p = g_actor_ptr_list; p != g_game_state.f1828C; p++) {
        if ((u8 *)arg0 != *p && (*(s32 *)(*p) & 1)) {
            col_actor_vs_actor(*p, arg0);
        }
    }
    col_check_actor_bg(arg0, 0x400);
}

void g_adult_render_cb(void) {
    skin_update_and_draw_part();
}

void g_adult_init(GAdultWork *arg0, s32 arg1, s32 arg2) {
    extern u16 g_g_adult_eye_uv_acc_x;
    extern u16 g_g_adult_eye_uv_acc_y;

    extern u32 actor_rand_u8(void);
    extern void morph_anim_eval_part_and_bones(void *, void *);
    extern void morph_anim_eval_bones_only(void *, void *);
    extern void skelanim_step_euler_keyframe(void *, s32, s32, s32);
    extern GameState g_game_state;

    s32 pad[2];
    GAdultPart *p;
    GAdultPart *base;

    arg0->state.word = 0x01000000;
    arg0->hp = 0x258;
    arg0->hit_off_z = 0;
    arg0->hit_off_y = 0;
    arg0->hit_off_x = 0;
    arg0->invuln_timer.s = 0;
    if (g_game_state.s18000.f1A3C & 0x20) {
        arg0->hp = 0x1C2;
    }
    arg0->anim_rate_a = -0x7E;
    arg0->anim_rate_b = -0x7E;
    arg0->anim_rate_c = -0x7E;
    arg0->sound_bank = 4;
    arg0->col_flags = 0;
    arg0->flags |= 0x400000;

    p = &arg0->parts[4];
    p->spring_vel_x = 0x20;
    p->spring_vel_y = 0x20;
    p->spring_limit_x = 0x32C;
    p->spring_limit_y = 0x138;
    p->spring_rot_x = 0;
    p->spring_rot_y = 0;

    arg0->attack_cooldown.s = 0xA;
    arg0->phase_timer = 0;
    arg0->idle_timer = ((actor_rand_u8() & 0xFF) >> 1) + 0x78;
    arg0->arm_hp = 6;
    arg0->grab_cooldown.s = 0;
    arg0->pulse_phase.s = 0;
    arg0->flinch_timer.s = 0;
    arg0->acid_flag.s = 0;
    arg0->fire_fx_timer.s = 0;
    g_g_adult_eye_uv_x = 0;
    g_g_adult_eye_uv_y = 0;
    g_g_adult_eye_uv_vel_x = 0;
    g_g_adult_eye_uv_vel_y = 0;
    g_g_adult_eye_uv_acc_x = 0;
    g_g_adult_eye_uv_acc_y = 0;
    g_g_adult_eye_uv_target_x = 0;
    g_g_adult_eye_uv_target_y = 0;
    arg0->col_cyl_count = 3;
    arg0->ai_flags = 0;
    arg0->col_cyl[0].off_x = 0;
    arg0->col_cyl[0].off_y = -0x5DC;
    arg0->col_cyl[0].width_x.s = 0x514;
    arg0->col_cyl[0].width_z.s = 0x514;
    arg0->col_cyl[0].radius_x.s = 0x514;
    arg0->col_cyl[0].radius_z.s = 0x514;
    arg0->col_cyl[0].off_z = 0;
    arg0->col_cyl[0].height = 0x5DC;
    arg0->col_cyl[1].width_x.s = 0x320;
    arg0->col_cyl[1].height = 0x5DC;
    arg0->col_cyl[1].width_z.s = 0x320;
    arg0->col_cyl[1].radius_x.s = 0x320;
    arg0->col_cyl[1].radius_z.s = 0x320;
    arg0->col_cyl[1].off_x = 0;
    arg0->col_cyl[1].off_y = -0x5DC;
    arg0->col_cyl[1].off_z = 0;
    arg0->col_cyl[2].width_x.s = 0x320;
    arg0->col_cyl[2].width_z.s = 0x320;
    arg0->col_cyl[2].radius_x.s = 0x320;
    arg0->col_cyl[2].radius_z.s = 0x320;
    arg0->col_radius = 0x320;
    arg0->anim_cmd.word = 0x01000000;
    arg0->col_cyl[2].height = 0x5DC;
    arg0->col_cyl[2].off_x = 0;
    arg0->col_cyl[2].off_y = -0x5DC;
    arg0->col_cyl[2].off_z = 0;
    arg0->flags |= 0x0C000000;
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
    shadow_alloc_slot(&arg0->shadow_slot, 0, 0x05140514, 0, &arg0->pos_x);
    g_game_state.s18000.f298[arg0->enemy_id - 0x10] = g_adult_player_grab_update;
    g_game_state.s18000.f398[arg0->enemy_id - 0x10] = g_adult_player_death_update;
    arg0->flags |= 4;

    base = arg0->parts;
    p = &base[9];
    p->flags.u &= ~0x40;
    p->flags.u &= ~0x2000;
    p->tint_rgb.s = 0x808080;
    p->scale_x.s = 0x1000;
    p->scale_y.s = 0x1000;
    p->scale_z.s = 0x1000;

    p = &base[10];
    p->flags.u &= ~0x200;
    p->flags.u &= ~0x2000;
    p->tint_rgb.s = 0x808080;
    p->scale_x.s = 0x1000;
    p->scale_y.s = 0x1000;
    p->scale_z.s = 0x1000;

    p = &base[11];
    p->flags.u &= ~0x200;
    p->flags.u &= ~0x2000;
    p->tint_rgb.s = 0x808080;
    p->scale_x.s = 0x1000;
    p->scale_y.s = 0x1000;
    p->scale_z.s = 0x1000;

    p = &base[12];
    p->flags.u &= ~0x200;
    p->flags.u &= ~0x2000;
    p->tint_rgb.s = 0x808080;
    p->scale_x.s = 0x1000;
    p->scale_y.s = 0x1000;
    p->scale_z.s = 0x1000;

    arg0->parts[2].flags.u |= 0x4000;
    g_game_state.s18000.f284 = skin_init_single_joint_part(arg0, g_game_state.s18000.f284);
    arg0->render_cb = (void *)&g_adult_render_cb;
    if ((arg0->status_flags.u & 0xFFF) == 1) {
        arg0->state.bytes.sub.s = 1;
        arg0->status_flags.u = 0;
        arg0->ai_flags |= 0x100;
        return;
    }
    arg0->status_flags.u |= 0x4000;
    p = &arg0->parts[1];
    p->morph->pulse_weight.s = 0x1000;
    p->morph->melt_weight.s = 0;
    morph_anim_eval_part_and_bones(arg0, p);
    morph_anim_eval_bones_only(arg0, p);
    arg0->anim_cmd.word = 0x0C000000;
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x10100);
    arg0->state.bytes.sub.s = 8;

    p = &arg0->parts[2];
    p->flags.u |= 0x400;
    p->scale_x.s = 0;
    p->scale_y.s = 0x1000;
    p->scale_z.s = 0x1000;

    p = &arg0->parts[3];
    p->flags.u |= 0xC00;
    p->scale_x.s = 0;
    p->scale_y.s = 0x1000;
    p->scale_z.s = 0x1000;

    p = &arg0->parts[4];
    p->flags.u |= 0xC00;
    p->scale_x.s = 0;
    p->scale_y.s = 0x1000;
    p->scale_z.s = 0x1000;

    p = &arg0->parts[9];
    p->flags.u |= 0x400;
    p->scale_x.s = 0x1000;
    p->scale_y.s = 0;
    p->scale_z.s = 0x1000;

    p = &arg0->parts[10];
    p->flags.u |= 0xC00;
    p->scale_x.s = 0x1000;
    p->scale_y.s = 0;
    p->scale_z.s = 0x1000;

    p = &arg0->parts[11];
    p->flags.u |= 0xC00;
    p->scale_x.s = 0x1000;
    p->scale_y.s = 0;
    p->scale_z.s = 0x1000;

    p = &arg0->parts[12];
    p->flags.u |= 0xC00;
    p->scale_x.s = 0x1000;
    p->scale_y.s = 0;
    p->scale_z.s = 0x1000;

    p = &arg0->parts[13];
    p->flags.u |= 0x400;
    p->scale_x.s = 0x1000;
    p->scale_y.s = 0;
    p->scale_z.s = 0x1000;

    p = &arg0->parts[14];
    p->flags.u |= 0xC00;
    p->scale_x.s = 0x1000;
    p->scale_y.s = 0;
    p->scale_z.s = 0x1000;

    p = &arg0->parts[15];
    p->flags.u |= 0xC00;
    p->scale_x.s = 0x1000;
    p->scale_y.s = 0;
    p->scale_z.s = 0x1000;

    p = &arg0->parts[16];
    p->flags.u |= 0x400;
    p->scale_x.s = 0x400;
    p->scale_y.s = 0xC00;
    p->scale_z.s = 0x400;

    p = &arg0->parts[17];
    p->flags.u |= 0xC00;
    p->scale_x.s = 0x400;
    p->scale_y.s = 0xC00;
    p->scale_z.s = 0x400;

    p = &arg0->parts[18];
    p->flags.u |= 0xC00;
    p->scale_x.s = 0x800;
    p->scale_y.s = 0xC00;
    p->scale_z.s = 0x800;

    p = &arg0->parts[19];
    p->flags.u |= 0xC00;
    p->scale_x.s = 0x800;
    p->scale_y.s = 0xC00;
    p->scale_z.s = 0x800;

    p = &arg0->parts[20];
    p->flags.u |= 0xC00;
    p->scale_x.s = 0x800;
    p->scale_y.s = 0xC00;
    p->scale_z.s = 0x800;

    p = &arg0->parts[21];
    p->flags.u |= 0xC00;
    p->scale_x.s = 0x800;
    p->scale_y.s = 0xC00;
    p->scale_z.s = 0x800;

    p = &arg0->parts[22];
    p->flags.u |= 0xC00;
    p->scale_x.s = 0x800;
    p->scale_y.s = 0xC00;
    p->scale_z.s = 0x800;

    arg0->col_flags |= 2;
}

void g_adult_move(void *arg0, s32 arg1, s32 arg2) {
    extern s32 k_g_adult_move_mode_tbl;

    ((s32 (*)()) (&k_g_adult_move_mode_tbl)[(*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0x3F])();
}

void g_adult_move_normal(void *arg0, s32 arg1, s32 arg2) {
    ((s32 (*)(void *)) (&k_g_adult_move_think_tbl)[(*(u8 *)((s8 *)(arg0) + (5)))])(arg0);
    ((s32 (*)(void *, s32, s32)) (&k_g_adult_move_exec_tbl)[(*(u8 *)((s8 *)(arg0) + (5)))])(arg0, arg1, arg2);
}

void g_adult_move_alt(void *arg0, s32 arg1, s32 arg2) {
    extern void (*k_g_adult_damage_react_tbl[])(void *);

    extern u8 k_g_adult_move_mode_tbl[];

    k_g_adult_damage_react_tbl[(*(u8 *)((s8 *)(arg0) + (5)))](arg0);
    ((void (**)(void *, s32, s32))(k_g_adult_move_mode_tbl + 0x58))[(*(u8 *)((s8 *)(arg0) + (5)))](arg0, arg1, arg2);
}

void g_adult_idle_think(void *arg0) {
    extern s32 actor_calc_turn_step_xz();
    extern S_800c76b0 g_game_state;

    actor_calc_turn_step_xz(arg0, g_game_state.unk19AA8, g_game_state.unk19AB0, 0x400);
    actor_calc_turn_step_xz(arg0, g_game_state.unk19AA8, g_game_state.unk19AB0, 0x320);
    (*(s32 *)((s8 *)(arg0) + (4))) = 0x01010000;
}

void g_adult_idle_exec(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_rand_u8();
    extern s32 skelanim_step_euler_keyframe();

    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {                              
    case 0:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = (s32) (((actor_rand_u8() & 0x1F) << 0x10) + 0x3F00);
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(u8 *)((s8 *)(arg0) + (0x25C))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x25C))) & 0xFD);
        
    case 1:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x40);
        return;
    }
}

void g_adult_walk_think(Work *arg0) {
    extern s16 actor_calc_turn_step_xz(Work *, s32, s32, s32);
    extern void gte_rot_matrix_yxz(SVECTOR *, MATRIX *);
    extern GState g_game_state;

    SVECTOR sp10;
    VECTOR sp18;
    MATRIX sp28;
    u32 dist = arg0->f28C;
    s16 d1 = actor_calc_turn_step_xz(arg0, g_game_state.f19AA8, g_game_state.f19AB0, 0x4C8);
    s16 d2 = actor_calc_turn_step_xz(arg0, g_game_state.f19AA8, g_game_state.f19AB0, 0x338);

    if (actor_calc_turn_step_xz(arg0, g_game_state.f19AA8, g_game_state.f19AB0, 0x400) != 0) {
        arg0->f2B6++;
    }
    if (arg0->f2B8 != 0) {
        arg0->f2B8--;
    }
    if (d1 != 0 && dist < 0x1770U && arg0->f2B6 >= 0x3DU) {
        arg0->f04 = 0x01020000;
    }
    gte_rot_matrix_yxz(&arg0->rot, &sp28);
    sp10.vx = 0x7D0;
    sp10.vy = 0;
    sp10.vz = 0;
    gte_apply_matrix_asm(&sp28, &sp10, &sp18);
    sp18.vx += arg0->f28;
    sp18.vz += arg0->f30;
    if (g_game_state.f19A76 < 5U && arg0->f2B4 == 0 && sca_check_actor_collision(&sp18, 0x190, 1 << (s16)(arg0->f25E / -1800), 0x400) == 0) {
        arg0->f04 = 0x01060000;
    }
    if (d2 == 0 && dist < 0xDACU && g_game_state.f19CEF == 0 && arg0->f2B9 == 0) {
        arg0->f04 = 0x01030000;
    }
    if (d2 == 0 && dist < 0x7D0U) {
        arg0->f04 = 0x01090000;
    }
}

void g_adult_walk_exec(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_apply_local_vel_xz();
    extern s32 actor_turn_toward_xz();
    extern s32 actor_extract_anim_root_delta();
    extern s32 skelanim_step_euler_keyframe();
    extern S_800c76b0_u9 g_game_state;

    switch (*(u8 *)((u8 *)arg0 + 6)) {
    case 0:
        *(s32 *)((u8 *)arg0 + 0x1E8) = 0x01003F00;
        *(u8 *)((u8 *)arg0 + 6) = 1;
        *(u8 *)((u8 *)arg0 + 0x25C) &= 0xFD;
    case 1:
        if (*(s16 *)((u8 *)arg0 + 0x1E0) >= 0x10) {
            actor_turn_toward_xz(arg0, *(s16 *)((u8 *)arg0 + 0x260), *(s16 *)((u8 *)arg0 + 0x262), 8);
        }
        if (*(s16 *)((u8 *)arg0 + 0x1E0) >= 0xB) {
            actor_turn_toward_xz(arg0, *(s16 *)((u8 *)arg0 + 0x260), *(s16 *)((u8 *)arg0 + 0x262), 8);
        }
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x40);
        if (geom2d_point_in_quad((u8 *)arg0 + 0x28, g_game_state.f18290) == 0) {
            *(s16 *)((u8 *)arg0 + 0x1E0) += 0x32;
        }
        actor_apply_local_vel_xz(arg0, 0);
        break;
    }
}

void g_adult_turn_around_think(void) {

}

void g_adult_turn_around_exec(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_apply_local_vel_xz();
    extern s32 actor_turn_toward_xz();
    extern s32 actor_extract_anim_root_delta();
    extern s32 actor_rand_u8();
    extern s32 skelanim_step_euler_keyframe();
    extern S_800c76b0 g_game_state;

    u8 temp_v1;

    if ((*(s8 *)((s8 *)(arg0) + (0x2BE))) < 3) {
        (*(s8 *)((s8 *)(arg0) + (0x2BE))) = (s8) ((u8) (*(s8 *)((s8 *)(arg0) + (0x2BE))) | 0x82);
    }
    if ((*(s8 *)((s8 *)(arg0) + (0x2BC))) < 2) {
        (*(s8 *)((s8 *)(arg0) + (0x2BC))) = 1;
    }
    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {
    case 0:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x08001F00;
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s16 *)((s8 *)(arg0) + (0x2B6))) = 0;
        (*(u8 *)((s8 *)(arg0) + (0x25C))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x25C))) | 2);
        (*(u16 *)((s8 *)(arg0) + (0x2BA))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x2BA))) | 0x2000);

    case 1:
        actor_turn_toward_xz(arg0, g_game_state.unk19AA8, g_game_state.unk19AB0, -0x20);
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80) != 0) {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x01010000;
            (*(u16 *)((s8 *)(arg0) + (0x66))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x66))) + 0x800);
            (*(s8 *)((s8 *)(arg0) + (0x2B8))) = (s8) (((u32) (actor_rand_u8() & 0xFF) >> 1) + 0x78);
            (*(s8 *)((s8 *)(arg0) + (0x2BE))) = (s8) ((u8) (*(s8 *)((s8 *)(arg0) + (0x2BE))) & 0x7F);
            (*(u16 *)((s8 *)(arg0) + (0x2BA))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x2BA))) & 0xDFFF);
            return;
        }
        actor_apply_local_vel_xz(arg0, 0);
        return;
    }
}

void g_adult_arm_swipe_think(void) {

}

void g_adult_arm_swipe_exec(Work_u13 *arg0, s32 arg1, s32 arg2) {
    extern void pad_rumble_add_large(s32, s32, s32);

    extern void actor_apply_local_vel_xz(Work_u13 *, s32);
    extern void actor_turn_toward_xz(Work_u13 *, s32, s32, s32);
    extern s32 actor_calc_turn_step_xz(Work_u13 *, s32, s32, s32);
    extern void actor_extract_anim_root_delta(Work_u13 *, s32, s32, s32);
    extern u32 actor_rand_u8(void);
    extern void esp_spawn_basic(u32, s32, void *, s32);
    extern void sndmgr_queue_actor_sfx(s32, Work_u13 *);
    extern s32 skelanim_step_euler_keyframe(Work_u13 *, s32, s32, s32);
    extern GameState_u13 g_game_state;
    extern s32 g_player_pos;

    if (arg0->f2BE < 3) {
        arg0->f2BE = (u8)arg0->f2BE | 0x82;
    }
    if (arg0->f2BC < 2) {
        arg0->f2BC = 1;
    }
    arg0->f2B9 = 0xF;

    switch (arg0->f04.b.b2) {
    case 0:
        arg0->f1E8.w = 0x04003F00;
        arg0->f04.b.b2 = 1;
        arg0->f1F4 = 0;
        arg0->f1F6 = 0;
        arg0->f25C |= 2;
    case 1:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x40) != 0) {
            arg0->f04.w = 0x01010000;
            arg0->f66 += 0x400;
            arg0->f2BE = (u8)arg0->f2BE & 0x7F;
            actor_turn_toward_xz(arg0, g_game_state.s18000.f1AA8.w, g_game_state.s18000.f1AB0.w, 0x10);
            arg0->f2B8 = ((actor_rand_u8() & 0xFF) >> 1) + 0x78;
        }
        actor_apply_local_vel_xz(arg0, 0);
        if ((u32)(arg0->f1E8.b.b1 - 6) < 0x18U) {
            actor_turn_toward_xz(arg0, g_game_state.s18000.f1AA8.w, g_game_state.s18000.f1AB0.w, 8);
            if (arg0->f28C >= 0x1195U || actor_calc_turn_step_xz(arg0, g_game_state.s18000.f1AA8.w, g_game_state.s18000.f1AB0.w, 0x4C8) != 0) {
                arg0->f04.w = 0x01010000;
                arg0->f2B9 = 0xF;
                arg0->f2BE = (u8)arg0->f2BE & 0x7F;
            }
        }
        arg0->f66 += 0x200;
        actor_turn_toward_xz(arg0, g_game_state.s18000.f1AA8.w, g_game_state.s18000.f1AB0.w, 4);
        arg0->f66 -= 0x200;
        if ((u32)(arg0->f1E8.b.b1 - 0x36) < 0x16U) {
            arg0->f66 += 0x200;
            actor_turn_toward_xz(arg0, g_game_state.s18000.f1AA8.w, g_game_state.s18000.f1AB0.w, 0x20);
            arg0->f66 -= 0x200;
            if (arg0->f1F4 == 0) {
                s32 hit = 0;
                u8 *parts = arg0->f234;
                if (actor_within_xz_dist(parts + 0x11EC, &g_player_pos, 0x320) != 0 ||
                    actor_within_xz_dist(parts + 0xEFC, &g_player_pos, 0x3E8) != 0) {
                    hit = 1;
                }
                if (hit != 0 && g_game_state.s18000.f1CEF == 0) {
                    if (pl_apply_damage(0x1E, 0) == 2) {
                        g_player_state_word = 0x03000000;
                    } else {
                        g_player_state_word = 0x05000000;
                        if (((((s16)(actor_atan2_xz(g_game_state.s18000.f1AA8.h.lo,
                                                   g_game_state.s18000.f1AB0.h.lo,
                                                   arg0->f2A, arg0->f32) - 0x400) -
                               g_game_state.s18000.f1AE6) + 0x400) & 0xFFF) < 0x800) {
                            g_game_state.s18000.f1A85++;
                        }
                    }
                    g_game_state.s18000.f1CD0 = arg0;
                    g_game_state.s18000.f1CEF |= 0x80;
                    g_game_state.s18000.f1CA4 = arg0->f224;
                    g_game_state.s18000.f1CA8 = arg0->f228;
                    arg0->f1F4 = 1;
                    arg0->f1F6 = 4;
                    pad_rumble_add_small(3, 0);
                    pad_rumble_add_large(0xA, 0xC8, 0);
                    sndmgr_queue_actor_sfx(6, arg0);
                }
            }
        }
        if (arg0->f1F4 != 0) {
            if (arg0->f1F6 != 0) {
                arg0->f1F6--;
                esp_spawn_basic(((arg0->f1F6 * 0xC8) + 0x818) | 0x10000, 0, arg0->f234 + 0x11D8, 0);
            }
        }
        break;
    case 2:
        arg0->f2B9 = 0x1E;
        break;
    }
}

void g_adult_step_start_think(void) {

}

void g_adult_step_start_exec(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_apply_local_vel_xz();
    extern s32 actor_extract_anim_root_delta();
    extern s32 skelanim_step_euler_keyframe();

    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {                              
    case 0:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x02003F00;
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(u8 *)((s8 *)(arg0) + (0x25C))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x25C))) | 2);
        
    case 1:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x40) != 0) {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x01050000;
        }
        actor_apply_local_vel_xz(arg0, 0);
        return;
    }
}

void g_adult_step_end_think(void) {

}

void g_adult_step_end_exec(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_apply_local_vel_xz();
    extern s32 actor_extract_anim_root_delta();
    extern s32 skelanim_step_euler_keyframe();

    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {                              
    case 0:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x03003F00;
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(u8 *)((s8 *)(arg0) + (0x25C))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x25C))) & 0xFD);
        
    case 1:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x40) != 0) {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x01010000;
        }
        actor_apply_local_vel_xz(arg0, 0);
        return;
    }
}

void g_adult_spit_embryo_think(void) {

}

void g_adult_spit_embryo_exec(Work_u19 *arg0, s32 arg1, s32 arg2) {
    extern Work_u19 *em_mgr_spawn_enemy(s32);

    extern u32 actor_rand_u8(void);
    extern void esp_spawn_basic(u32, s32, void *, SVECTOR_u19 *);
    extern s32 skelanim_step_euler_keyframe(Work_u19 *, s32, s32, s32);
    extern S_c76b0 g_game_state;

    SVECTOR_u19 vec;
    Work_u19 *sp;
    Part *p;

    if (arg0->f2BE < 3) {
        arg0->f2BE |= 0x82;
    }
    if (arg0->f2BC < 2) {
        arg0->f2BC = 1;
    }

    switch (arg0->st.b.f06) {
    case 0:
        arg0->f1E8.w = 0x05003F00;
        arg0->st.b.f06 = 1;
        if (!(arg0->f2BA & 0x400)) {
            *g_game_state.f19D44 = 0;
            arg0->f2BA |= 0x400;
            g_game_state.f19A76--;
        }
        sp = em_mgr_spawn_enemy(0x27);
        p = &arg0->f234[4];
        sp->f28 = p->f4C;
        sp->f2C = arg0->f2C;
        sp->f30 = p->f54;
        sp->f66 = arg0->f66 - ((actor_rand_u8() & 0xFF) - 0x80);
        sp->f1AA = 2;
        arg0->f1F4 = 0x78;
        arg0->f25C |= 2;
    case 1:
        if (arg0->f1F4 == 0x64 && g_game_state.f19A76 < 5) {
            sp = em_mgr_spawn_enemy(0x27);
            p = &arg0->f234[4];
            sp->f28 = p->f4C;
            sp->f2C = arg0->f2C;
            sp->f30 = p->f54;
            sp->f66 = arg0->f66 - (actor_rand_u8() & 0xFF) + 0x880;
            sp->f1AA = 2;
        }
        if (arg0->f1F4 == 0x5A && g_game_state.f19A76 < 5 && (actor_rand_u8() & 1)) {
            sp = em_mgr_spawn_enemy(0x27);
            p = &arg0->f234[4];
            sp->f28 = p->f4C;
            sp->f2C = arg0->f2C;
            sp->f30 = p->f54;
            sp->f66 = arg0->f66 - (actor_rand_u8() & 0xFF) + 0x480;
            sp->f1AA = 2;
        }
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x40)) {
            arg0->f1E8.b.b2 = 0x3F;
            g_g_adult_eye_uv_target_x = 3 - ((actor_rand_u8() & 0xFF) % 6U);
            g_g_adult_eye_uv_target_y = 15 - ((actor_rand_u8() & 0xFF) % 30U);
        }
        if (arg0->f1F4 < 0x3C && !(arg0->f1F4 & 0xF)) {
            Part *p2 = arg0->f234;
            vec.vx = 0x80 - (actor_rand_u8() & 0xFF);
            vec.vy = 0;
            vec.vz = 0x80 - (actor_rand_u8() & 0xFF);
            esp_spawn_basic(0x00151000, arg0->f66, p2[4].f38, &vec);
        }
        if (--arg0->f1F4 == -1) {
            u32 t;
            arg0->st.w = 0x01010000;
            arg0->f2BE &= 0x7F;
            t = (actor_rand_u8() & 0xFF) + 0x12C;
            arg0->f2B4 = t;
            if (g_game_state.f19A76 < 4) {
                arg0->f2B4 = t >> 1;
            }
            if (arg0->f28C < 0xFA0U && g_game_state.f19CEF == 0) {
                arg0->st.w = 0x01030000;
            }
        }
        break;
    case 2:
        break;
    }
}

void g_adult_roar_think(void) {

}

void g_adult_roar_exec(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_apply_local_vel_xz();
    extern s32 actor_extract_anim_root_delta();
    extern s32 actor_rand_u8();
    extern s32 skelanim_step_euler_keyframe();

    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {                              
    case 0:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x0A003F00;
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s8 *)((s8 *)(arg0) + (0x2B8))) = (s8) (((u32) (actor_rand_u8() & 0xFF) >> 1) + 0x78);
        (*(u8 *)((s8 *)(arg0) + (0x25C))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x25C))) & 0xFD);
        
    case 1:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x40) != 0) {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x01010000;
        }
        actor_apply_local_vel_xz(arg0, 0);
        return;
    }
}

void g_adult_emerge_think(void) {

}

void g_adult_emerge_exec(GAdultWork *arg0, s32 arg1, s32 arg2) {
    extern u32 actor_rand_u8(void);
    extern s32 esp_spawn_basic();
    extern s32 morph_anim_eval_part_and_bones();
    extern s32 morph_anim_eval_bones_only();
    extern s32 sndmgr_queue_actor_sfx();
    extern s32 skelanim_step_euler_keyframe();

    SVECTOR_u23 sp10;
    s16 tbl[32] = {
        5, 14, 26, 37, 44, 48, 50, 48,
        45, 40, 33, 26, 19, 14, 7, 0,
        -5, -10, -15, -19, -23, -26, -28, -30,
        -29, -27, -23, -19, -16, -11, -6, -1
    };
    GAdultPart *p;

    switch (arg0->state.bytes.step) {
    case 0: {
        GAdultPart *base;
        arg0->anim_cmd.word = 0x0C000700;
        arg0->timer_a.u = 0;
        arg0->timer_b.s = 1;
        arg0->parts[4].scale_x.s = 0x200;
        arg0->step_cnt_b.u = (actor_rand_u8() & 7) + 7;
        arg0->step_cnt_a.u = 5;
        base = arg0->parts;
        base[13].flags.u |= 0x4000;
        p = &base[13];
        p[1].flags.u |= 0x4000;
        p[2].flags.u |= 0x4000;
        arg0->parts[4].flags.u |= 0x4000;
        if (arg0->spawn_flags & 1) {
            arg0->state.bytes.step = 1;
        }
        arg0->parts[2].tint_rgb.s = 0x608060;
        arg0->parts[4].tint_rgb.s = 0x608060;
        p = &arg0->parts[9];
        p[0].tint_rgb.s = 0x608060;
        p[1].tint_rgb.s = 0x608060;
        p[2].tint_rgb.s = 0x608060;
        p[3].tint_rgb.s = 0x608060;
        p = &arg0->parts[13];
        p[0].tint_rgb.s = 0x608060;
        p[1].tint_rgb.s = 0x608060;
        p[2].tint_rgb.s = 0x608060;
        p = &arg0->parts[16];
        p[0].tint_rgb.s = 0x608060;
        p[1].tint_rgb.s = 0x608060;
        break;
    }
    case 1:
        arg0->step_cnt_b.s -= 1;
        if (arg0->step_cnt_b.s == -1) {
            arg0->state.bytes.step = 2;
            sndmgr_queue_actor_sfx(8, arg0);
            g_g_adult_eye_uv_target_x = 3 - (u32)(actor_rand_u8() & 0xFF) % 6U;
            g_g_adult_eye_uv_target_y = 0xF - (u32)(actor_rand_u8() & 0xFF) % 30U;
        }
        break;
    case 2:
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200) != 0) {
            arg0->state.bytes.step = 1;
            arg0->step_cnt_b.u = (actor_rand_u8() & 7) + 7;
            arg0->step_cnt_a.s -= 1;
            if (arg0->step_cnt_a.s == -1) {
                arg0->state.bytes.step = 3;
                arg0->step_cnt_b.u = 0x78;
                arg0->step_cnt_a.u = 0;
                g_g_adult_eye_uv_target_x = 0;
                g_g_adult_eye_uv_target_y = 0;
                sndmgr_queue_actor_sfx(9, arg0);
            }
        }
        break;
    case 3:
        arg0->anim_cmd.bytes.flags = 0x30;
        arg0->timer_a.u += 1;
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x40);
        arg0->step_cnt_b.s -= 1;
        if (arg0->step_cnt_b.s == -1) {
            arg0->state.bytes.step = 4;
            arg0->anim_cmd.word = 0x0D003F00;
        }
        break;
    case 4:
        arg0->timer_a.u += 1;
        arg0->state.bytes.step += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x40);
        if (arg0->timer_a.u & 0x10) {
            g_g_adult_eye_uv_target_x = 3 - (u32)(actor_rand_u8() & 0xFF) % 6U;
            g_g_adult_eye_uv_target_y = 0xF - (u32)(actor_rand_u8() & 0xFF) % 30U;
        }
        break;
    case 5: {
        GAdultPart *base;
        s16 *pulse_ptr = &arg0->parts[1].morph->pulse_weight.s;
        *pulse_ptr = 0;
        arg0->state.word = 0x01010000;
        g_g_adult_eye_uv_target_x = 0;
        g_g_adult_eye_uv_target_y = 0;
        arg0->status_flags.u &= 0xBFFF;
        base = arg0->parts;
        base[16].flags.u &= ~0xC00;
        p = &base[16];
        p[1].flags.u &= ~0xC00;
        p[2].flags.u &= ~0xC00;
        p[3].flags.u &= ~0xC00;
        p[4].flags.u &= ~0xC00;
        p[5].flags.u &= ~0xC00;
        p[6].flags.u &= ~0xC00;
        break;
    }
    }

    arg0->timer_b.s *= -1;

    if ((u16)(arg0->timer_a.u - 2) < 0xDU) {
        GAdultPart *parts = arg0->parts;
        sp10.vx = 0x3F4 - ((actor_rand_u8() & 0xFF) * 4);
        sp10.vy = -0xC8;
        sp10.vz = 0x200 - ((actor_rand_u8() & 0xFF) * 4);
        esp_spawn_basic((((actor_rand_u8() & 0xFF) * 8) + 0x17D0) | 0x80000, (actor_rand_u8() & 0xFF) * 0x10, parts[1].world_mtx, &sp10);
        sp10.vx = 0x3F4 - ((actor_rand_u8() & 0xFF) * 4);
        sp10.vy = -0xC8;
        sp10.vz = 0x200 - ((actor_rand_u8() & 0xFF) * 4);
        esp_spawn_basic((((actor_rand_u8() & 0xFF) * 8) + 0x17D0) | 0x100000, (actor_rand_u8() & 0xFF) * 0x10, parts[1].world_mtx, &sp10);
    }

    if (arg0->timer_a.s >= 2 && !(arg0->ai_flags & 8)) {
        GAdultPart *base = arg0->parts;
        p = &base[1];
        p->morph->pulse_weight.u -= tbl[arg0->step_cnt_a.s] * 3;
        arg0->step_cnt_a.u = (arg0->step_cnt_a.u + 1) & 0x1F;
        if (p->morph->pulse_weight.s < 0) {
            p->morph->pulse_weight.u = 0;
            arg0->ai_flags |= 0x108;
        }
        morph_anim_eval_part_and_bones(arg0, p);
        morph_anim_eval_bones_only(arg0, p);
        if (!(arg0->step_cnt_a.u & 1)) {
            sp10.vx = 0x3F4 - ((actor_rand_u8() & 0xFF) * 4);
            sp10.vy = -0xC8;
            sp10.vz = 0x200 - ((actor_rand_u8() & 0xFF) * 4);
            esp_spawn_basic(((((actor_rand_u8() & 1) * 8) + 8) << 16) | (((actor_rand_u8() & 0xFF) * 8) + 0xC18), (actor_rand_u8() & 0xFF) * 0x10, base[1].world_mtx, &sp10);
        }
    }

    if (arg0->timer_a.s >= 0xE7) {
        GAdultPart *base = arg0->parts;
        s32 v;
        p = &base[4];
        v = p->scale_x.u;
        if (p->scale_x.s < 0x1000) {
            s32 t = v - 0xA;
            p->scale_x.s = t + ((arg0->timer_a.u & 1) * 0x64);
            if (arg0->step_cnt_a.s < 5) {
                sp10.vx = 0x40 - (actor_rand_u8() & 0x7F);
                sp10.vy = 0x40 - (actor_rand_u8() & 0x7F);
                sp10.vz = 0x40 - (actor_rand_u8() & 0x7F);
            }
            p = &arg0->parts[2];
            if ((p->tint_rgb.u & 0xFF) != 0x80) {
                p->tint_rgb.u += 0x10001;
                p = &arg0->parts[4];
                p->tint_rgb.u += 0x10001;
            }
        } else {
            base[4].flags.u &= ~0xC00;
        }
    }

    if (arg0->timer_a.s >= 0xA1) {
        GAdultPart *base = arg0->parts;
        p = &base[2];
        p[2].flags.u &= ~0x4000;
        if (p[0].scale_x.s < 0x1000) {
            p[0].scale_x.s = (u16)p[0].scale_x.s + 0xA + ((arg0->timer_a.u & 1) * 0x46);
            p[1].scale_x.s = (u16)p[1].scale_x.s + 0xA + ((arg0->timer_a.u & 1) * 0x46);
            sp10.vx = 0x40 - (actor_rand_u8() & 0x7F);
            sp10.vy = 0x40;
            sp10.vz = 0x40 - (actor_rand_u8() & 0x7F);
            esp_spawn_basic(((actor_rand_u8() & 0xFF) * 4) | 0x81000, (actor_rand_u8() & 0xFF) * 0x10, base[2].world_mtx, &sp10);
            sp10.vy = -0x40;
            esp_spawn_basic(((((actor_rand_u8() & 1) * 8) + 8) << 16) | (((actor_rand_u8() & 0xFF) * 4) + 0xC18), (actor_rand_u8() & 0xFF) * 0x10, base[2].world_mtx, &sp10);
        } else {
            base[2].flags.u &= ~0xC00;
            p[1].flags.u &= ~0xC00;
            if (!(arg0->timer_a.u & 7)) {
                sp10.vx = 0x40 - (actor_rand_u8() & 0x7F);
                sp10.vy = 0x40 - (actor_rand_u8() & 0x7F);
                sp10.vz = 0x40 - (actor_rand_u8() & 0x7F);
                esp_spawn_basic(((((actor_rand_u8() & 1) * 8) + 8) << 16) | (((actor_rand_u8() & 0xFF) * 4) + 0xC18), (actor_rand_u8() & 0xFF) * 0x10, base[2].world_mtx, &sp10);
            }
        }
    }

    if (arg0->timer_a.s >= 0x65) {
        GAdultPart *base = arg0->parts;
        p = &base[9];
        if (p[0].scale_y.s < 0x1000) {
            p[0].scale_y.s += tbl[arg0->step_cnt_a.s] * 3;
            p[1].scale_y.u += tbl[arg0->step_cnt_a.s] * 3;
            p[2].scale_y.u += tbl[arg0->step_cnt_a.s] * 3;
            p[3].scale_y.u += tbl[arg0->step_cnt_a.s] * 3;
        } else {
            base[9].flags.u &= ~0xC00;
            p[1].flags.u &= ~0xC00;
            p[2].flags.u &= ~0xC00;
            p[3].flags.u &= ~0xC00;
            if ((p[0].tint_rgb.u & 0xFF) != 0x80) {
                p[0].tint_rgb.u += 0x10001;
                p[1].tint_rgb.u += 0x10001;
                p[2].tint_rgb.u += 0x10001;
                p[3].tint_rgb.u += 0x10001;
            }
        }
        if (arg0->step_cnt_a.s < 0xF || !(arg0->timer_a.u & 7)) {
            sp10.vx = 0x40 - (actor_rand_u8() & 0x7F);
            sp10.vy = 0x40 - (actor_rand_u8() & 0x7F);
            sp10.vz = 0x40 - (actor_rand_u8() & 0x7F);
            esp_spawn_basic((((actor_rand_u8() & 0xFF) * 8) + 0x830) | 0x80000, (actor_rand_u8() & 0xFF) * 0x10, p->world_mtx, &sp10);
        }
    }

    if (arg0->timer_a.s >= 0x3D) {
        GAdultPart *base = arg0->parts;
        p = &base[13];
        base[13].flags.u &= ~0x4000;
        p[1].flags.u &= ~0x4000;
        p[2].flags.u &= ~0x4000;
        if (p[0].scale_y.s < 0x1000) {
            p[0].scale_y.s = (u16)p[0].scale_y.s + 0x14 + ((arg0->timer_a.u & 1) * 0x50);
            p[1].scale_y.s = (u16)p[1].scale_y.s + 0x14 + ((arg0->timer_a.u & 1) * 0x50);
            p[2].scale_y.s = (u16)p[2].scale_y.s + 0x14 + ((arg0->timer_a.u & 1) * 0x50);
            if (arg0->timer_a.u & 1) {
                sp10.vx = 0x40 - (actor_rand_u8() & 0x7F);
                sp10.vy = 0x40 - (actor_rand_u8() & 0x7F);
                sp10.vz = 0x40 - (actor_rand_u8() & 0x7F);
            }
        } else {
            base[13].flags.u &= ~0xC00;
            p[1].flags.u &= ~0xC00;
            p[2].flags.u &= ~0xC00;
            if ((p[0].tint_rgb.u & 0xFF) != 0x80) {
                p[0].tint_rgb.u += 0x10001;
                p[1].tint_rgb.u += 0x10001;
                p[2].tint_rgb.u += 0x10001;
            }
        }
        if (arg0->step_cnt_a.s < 0xF) {
            sp10.vx = 0x40 - (actor_rand_u8() & 0x7F);
            sp10.vy = 0x40 - (actor_rand_u8() & 0x7F);
            sp10.vz = 0x40 - (actor_rand_u8() & 0x7F);
        }
    }

    if (arg0->timer_a.s >= 2) {
        GAdultPart *base = arg0->parts;
        p = &base[16];
        if (p[0].scale_y.s < 0x1000 && !(arg0->ai_flags & 0x10)) {
            p[0].scale_y.s += tbl[arg0->step_cnt_a.s] * 3;
            p[1].scale_y.u += tbl[arg0->step_cnt_a.s] * 3;
            sp10.vx = 0x40 - (actor_rand_u8() & 0x7F);
            sp10.vy = 0x40 - (actor_rand_u8() & 0x7F);
            sp10.vz = 0x40 - (actor_rand_u8() & 0x7F);
            esp_spawn_basic(((((actor_rand_u8() & 1) * 8) + 8) << 16) | (((actor_rand_u8() & 0xFF) * 8) + 0xC18), (actor_rand_u8() & 0xFF) * 0x10, base[16].world_mtx, &sp10);
        } else {
            p[0].scale_y.s = 0x1000;
            p[1].scale_y.u = 0x1000;
            arg0->ai_flags |= 0x10;
            if (arg0->timer_a.s >= 0xC9) {
                if ((p[0].tint_rgb.u & 0xFF) != 0x80) {
                    p[0].tint_rgb.u += 0x10001;
                    p[1].tint_rgb.u += 0x10001;
                }
            }
        }
        if (arg0->step_cnt_a.s < 0xF || !(arg0->timer_a.u & 7)) {
            sp10.vx = 0x40 - (actor_rand_u8() & 0x7F);
            sp10.vy = 0x40 - (actor_rand_u8() & 0x7F);
            sp10.vz = 0x40 - (actor_rand_u8() & 0x7F);
        }
        if (p[0].scale_x.s < 0x1000 && !(arg0->ai_flags & 0x20)) {
            p[0].scale_x.s += tbl[arg0->step_cnt_a.s] * 3;
            p[1].scale_x.u += tbl[arg0->step_cnt_a.s] * 3;
            p[0].scale_z.u += tbl[arg0->step_cnt_a.s] * 3;
            p[1].scale_z.u += tbl[arg0->step_cnt_a.s] * 3;
        } else {
            p[0].scale_x.s = 0x1000;
            p[1].scale_x.u = 0x1000;
            p[0].scale_z.u = 0x1000;
            p[1].scale_z.u = 0x1000;
            arg0->ai_flags |= 0x20;
            p[0].flags.u &= ~0xC00;
            p[1].flags.u &= ~0xC00;
        }
        if (arg0->timer_a.s >= 2) {
            p = &arg0->parts[18];
            if (p[0].scale_y.s < 0x1000 && !(arg0->ai_flags & 0x40)) {
                p[0].scale_y.s += tbl[arg0->step_cnt_a.s] * 3;
                p[1].scale_y.u += tbl[arg0->step_cnt_a.s] * 3;
                p[2].scale_y.u += tbl[arg0->step_cnt_a.s] * 3;
                p[3].scale_y.u += tbl[arg0->step_cnt_a.s] * 3;
                p[4].scale_y.u += tbl[arg0->step_cnt_a.s] * 3;
                sp10.vx = 0x40 - (actor_rand_u8() & 0x7F);
                sp10.vy = 0x40 - (actor_rand_u8() & 0x7F);
                sp10.vz = 0x40 - (actor_rand_u8() & 0x7F);
            } else {
                p[0].scale_y.s = 0x1000;
                p[1].scale_y.u = 0x1000;
                p[2].scale_y.u = 0x1000;
                p[3].scale_y.u = 0x1000;
                p[4].scale_y.u = 0x1000;
                p[0].flags.u &= ~0xC00;
                p[1].flags.u &= ~0xC00;
                p[2].flags.u &= ~0xC00;
                p[3].flags.u &= ~0xC00;
                p[4].flags.u &= ~0xC00;
                arg0->ai_flags |= 0x40;
            }
            if (arg0->step_cnt_a.s < 0xF || !(arg0->timer_a.u & 7)) {
                sp10.vx = 0x40 - (actor_rand_u8() & 0x7F);
                sp10.vy = 0x40 - (actor_rand_u8() & 0x7F);
                sp10.vz = 0x40 - (actor_rand_u8() & 0x7F);
            }
            if (p[0].scale_x.s < 0x1000 && !(arg0->ai_flags & 0x80)) {
                p[0].scale_x.s = (u16)p[0].scale_x.s + 0xA + ((arg0->timer_a.u & 1) * 0x14);
                p[1].scale_x.s = (u16)p[1].scale_x.s + 0xA + ((arg0->timer_a.u & 1) * 0xA);
                p[2].scale_x.s = (u16)p[2].scale_x.s + 0xA + ((arg0->timer_a.u & 1) * 0xA);
                p[3].scale_x.s = (u16)p[3].scale_x.s + 0xA + ((arg0->timer_a.u & 1) * 0xA);
                p[4].scale_x.s = (u16)p[4].scale_x.s + 0xA + ((arg0->timer_a.u & 1) * 0xA);
                p[0].scale_z.s = (u16)p[0].scale_z.s + 0xA + ((arg0->timer_a.u & 1) * 0x14);
                p[1].scale_z.s = (u16)p[1].scale_z.s + 0xA + ((arg0->timer_a.u & 1) * 0xA);
                p[2].scale_z.s = (u16)p[2].scale_z.s + 0xA + ((arg0->timer_a.u & 1) * 0xA);
                p[3].scale_z.s = (u16)p[3].scale_z.s + 0xA + ((arg0->timer_a.u & 1) * 0xA);
                p[4].scale_z.s = (u16)p[4].scale_z.s + 0xA + ((arg0->timer_a.u & 1) * 0xA);
            } else {
                p[0].scale_x.s = 0x1000;
                p[1].scale_x.u = 0x1000;
                p[2].scale_x.u = 0x1000;
                p[3].scale_x.u = 0x1000;
                p[4].scale_x.u = 0x1000;
                p[0].scale_z.u = 0x1000;
                p[1].scale_z.u = 0x1000;
                p[2].scale_z.u = 0x1000;
                p[3].scale_z.u = 0x1000;
                p[4].scale_z.u = 0x1000;
                arg0->ai_flags |= 0x80;
                p[0].flags.u &= ~0xC00;
                p[1].flags.u &= ~0xC00;
                p[2].flags.u &= ~0xC00;
                p[3].flags.u &= ~0xC00;
                p[4].flags.u &= ~0xC00;
            }
        }
    }
}

void g_adult_backstep_think(Work_u24 *arg0) {
    extern s16 actor_calc_turn_step_xz(void *, s32, s32, s32);
    extern GlobalC76B0_u24 g_game_state;

    s32 pad[14];
    u32 dist = arg0->f28C;
    s16 r1;
    s16 r2;

    r1 = actor_calc_turn_step_xz(arg0, g_game_state.f19AA8, g_game_state.f19AB0, 1524);
    r2 = actor_calc_turn_step_xz(arg0, g_game_state.f19AA8, g_game_state.f19AB0, 824);
    if (actor_calc_turn_step_xz(arg0, g_game_state.f19AA8, g_game_state.f19AB0, 1024) != 0) {
        arg0->f2B6 += 2;
    }
    if (r1 != 0 && dist < 5000 && arg0->f2B6 >= 91) {
        arg0->f4 = 0x01020000;
    }
    if (r2 == 0 && dist < 3500 && g_game_state.f19CEF == 0 && arg0->f2B9 == 0 && arg0->f1F4 < 30) {
        arg0->f4 = 0x01030000;
    }
    if (dist > 3500) {
        arg0->f4 = 0x01010000;
    }
}

void g_adult_backstep_exec(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_apply_local_vel_xz();
    extern s32 actor_turn_toward_xz();
    extern s32 actor_rand_u8();
    extern s32 skelanim_step_euler_keyframe();
    extern S_c76b0_u25 g_game_state;

    u16 temp_v0;
    u8 temp_v1;

    temp_v1 = *(u8 *)((s8 *)arg0 + 6);
    switch (temp_v1) {
    case 0:
        *(s32 *)((s8 *)arg0 + 0x1E8) = 0x01003F00;
        *(u8 *)((s8 *)arg0 + 6) = 1U;
        *(u8 *)((s8 *)arg0 + 0x25C) &= 0xFD;
        *(u16 *)((s8 *)arg0 + 0x1F4) = (actor_rand_u8() & 0x1F) + 0x82;
        *(s16 *)((s8 *)arg0 + 0x1E0) = 0xA;
        *(s16 *)((s8 *)arg0 + 0x1E4) = 0;
    case 1:
        if (*(s16 *)((s8 *)arg0 + 0x1E0) >= 0x10) {
            actor_turn_toward_xz(arg0, g_game_state.f19AA8, g_game_state.f19AB0, 4);
        }
        if (*(s16 *)((s8 *)arg0 + 0x1E0) >= 0xB) {
            actor_turn_toward_xz(arg0, g_game_state.f19AA8, g_game_state.f19AB0, 4);
        }
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x10040);
        actor_apply_local_vel_xz(arg0, 0x800);
        temp_v0 = *(u16 *)((s8 *)arg0 + 0x1F4) - 1;
        *(u16 *)((s8 *)arg0 + 0x1F4) = temp_v0;
        if ((s16)temp_v0 == -1) {
            *(s32 *)((s8 *)arg0 + 4) = 0x01010000;
        }
        return;
    }
}

void g_adult_spawn_fire_fx(void *arg0) {
    extern s32 actor_rand_u8();
    extern s32 esp_spawn_basic();

    s32 temp_s2;
    s32 temp_s2_2;
    s32 temp_s2_3;
    s32 temp_s2_4;

    temp_s2 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1FA0) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2 + 0x328, 0);
    temp_s2_2 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1FA0) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_2 + 0x38, 0);
    temp_s2_3 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x17D0) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_3 + 0x790, 0);
    temp_s2_4 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x17D0) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_4 + 0x17B8, 0);
}

void g_adult_spawn_acid_fx(void *arg0) {
    extern s32 actor_rand_u8();
    extern s32 esp_spawn_basic();

    s32 temp_s2;
    s32 temp_s2_2;
    s32 temp_s2_3;
    s32 temp_s2_4;

    temp_s2 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x17D0) | 0x040F0000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2 + 0x328, 0);
    temp_s2_2 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1FA0) | 0x040F0000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_2 + 0x38, 0);
    temp_s2_3 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1000) | 0x040F0000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_3 + 0x790, 0);
    temp_s2_4 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1000) | 0x040F0000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_4 + 0x17B8, 0);
}

void g_adult_spawn_grenade_fx(void *arg0) {
    extern s32 actor_rand_u8();
    extern s32 esp_spawn_basic();

    s32 temp_s2;
    s32 temp_s2_2;
    s32 temp_s2_3;
    s32 temp_s2_4;
    s32 temp_s2_5;
    s32 temp_s2_6;

    temp_s2 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1FA0) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2 + 0x328, 0);
    temp_s2_2 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x13E8) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_2 + 0x38, 0);
    temp_s2_3 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1000) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_3 + 0x17B8, 0);
    temp_s2_4 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1000) | 0x040F0000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_4 + 0x328, 0);
    temp_s2_5 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1000) | 0x040F0000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_5 + 0x38, 0);
    temp_s2_6 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0xC18) | 0x040F0000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_6 + 0x1350, 0);
}

void g_adult_spawn_rocket_fx(void *arg0) {
    extern s32 actor_rand_u8();
    extern s32 esp_spawn_basic();

    s32 temp_s2;
    s32 temp_s2_10;
    s32 temp_s2_11;
    s32 temp_s2_2;
    s32 temp_s2_3;
    s32 temp_s2_4;
    s32 temp_s2_5;
    s32 temp_s2_6;
    s32 temp_s2_7;
    s32 temp_s2_8;
    s32 temp_s2_9;

    temp_s2 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x3328) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2 + 0x328, 0);
    temp_s2_2 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x3E58) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_2 + 0x38, 0);
    temp_s2_3 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x3328) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_3 + 0x17B8, 0);
    temp_s2_4 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x2770) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_4 + 0xEE8, 0);
    temp_s2_5 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x17D0) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_5 + 0x4A0, 0);
    temp_s2_6 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x2770) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_6 + 0xD70, 0);
    temp_s2_7 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x2770) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_7 + 0x790, 0);
    temp_s2_8 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x17D0) | 0x040F0000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_8 + 0x328, 0);
    temp_s2_9 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x17D0) | 0x040F0000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_9 + 0x38, 0);
    temp_s2_10 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x17D0) | 0x040F0000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_10 + 0x1350, 0);
    temp_s2_11 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x17D0) | 0x040F0000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_11 + 0xD70, 0);
}

void g_adult_spawn_spark_fx(EnemyWork *arg0, u8 arg1) {
    extern u32 actor_rand_u8(void);
    extern void esp_spawn_basic(s32, s16, u8 *, SVec *);

    SVec sv;
    u8 *p3;

    {
        u8 *p = arg0->f234;
        sv.x = 0x80 - (actor_rand_u8() & 0xFF);
        sv.y = (s16)(0xFC98 - (actor_rand_u8() & 0xFF));
        sv.z = 0x80 - (actor_rand_u8() & 0xFF);
        esp_spawn_basic((((actor_rand_u8() & 0xFF) << 3) + 0x17D0) | 0x06000000, arg0->f66, p + 0x38, &sv);
    }
    {
        u8 *p = arg0->f234;
        sv.x = 0x80 - (actor_rand_u8() & 0xFF);
        sv.y = 0x80 - (actor_rand_u8() & 0xFF);
        sv.z = 0x80 - (actor_rand_u8() & 0xFF);
        esp_spawn_basic((((actor_rand_u8() & 0xFF) << 3) + 0x17D0) | 0x06000000, arg0->f66, p + 0x38, &sv);
    }
    p3 = arg0->f234;
    sv.x = 0x80 - (actor_rand_u8() & 0xFF);
    sv.y = (s16)(0xFC98 - (actor_rand_u8() & 0xFF));
    sv.z = 0x80 - (actor_rand_u8() & 0xFF);
    esp_spawn_basic((((actor_rand_u8() & 0xFF) << 3) + 0x1BB8) | 0x06000000, arg0->f66, p3 + 0x1B0, &sv);
    {
        u8 *p = arg0->f234;
        sv.x = 0x80 - (actor_rand_u8() & 0xFF);
        sv.y = 0x80 - (actor_rand_u8() & 0xFF);
        sv.z = 0x80 - (actor_rand_u8() & 0xFF);
        esp_spawn_basic((((actor_rand_u8() & 0xFF) << 3) + 0x1BB8) | 0x06000000, arg0->f66, p + 0x1B0, &sv);
    }
    {
        u8 *p = arg0->f234;
        sv.x = 0x80 - (actor_rand_u8() & 0xFF);
        sv.y = 0x80 - (actor_rand_u8() & 0xFF);
        sv.z = 0x80 - (actor_rand_u8() & 0xFF);
        esp_spawn_basic((((actor_rand_u8() & 0xFF) << 3) + 0x13E8) | 0x06000000, arg0->f66, p + 0xD70, &sv);
    }
    {
        u8 *p = arg0->f234;
        sv.x = 0x80 - (actor_rand_u8() & 0xFF);
        sv.y = 0x80 - (actor_rand_u8() & 0xFF);
        sv.z = 0x80 - (actor_rand_u8() & 0xFF);
        esp_spawn_basic((((actor_rand_u8() & 0xFF) << 3) + 0x13E8) | 0x06000000, arg0->f66, p + 0x790, &sv);
    }
    {
        u8 *p = arg0->f234;
        sv.x = 0x80 - (actor_rand_u8() & 0xFF);
        sv.y = 0x80 - (actor_rand_u8() & 0xFF);
        sv.z = 0x80 - (actor_rand_u8() & 0xFF);
        esp_spawn_basic((((actor_rand_u8() & 0xFF) << 3) + 0x13E8) | 0x06000000, arg0->f66, p + 0x4A0, &sv);
    }

    if (arg1) {
        {
            u8 *p = arg0->f234;
            esp_spawn_basic((((actor_rand_u8() & 0xFF) << 2) + 0x17D0) | 0x040F0000, arg0->f66, p + 0x328, NULL);
        }
        p3 = arg0->f234;
        esp_spawn_basic((((actor_rand_u8() & 0xFF) << 2) + 0x1FA0) | 0x040F0000, arg0->f66, p3 + 0x38, NULL);
    }
}

void g_adult_update_blood_spray(Work_u31 *arg0) {
    extern void gte_apply_matrix_sv_asm(MATRIX_u31 *, SVECTOR_u31 *, SVECTOR_u31 *);

    extern u32 actor_rand_u8(void);
    extern void esp_spawn_basic(u32, s32, void *, SVECTOR_u31 *);
    extern void gte_rot_matrix_yxz(SVECTOR_u31 *, MATRIX_u31 *);
    extern S_c76b0_u31 g_game_state;

    SVECTOR_u31 v1;
    SVECTOR_u31 v2;
    SVECTOR_u31 v3;
    MATRIX_u31 mtx;
    s16 ang;

    switch (arg0->f2BF) {
    case 0:
        break;
    case 1:
        arg0->f2BF = 2;
        arg0->f2C0 = 0;
        arg0->f2C2 = actor_atan2_xz((s16)arg0->f28, (s16)arg0->f30, (s16)g_game_state.f19AA8, (s16)g_game_state.f19AB0);
    case 2:
        v1.vx = 0;
        ang = arg0->f2C2;
        v1.vy = ang;
        v1.vz = 0;
        gte_rot_matrix_yxz(&v1, &mtx);

        v1.vx = -(arg0->f2C0 * 200) - 200;
        v1.vy = 200;
        gte_apply_matrix_sv_asm(&mtx, &v1, &v2);

        v1.vx = -200;
        v1.vy = 0;
        v1.vz = 0;
        gte_apply_matrix_sv_asm(&mtx, &v1, &v3);

        {
            Part_u31 *p = arg0->f234;
            v1.vx = arg0->f28 + v2.vx;
            v1.vy = p->f50;
            v1.vz = arg0->f30 + v2.vz;
        }
        {
            s32 t = 0x1080 - (actor_rand_u8() & 0xFF);
            esp_spawn_basic((t - arg0->f2C0 * 160) | 0x90000, ang, &k_gte_identity_mtx, &v1);
        }

        arg0->f2C0++;
        v1.vx = arg0->f28 + v2.vx + v3.vx - ((actor_rand_u8() & 0xFF) - 0x80);
        v1.vz = arg0->f30 + v2.vz + v3.vz - ((actor_rand_u8() & 0xFF) - 0x80);
        {
            u32 r0 = actor_rand_u8();
            u32 r1 = actor_rand_u8();
            u32 hi = (9 - (r0 & 1)) << 16;
            s32 t = 0x1080 - (r1 & 0xFF);
            esp_spawn_basic(hi | (t - arg0->f2C0 * 160), ang, &k_gte_identity_mtx, &v1);
        }

        if (arg0->f2C0 == 1) {
            esp_spawn_basic(0x000A1000, (s16)(ang + 0x800), &k_gte_identity_mtx, &v1);
        }

        arg0->f2C0++;
        v1.vx = arg0->f28 + v2.vx + (v3.vx << 1);
        v1.vz = arg0->f30 + v2.vz + (v3.vz << 1);
        {
            s32 t = 0x1080 - (actor_rand_u8() & 0xFF);
            esp_spawn_basic((t - arg0->f2C0 * 160) | 0x90000, ang, &k_gte_identity_mtx, &v1);
        }

        arg0->f2C0++;
        v1.vx = arg0->f28 + v2.vx + v3.vx * 3 - ((actor_rand_u8() & 0xFF) - 0x80);
        v1.vz = arg0->f30 + v2.vz + v3.vz * 3 - ((actor_rand_u8() & 0xFF) - 0x80);
        {
            u32 r0 = actor_rand_u8();
            u32 r1 = actor_rand_u8();
            u32 hi = (9 - (r0 & 1)) << 16;
            s32 t = 0x1080 - (r1 & 0xFF);
            esp_spawn_basic(hi | (t - arg0->f2C0 * 160), ang, &k_gte_identity_mtx, &v1);
        }

        if (arg0->f2C0++ >= 13) {
            arg0->f2BF = 0;
        }
        break;
    }
}

void g_adult_damage(Work_u1 *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_calc_turn_step_xz(Work_u1 *, s32, s32, s32);
    extern u32 actor_rand_u8(void);
    extern void esp_spawn_basic(u32, s32, void *, SVECTOR_u1_2 *);
    extern void gte_rot_matrix_yxz(SVECTOR_u1_2 *, MATRIX *);
    extern void gte_apply_matrix_sv_asm(MATRIX *, SVECTOR_u1_2 *, SVECTOR_u1_2 *);
    extern GameState_u1 g_game_state;
    extern void (*k_g_adult_damage_react_tbl[][9])(Work_u1 *, s32, s32);

    SVECTOR_u1_2 sv;
    MATRIX mat;

    if (arg0->f04.b.b2 == 0) {
        g_g_adult_eye_uv_target_x = 3 - ((actor_rand_u8() & 0xFF) % 6);
        g_g_adult_eye_uv_target_y = 0xF - ((actor_rand_u8() & 0xFF) % 30);
        if (arg0->f04.b.b1 != 0x10) {
            GAdultPart *p = &((GAdultPart *)arg0->f234)[1];
            s32 ang = actor_atan2_xz(arg0->f2A, arg0->f32, g_game_state.s18000.f1AA8.h.lo, g_game_state.s18000.f1AB0.h.lo);
            sv.vx = 0;
            sv.vy = ang;
            sv.vz = 0x80 - (actor_rand_u8() & 0xFF);
            gte_rot_matrix_yxz(&sv, &mat);
            sv.vx = 0x320;
            sv.vy = 0;
            if (arg0->f26E == 0) {
                sv.vx = 0x1F4;
                sv.vy = 0xC8;
            }
            gte_apply_matrix_sv_asm(&mat, &sv, &sv);
            sv.vx += p->world_x.half.lo;
            sv.vy += p->world_y.half.lo;
            sv.vz += p->world_z.half.lo;
            esp_spawn_basic((((actor_rand_u8() & 0xFF) * 8) + 0x1FA0) | 0x90000, (s16)ang, &k_gte_identity_mtx, &sv);
            if (k_g_adult_weapon_dmg_tbl[arg0->f04.b.b1 - 1].b0 >= 4) {
                sv.vy -= (u8)(actor_rand_u8() & 0x3F) - 0x40;
                esp_spawn_basic((((actor_rand_u8() & 0xFF) * 8) + 0x1FA0) | 0x80000, (s16)ang, &k_gte_identity_mtx, &sv);
            }
            if (!(actor_rand_u8() & 3)) {
                esp_spawn_basic(0x1017D0, (s16)ang, &k_gte_identity_mtx, &sv);
                esp_spawn_basic(0x1F0817D0, (s16)(ang - (((actor_rand_u8() & 0xFF) * 4) - 0x200)), &k_gte_identity_mtx, &sv);
            }
        }
        if (arg0->f2BC != 0) {
            arg0->f2BC -= k_g_adult_weapon_dmg_tbl[arg0->f04.b.b1 - 1].b1;
            if (arg0->f2BC <= 0) {
                arg0->f2BC = 1;
            }
            arg0->f66 -= 0x23E;
            {
                s16 chk = actor_calc_turn_step_xz(arg0, g_game_state.s18000.f1AA8.w, g_game_state.s18000.f1AB0.w, 0x1C2);
                arg0->f66 += 0x23E;
                if (chk == 0 && arg0->f2BC == 1) {
                    arg0->f2BC = 0;
                }
            }
        }
        if (arg0->f04.b.b1 == 9) {
            g_adult_spawn_grenade_fx(arg0);
        }
        if (arg0->f04.b.b1 == 0x11) {
            g_adult_spawn_rocket_fx(arg0);
        }
        if (arg0->f04.b.b1 == 0xA) {
            g_adult_spawn_fire_fx(arg0);
        }
        if (arg0->f04.b.b1 == 0xB) {
            g_adult_spawn_acid_fx(arg0);
        }
        if (arg0->f04.b.b1 == 0xE) {
            g_adult_spawn_spark_fx(arg0, 1);
        }
        if (arg0->f04.b.b1 == 0x10 && arg0->f2C4 == 0) {
            g_adult_spawn_fire_fx(arg0);
            arg0->f2C4 = 0x2D;
        }
        if ((u32)(arg0->f04.b.b1 - 5) < 2U && arg0->f2BF == 0) {
            arg0->f2BF = 1;
        }
        arg0->f2BA &= ~0x2000;
        if (arg0->f2BE != 0) {
            arg0->f04.w = arg0->f298;
            if (arg0->f04.b.b0 != 2) {
                g_adult_move(arg0, arg1, arg2);
                return;
            }
            if ((arg0->f2BA & 0x1000) && arg0->f2BC == 0) {
                arg0->f2BC = 1;
            }
        }
    }
    if (arg0->f2BC == 0) {
        g_adult_arm_sever_react((GAdultWork *)arg0, arg1, arg2);
        return;
    }
    k_g_adult_damage_react_tbl[arg0->f04.b.b1 - 1][arg0->f26E](arg0, arg1, arg2);
}

void g_adult_arm_sever_react(GAdultWork *arg0, s32 arg1, s32 arg2) {
    extern u32 actor_rand_u8(void);
    extern s32 pad_rumble_add_large();

    extern s32 actor_apply_local_vel_xz();
    extern s32 actor_extract_anim_root_delta();
    extern s32 esp_spawn_basic();
    extern s32 skelanim_step_euler_keyframe();

    SVECTOR_u2 sp10;

    arg0->flinch_timer.u |= 0x52;
    switch (arg0->state.bytes.step) {
    case 0: {
        GAdultPart *p = arg0->parts;
        arg0->anim_cmd.word = 0x02001F00;
        arg0->state.bytes.step = 1;
        arg0->ai_flags |= 1;
        p[9].flags.s |= 0x40;
        arg0->col_flags &= 0xFD;
        arg0->ai_flags |= 0x200;
    }
    case 1:
        if (arg0->anim_cmd.bytes.frame == 0x23) {
            pad_rumble_add_large(8, 0x96, 0);
        }
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80) != 0) {
            GAdultPart *p = arg0->parts;
            arg0->state.bytes.step = 2;
            p[10].flags.s |= 0x200;
            p[11].flags.s |= 0x200;
            p[12].flags.s |= 0x200;
            arg0->anim_cmd.word = 0x09001F00;
            arg0->timer_a.u = 0xB4;
            arg0->step_cnt_b.u = 0;
        }
        actor_apply_local_vel_xz(arg0, 0);
        {
            GAdultPart *p = arg0->parts;
            gte_mul_matrix0_asm(p[1].world_mtx, p[9].local.raw, p[9].world_mtx);
        }
        break;
    case 2:
        if ((s8)(--arg0->step_cnt_b.s) == -1) {
            arg0->step_cnt_b.u = (actor_rand_u8() & 1) + 1;
            arg0->timer_b.s = 0x20 - (actor_rand_u8() & 0x3F);
            arg0->vel_x = 0x10 - (actor_rand_u8() & 0x1F);
            arg0->vel_z = 0x10 - (actor_rand_u8() & 0x1F);
        }
        arg0->rot_y.u += arg0->timer_b.u;
        arg0->pos_x += arg0->vel_x;
        arg0->pos_z += arg0->vel_z;
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80);
        if ((s16)(--arg0->timer_a.s) == -1) {
            arg0->state.bytes.step = 3;
            arg0->parts[9].blood_drip_timer = 0xFF;
        }
        if (!(arg0->timer_a.u & 3)) {
            GAdultPart *p = arg0->parts;
            GAdultPart *q = &p[9];
            s32 r;
            r = (actor_rand_u8() & 0x7F) - 0x40;
            sp10.vx = q->local.mtx.tx.half.lo - r;
            r = (actor_rand_u8() & 0x7F) - 0x40;
            sp10.vy = q->local.mtx.ty.half.lo - r;
            r = (actor_rand_u8() & 0x7F) - 0x40;
            sp10.vz = q->local.mtx.tz.half.lo - r;
            esp_spawn_basic(((actor_rand_u8() & 0xFF) * 8) | 0x91000, (s16)(arg0->rot_y.u - 0x400), p[1].world_mtx, &sp10);
        }
        break;
    case 3:
        arg0->anim_cmd.word = 0x0B001F00;
        arg0->state.bytes.step = 4;
    case 4:
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80) != 0) {
            arg0->state.bytes.step = 5;
            arg0->anim_cmd.word = 0x03001F00;
        }
        break;
    case 5:
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80) != 0) {
            arg0->state.word = 0x01010000;
            arg0->arm_hp = 6;
            arg0->flinch_timer.u &= 0x7F;
            arg0->ai_flags &= 0xFDFF;
        }
        break;
    }
    if (!(arg0->anim_cmd.bytes.frame & 0xF)) {
        g_g_adult_eye_uv_target_x = 3 - ((actor_rand_u8() & 0xFF) % 6U);
        g_g_adult_eye_uv_target_y = 0xF - ((actor_rand_u8() & 0xFF) % 30U);
    }
}

void g_adult_update_severed_arm(Work_u2_2 *arg0, Part_u2_2 *arg1) {
    extern u32 actor_rand_u8(void);

    extern void esp_spawn_basic(s32, s16, MATRIX *, SVECTOR_u1 *);

    SVECTOR_u1 sv;
    s32 i;
    Part_u2_2 *p;

    if (arg0->f2BA & 1) {
        arg1->f00 |= 0x40;
        arg0->f2BA = (arg0->f2BA | 2) & 0xFFFE;
        arg1->f130 = 0;
    }

    if (arg0->f2BA & 2) {
        s32 *pos = arg1->f38.t;
        p = &arg0->f234[1];
        switch (arg1->f130) {
        case 0:
            arg1->f130 = 1;
            arg1->f11C = 0x64;
            arg1->f112 = 4;
            arg1->f111 = 0;
            sv.vx = arg1->f1E - ((actor_rand_u8() & 0x7F) - 0x40);
            sv.vy = arg1->f22 - ((actor_rand_u8() & 0x7F) - 0x40);
            sv.vz = arg1->f26 - ((actor_rand_u8() & 0x7F) - 0x40);
            esp_spawn_basic(0x91F40, arg0->f66 - 0x400, &p->f38, &sv);
        case 1:
            if (++arg1->f111 < 0x5A && !(arg1->f111 & 3)) {
                sv.vx = arg1->f1E - ((actor_rand_u8() & 0x7F) - 0x40);
                sv.vy = arg1->f22 - ((actor_rand_u8() & 0x7F) - 0x40);
                sv.vz = arg1->f26 - ((actor_rand_u8() & 0x7F) - 0x40);
                esp_spawn_basic((((actor_rand_u8() & 0xFF) * 8) + 0x1000) | 0x80000, arg0->f66 - 0x400, &p->f38, &sv);
                sv.vx = 0x40 - (actor_rand_u8() & 0x7F);
                sv.vy = 0x40 - (actor_rand_u8() & 0x7F);
                sv.vz = 0x40 - (actor_rand_u8() & 0x7F);
                esp_spawn_basic((((actor_rand_u8() & 0xFF) * 8) + 0x1000) | 0x80000, 0, &arg1->f38, &sv);
            }
            pos[1] += (arg1->f11C += 0x1E);
            if (arg0->f25E - 0xC8 < pos[1]) {
                pos[1] = arg0->f25E - 0xC8;
                arg1->f112--;
                arg1->f11C *= -1;
                arg1->f11C >>= 1;
                sv.vx = 0x40 - (actor_rand_u8() & 0x7F);
                sv.vy = 0x40 - (actor_rand_u8() & 0x7F);
                sv.vz = 0x40 - (actor_rand_u8() & 0x7F);
                esp_spawn_basic(((actor_rand_u8() & 0xFF) * 8) | 0x81000, 0, &arg1->f38, &sv);
                if (arg1->f112 == 0) {
                    arg1->f130 = 2;
                }
            }
            break;
        case 2:
            arg1->f130 = 3;
            for (i = 4; i != 0; i--) {
                p = &arg1[i] - 1;
                p->f00 |= 0x2000;
                p->f124 = 0x1000;
                p->f126 = 0x1000;
                p->f128 = 0x1000;
            }
            arg1->f11C = 0;
        case 3:
            arg1->f11C++;
            pos[1] += 2;
            for (i = 4; i != 0; i--) {
                p = &arg1[i] - 1;
                p->f00 |= 0x2000;
                p->f124 += 0x14;
                p->f126 -= 0x28;
                p->f128 += 0x14;
                p->f60.w += 0xFFFEFFFF;
            }
            if (!(arg1->f11C & 1)) {
                sv.vx = 0x80 - (actor_rand_u8() & 0xFF);
                sv.vy = 0x80 - (actor_rand_u8() & 0xFF);
                sv.vz = 0x80 - (actor_rand_u8() & 0xFF);
                esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x448) | 0x80000, 0, &arg1[(actor_rand_u8() & 1) + 1].f38, &sv);
            }
            if (arg1->f126 < 0x28) {
                arg1->f130 = 4;
            }
            break;
        case 4:
            for (i = 4; i != 0; i--) {
                p = &arg1[i] - 1;
                mirror_post_pass_noop(&p->f04, 1);
                p->f04 |= 2;
                p->f60.w -= 0x2000;
            }
            arg1->f130 = 5;
        case 5:
            if (arg1->f60.b.b3 != 0) {
                for (i = 4; i != 0; i--) {
                    p = &arg1[i] - 1;
                    p->f60.w += 0xFFFEFFFF;
                }
            }
            if (arg1->f60.w & 0xFF00) {
                for (i = 4; i != 0; i--) {
                    p = &arg1[i] - 1;
                    p->f60.w -= 0x100;
                }
            } else {
                arg1->f130 = 6;
            }
            break;
        case 6:
            for (i = 4; i != 0; i--) {
                p = &arg1[i] - 1;
                p->f04 &= ~2;
                p->f00 &= ~0x2000;
                p->f00 |= 0x400;
                p->f00 &= ~0x40;
                p->f00 &= ~0x200;
                if (i != 1) {
                    p->f00 |= 0x800;
                }
                p->f60.w = 0x508050;
                p->f124 = 0x1000;
                p->f126 = 0;
                p->f128 = 0x1000;
            }
            arg1->f130 = 7;
            arg1->f11C = 0;
        case 7:
            if (arg1->f11C == 0xFF) {
                arg1->f130 = 8;
                arg1->f112 = 4;
                arg1->f11C = 0;
                arg1->f111 = 1;
                arg1->f11E = 0;
            }
            break;
        case 8:
            if (!(++arg1->f11C & 3)) {
                sv.vx = 0x80 - (actor_rand_u8() & 0xFF);
                sv.vy = 0x80 - (actor_rand_u8() & 0xFF);
                sv.vz = 0x80 - (actor_rand_u8() & 0xFF);
                esp_spawn_basic((((actor_rand_u8() & 0xFF) * 8) + 0xC18) | 0x80000, arg0->f66 - 0x400, &arg1->f38, &sv);
                sv.vx = 0x80 - (actor_rand_u8() & 0xFF);
                sv.vy = 0x80 - (actor_rand_u8() & 0xFF);
                sv.vz = 0x80 - (actor_rand_u8() & 0xFF);
                esp_spawn_basic((((actor_rand_u8() & 0xFF) * 8) + 0x830) | 0x110000, arg0->f66 - 0x400, &arg1->f38, &sv);
            }
            if (arg1->f11C >= 0x3D && arg1->f60.b.b3 != 0x80) {
                p = arg1;
                for (i = 4; i != 0; i--) {
                    p->f60.w += 0x80008;
                    p++;
                }
            }
            p = &arg1[arg1->f112] - 1;
            p->f126 += 0xF0 + (arg1->f111 * 0x78);
            arg1->f111 *= -1;
            if (p->f126 >= 0x1001) {
                p->f126 = 0x1000;
                p->f00 &= ~0x400;
                p[1].f00 &= ~0x800;
                arg1->f112--;
                arg0->f207 = 0;
                if (arg1->f112 == 0) {
                    arg1->f130 = 9;
                }
            }
            break;
        case 9:
            break;
        }
    }
}

void g_adult_damage_flinch(Work_u2 *arg0, s32 arg1, s32 arg2) {
    extern u32 actor_rand_u8(void);

    extern void actor_apply_local_vel_xz(void *, s32);
    extern void actor_extract_anim_root_delta(void *, s32, s32, s32);
    extern s32 skelanim_step_euler_keyframe(void *, s32, s32, s32);

    s32 pad[10];
    Part_u2 *p;

    arg0->f2BE |= 0x82;
    switch (arg0->f4.b.b2) {
    case 0:
        p = arg0->f234;
        arg0->f1E8 = 0x06000700;
        arg0->f4.b.b2 = 1;
        arg0->f1F4 = 0;
        arg0->f25C &= 0xFD;
        arg0->f66 += p->f5A;
        p->f5A = 0;
        arg0->f2BA |= 0x1000;
    case 1:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200) != 0) {
            arg0->f4.w = 0x01010000;
            arg0->f2BE &= 0x7F;
            p = &arg0->f234[2];
            p[0].f0 &= ~0xC00;
            p[1].f0 &= ~0xC00;
            arg0->f2BA &= 0xEFFF;
        }
        actor_apply_local_vel_xz(arg0, 0);
        break;
    }
    if ((*((u8 *)arg0 + 0x1E9) & 0xF) == 0) {
        g_g_adult_eye_uv_target_x = 3 - (actor_rand_u8() & 0xFF) % 6U;
        g_g_adult_eye_uv_target_y = 15 - (actor_rand_u8() & 0xFF) % 30U;
    }
}

void g_adult_damage_flinch_heavy(GAdultWork *arg0, s32 arg1, s32 arg2) {
    extern u32 actor_rand_u8(void);

    extern s32 actor_apply_local_vel_xz();
    extern s32 actor_extract_anim_root_delta();
    extern s32 esp_spawn_basic();
    extern s32 skelanim_step_euler_keyframe();

    s32 pad[2];

    arg0->flinch_timer.u |= 0x82;
    switch (arg0->state.bytes.step) {
    case 0: {
        GAdultPart *p = arg0->parts;
        arg0->state.bytes.step = 1;
        arg0->anim_cmd.word = 0x06000700;
        arg0->col_flags &= 0xFD;
        arg0->rot_y.u += p->rot.axis.y.u;
        p->rot.axis.y.u = 0;
        if (arg0->state.bytes.sub.u == 0x11) {
            g_adult_spawn_acid_fx(arg0);
        }
        arg0->ai_flags |= 0x1000;
    }
    case 1:
        if (arg0->state.bytes.sub.u == 0xE) {
            if (!(arg0->anim_cmd.bytes.frame & 3)) {
                g_adult_spawn_spark_fx(arg0, 0);
            }
        }
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200) != 0) {
            GAdultPart *p1, *p2, *p3, *p4;
            arg0->anim_cmd.word = 0x0A003F00;
            arg0->state.bytes.step = 2;
            arg0->col_flags &= 0xFD;
            p1 = arg0->parts;
            esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x17D0) | 0x040F0000, arg0->rot_y.s, p1[9].world_mtx, 0);
            p2 = arg0->parts;
            esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1FA0) | 0x040F0000, arg0->rot_y.s, p2[13].world_mtx, 0);
            p3 = arg0->parts;
            esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1000) | 0x040F0000, arg0->rot_y.s, p3[3].world_mtx, 0);
            p4 = arg0->parts;
            esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1000) | 0x040F0000, arg0->rot_y.s, p4[1].world_mtx, 0);
            if (arg0->state.bytes.sub.u == 0xE) {
                g_adult_spawn_spark_fx(arg0, 1);
            }
        }
        actor_apply_local_vel_xz(arg0, 0);
        break;
    case 2:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x40) != 0) {
            arg0->state.word = 0x01010000;
            arg0->flinch_timer.u &= 0x7F;
        }
        actor_apply_local_vel_xz(arg0, 0);
        break;
    }
    if (!(arg0->anim_cmd.bytes.frame & 3)) {
        g_g_adult_eye_uv_target_x = 3 - ((actor_rand_u8() & 0xFF) % 6U);
        g_g_adult_eye_uv_target_y = 0xF - ((actor_rand_u8() & 0xFF) % 30U);
    }
}

void g_adult_die(void *arg0, s32 arg1, s32 arg2) {
    if ((*(u16 *)((s8 *)(arg0) + (0x2BA))) & 0x2000) {
        (*(s16 *)((s8 *)(arg0) + (0x1F2))) = 0;
        (*(s32 *)((s8 *)(arg0) + (4))) = (s32) (*(s32 *)((s8 *)(arg0) + (0x298)));
        g_adult_move(arg0, arg1, arg2);
        return;
    }
    g_adult_die_melt(arg0, arg1, arg2);
}

void g_adult_die_melt(GAdultWork *arg0, s32 arg1, s32 arg2) {
    extern u8 *em_mgr_spawn_enemy(s32);
    extern s32 actor_extract_anim_root_delta();
    extern u32 actor_rand_u8(void);
    extern s32 esp_spawn_basic();
    extern void pad_rumble_add_large(s32, s32, s32);
    extern s32 sndmgr_queue_actor_sfx();

    extern void actor_apply_local_vel_xz(void *, s32);
    extern GameState_u3 g_game_state;

    SVECTOR_u3 sp10;
    s16 tbl[8] = { 31, 40, 22, -20, -30, 10, 22, 0 };
    GAdultShadowSlot *p208 = arg0->shadow_slot;
    GAdultPart *p;
    s32 cnt;

    switch (arg0->state.bytes.step) {
    case 0:
        actor_set_defeated_flag(arg0);
        arg0->anim_cmd.word = 0x07003F00;
        if (arg0->ai_flags & 0x200) {
            arg0->anim_cmd.bytes.frame = 0x32;
            actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        }
        arg0->state.bytes.step = 1;
        arg0->step_cnt_b.s = 0;
        arg0->invuln_timer.u |= 0x80;
        if (arg0->ai_flags & 2) {
            arg0->ai_flags &= ~2;
            arg0->step_cnt_b.s = 1;
        }
        if (arg0->state.bytes.sub.u == 9) {
            g_adult_spawn_grenade_fx(arg0);
        }
        if (arg0->state.bytes.sub.u == 0x11) {
            g_adult_spawn_rocket_fx(arg0);
        }
        if (arg0->state.bytes.sub.u == 0xA) {
            g_adult_spawn_fire_fx(arg0);
        }
        if (arg0->state.bytes.sub.u == 0xB) {
            g_adult_spawn_acid_fx(arg0);
        }
        if (arg0->state.bytes.sub.u == 0xE) {
            g_adult_spawn_spark_fx(arg0, 1);
        }
        if ((u32)(arg0->state.bytes.sub.u - 5) < 2U && arg0->acid_flag.u == 0) {
            arg0->acid_flag.u = 1;
        }
        if (arg0->state.bytes.sub.u == 0x10) {
            g_adult_spawn_fire_fx(arg0);
        }
        arg0->ai_flags |= 0x4000;
    case 1:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        if (skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x40) != 0) {
            s32 i;
            arg0->state.bytes.step = 2;
            arg0->anim_cmd.word = 0x0E003F00;
            arg0->timer_a.s = 0;
            arg0->step_cnt_a.s = (actor_rand_u8() & 0x1F) + 8;
            p = arg0->parts;
            cnt = 0x17;
            i = 0;
            do {
                if (arg0->step_cnt_b.s == 0 || (u32)(i - 9) >= 4U) {
                    p->flags.u |= 0x2000;
                    p->scale_x.s = 0x1000;
                    p->scale_y.s = 0x1000;
                    p->scale_z.s = 0x1000;
                }
                i++;
                p++;
            } while (--cnt != 0);
            arg0->parts[1].flags.u &= ~0x2000;
            arg0->step_cnt_b.s = -1;
            sndmgr_queue_actor_sfx(0xC, arg0);
        }
        actor_apply_local_vel_xz(arg0, 0);
        if (!(arg0->anim_cmd.bytes.frame & 0xF)) {
            g_g_adult_eye_uv_target_x = 3 - ((actor_rand_u8() & 0xFF) % 6U);
            g_g_adult_eye_uv_target_y = 0xF - ((actor_rand_u8() & 0xFF) % 30U);
        }
        if (arg0->anim_cmd.bytes.frame == 0x31) {
            pad_rumble_add_large(8, 0x96, 5);
        }
        break;
    case 2:
        skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x40);
        if (arg0->col_cyl[0].width_x.u >= 0x12DU) {
            arg0->col_cyl[0].width_x.u -= 6;
            arg0->col_cyl[0].width_z.u -= 6;
            arg0->col_cyl[0].radius_x.u -= 6;
            arg0->col_cyl[0].radius_z.u -= 6;
            arg0->col_cyl[1].width_x.u -= 3;
            arg0->col_cyl[1].width_z.u -= 3;
            arg0->col_cyl[1].radius_x.u -= 3;
            arg0->col_cyl[1].radius_z.u -= 3;
            arg0->col_cyl[2].width_x.u -= 3;
            arg0->col_cyl[2].width_z.u -= 3;
            arg0->col_cyl[2].radius_x.u -= 3;
            arg0->col_cyl[2].radius_z.u -= 3;
        }
        if (arg0->timer_a.s == 0x3C) {
            arg0->anim_cmd.word = 0x0F003F00;
        }
        if (arg0->timer_a.s == 0x78) {
            arg0->anim_cmd.word = 0x10003F00;
        }
        p = arg0->parts;
        if (p->scale_y.s >= 0x15) {
            cnt = 0x17;
            do {
                if (p->scale_y.s >= 0x15) {
                    p->scale_y.s -= 7;
                    p->scale_x.u -= 4;
                    p->scale_z.u -= 4;
                }
                p++;
            } while (--cnt != 0);
        }
        p = &arg0->parts[1];
        p->morph->melt_weight.u += 0xA;
        if (arg0->step_cnt_a.s == 0) {
            arg0->step_cnt_b.s = 0;
            arg0->step_cnt_a.s = (actor_rand_u8() & 0x1F) + 0xC;
        } else {
            arg0->step_cnt_a.s -= 1;
        }
        {
            u8 idx = arg0->step_cnt_b.u;
            if (idx != 0xFF) {
                p->morph->melt_weight.u -= tbl[(s8)idx] * 2;
                arg0->step_cnt_b.s += 1;
                if (arg0->step_cnt_b.s >= 8) {
                    arg0->step_cnt_b.s = -1;
                }
            }
        }
        if ((p208->color_rgba & 0xFF0000) != 0x100000) {
            p208->color_rgba -= 0x10000;
            p208->color_rgba += 0x01000100;
            p208->radius_x += 5;
            p208->radius_z += 5;
        }
        if (p->morph->melt_weight.s >= 0x1001) {
            p->morph->melt_weight.u = 0x1000;
            arg0->state.bytes.step = 3;
        }
        if ((s16)(arg0->timer_a.s % 3) == 0) {
            if ((p[0].tint_rgb.u & 0xFF) != 0x40) {
                p[0].tint_rgb.u += 0xFFFEFFFF;
            }
            if ((p[0].tint_rgb.u & 0xFF00) != 0x6000) {
                p[0].tint_rgb.u -= 0x100;
            }
            if ((p[1].tint_rgb.u & 0xFF) != 0x40) {
                p[1].tint_rgb.u += 0xFFFEFFFF;
            }
            if ((p[1].tint_rgb.u & 0xFF00) != 0x6000) {
                p[1].tint_rgb.u -= 0x100;
            }
            if ((p[3].tint_rgb.u & 0xFF) != 0x40) {
                p[3].tint_rgb.u += 0xFFFEFFFF;
            }
            if ((p[3].tint_rgb.u & 0xFF00) != 0x6000) {
                p[3].tint_rgb.u -= 0x100;
            }
            sp10.vx = 0x400 - ((actor_rand_u8() & 0xFF) * 8);
            sp10.vy = -0xC8;
            sp10.vz = 0x400 - ((actor_rand_u8() & 0xFF) * 8);
            esp_spawn_basic((((actor_rand_u8() & 0xFF) * 8) + 0x830) | 0x90000, (actor_rand_u8() & 0xFF) * 0x10, p->world_mtx, &sp10);
        }
        arg0->timer_a.s += 1;
        if ((((u32)arg0) << 1) & 1U) {
            arg0->timer_a.s = 0;
        }
        if (!(arg0->anim_cmd.bytes.frame & 7)) {
            g_g_adult_eye_uv_target_x = 3 - ((actor_rand_u8() & 0xFF) % 6U);
            g_g_adult_eye_uv_target_y = 0xF - ((actor_rand_u8() & 0xFF) % 30U);
        }
        break;
    case 3: {
        s32 n;
        s16 cnt16;
        u16 tmp;
        arg0->flags |= 2;
        p = arg0->parts;
        cnt = 0x17;
        do {
            p->flags.s = 0;
            p++;
        } while (--cnt != 0);
        arg0->parts[1].flags.s = 1;
        n = 4 - g_game_state.s18000.f1A76;
        if (n < 0) {
            cnt16 = 0;
        } else {
            cnt16 = n;
        }
        while (--cnt16 != -1) {
            GAdultWork *e = (GAdultWork *)em_mgr_spawn_enemy(0x27);
            e->pos_x = arg0->pos_x;
            e->pos_y = arg0->pos_y;
            e->pos_z = arg0->pos_z;
            e->rot_y.s = (actor_rand_u8() & 0xFF) * 0x10;
            e->status_flags.s = 3;
        }
        arg0->state.bytes.step = 4;
        arg0->timer_a.s = 0x1F4;
        {
            u16 *melt_ptr = &arg0->parts[1].morph->melt_weight.u;
            tmp = *melt_ptr;
        }
        g_g_adult_eye_uv_target_x = 0;
        g_g_adult_eye_uv_target_y = 0xA;
        arg0->timer_b.u = tmp;
    }
    case 4: {
        u8 idx;
        p = &arg0->parts[1];
        if (arg0->step_cnt_a.s == 0) {
            arg0->step_cnt_b.s = 0;
            arg0->step_cnt_a.s = (actor_rand_u8() & 0x3F) + 0x10;
        } else {
            arg0->step_cnt_a.s -= 1;
        }
        idx = arg0->step_cnt_b.u;
        if (idx != 0xFF) {
            p->morph->melt_weight.s = arg0->timer_b.u + tbl[(s8)idx] * 3;
            arg0->step_cnt_b.s += 1;
            if (arg0->step_cnt_b.s >= 8) {
                arg0->step_cnt_b.s = -1;
            }
        }
        arg0->timer_a.s -= 1;
        if (arg0->timer_a.s == -1) {
            arg0->state.bytes.step = 5;
            arg0->ai_flags &= 0xFEFF;
        }
        break;
    }
    case 5:
        break;
    }
}

void g_adult_event(void *arg0) {
    ((s32 (*)()) (&k_g_adult_event_grab_tbl)[(*(u8 *)((s8 *)(arg0) + (5)))])();
}

void g_adult_stub_a(void) {

}

void g_adult_stub_b(void) {

}

void g_adult_player_grab_update(void *arg0) {
    ((s32 (*)()) (&k_g_adult_event_grab_tbl)[(*(u8 *)((s8 *)(arg0) + (5)))])();
}

void g_adult_player_hit_knockback(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_extract_anim_root_delta();

    extern s32 actor_apply_local_vel_xz();
    extern s32 skelanim_step_euler_keyframe();
    extern S_800c76b0_u3 g_game_state;

    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {
    case 0:
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = (s32) (((*(u8 *)((s8 *)(arg0) + (5))) << 0x18) + 0x300);
        g_game_state.unk19A5C |= 0x40;
        (*(s8 *)((s8 *)(arg0) + (0x25C))) = 1;
        (*(u8 *)((s8 *)(arg0) + (0x26F))) |= 0x80;
        if ((*(u8 *)((s8 *)(arg0) + (5))) == 0) {
            sndmgr_queue_sfx_3d(0x04000001, (unsigned char *)(arg0) + 0x28);
        } else {
            sndmgr_queue_sfx_3d(0x04010001, (unsigned char *)(arg0) + 0x28);
        }

    case 1:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400) != 0) {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x01000000;
            (*(s8 *)((s8 *)(arg0) + (0x25C))) = 0;
            (*(u8 *)((s8 *)(arg0) + (0x26F))) &= 0x7F;
            g_game_state.unk19A5C &= ~0x40;
        }
        actor_apply_local_vel_xz(arg0, 0);
        return;
    }
}

void g_adult_player_slam_slide(Work_u3 *arg0, s32 arg1, s32 arg2) {
    extern void actor_apply_local_vel_xz(void *, s32);
    extern s32 skelanim_step_euler_keyframe(void *, s32, s32, s32);
    extern GlobalC76B0_u3 g_game_state;

    switch (*((u8 *)arg0 + 6)) {
    case 0:
        arg0->f1E8 = 0x01060300;
        *((u8 *)arg0 + 6) = 1;
        arg0->f1E0 = 800;
        arg0->f1E4 = 0;
        g_game_state.f19A5C |= 0x40;
        arg0->f25C = 1;
        arg0->f26F |= 0x80;
    case 1:
        *((u8 *)arg0 + 6) += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400);
        arg0->f1E0 -= 150;
        if (arg0->f1E0 < 300) {
            arg0->f1E0 = 300;
        }
        break;
    case 2:
        arg0->f1E8 = 0x02000300;
        *((u8 *)arg0 + 6) = 3;
    case 3:
        *((u8 *)arg0 + 6) += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400);
        arg0->f1E0 -= 20;
        if (arg0->f1E0 < 0) {
            arg0->f1E0 = 0;
        }
        break;
    case 4:
        arg0->f4 = 0x01000000;
        arg0->f25C = 1;
        arg0->f26F &= 0x7F;
        g_game_state.f19A5C &= ~0x40;
        break;
    }
    actor_apply_local_vel_xz(arg0, 0x800);
}

void g_adult_player_death_update(void *arg0) {
    ((s32 (*)()) (&k_g_adult_pl_death_tbl)[(*(u8 *)((s8 *)(arg0) + (5)))])();
}

void g_adult_update_eyeball_uv(s32 arg0, s32 arg1) {
    extern s16 g_g_adult_eye_uv_acc_x;
    extern s16 g_g_adult_eye_uv_acc_y;

    s8 arr1[17] = { 16, 12, 48, 52, 53, 54, 55, 56, 57, 58, 59, 60, 63, -110, -109, -102, -98 };
    s8 arr2[13] = { 12, 1, 9, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26 };
    s16 old_x, old_y;
    s32 v;

    old_x = g_g_adult_eye_uv_acc_x;
    old_y = g_g_adult_eye_uv_acc_y;

    if (g_g_adult_eye_uv_x > g_g_adult_eye_uv_target_x) {
        g_g_adult_eye_uv_acc_x = -1;
    }
    if (g_g_adult_eye_uv_x < g_g_adult_eye_uv_target_x) {
        g_g_adult_eye_uv_acc_x = 1;
    }
    if (g_g_adult_eye_uv_y > g_g_adult_eye_uv_target_y) {
        g_g_adult_eye_uv_acc_y = -1;
    }
    if (g_g_adult_eye_uv_y < g_g_adult_eye_uv_target_y) {
        g_g_adult_eye_uv_acc_y = 1;
    }
    if (-g_g_adult_eye_uv_acc_x == old_x) {
        g_g_adult_eye_uv_vel_x = (g_g_adult_eye_uv_vel_x * 2) / 3;
    }
    if (-g_g_adult_eye_uv_acc_y == old_y) {
        g_g_adult_eye_uv_vel_y = (g_g_adult_eye_uv_vel_y * 2) / 3;
    }
    if (g_g_adult_eye_uv_x == g_g_adult_eye_uv_target_x) {
        v = g_g_adult_eye_uv_vel_x;
        if (v < 0) {
            v = -v;
        }
        if (v < 3) {
            g_g_adult_eye_uv_x = g_g_adult_eye_uv_target_x;
            g_g_adult_eye_uv_acc_x = 0;
            g_g_adult_eye_uv_vel_x = 0;
        }
    }
    if (g_g_adult_eye_uv_y == g_g_adult_eye_uv_target_y) {
        v = g_g_adult_eye_uv_vel_y;
        if (v < 0) {
            v = -v;
        }
        if (v < 3) {
            g_g_adult_eye_uv_y = g_g_adult_eye_uv_target_y;
            g_g_adult_eye_uv_acc_y = 0;
            g_g_adult_eye_uv_vel_y = 0;
        }
    }
    old_x = g_g_adult_eye_uv_x;
    old_y = g_g_adult_eye_uv_y;
    g_g_adult_eye_uv_vel_x += g_g_adult_eye_uv_acc_x;
    g_g_adult_eye_uv_vel_y += g_g_adult_eye_uv_acc_y;
    g_g_adult_eye_uv_x += *((s8 *)&g_g_adult_eye_uv_vel_x + 1);
    g_g_adult_eye_uv_y += *((s8 *)&g_g_adult_eye_uv_vel_y + 1);
    if (g_g_adult_eye_uv_x > 3) {
        g_g_adult_eye_uv_x = 3;
    }
    if (g_g_adult_eye_uv_x < -3) {
        g_g_adult_eye_uv_x = -3;
    }
    if (g_g_adult_eye_uv_y > 15) {
        g_g_adult_eye_uv_y = 15;
    }
    if (g_g_adult_eye_uv_y < -15) {
        g_g_adult_eye_uv_y = -15;
    }
    {
        s16 dx = g_g_adult_eye_uv_x - old_x;
        s16 dy = g_g_adult_eye_uv_y - old_y;
        actor_scroll_part_tex_uv(arg1, dy, dx, g_em_eyeball_tex_slot);
    }
}

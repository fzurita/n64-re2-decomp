/* Merged Pure-C TU: ovl31/ovl31_mod_03 (30 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR;
typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;
typedef struct {
    u8 pad00[0x1C];
    s16 f1C;
} SubMat;
typedef struct {
    u32 f00;
    u8 pad04[0x34];
    u8 f38[0x14];
    union {
        s32 w;
        struct { s16 hi, lo; } h;
    } f4C;
    union {
        s32 w;
        struct { s16 hi, lo; } h;
    } f50;
    union {
        s32 w;
        struct { s16 hi, lo; } h;
    } f54;
    u8 pad58[0xC8];
    SubMat *f120;
    s16 f124;
    s16 f126;
    s16 f128;
    u8 pad12A[6];
    s32 f130;
    s32 f134;
    u8 pad138[0x40];
} Part;
typedef struct {
    u32 f00;
    union {
        s32 w;
        struct { u8 b0, b1, b2, b3; } b;
    } f04;
    u8 pad08[0x20];
    union {
        s32 w;
        struct { s16 hi, lo; } h;
    } f28;
    s32 f2C;
    union {
        s32 w;
        struct { s16 hi, lo; } h;
    } f30;
    u8 pad34[0x1AC];
    u16 f1E0;
    u8 pad1E2[6];
    union {
        s32 w;
        struct { u8 b0, b1, b2, b3; } b;
    } f1E8;
    u8 pad1EC[0xA];
    s16 f1F6;
    u8 pad1F8[0xE];
    s8 f206;
    s8 f207;
    s32 f208;
    u8 pad20C[0x28];
    Part *f234;
    u8 pad238[0x24];
    u8 f25C;
    u8 pad25D[0x11];
    u8 f26E;
    u8 f26F;
    u16 f270;
    u8 pad272[8];
    s16 f27A;
    u8 pad27C[0x1C];
    s32 f298;
    u8 pad29C[0x1A];
    u16 f2B6;
    u8 pad2B8[4];
    s8 f2BC;
} Work;
typedef struct {
    u8 pad00[0x18000];
    struct {
        u8 pad00[0x1AA8];
        union {
            s32 w;
            struct { s16 hi, lo; } h;
        } f1AA8;
        u8 pad1AAC[4];
        union {
            s32 w;
            struct { s16 hi, lo; } h;
        } f1AB0;
    } s18000;
} GameState;
typedef struct {
    s16 a[8];
} Tbl16;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR_u5;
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
    u8 pad68[0x13C];
    s32 f1A4;
    u8 pad1A8[0x38];
    s16 f1E0;
    u8 pad1E2[0x6];
    union {
        u32 w;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } f1E8;
    u8 pad1EC[0xA];
    s16 f1F6;
    u8 pad1F8[0x8];
    s16 f200;
    u8 pad202[0x2];
    s16 f204;
    u8 pad206[0xE];
    u32 *f214;
    s32 f218;
    u8 pad21C[0x18];
    u8 *f234;
    u8 pad238[0x24];
    u8 f25C;
    u8 pad25D[0x12];
    u8 f26F;
} Work_u5;
typedef struct {
    u8 pad0[0x19A5C];
    u32 f19A5C;
    u8 pad1[0x19AE6 - 0x19A60];
    s16 f19AE6;
} S_c76b0;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR_u8;
typedef struct {
    s16 val;
    s16 pad_a;
} BirkinG4WeightElem;
typedef struct {
    u32 flags;
    u8 pad_a[4];
    u8 local_mtx[0x14];
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } h;
    } local_tx;
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } h;
    } local_ty;
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } h;
    } local_tz;
    u8 pad_b[0x10];
    u8 world_mtx[0x20];
    u16 rot_x;
    u16 rot_y;
    u16 rot_z;
    u8 pad_c[6];
    void *parent_mtx;
    u8 pad_d[0xB8];
    BirkinG4WeightElem *aim_weights;
    u8 pad_e[8];
    void *parent_part;
    s32 stain_rate;
    s32 stain_color;
    u8 pad_f[0x40];
} BirkinG4ModelPart;
typedef struct {
    u32 flags;
    union {
        u32 word;
        struct {
            u8 main_state;
            u8 sub_state;
            u8 phase;
            u8 step;
        } bytes;
    } state;
    u8 pad_a[0x20];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad_b[0x32];
    union {
        s16 s;
        u16 u;
    } yaw;
    u8 pad_c[0x13C];
    s32 alt_anim_table;
    u8 pad_d[0x40];
    union {
        s32 word;
        struct {
            u8 anim_id;
            u8 frame;
            u8 blend;
            u8 mode;
        } bytes;
    } anim;
    u8 pad_e[0xA];
    union {
        s16 s;
        u16 u;
    } target_yaw;
    u8 pad_f[8];
    s16 target_x;
    u8 pad_g[2];
    s16 target_z;
    u8 pad_h[0xE];
    u32 *anim_event_flags;
    s32 alt_anim_data;
    u8 pad_i[0x18];
    BirkinG4ModelPart *parts;
    u8 pad_j[0x24];
    u8 grapple_flag;
    u8 pad_k[0x12];
    u8 invuln_flags;
} BirkinG4PlayerDeadActor;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x1A5C];
        u32 f1A5C;
        u8 pad1A60[0x1D40 - 0x1A60];
        BirkinG4PlayerDeadActor *f1D40;
    } s18000;
} GameState_u8;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR_u9;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x1A5C];
        u32 f1A5C;
        u8 pad1A60[0x1AE6 - 0x1A60];
        u16 f1AE6;
    } s18000;
} GameState_u9;
typedef struct {
    u8 pad00[8];
    MATRIX mat;
    u8 pad28[0x24];
    s32 f4C;
    s32 pad50;
    s32 f54;
    u8 pad58[0x120];
} Part_u13;
typedef struct {
    u8 pad00[0x14];
    MATRIX f14;
    u8 pad34[0x30];
    u8 f64[0x17C];
    s16 f1E0;
    u8 pad1E2[0x52];
    Part_u13 *f234;
} Work_u13;
typedef struct {
    u8 pad0[0x10];
    s16 f10;
    u8 pad12[2];
    s16 f14;
    u8 pad16[2];
    s16 f18;
} PartSub;
typedef struct {
    u8 pad0[0x120];
    PartSub *f120;
} Part_u16;
typedef struct {
    u8 pad0[0x2C4];
    u8 f2C4;
    u8 f2C5;
    s16 f2C6;
    s16 f2C8;
    s8 f2CA;
} EnemyWork;
typedef struct {
    s16 f0;
    s16 f2;
} Elem4;
typedef struct {
    u8 pad0[0x120];
    Elem4 *f120;
} Work2;
typedef struct {
    u8 pad0[0x2C4];
    s8 f2C4;
    u8 f2C5;
    s16 f2C6;
    s16 f2C8;
    u8 pad2CA[6];
    u8 f2D0;
    u8 f2D1;
} Work_u17;
typedef struct {
    s16 x;
    s16 y;
} Pair;
typedef struct {
    u8 pad00[0x120];
    Pair *f120;
} Sub;
typedef struct {
    u8 pad00[0x2C4];
    s8 f2C4;
    u8 f2C5;
    s16 f2C6;
    s16 f2C8;
    u8 pad2CA[6];
    u8 f2D0;
    u8 f2D1;
} Work_u19;
typedef struct {
    u8 pad00[0x2C4];
    s8 f2C4;
    u8 f2C5;
    u16 f2C6;
    u8 pad2C8[8];
    u8 f2D0;
    u8 f2D1;
} Work_u20;
typedef struct {
    s16 f00;
    s16 f02;
} Item4;
typedef struct {
    u8 pad00[0x120];
    Item4 *f120;
} Work2_u21;
typedef struct {
    u8 pad00[0x2C3];
    u8 f2C3;
    u8 pad2C4;
    u8 f2C5;
    s16 f2C6;
    s16 f2C8;
    s8 f2CA;
    s8 f2CB;
    u8 pad2CC[4];
    u8 f2D0;
    u8 f2D1;
} Work_u21;
typedef struct { s16 x, y, z, pad; } SVECTOR_u22;
typedef struct {
    u8 pad0[0x66];
    s16 f66;
    u8 pad68[0x142];
    u16 f1AA;
    u8 pad1AC[0x88];
    BirkinG4ModelPart *f234;
    u8 pad238[0x18];
    void *f250;
} Obj_ovl31_8016b8d4;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
} SVECTOR_u23;
typedef struct {
    s16 m[3][3];
    s32 t[3];
} MATRIX_u23;
typedef struct {
    u8 pad[0x178];
} Part_u27;
typedef struct {
    u8 pad00[0x234];
    Part_u27 *f234;
} Work_u27;
typedef struct {
    s8 f00;
    s8 f01;
    s8 f02;
    s8 f03;
    union {
        s16 w;
        struct {
            s8 hi;
            u8 lo;
        } b;
    } f04;
    union {
        s16 w;
        struct {
            s8 hi;
            u8 lo;
        } b;
    } f06;
    s16 f08;
    s16 f0A;
    u8 pad0C[0x8];
    u8 f14;
    s8 f15;
    s8 f16;
    s8 f17;
    s8 f18;
    u8 pad19[0x3];
} Entry;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR_u28;
typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
    s32 pad;
} VECTOR;
typedef struct {
    s16 x;
    s16 z;
} Pair16;
typedef struct {
    u8 pad00[0x28];
    s32 f28;
    s32 f2C;
    s32 f30;
} Work_u28;
typedef struct {
    u8 pad00[0x19AA8];
    s32 f19AA8;
    s32 f19AAC;
    s32 f19AB0;
} GState;
typedef struct {
    s16 x;
    s16 z;
} Point2s;
typedef struct {
    u8 pad0[0x1AA8];
    s32 unk_1AA8;
    s32 pad1;
    s32 unk_1AB0;
} GlobalDF6B0;

extern s32 k_gte_identity_mtx;
extern Tbl16 k_birkin_g4_death_collapse_params;
extern u32 g_birkin_g4_death_shadow_color;
extern s32 k_birkin_g4_attack_pl_hit_tbl;
extern s32 k_birkin_g4_pl_dead_tbl;
extern s32 k_birkin_g4_jaw_state_tbl;
extern s32 k_birkin_g4_jaw_pulse_curve;
extern u16 k_birkin_g4_jaw_open_amp_tbl[];
extern s32 g_player_actor;
extern s32 k_birkin_g4_head_aim_weights[];
extern s32 g_birkin_g4_skin_joint_0;
extern s32 g_em_eyeball_tex_slot;
extern Pair16 k_birkin_g4_leap_probe_ofs_tbl[];
extern GlobalDF6B0 g_game_state_hi;
extern Point2s k_birkin_g4_crate_jump_nodes[];
extern u8 g_birkin_g4_valid_jump_node_cnt;
extern u8 g_birkin_g4_valid_jump_node_ids[];
extern Point2s k_birkin_g4_evade_hop_nodes[];
extern u8 g_birkin_g4_nearest_evade_node;

extern void shadow_set_slot_color(s32, s32);
extern void morph_anim_eval_bones_only(Work *, Part *);
extern void sndmgr_queue_actor_sfx(s32, Work *);
extern void birkin_g4_ai_dispatch(Work *, s32, s32);
extern void birkin_g4_fx_flame_hit(Work *);
extern void birkin_g4_fx_acid_hit(Work *);
extern void birkin_g4_fx_grenade_hit(Work *);
extern void birkin_g4_fx_heavy_explosive_hit(Work *);
extern void birkin_g4_fx_rocket_hit(Work *);
extern void pad_rumble_add_small(s32, s32);
extern void pad_rumble_add_large(s32, s32, s32);
extern void pad_rumble_add_ramp(s32, s32, s32, s32);
extern void ik_calc_head_yaw_offset(void *, s32, u16 *);
extern s32 skin_alloc_joint_blend_bufs();
extern s32 skin_blend_joint_vertices();
extern s32 skin_submit_scaled_part_dl();
extern void actor_scroll_part_tex_uv(Part_u27 *, s16, s16, s32);
extern void gte_apply_matrix_asm(MATRIX *, SVECTOR_u28 *, VECTOR *);
extern s32 sca_check_actor_collision(VECTOR *, s32, s32, s32);
extern s32 actor_calc_turn_step_xz();
void birkin_g4_set_eye_target(u8 arg0, s32 arg1, s32 arg2);

void birkin_g4_death_collapse(Work *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_atan2_xz(s32, s32, s32, s32);
    extern u32 actor_rand_u8(void);
    extern void esp_spawn_basic(s32, s32, void *, SVECTOR *);
    extern void gte_rot_matrix_yxz(SVECTOR *, MATRIX *);
    extern void gte_apply_matrix_sv_asm(MATRIX *, SVECTOR *, SVECTOR *);
    extern void morph_anim_eval_part_and_bones(Work *, Part *);
    extern s32 skelanim_step_euler_keyframe(Work *, s32, s32, s32);
    extern GameState g_game_state;

    Tbl16 tbl;
    SVECTOR sv0;
    SVECTOR sv1;
    MATRIX mat;
    Part *p;

    tbl = k_birkin_g4_death_collapse_params;

    arg0->f2B6 |= 0x40;
    switch (arg0->f04.b.b2) {
    case 0:
        {
            s32 ang;
            p = &arg0->f234[10];
            ang = actor_atan2_xz(arg0->f28.h.lo, arg0->f30.h.lo, g_game_state.s18000.f1AA8.h.lo, g_game_state.s18000.f1AB0.h.lo);
            sv0.vx = 0;
            sv0.vy = ang;
            sv0.vz = 0;
            gte_rot_matrix_yxz(&sv0, &mat);
            sv0.vx = 0xC8;
            sv0.vy = -0xC8;
            sv1.vx = arg0->f1E0 * 4 + 0x12C;
            sv1.vy = 0;
            sv1.vz = 0;
            if ((arg0->f26E % 3) == 0) {
                sv0.vx = 0x96;
                sv0.vy = 0x320;
                sv1.vx = arg0->f1E0 * 2 + 0x96;
                sv1.vy = 0x2BC;
            }
            gte_apply_matrix_sv_asm(&mat, &sv0, &sv0);
            sv0.vx += p->f4C.h.lo;
            sv0.vy += p->f50.h.lo;
            sv0.vz += p->f54.h.lo;
            gte_apply_matrix_sv_asm(&mat, &sv1, &sv1);
            sv1.vx += p->f4C.h.lo;
            sv1.vy += p->f50.h.lo;
            sv1.vz += p->f54.h.lo;
            if (arg0->f04.b.b1 != 0x10 && arg0->f04.b.b1 != 0xC) {
                esp_spawn_basic((((actor_rand_u8() & 0xFF) * 8) + 0x17D0) | 0x10000, (s16)ang, &k_gte_identity_mtx, &sv0);
                sv0.vy -= (u8)(actor_rand_u8() & 0x3F) - 0x40;
                esp_spawn_basic(((actor_rand_u8() & 0xFF) * 8) + 0x17D0, (s16)ang, &k_gte_identity_mtx, &sv0);
                esp_spawn_basic(((actor_rand_u8() & 0xFF) * 8) + 0x17D0, (s16)ang, &k_gte_identity_mtx, &sv1);
                sv0.vy -= (u8)(actor_rand_u8() & 0x3F) - 0x40;
                esp_spawn_basic(((actor_rand_u8() & 0xFF) * 8) + 0x17D0, (s16)ang, &k_gte_identity_mtx, &sv1);
                if (arg0->f04.b.b1 != 1) {
                    sndmgr_queue_actor_sfx(0xD, arg0);
                }
            }
            if (arg0->f04.b.b1 == 5 || arg0->f04.b.b1 == 6) {
                arg0->f2BC = 1;
            }
            if (arg0->f26E < 3) {
                if (arg0->f04.b.b1 == 9) {
                    birkin_g4_fx_grenade_hit(arg0);
                }
                if (arg0->f04.b.b1 == 0x11) {
                    birkin_g4_fx_heavy_explosive_hit(arg0);
                }
                if (arg0->f04.b.b1 == 0xA) {
                    birkin_g4_fx_flame_hit(arg0);
                }
                if (arg0->f04.b.b1 == 0xB) {
                    birkin_g4_fx_acid_hit(arg0);
                }
            }
            if (arg0->f04.b.b1 == 0xE) {
                birkin_g4_fx_rocket_hit(arg0);
            }
            if (arg0->f2B6 & 0x80) {
                arg0->f04.w = arg0->f298;
                birkin_g4_ai_dispatch(arg0, arg1, arg2);
                arg0->f2B6 |= 0x100;
                return;
            }
            arg0->f1E8.w = 0x11000700;
            arg0->f04.b.b2 = 1;
            arg0->f270 |= 4;
            arg0->f26F |= 0x80;
            g_birkin_g4_death_shadow_color = 0x80808000;
            arg0->f2B6 |= 0x1000;
            arg0->f25C |= 2;
            arg0->f00 |= 2;
            p = &arg0->f234[0]; p->f00 |= 0x400; p->f124 = 0x1000; p->f126 = 0x1000; p->f128 = 0x1000;
            p = &arg0->f234[9]; p->f00 |= 0x400; p->f124 = 0x1000; p->f126 = 0x1000; p->f128 = 0x1000;
            p = &arg0->f234[5]; p->f00 |= 0x400; p->f124 = 0x1000; p->f126 = 0x1000; p->f128 = 0x1000;
            p = &arg0->f234[6]; p->f00 |= 0x400; p->f124 = 0x1000; p->f126 = 0x1000; p->f128 = 0x1000;
            p = &arg0->f234[7]; p->f00 |= 0x400; p->f124 = 0x1000; p->f126 = 0x1000; p->f128 = 0x1000;
            p = &arg0->f234[1]; p->f00 |= 0x400; p->f124 = 0x1000; p->f126 = 0x1000; p->f128 = 0x1000;
            p = &arg0->f234[2]; p->f00 |= 0x400; p->f124 = 0x1000; p->f126 = 0x1000; p->f128 = 0x1000;
            p = &arg0->f234[3]; p->f00 |= 0x400; p->f124 = 0x1000; p->f126 = 0x1000; p->f128 = 0x1000;
        }
    case 1:
        if ((u32)(arg0->f1E8.b.b1 - 0xB) < 0x4FU) {
            Part *p = arg0->f234;
            sv1.vx = 0x39D - ((actor_rand_u8() & 0xFF) * 2);
            sv1.vy = 0x7D - ((actor_rand_u8() & 0xFF) * 2);
            sv1.vz = 0x7D - ((actor_rand_u8() & 0xFF) * 2);
            esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & 0xFF) * 4) + 0x13E8), (actor_rand_u8() & 0xFF) * 0x10, p[10].f38, &sv1);
            sv1.vx = 0x39D - ((actor_rand_u8() & 0xFF) * 2);
            sv1.vy = 0x7D - ((actor_rand_u8() & 0xFF) * 2);
            sv1.vz = 0x7D - ((actor_rand_u8() & 0xFF) * 2);
            esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & 0xFF) * 4) + 0xC18), (actor_rand_u8() & 0xFF) * 0x10, p[10].f38, &sv1);
        }
        {
            u32 f = arg0->f1E8.b.b1;
            if (f >= 0x5B && !(f & 3)) {
                Part *p = arg0->f234;
                sv1.vx = 0x39D - ((actor_rand_u8() & 0xFF) * 2);
                sv1.vy = 0x7D - ((actor_rand_u8() & 0xFF) * 2);
                sv1.vz = 0x7D - ((actor_rand_u8() & 0xFF) * 2);
                esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & 0xFF) * 8) + 0x1000), (actor_rand_u8() & 0xFF) * 0x10, p[10].f38, &sv1);
                sv1.vx = 0x39D - ((actor_rand_u8() & 0xFF) * 2);
                sv1.vy = 0x7D - ((actor_rand_u8() & 0xFF) * 2);
                sv1.vz = 0x7D - ((actor_rand_u8() & 0xFF) * 2);
                esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & 0xFF) * 8) + 0x830), (actor_rand_u8() & 0xFF) * 0x10, p[10].f38, &sv1);
                f = arg0->f1E8.b.b1;
            }
            if ((u32)(f - 6) < 0x1DU || (u32)(f - 0x3D) < 0x1DU) {
            Part *p = arg0->f234;
            sv1.vx = 0x12C;
            sv1.vy = 0x19E - (actor_rand_u8() & 0xFF);
            sv1.vz = 0x40 - (actor_rand_u8() & 0xFF);
            esp_spawn_basic((((actor_rand_u8() & 1) + 0x10) << 16) | (((actor_rand_u8() & 0xFF) * 4) + 0x17D0), (actor_rand_u8() & 0xFF) * 0x10, p[26].f38, &sv1);
        }
        }
        if (arg0->f1E8.b.b1 >= 6 && !(arg0->f1E8.b.b1 & 3)) {
            Part *p = arg0->f234;
            sv1.vx = 0xC8;
            sv1.vy = 0x19E - (actor_rand_u8() & 0xFF);
            sv1.vz = 0x40 - (actor_rand_u8() & 0xFF);
            esp_spawn_basic((((actor_rand_u8() & 1) + 0x10) << 16) | (((actor_rand_u8() & 0xFF) * 4) + 0x1000), (actor_rand_u8() & 0xFF) * 0x10, p[26].f38, &sv1);
        }
        if (arg0->f1E8.b.b1 == 0x32) {
            p = &arg0->f234[10];
            p->f00 |= 0x80;
            p->f130 = 0x30;
            p->f134 = 0x202020;
        }
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200) != 0) {
            arg0->f04.b.b2 = 2;
            arg0->f27A = 0x1000;
            arg0->f206 = 0;
            arg0->f207 = (actor_rand_u8() & 0x1F) + 0xA;
            arg0->f1E8.w = 0x1C000700;
            arg0->f1F6 = 0;
        }
        if (arg0->f1E8.b.b1 >= 0x3D) {
            p = &arg0->f234[10];
            p->f120->f1C += 4;
            arg0->f27A -= 4;
            if (arg0->f27A < 0x800) {
                arg0->f27A = 0x800;
            }
            if (p->f120->f1C >= 0x801) {
                p->f120->f1C = 0x800;
            }
            morph_anim_eval_part_and_bones(arg0, p);
            morph_anim_eval_bones_only(arg0, p);
        }
        break;
    case 2:
        {
            g_birkin_g4_death_shadow_color += 0x00010100;
            g_birkin_g4_death_shadow_color -= 0x01000000;
            if ((g_birkin_g4_death_shadow_color & 0xFF0000) > 0xBF0000U) {
                g_birkin_g4_death_shadow_color = (g_birkin_g4_death_shadow_color & 0xFF0000FF) | 0xBFBF00;
            }
            if ((g_birkin_g4_death_shadow_color & 0xFF000000) <= 0x0FFFFFFFU) {
                g_birkin_g4_death_shadow_color = (g_birkin_g4_death_shadow_color & 0xFFFFFF) | 0x10000000;
            }
            shadow_set_slot_color(arg0->f208, g_birkin_g4_death_shadow_color);
            p = &arg0->f234[0];
            if (p->f124 >= 0x81) {
                p->f124 -= 8; p->f126 -= 8; p->f128 -= 8;
                p = &arg0->f234[9]; p->f124 -= 8; p->f126 -= 8; p->f128 -= 8;
                p = &arg0->f234[5]; p->f124 -= 8; p->f126 -= 8; p->f128 -= 8;
                p = &arg0->f234[6]; p->f124 -= 8; p->f126 -= 8; p->f128 -= 8;
                p = &arg0->f234[7]; p->f124 -= 8; p->f126 -= 8; p->f128 -= 8;
                p = &arg0->f234[1]; p->f124 -= 8; p->f126 -= 8; p->f128 -= 8;
                p = &arg0->f234[2]; p->f124 -= 8; p->f126 -= 8; p->f128 -= 8;
                p = &arg0->f234[3]; p->f124 -= 8; p->f126 -= 8; p->f128 -= 8;
            }
            if (!(arg0->f1F6 & 7)) {
                Part *p2 = arg0->f234;
                sv1.vx = 0x39D - ((actor_rand_u8() & 0xFF) * 2);
                sv1.vy = 0x7D - ((actor_rand_u8() & 0xFF) * 2);
                sv1.vz = 0x7D - ((actor_rand_u8() & 0xFF) * 2);
                esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & 0xFF) * 8) + 0x1000), (actor_rand_u8() & 0xFF) * 0x10, p2[10].f38, &sv1);
                sv1.vx = 0x145 - ((actor_rand_u8() & 0xFF) * 2);
                sv1.vy = 0x7D - ((actor_rand_u8() & 0xFF) * 2);
                sv1.vz = 0x7D - ((actor_rand_u8() & 0xFF) * 2);
                esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & 0xFF) * 8) + 0x1000), (actor_rand_u8() & 0xFF) * 0x10, p2[10].f38, &sv1);
            }
            if (arg0->f1F6 < 0x1E && !(arg0->f1F6 & 3)) {
                Part *p2 = arg0->f234;
                sv1.vx = 0xC8;
                sv1.vy = 0x16C - (actor_rand_u8() & 0xFF);
                sv1.vz = 0x40 - (actor_rand_u8() & 0xFF);
                esp_spawn_basic((((actor_rand_u8() & 1) + 0x10) << 16) | (((actor_rand_u8() & 0xFF) * 4) + 0x1000), (actor_rand_u8() & 0xFF) * 0x10, p2[26].f38, &sv1);
            }
            arg0->f1F6++;
            skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
            p = &arg0->f234[10];
            p->f120->f1C += 2;
            if (arg0->f27A < 0x1000) {
                arg0->f27A += 0x10;
            }
            if (arg0->f207 == 0) {
                p->f120->f1C += tbl.a[arg0->f206] * 2;
                if (++arg0->f206 >= 8) {
                    arg0->f206 = 0;
                    arg0->f207 = (actor_rand_u8() & 0x1F) + 0xA;
                }
            } else {
                arg0->f207--;
            }
            if (p->f120->f1C >= 0x13E9) {
                arg0->f04.b.b2 = 3;
                arg0->f2B6 |= 0x800;
                birkin_g4_set_eye_target(0, 5, 0);
                birkin_g4_set_eye_target(1, 0, 4);
                birkin_g4_set_eye_target(2, 7, -7);
            }
            morph_anim_eval_part_and_bones(arg0, p);
            morph_anim_eval_bones_only(arg0, p);
        }
        break;
    case 3:
        arg0->f1E8.b.b1 = 1;
        break;
    }
}

void birkin_g4_attack_dispatch(void *arg0) {
    (*(s32 (**)())((((s32)&k_birkin_g4_attack_pl_hit_tbl) + ((*(u8 *)((s8 *)(arg0) + (5))) * 4))))();
}

void birkin_g4_attack_noop(void) {

}

void birkin_g4_corpse_noop(void) {

}

void birkin_g4_player_hit_dispatch(void *arg0) {
    (*(s32 (**)())((((s32)&k_birkin_g4_attack_pl_hit_tbl) + ((*(u8 *)((s8 *)(arg0) + (5))) * 4))))();
}

void birkin_g4_player_hit_maul(Work_u5 *arg0, s32 arg1, s32 arg2) {
    extern void actor_apply_local_vel_xz(Work_u5 *, s32);
    extern void actor_turn_toward_yaw(Work_u5 *, s32, s32);
    extern void actor_apply_grapple_offset(Work_u5 *, s32, s32, s32);
    extern void actor_extract_anim_root_delta(Work_u5 *, s32, s32, s32);
    extern u32 actor_rand_u8(void);
    extern void esp_spawn_basic(u32, s32, void *, SVECTOR_u5 *);
    extern void sndmgr_queue_sfx_3d(u32, void *);
    extern void sndmgr_play_footstep_sfx(s32, s32, Work_u5 *);
    extern s32 skelanim_step_euler_keyframe(Work_u5 *, s32, s32, s32);
    extern S_c76b0 g_game_state;

    SVECTOR_u5 vec;

    switch (arg0->st.b.f06) {
    case 0:
        arg0->f1E8.w = 0x01000700;
        arg0->st.b.f06 = 1;
        g_game_state.f19A5C |= 0x40;
        arg0->f25C = 1;
        arg0->f26F |= 0x80;
    case 1:
        arg0->f28 += (arg0->f200 - arg0->f28) >> 1;
        arg0->f30 += (arg0->f204 - arg0->f30) >> 1;
        actor_turn_toward_yaw(arg0, arg0->f1F6, 0x100);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        if (arg0->f1E8.b.b1 == 8) {
            arg0->st.b.f06 = 2;
            arg0->f66 = arg0->f1F6;
            sndmgr_queue_sfx_3d(0x04010001, &arg0->f28);
        }
        break;
    case 2:
        g_game_state.f19AE6 += 0x800;
        actor_apply_grapple_offset(arg0, arg1, arg2, 0);
        g_game_state.f19AE6 -= 0x800;
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200)) {
            arg0->st.b.f06 = 3;
        }
        break;
    case 3:
        arg0->f1E8.w = 0x02000000;
        arg0->st.b.f06 = 4;
        arg0->f66 += 0x12C;
        arg0->f00 &= ~8;
    case 4:
        if (arg0->f1E8.b.b1 < 10) {
            u8 *p;
            vec.vx = 0x100 - ((actor_rand_u8() & 0xFF) << 1);
            vec.vy = 0x100 - ((actor_rand_u8() & 0xFF) << 1);
            vec.vz = 0x100 - ((actor_rand_u8() & 0xFF) << 1);
            p = arg0->f234;
            esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & 0xFF) << 1) + 0x830), arg0->f66, p + 0x38, &vec);
        }
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        arg0->f1E0 += arg0->f1E0 >> 1;
        arg0->st.b.f06 += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400);
        actor_apply_local_vel_xz(arg0, 0x800);
        if (arg0->f1E8.b.b1 == 3) {
            sndmgr_queue_sfx_3d(0x04020001, &arg0->f28);
        }
        if (*arg0->f214 & 0x10000) {
            sndmgr_play_footstep_sfx(2, 0, arg0);
            pad_rumble_add_small(3, 0);
            pad_rumble_add_large(6, 0xFA, 0);
        }
        break;
    case 5:
        arg0->st.b.f06 = 6;
        arg0->f1E8.w = 0x06000700;
    case 6:
        if (skelanim_step_euler_keyframe(arg0, arg0->f1A4, arg0->f218, 0x10200)) {
            arg0->st.w = 0x01000000;
            arg0->f25C = 0;
            arg0->f26F &= 0x7F;
            g_game_state.f19A5C &= ~0x40;
        }
        break;
    }
}

void birkin_g4_player_hit_unused_noop(void) {

}

void birkin_g4_player_dead_dispatch(void *arg0) {
    (*(s32 (**)())((((s32)&k_birkin_g4_pl_dead_tbl) + ((*(u8 *)((s8 *)(arg0) + (5))) * 4))))();
}

void birkin_g4_player_dead_slash(BirkinG4PlayerDeadActor *arg0, s32 arg1, s32 arg2) {
    extern void actor_apply_local_vel_xz(void *, s32);
    extern void actor_extract_anim_root_delta(void *, s32, s32, s32);
    extern u32 actor_rand_u8(void);
    extern void esp_spawn_basic(s32, s32, void *, void *);
    extern s32 skelanim_step_euler_keyframe(void *, s32, s32, s32);
    extern GameState_u8 g_game_state;

    SVECTOR_u8 sv;
    BirkinG4ModelPart *p;

    switch (arg0->state.bytes.phase) {
    case 0:
        arg0->anim.word = 0x700;
        arg0->state.bytes.phase = 1;
        g_game_state.s18000.f1A5C |= 0x40;
        arg0->grapple_flag = 1;
        arg0->invuln_flags |= 0x80;
        if (arg0->state.bytes.sub_state == 0) {
            BirkinG4ModelPart *p3;
            p = &arg0->parts[8];
            sv.vx = p->local_tx.h.lo;
            sv.vy = p->local_ty.h.lo;
            sv.vz = p->local_tz.h.lo;
            p = arg0->parts;
            esp_spawn_basic(0x1F40, arg0->yaw.s, p->world_mtx, &sv);
            esp_spawn_basic(0x21F40, arg0->yaw.s, p->world_mtx, &sv);
            esp_spawn_basic(0x21F40, (s16)(arg0->yaw.s + 0x800), p->world_mtx, &sv);
            p->stain_rate = 0x40;
            p->stain_color = 0x30;
            p->flags |= 0x80;
            p3 = &g_game_state.s18000.f1D40->parts[0x12 - arg0->state.bytes.sub_state * 5];
            p = &arg0->parts[8];
            p->flags |= 0x4000;
            p->parent_mtx = p3->world_mtx;
            p->parent_part = p3;
            p->local_tx.w = 0;
            p->local_ty.w = 0x258;
            p->local_tz.w = 0x12C - arg0->state.bytes.sub_state * 0x258;
        } else {
            BirkinG4ModelPart *base = arg0->parts;
            void *p0 = base[1].world_mtx;
            sv.vx = 0;
            sv.vy = -0x12C;
            sv.vz = 0;
            p = &base[1];
            esp_spawn_basic(0x1F40, arg0->yaw.s, p0, &sv);
            esp_spawn_basic(0x21F40, arg0->yaw.s, p0, NULL);
            esp_spawn_basic(0x21F40, (s16)(arg0->yaw.s + 0x800), p0, NULL);
            base[1].flags |= 0x80;
            p->stain_rate = 0x40;
            p->stain_color = 0x30;
            esp_spawn_basic(0x1F40, arg0->yaw.s, arg0->parts[8].world_mtx, NULL);
            esp_spawn_basic(0x1F40, arg0->yaw.s, arg0->parts[9].world_mtx, NULL);
            esp_spawn_basic(0x1F40, arg0->yaw.s, arg0->parts[12].world_mtx, NULL);
        }
        pad_rumble_add_small(2, 0);
        pad_rumble_add_small(6, 0xA);
        pad_rumble_add_small(0xA, 0x17);
        pad_rumble_add_small(6, 0x28);
        pad_rumble_add_large(0x1E, 0xFA, 0);
        pad_rumble_add_ramp(0x78, 0xFA, 0, 0x1E);
        pad_rumble_add_small(3, 0x48);
        pad_rumble_add_large(8, 0xFA, 0x48);
        /* fallthrough */
    case 1:
        if (arg0->state.bytes.sub_state == 0) {
            if (arg0->anim.bytes.frame < 0x3C && (arg0->anim.bytes.frame & 1)) {
                BirkinG4ModelPart *base = arg0->parts;
                esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & 0xFF) * 4) + 0x7D0), 0, base[8].world_mtx, NULL);
                sv.vx = 0;
                sv.vy = -0x258;
                sv.vz = 0;
                p = arg0->parts;
                esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & 0xFF) * 8) + 0x7D0), arg0->yaw.s, p->world_mtx, &sv);
            }
        } else {
            if (arg0->anim.bytes.frame < 0x3C && (arg0->anim.bytes.frame & 1)) {
                BirkinG4ModelPart *base = arg0->parts;
                esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & 0xFF) * 8) + 0xFA0), arg0->yaw.s, base[1].world_mtx, NULL);
            }
        }
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200) != 0) {
            arg0->state.bytes.phase = 2;
        }
        actor_apply_local_vel_xz(arg0, 0);
        break;
    case 2:
        break;
    }
}

void birkin_g4_player_dead_maul(BirkinG4PlayerDeadActor *arg0, s32 arg1, s32 arg2) {
    extern void actor_apply_local_vel_xz(void *, s32);
    extern void actor_turn_toward_yaw(void *, s32, s32);
    extern void actor_apply_grapple_offset(void *, s32, s32, s32);
    extern void actor_extract_anim_root_delta(void *, s32, s32, s32);
    extern u32 actor_rand_u8(void);
    extern void esp_spawn_basic(s32, s32, void *, void *);
    extern void sndmgr_queue_sfx_3d(s32, void *);
    extern void sndmgr_play_footstep_sfx(s32, s32, void *);
    extern s32 skelanim_step_euler_keyframe(void *, s32, s32, s32);
    extern GameState_u9 g_game_state;

    SVECTOR_u9 sv;
    BirkinG4ModelPart *p;

    switch (arg0->state.bytes.phase) {
    case 0:
        arg0->anim.word = 0x01000700;
        arg0->state.bytes.phase = 1;
        g_game_state.s18000.f1A5C |= 0x40;
        arg0->grapple_flag = 1;
        arg0->invuln_flags |= 0x80;
        sndmgr_queue_sfx_3d(0x04010001, &arg0->pos_x);
        arg0->flags |= 2;
        pad_rumble_add_large(0x1E, 0x78, 5);
        /* fallthrough */
    case 1:
        arg0->pos_x += (arg0->target_x - arg0->pos_x) >> 1;
        arg0->pos_z += (arg0->target_z - arg0->pos_z) >> 1;
        actor_turn_toward_yaw(arg0, arg0->target_yaw.s, 0x100);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        if (arg0->anim.bytes.frame == 8) {
            arg0->state.bytes.phase = 2;
            arg0->yaw.u = arg0->target_yaw.u;
            sndmgr_queue_sfx_3d(0x04010001, &arg0->pos_x);
        }
        break;
    case 2:
        g_game_state.s18000.f1AE6 += 0x800;
        actor_apply_grapple_offset(arg0, arg1, arg2, 0);
        g_game_state.s18000.f1AE6 -= 0x800;
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200) != 0) {
            arg0->state.bytes.phase = 3;
        }
        if (arg0->anim.bytes.frame == 0x1E) {
            sndmgr_queue_sfx_3d(0x04000001, &arg0->pos_x);
            p = &arg0->parts[0];
            p->stain_rate = 0x30;
            p->stain_color = 0x202020;
            p->flags |= 0x80;
            p = &arg0->parts[1];
            p->flags |= 0x80;
            p->stain_rate = 0x30;
            p->stain_color = 0x202020;
            p = &arg0->parts[2];
            p->flags |= 0x80;
            p->stain_rate = 0x30;
            p->stain_color = 0x202020;
            p = &arg0->parts[5];
            p->flags |= 0x80;
            p->stain_rate = 0x30;
            p->stain_color = 0x202020;
            p = &arg0->parts[8];
            p->flags |= 0x80;
            p->stain_rate = 0x30;
            p->stain_color = 0x202020;
            p = &arg0->parts[9];
            p->flags |= 0x80;
            p->stain_rate = 0x30;
            p->stain_color = 0x202020;
            p = &arg0->parts[12];
            p->flags |= 0x80;
            p->stain_rate = 0x30;
            p->stain_color = 0x202020;
        }
        break;
    case 3:
        arg0->anim.word = 0x02000000;
        arg0->state.bytes.phase = 4;
        arg0->yaw.u += 0x64;
        arg0->flags &= ~8;
        /* fallthrough */
    case 4:
        if (arg0->anim.bytes.frame < 0xA) {
            sv.vx = 0x100 - ((actor_rand_u8() & 0xFF) * 2);
            sv.vy = 0x100 - ((actor_rand_u8() & 0xFF) * 2);
            sv.vz = 0x100 - ((actor_rand_u8() & 0xFF) * 2);
            p = arg0->parts;
            esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & 0xFF) * 2) + 0x830), arg0->yaw.s, p->world_mtx, &sv);
        }
        if (arg0->anim.bytes.frame == 3) {
            sndmgr_queue_sfx_3d(0x04020001, &arg0->pos_x);
        }
        if (*arg0->anim_event_flags & 0x10000) {
            sndmgr_play_footstep_sfx(2, 0, arg0);
            pad_rumble_add_small(3, 0);
            pad_rumble_add_large(6, 0xFA, 0);
        }
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400);
        actor_apply_local_vel_xz(arg0, 0x800);
        if (arg0->anim.bytes.frame == 0x23) {
            arg0->state.bytes.phase = 5;
            arg0->anim.word = 0x02550F00;
            pad_rumble_add_small(5, 0);
            pad_rumble_add_large(5, 0x78, 0);
            pad_rumble_add_ramp(0x3C, 0xFA, 0, 5);
        }
        break;
    case 5:
        arg0->state.bytes.phase += skelanim_step_euler_keyframe(arg0, arg0->alt_anim_table, arg0->alt_anim_data, 0x100);
        break;
    case 6:
        break;
    }
}

s32 birkin_g4_calc_wall_kick_yaw(void *arg0, s16 arg1) {
    s32 a = (~arg1 & 1) << 10;
    u32 h = *(u16 *)((u8 *)arg0 + 0x66);
    s32 b = a;

    if (((u32)arg0 << 1) & 1U) {
        a = 1;
        b = 2;
        *(u16 *)((u8 *)arg0 + 0x68) = h;
        *(u16 *)((u8 *)arg0 + 0x6a) = h;
        h = 3;
    }
    if (((u32)arg0 << 2) & 1U) {
        return h;
    }
    a = a - h;
    a = a + 0x400;
    a = a & 0xFFF;
    a = (u32)a < 0x800U;
    if (a) {
        return b;
    }
    return b | 0x800;
}

void birkin_g4_get_right_claw_mtx(void *arg0, s32 arg1) {
    extern s32 gte_rot_matrix_yxz();
    extern s32 gte_comp_matrix_asm();

    s32 temp_s1;
    s32 temp_s2;

    temp_s2 = (unsigned char *)(arg0) + 0x14;
    gte_rot_matrix_yxz((unsigned char *)(arg0) + 0x64, temp_s2);
    temp_s1 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    gte_comp_matrix_asm(temp_s2, temp_s1 + 8, arg1);
    gte_comp_matrix_asm(arg1, temp_s1 + 0xD40, arg1);
    gte_comp_matrix_asm(arg1, temp_s1 + 0xEB8, arg1);
    gte_comp_matrix_asm(arg1, temp_s1 + 0x1610, arg1);
    gte_comp_matrix_asm(arg1, temp_s1 + 0x1788, arg1);
    gte_comp_matrix_asm(arg1, temp_s1 + 0x1900, arg1);
    gte_comp_matrix_asm(arg1, temp_s1 + 0x1A78, arg1);
}

void birkin_g4_get_left_claw_mtx(void *arg0, s32 arg1) {
    extern s32 gte_rot_matrix_yxz();
    extern s32 gte_comp_matrix_asm();

    s32 temp_s1;
    s32 temp_s2;

    temp_s2 = (unsigned char *)(arg0) + 0x14;
    gte_rot_matrix_yxz((unsigned char *)(arg0) + 0x64, temp_s2);
    temp_s1 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    gte_comp_matrix_asm(temp_s2, temp_s1 + 8, arg1);
    gte_comp_matrix_asm(arg1, temp_s1 + 0xD40, arg1);
    gte_comp_matrix_asm(arg1, temp_s1 + 0xEB8, arg1);
    gte_comp_matrix_asm(arg1, temp_s1 + 0x1030, arg1);
    gte_comp_matrix_asm(arg1, temp_s1 + 0x11A8, arg1);
    gte_comp_matrix_asm(arg1, temp_s1 + 0x1320, arg1);
}

void birkin_g4_align_claw_root(Work_u13 *arg0, s32 arg1, s32 arg2) {
    extern s16 gte_sqrt_u32(s32);
    extern void gte_rot_matrix_yxz(void *, MATRIX *);
    extern void gte_comp_matrix_asm(MATRIX *, MATRIX *, MATRIX *);

    MATRIX mat;
    Part_u13 *p;

    p = arg0->f234;
    gte_rot_matrix_yxz(arg0->f64, &arg0->f14);
    gte_comp_matrix_asm(&arg0->f14, &p[0].mat, &mat);
    gte_comp_matrix_asm(&mat, &p[9].mat, &mat);
    gte_comp_matrix_asm(&mat, &p[10].mat, &mat);
    if (arg2 == 0) {
        p = &p[19];
        gte_comp_matrix_asm(&mat, &p[-4].mat, &mat);
    } else {
        p = &p[14];
    }
    gte_comp_matrix_asm(&mat, &p[-3].mat, &mat);
    gte_comp_matrix_asm(&mat, &p[-2].mat, &mat);
    gte_comp_matrix_asm(&mat, &p[-1].mat, &mat);
    gte_comp_matrix_asm(&mat, &p[0].mat, &mat);
    if (arg1 == 0) {
        arg0->f14.t[0] -= (mat.t[0] - p->f4C);
        arg0->f14.t[2] -= (mat.t[2] - p->f54);
    } else {
        s32 dx = mat.t[0] - p->f4C;
        s32 dz = mat.t[2] - p->f54;
        arg0->f1E0 = gte_sqrt_u32(dx * dx + dz * dz);
    }
}

void birkin_g4_jaw_dispatch(void *arg0, s32 arg1) {
    extern s32 morph_anim_eval_part_and_bones();

    if ((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 1) {
        (*(s32 (**)())((((s32)&k_birkin_g4_jaw_state_tbl) + ((*(u8 *)((s8 *)(arg0) + (0x2C4))) * 4))))();
        morph_anim_eval_part_and_bones(arg0, arg1);
    }
}

void birkin_g4_jaw_idle_breathe(void *arg0, void *arg1) {
    u8 temp_v1;
    void *temp_v1_2;
    void *temp_v1_3;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (0x2C5)));
    switch (temp_v1) {                              
    case 0:
        (*(u8 *)((s8 *)(arg0) + (0x2C3))) = 0U;
        (*(u8 *)((s8 *)(arg0) + (0x2C5))) = 1U;
        (*(s16 *)((s8 *)(arg0) + (0x2C6))) = 0x78;
        
    case 1:
        if ((*(u8 *)((s8 *)(arg0) + (0x2C3))) == 0x3F) {
            (*(u8 *)((s8 *)(arg0) + (0x2C5))) = 2U;
        }
        temp_v1_2 = (*(s32 **)((s8 *)(arg1) + (0x120)));
        (*(u16 *)((s8 *)(temp_v1_2) + (0x10))) = (u16) ((s32) ((*(u16 *)((s8 *)(temp_v1_2) + (0x10))) << 0x10) >> 0x11);
        temp_v1_3 = (*(s32 **)((s8 *)(arg1) + (0x120)));
        (*(u16 *)((s8 *)(temp_v1_3) + (0x14))) = (u16) ((s32) ((*(u16 *)((s8 *)(temp_v1_3) + (0x14))) << 0x10) >> 0x11);
        (*(s16 *)((s8 *)((*(s32 **)((s8 *)(arg1) + (0x120)))) + (0x18))) = (s16) ((*(s8 *)((((s32)&k_birkin_g4_jaw_pulse_curve) + (*(u8 *)((s8 *)(arg0) + (0x2C3)))))) * 0x10);
        break;
    case 2:
        if ((*(u8 *)((s8 *)(arg0) + (0x2C3))) == 0x3F) {
            (*(u8 *)((s8 *)(arg0) + (0x2C5))) = 3U;
        }
        (*(u16 *)((s8 *)((*(s32 **)((s8 *)(arg1) + (0x120)))) + (0x10))) = (u16) ((*(s8 *)((((s32)&k_birkin_g4_jaw_pulse_curve) + (s32) (void *) (*(u8 *)((s8 *)(arg0) + (0x2C3)))))) * 0x10);
        break;
    case 3:
        if ((*(u8 *)((s8 *)(arg0) + (0x2C3))) == 0x3F) {
            (*(u8 *)((s8 *)(arg0) + (0x2C5))) = 1U;
        }
        (*(u16 *)((s8 *)((*(s32 **)((s8 *)(arg1) + (0x120)))) + (0x14))) = (u16) ((*(s8 *)((((s32)&k_birkin_g4_jaw_pulse_curve) + (*(u8 *)((s8 *)(arg0) + (0x2C3)))))) * 0x10);
        break;
    }
    (*(u8 *)((s8 *)(arg0) + (0x2C3))) = (u8) (((*(u8 *)((s8 *)(arg0) + (0x2C3))) + 1) & 0x3F);
}

void birkin_g4_jaw_roar_chomp(EnemyWork *arg0, Part_u16 *arg1) {
    extern u32 actor_rand_u8(void);

    s32 pad[2];

    switch (arg0->f2C5) {
    case 0:
        arg0->f2C5 = 1;
        arg0->f2C6 = 0;
    case 1:
        arg1->f120->f10 += arg0->f2C6;
        arg1->f120->f14 += arg0->f2C6 / 4;
        arg0->f2C6 += 4;
        arg1->f120->f18 >>= 1;
        if (arg1->f120->f14 > 0x400) {
            arg1->f120->f14 = 0x400;
        }
        if (arg1->f120->f10 > 0xC00) {
            arg1->f120->f10 = 0xC00;
            arg0->f2C5 = 2;
        }
        break;
    case 2:
        arg1->f120->f10 -= arg0->f2C6;
        arg1->f120->f14 += arg0->f2C6;
        arg0->f2C6 += 8;
        if (arg1->f120->f14 > 0x1000) {
            arg1->f120->f14 = 0x1000;
            arg0->f2C5 = 3;
            arg0->f2C6 = 0;
            arg0->f2CA = 0xA;
            {
                u32 a = actor_rand_u8();
                u32 b = actor_rand_u8();
                u32 c = actor_rand_u8();
                a &= 0xFF; a <<= 1; a += 0x400;
                b &= 0xFF; b += a;
                c &= 0xFF; c += b;
                arg0->f2C8 = c;
            }
        }
        break;
    case 3:
        arg1->f120->f10 >>= 1;
        arg1->f120->f14 -= arg0->f2C6;
        arg1->f120->f18 += arg0->f2C6;
        arg0->f2C6 += 0x20;
        if (arg0->f2C6 > 0x100) {
            arg0->f2C6 = 0x100;
        }
        if (arg1->f120->f18 > arg0->f2C8) {
            arg1->f120->f18 = arg0->f2C8;
            arg1->f120->f14 = 0x1000 - arg0->f2C8;
            arg0->f2C5 = 4;
            arg0->f2C6 = 0;
            arg0->f2C8 -= (actor_rand_u8() & 0xFF) + 0x264;
            if (--arg0->f2CA == -1) {
                arg0->f2C5 = 5;
            }
        }
        break;
    case 4:
        arg1->f120->f14 += arg0->f2C6;
        arg1->f120->f18 -= arg0->f2C6;
        arg0->f2C6 += 8;
        if (arg0->f2C6 > 0x40) {
            arg0->f2C6 = 0x40;
        }
        if (arg1->f120->f18 < arg0->f2C8) {
            arg1->f120->f14 = 0x1000 - arg0->f2C8;
            arg1->f120->f18 = arg0->f2C8;
            arg0->f2C5 = 3;
            arg0->f2C6 = 0;
            arg0->f2C8 += (actor_rand_u8() & 0xFF) + 0x2C8;
        }
        break;
    case 5:
        arg1->f120->f14 -= 0x20;
        arg1->f120->f18 -= 0x20;
        if (arg1->f120->f18 < 0) {
            arg1->f120->f18 = 0;
        }
        if (arg1->f120->f14 < 0) {
            arg1->f120->f14 = 0;
        }
        if (arg1->f120->f14 == 0 && arg1->f120->f18 == 0) {
            arg0->f2C4 = 0;
            arg0->f2C5 = 0;
        }
        break;
    }
}

void birkin_g4_jaw_open_slow(Work_u17 *arg0, Work2 *arg1) {
    extern u32 actor_rand_u8(void);

    s32 pad[2];
    s32 r;
    u8 idx;

    switch (arg0->f2C5) {
    case 0:
        arg0->f2C5 = 1;
        arg0->f2C6 = 0;
        r = actor_rand_u8();
        idx = (((r & 0xFF) >> (actor_rand_u8() & 3)) & 1) + 5;
        arg0->f2D0 = idx;
        arg0->f2D1 = 11 - idx;
        arg0->f2C8 = k_birkin_g4_jaw_open_amp_tbl[actor_rand_u8() & 0x1F] + 0x800;
    case 1:
        arg1->f120[arg0->f2D0].f0 += arg0->f2C6;
        arg0->f2C6++;
        arg1->f120[arg0->f2D1].f0 += arg0->f2C6 / 3;
        if (arg1->f120[arg0->f2D1].f0 > 0x1000 - arg0->f2C8) {
            arg1->f120[arg0->f2D1].f0 = 0x1000 - arg0->f2C8;
        }
        arg1->f120[4].f0 >>= 1;
        if (arg1->f120[arg0->f2D0].f0 > arg0->f2C8) {
            arg1->f120[arg0->f2D0].f0 = arg0->f2C8;
            arg0->f2C4 = 6;
            arg0->f2C5 = 0;
        }
        break;
    }
}

void birkin_g4_jaw_snap_shut(void *arg0, void *arg1) {
    s32 pad[2];

    switch (*(u8 *)((u8 *)arg0 + 0x2C5)) {
    case 0:
        *(u8 *)((u8 *)arg0 + 0x2C5) = 1;
        *(s16 *)((u8 *)arg0 + 0x2C6) = 8;
    case 1:
        (*(Elem4 **)((u8 *)arg1 + 0x120))[*(u8 *)((u8 *)arg0 + 0x2D0)].f0 -= *(s16 *)((u8 *)arg0 + 0x2C6);
        (*(Elem4 **)((u8 *)arg1 + 0x120))[*(u8 *)((u8 *)arg0 + 0x2D1)].f0 -= *(s16 *)((u8 *)arg0 + 0x2C6);
        if ((*(Elem4 **)((u8 *)arg1 + 0x120))[*(u8 *)((u8 *)arg0 + 0x2D1)].f0 < 0) {
            (*(Elem4 **)((u8 *)arg1 + 0x120))[*(u8 *)((u8 *)arg0 + 0x2D1)].f0 = 0;
        }
        *(s16 *)((u8 *)arg0 + 0x2C6) *= 2;
        *(s16 *)(*(u8 **)((u8 *)arg1 + 0x120) + 0x10) >>= 1;
        if ((*(Elem4 **)((u8 *)arg1 + 0x120))[*(u8 *)((u8 *)arg0 + 0x2D0)].f0 < -0x338) {
            (*(Elem4 **)((u8 *)arg1 + 0x120))[*(u8 *)((u8 *)arg0 + 0x2D0)].f0 = -0x338;
        }
        if ((*(Elem4 **)((u8 *)arg1 + 0x120))[*(u8 *)((u8 *)arg0 + 0x2D0)].f0 == -0x338 &&
            (*(Elem4 **)((u8 *)arg1 + 0x120))[*(u8 *)((u8 *)arg0 + 0x2D1)].f0 == 0) {
            *(u8 *)((u8 *)arg0 + 0x2C5) = 2;
            *(s16 *)((u8 *)arg0 + 0x2C6) = 0;
        }
        break;
    case 2:
        (*(Elem4 **)((u8 *)arg1 + 0x120))[*(u8 *)((u8 *)arg0 + 0x2D0)].f0 += *(s16 *)((u8 *)arg0 + 0x2C6);
        *(s16 *)((u8 *)arg0 + 0x2C6) += 1;
        if ((*(Elem4 **)((u8 *)arg1 + 0x120))[*(u8 *)((u8 *)arg0 + 0x2D0)].f0 > 0) {
            (*(Elem4 **)((u8 *)arg1 + 0x120))[*(u8 *)((u8 *)arg0 + 0x2D0)].f0 = 0;
            *(u8 *)((u8 *)arg0 + 0x2C5) = 3;
        }
        break;
    case 3:
        *(s8 *)((u8 *)arg0 + 0x2C4) = 0;
        *(u8 *)((u8 *)arg0 + 0x2C5) = 0;
        break;
    }
}

void birkin_g4_jaw_open_fast(Work_u19 *arg0, Sub *arg1) {
    extern s32 actor_rand_u8(void);

    s32 pad[2];
    u8 r;
    u8 idx;

    switch (arg0->f2C5) {
    case 0:
        arg0->f2C5 = 1;
        arg0->f2C6 = 0;
        r = actor_rand_u8();
        idx = ((r >> (actor_rand_u8() & 3)) & 1) + 5;
        arg0->f2D0 = idx;
        arg0->f2D1 = 11 - idx;
        arg0->f2C8 = k_birkin_g4_jaw_open_amp_tbl[actor_rand_u8() & 0x1F] + 0x800;
    case 1:
        arg1->f120[arg0->f2D0].x += arg0->f2C6;
        arg0->f2C6 += 8;
        arg1->f120[arg0->f2D1].x += arg0->f2C6 / 3;
        if (arg1->f120[arg0->f2D1].x > 0x1000 - arg0->f2C8) {
            arg1->f120[arg0->f2D1].x = 0x1000 - arg0->f2C8;
        }
        arg1->f120[4].x >>= 1;
        if (arg1->f120[arg0->f2D0].x > arg0->f2C8) {
            arg1->f120[arg0->f2D0].x = arg0->f2C8;
            arg0->f2C4 = 6;
            arg0->f2C5 = 0;
        }
        break;
    }
}

void birkin_g4_jaw_close(Work_u20 *arg0, Sub *arg1) {
    s32 pad[2];

    switch (arg0->f2C5) {
    case 0:
        arg0->f2C5 = 1;
        arg0->f2C6 = 0;
    case 1:
        arg1->f120[arg0->f2D0].x -= arg0->f2C6;
        arg1->f120[arg0->f2D1].x -= arg0->f2C6;
        if (arg1->f120[arg0->f2D1].x < 0) {
            arg1->f120[arg0->f2D1].x = 0;
        }
        if (arg1->f120[arg0->f2D0].x < 0) {
            arg1->f120[arg0->f2D0].x = 0;
        }
        arg0->f2C6 += 2;
        arg1->f120[4].x >>= 1;
        if (arg1->f120[arg0->f2D0].x == 0 && arg1->f120[arg0->f2D1].x == 0) {
            arg0->f2C4 = 0;
            arg0->f2C5 = 0;
        }
        break;
    }
}

void birkin_g4_jaw_gnash_loop(Work_u21 *arg0, Work2_u21 *arg1) {
    extern u32 actor_rand_u8(void);

    switch (arg0->f2C5) {
    case 0:
        arg0->f2C3 = 0;
        arg0->f2C5 = 1;
        arg0->f2C6 = 0;
        arg0->f2CA = 0x78;
        arg0->f2C8 = ((actor_rand_u8() & 0xFF) >> 1) + 0x80;
        arg0->f2CB = 0;
    case 1:
        arg1->f120[4].f00 >>= 1;
        arg1->f120[arg0->f2D0].f00 -= arg0->f2C6;
        arg1->f120[arg0->f2D1].f00 += arg0->f2C6;
        if (arg0->f2CB != 0) {
            arg0->f2C6 -= 8;
            if (arg0->f2C6 < 0) {
                arg0->f2C5 = 2;
                arg0->f2C6 = 0;
                {
                    s32 r = ((actor_rand_u8() & 0xFF) >> 1) + 0x138;
                    s16 val = arg1->f120[arg0->f2D1].f00;
                    arg0->f2CB = 0;
                    arg0->f2C8 = val - r;
                }
                break;
            }
        } else {
            arg0->f2C6 += 4;
            if (arg0->f2C6 > 0x100) {
                arg0->f2C6 = 0x100;
            }
        }
        if (arg1->f120[arg0->f2D1].f00 > arg0->f2C8 && arg0->f2CB == 0) {
            arg0->f2CB = 1;
        }
        break;
    case 2:
        arg1->f120[arg0->f2D0].f00 += arg0->f2C6;
        arg1->f120[arg0->f2D1].f00 -= arg0->f2C6;
        if (arg0->f2CB != 0) {
            arg0->f2C6 -= 4;
            if (arg0->f2C6 < 0) {
                arg0->f2C5 = 1;
                arg0->f2C6 = 0;
                {
                    s32 r = ((actor_rand_u8() & 0xFF) >> 1) + 0x178;
                    s16 val = arg1->f120[arg0->f2D1].f00;
                    arg0->f2CB = 0;
                    arg0->f2C8 = val + r;
                }
                break;
            }
        } else {
            arg0->f2C6 += 2;
            if (arg0->f2C6 > 0x100) {
                arg0->f2C6 = 0x100;
            }
        }
        if (arg1->f120[arg0->f2D1].f00 < arg0->f2C8 && arg0->f2CB == 0) {
            arg0->f2CB = 1;
        }
        break;
    }
    arg0->f2C3 = (arg0->f2C3 + 1) & 0x3F;
}

void birkin_g4_update_head_aim(Obj_ovl31_8016b8d4 *arg0) {
    extern void gte_rot_matrix_yxz(SVECTOR_u22 *, void *);

    SVECTOR_u22 vec;
    u16 ang;
    s32 v;
    s32 i;
    s32 sum;
    BirkinG4ModelPart *base;

    arg0->f250 = &g_player_actor;
    ik_calc_head_yaw_offset(arg0, arg0->f66, &ang);
    v = ang & 0xFFF;
    ang = v;
    if (v >= 0x801) {
        ang = v - 0xFFF;
    }
    i = 0;
    sum = 0;
    if (arg0->f1AA & 1) {
        s32 *p1 = k_birkin_g4_head_aim_weights;
        BirkinG4WeightElem *p0 = arg0->f234[10].aim_weights;
        do {
            sum += ((*p1 << 4) * p0[3].val) >> 16;
            p1++;
            i++;
            p0++;
        } while (i < 4);
        if (sum < -0x2C8) {
            sum = -0x2C8;
        }
        if (sum > 0) {
            sum = 0;
        }
    }
    base = arg0->f234;
    i = (s32)&base[26];
    vec.x = ((BirkinG4ModelPart *)i)->rot_x;
    vec.y = ((BirkinG4ModelPart *)i)->rot_y + ang;
    vec.z = ((BirkinG4ModelPart *)i)->rot_z + sum;
    gte_rot_matrix_yxz(&vec, base[26].local_mtx);
}

void birkin_g4_set_launch_vel(s32 arg0, s16 arg1, s32 arg2) {
    extern s32 gte_rot_matrix_yxz();
    extern s32 gte_apply_matrix_sv_asm();

    SVECTOR_u23 sv;
    MATRIX_u23 mat;

    sv.vy = arg1;
    sv.vx = 0;
    sv.vz = 0;
    gte_rot_matrix_yxz(&sv, &mat);
    gte_apply_matrix_sv_asm(&mat, arg2, arg0 + 0x1E0);
}

s32 birkin_g4_init_morph(s32 arg0, s32 arg1) {
    return skin_alloc_joint_blend_bufs(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))) + 0x2630, ((s32)&g_birkin_g4_skin_joint_0), arg1);
}

void birkin_g4_step_morph(s32 arg0) {
    s32 temp_s0;

    temp_s0 = (*(s32 *)((s8 *)(arg0) + (0x234))) + 0x2630;
    skin_blend_joint_vertices(arg0, temp_s0, ((s32)&g_birkin_g4_skin_joint_0));
    skin_submit_scaled_part_dl(arg0, temp_s0);
}

void birkin_g4_set_eye_target(u8 arg0, s32 arg1, s32 arg2) {
    extern u8 g_birkin_g4_eye_uv_states;

    void *temp_v1;

    temp_v1 = (arg0 * 0x1C) + ((s32)&g_birkin_g4_eye_uv_states);
    (*(s8 *)((s8 *)(temp_v1) + (2))) = arg1;
    (*(s8 *)((s8 *)(temp_v1) + (3))) = arg2;
}

void birkin_g4_update_eye_uv(Work_u27 *arg0, u8 arg1) {
    extern Entry g_birkin_g4_eye_uv_states[];

    Entry *e = &g_birkin_g4_eye_uv_states[arg1];
    s16 old0 = e->f08;
    s16 old1 = e->f0A;
    Part_u27 *part = &arg0->f234[e->f14];

    if (e->f00 > e->f02) {
        e->f08 = -1;
    }
    if (e->f00 < e->f02) {
        e->f08 = 1;
    }
    if (e->f01 > e->f03) {
        e->f0A = -1;
    }
    if (e->f01 < e->f03) {
        e->f0A = 1;
    }

    if (-e->f08 == old0) {
        e->f04.w = (e->f04.w * 2) / 3;
    }
    if (-e->f0A == old1) {
        e->f06.w = (e->f06.w * 2) / 3;
    }

    if (e->f00 == e->f02) {
        s32 v = e->f04.w;
        if (v < 0) {
            v = -v;
        }
        if (v < 3) {
            e->f00 = e->f02;
            e->f08 = 0;
            e->f04.w = 0;
        }
    }
    if (e->f01 == e->f03) {
        s32 v = e->f06.w;
        if (v < 0) {
            v = -v;
        }
        if (v < 3) {
            e->f01 = e->f03;
            e->f0A = 0;
            e->f06.w = 0;
        }
    }

    if (e->f00 == e->f02 && (e->f00 >= e->f15 || e->f00 <= e->f16)) {
        e->f04.w = 0;
        e->f08 = 0;
    }
    if (e->f01 == e->f03 && (e->f01 >= e->f17 || e->f01 <= e->f18)) {
        e->f06.w = 0;
        e->f0A = 0;
    }

    {
        s8 tmp0 = e->f00;
        old0 = tmp0;
        old1 = e->f01;
        e->f04.w += e->f08;
        e->f00 = tmp0 + e->f04.b.lo;
        e->f06.w += e->f0A;
        e->f01 += e->f06.b.lo;
    }

    if (e->f00 > e->f15) {
        e->f00 = e->f15;
    }
    if (e->f00 < e->f16) {
        e->f00 = e->f16;
    }
    if (e->f01 > e->f17) {
        e->f01 = e->f17;
    }
    if (e->f01 < e->f18) {
        e->f01 = e->f18;
    }

    { s16 d0 = e->f00 - old0; s16 d1 = e->f01 - old1; actor_scroll_part_tex_uv(part, d1, d0, g_em_eyeball_tex_slot); }
}

s32 birkin_g4_calc_leap_target(Work_u28 *arg0, SVECTOR_u28 *arg1, s16 arg2, u16 arg3) {
    extern s16 actor_atan2_xz(s16, s16, s16, s16);
    extern s32 gte_sqrt_u32(s32);
    extern void gte_rot_matrix_yxz(SVECTOR_u28 *, MATRIX *);
    extern GState g_game_state;

    SVECTOR_u28 sv;
    MATRIX m;
    VECTOR v;
    s16 i;
    s32 dx, dz;

    sv.vy = actor_atan2_xz(g_game_state.f19AA8, g_game_state.f19AB0, arg0->f28, arg0->f30);
    sv.vx = 0;
    sv.vz = 0;
    gte_rot_matrix_yxz(&sv, &m);
    sv.vx = arg2;
    sv.vy = 0;
    gte_apply_matrix_asm(&m, &sv, &v);
    v.vx += g_game_state.f19AA8;
    v.vz += g_game_state.f19AB0;
    if (arg3 != 0) {
        if (sca_check_actor_collision(&v, 0x578, 1, 0x500) != 0) {
            for (i = 0; i < 9; i++) {
                v.vx = g_game_state.f19AA8 + k_birkin_g4_leap_probe_ofs_tbl[i].x;
                v.vz = g_game_state.f19AB0 + k_birkin_g4_leap_probe_ofs_tbl[i].z;
                if (sca_check_actor_collision(&v, 0x578, 1, 0x500) == 0) {
                    break;
                }
            }
        }
    }
    dx = v.vx - arg0->f28;
    dz = v.vz - arg0->f30;
    arg1->vx = v.vx;
    arg1->vz = v.vz;
    return gte_sqrt_u32(dx * dx + dz * dz);
}

void birkin_g4_update_jump_nodes(void *arg0) {
    extern s32 actor_rand_u8(void);
    extern s32 gte_sqrt_u32();

    u32 best;
    s32 r;
    s32 x;
    s32 side;
    u8 i;
    u8 base;
    u8 cnt;
    u16 flg;

    best = 0x7FFFFFFF;
    r = actor_rand_u8();
    side = ((r & 0xFF) >> (actor_rand_u8() & 3)) & 1;
    x = *(s32 *)((s8 *)arg0 + 0x28);
    if (x < -0x3A98) {
        side = 0;
    }
    if (x >= -0x2E17) {
        side = 1;
    }
    i = 0;
    base = (side & 0xFF) * 4;
    cnt = 0;
    flg = *(u16 *)((s8 *)arg0 + 0x2B6);
    g_birkin_g4_valid_jump_node_cnt = 0;
    if (flg & 0x20) {
        base = ((side & 0xFF) ^ 1) * 4;
    }
    do {
        if (actor_calc_turn_step_xz(arg0, k_birkin_g4_crate_jump_nodes[base + i].x, k_birkin_g4_crate_jump_nodes[base + i].z, 0x270) == 0) {
            g_birkin_g4_valid_jump_node_cnt += 1;
            g_birkin_g4_valid_jump_node_ids[cnt] = base + i;
            cnt++;
        }
    } while (++i < 4);
    i = 0;
    base = side * 8;
    g_birkin_g4_nearest_evade_node = 0;
    do {
        s32 dx = g_game_state_hi.unk_1AA8 - k_birkin_g4_evade_hop_nodes[base + i].x;
        s32 dz = g_game_state_hi.unk_1AB0 - k_birkin_g4_evade_hop_nodes[base + i].z;
        u32 d = gte_sqrt_u32(dx * dx + dz * dz);
        if (d < best) {
            g_birkin_g4_nearest_evade_node = base + i;
            best = d;
        }
    } while (++i < 8);
}

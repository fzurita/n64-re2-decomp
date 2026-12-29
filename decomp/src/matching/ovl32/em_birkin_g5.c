/* Merged Pure-C TU: ovl32/ovl32_mod_01 (3 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

typedef struct {
    u8 pad00[0x8];
    u8 f08[0x50];
    u8 f58[0x2];
    s16 f5A;
    u8 pad5C[0x11C];
} Part;
typedef struct {
    u32 f00;
    u8 f04;
    u8 pad05[0x8];
    u8 f0D;
    u8 pad0E[0x1A];
    s32 f28;
    u8 pad2C[0x3A];
    s16 f66;
    u8 pad68[0x13C];
    s32 f1A4;
    u8 pad1A8[0x41];
    u8 f1E9;
    u8 pad1EA[0x2E];
    s32 f218;
    u8 pad21C[0x18];
    Part *f234;
    u8 pad238[0x18];
    void *f250;
    u8 pad254[0x1B];
    u8 f26F;
    u8 pad270[0x4D];
    u8 f2BD;
    u8 f2BE;
    u8 pad2BF[0x3];
    u16 f2C2;
    u8 pad2C4;
    u8 f2C5;
} Work;
typedef struct {
    u8 pad[0x19A60];
    u32 f19A60;
} S_c76b0;
typedef struct {
    u8 pad[0x2B8];
    void *f2B8;
} S_e1130;
typedef struct {
    u8 pad00[0xC];
    s16 f0C;
    u8 pad0E[2];
    s16 f10;
} Sub120;
typedef struct Part_u2 Part_u2;
struct Part_u2 {
    u32 f00;
    u8 pad04[0x18];
    s32 f1C;
    s32 f20;
    s32 f24;
    u8 pad28[0x10];
    u8 f38[0x2C];
    void *f64;
    u8 pad68[0x64];
    u32 fCC;
    u8 padD0[0x50];
    Sub120 *f120;
    u8 pad124[8];
    Part_u2 *f12C;
    s16 f130;
    s16 f132;
    s16 f134;
    s16 f136;
    s16 f138;
    s16 f13A;
    u8 pad13C[0x3C];
};
typedef struct {
    u32 f00;
    u32 f04;
    u8 f08;
    u8 pad09[0x5D];
    s16 f66;
    u8 pad68[0xC4];
    s16 f12C;
    s16 f12E;
    s16 f130;
    s16 f132;
    s16 f134;
    s16 f136;
    s16 f138;
    s16 f13A;
    u8 pad13C[0x10];
    s16 f14C;
    s16 f14E;
    s16 f150;
    s16 f152;
    s16 f154;
    s16 f156;
    s16 f158;
    s16 f15A;
    u8 pad15C[0x8C];
    s32 f1E8;
    u8 pad1EC;
    s8 f1ED;
    s8 f1EE;
    s8 f1EF;
    u8 pad1F0[2];
    s16 f1F2;
    u8 pad1F4[0x14];
    u8 f208[0x2C];
    Part_u2 *f234;
    u8 pad238[0x24];
    s8 f25C;
    s8 f25D;
    u8 pad25E[6];
    s16 f264;
    u8 pad266[2];
    s16 f268;
    u8 pad26A[2];
    s16 f26C;
    u8 pad26E;
    s8 f26F;
    u8 pad270[0x14];
    s32 f284;
    u8 pad288[2];
    s16 f28A;
    s32 f28C;
    u8 pad290[0x14];
    void (*f2A4)(void *);
    u8 pad2A8[0xC];
    s8 f2B4;
    s8 f2B5;
    s8 f2B6;
    s8 f2B7;
    s16 f2B8;
    u8 pad2BA[5];
    s8 f2BF;
    s8 f2C0;
    s8 f2C1;
    u8 pad2C2[2];
    s8 f2C4;
    s8 f2C5;
} Enemy;
typedef struct {
    u8 f00;
    u8 f01;
    u8 f02;
    u8 f03;
    s16 f04;
    s16 f06;
    s16 f08;
    s16 f0A;
    u8 pad0C[0x10];
} Ovl32Entry;
typedef struct {
    u8 pad00[0x2C];
    s32 f2C;
} Unk19D44;
typedef struct {
    u8 pad0[0x18284];
    s32 f18284;
    u8 pad18288[0x10];
    void *f18298[0x40];
    void *f18398[0x40];
    u8 pad18498[0x19A3C - 0x18498];
    u32 f19A3C;
    u8 pad19A40[0x19D44 - 0x19A40];
    Unk19D44 *f19D44;
} GState;
typedef struct {
    u8 pad0[0x19A3C];
    s32 f_19A3C;
    u8 pad1[0x19AA8 - 0x19A40];
    s32 f_19AA8;
    s32 f_19AAC;
    s32 f_19AB0;
    u8 pad2[0x19C72 - 0x19AB4];
    s16 f_19C72;
    u8 pad3[0x19CEF - 0x19C74];
    u8 f_19CEF;
} GlobalC76B0;
typedef struct {
    u8 pad0[4];
    u8 f04;
    u8 f05;
    u8 f06;
    u8 f07;
    u8 pad08[0x20];
    s32 f28;
    u8 pad2C[0x1BC];
    s32 f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    u8 pad1F6[0x10];
    s8 f206;
    u8 f207;
    u8 pad208[0x84];
    u32 f28C;
    u8 pad290[0x34];
    u8 f2C4;
} Work32;
typedef struct {
    u8 pad0[4];
    s32 f04_32;
} Work32Hdr;
typedef struct {
    u8 b[4][4];
} Table4x4;
typedef struct {
    u8 pad0[0xC];
    s16 f0C;
    u8 pad0E[2];
    s16 f10;
    u8 pad12[2];
    s16 f14;
    u8 pad16[2];
    s16 f18;
} Sub120_u10;
typedef struct {
    u8 pad0[0x20];
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } h;
    } f20;
    u8 pad24[0xFC];
    Sub120_u10 *f120;
    s16 f124;
    u8 pad126[0x52];
} Part32;
typedef struct {
    u32 f00;
    union {
        u32 w;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } f04;
    u8 pad08[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x1B4];
    u32 f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    u8 pad1F6[0x3E];
    Part32 *f234;
    u8 pad238[0x24];
    u8 f25C;
    u8 pad25D[0x13];
    u16 f270;
    u8 pad272[0x42];
    s8 f2B4;
    s8 f2B5;
} Work32_u10;
typedef struct {
    u8 pad0[0x19D44];
    Work32_u10 *f19D44;
    Work32_u10 *f19D48;
    Work32_u10 *f19D4C;
    Work32_u10 *f19D50;
} GameState;
typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR;
typedef struct {
    u8 pad0[0xC];
    s16 f0C;
} SubObj;
typedef struct {
    u8 pad0[0x38];
    u8 f38[0xE8];
    SubObj *f120;
    u8 pad124[0x54];
} Part_u14;
typedef struct {
    u32 f00;
    u8 pad04[0x2];
    u8 f06;
    u8 pad07[0x5F];
    u16 f66;
    u8 pad68[0x180];
    union {
        s32 w;
        struct { u8 b0, b1, b2, b3; } b;
    } f1E8;
    u8 pad1EC[0xA];
    s16 f1F6;
    u8 pad1F8[0x2C];
    s32 f224;
    s32 f228;
    u8 pad22C[0x8];
    Part_u14 *f234;
    u8 pad238[0x37];
    u8 f26F;
    u8 pad270[0x44];
    s8 f2B4;
    s8 f2B5;
} Work_u14;
typedef struct {
    u8 pad0[0x19A80];
    u32 f19A80;
    u8 pad19A84[0x1F2];
    s16 f19C76;
    u8 pad19C78[0x2C];
    s32 f19CA4;
    s32 f19CA8;
    u8 pad19CAC[0x24];
    Work_u14 *f19CD0;
    u8 pad19CD4[0x1B];
    u8 f19CEF;
} GState_u14;
typedef struct {
    u8 pad0[0x19A4E];
    u16 f19A4E;
    u8 pad19A50[0x2];
    u16 f19A52;
    u8 pad19A54[0x2];
    u16 f19A56;
} GState_u25;
typedef struct {
    u8 pad0[0x38];
    u8 f38[0x16];
    u16 f4E;
    u8 pad50[0x2];
    u16 f52;
    u8 pad54[0x2];
    u16 f56;
    u8 pad58[0x120];
} Part_u25;
typedef struct {
    u8 pad0[0x66];
    s16 f66;
    u8 pad68[0x1CC];
    Part_u25 *f234;
} Work_u25;
typedef struct { s16 vx, vy, vz; } SVECTOR_u26;
typedef struct { u8 pad0[0x38]; u8 mat[0x16]; u16 f4E; u8 pad50[2]; u16 f52; u8 pad54[2]; u16 f56; u8 pad58[0x120]; } Part_u26;
typedef struct { u8 pad0[0x66]; s16 f66; u8 pad68[0x1CC]; Part_u26 *f234; } Work_u26;
typedef struct { u8 pad0[0x19A4E]; u16 f19A4E; u8 pad19A50[2]; u16 f19A52; u8 pad19A54[2]; u16 f19A56; } GState_u26;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR_u27;
typedef struct {
    u8 pad00[0x38];
    u8 f38[0x16];
    u16 f4E;
    u16 pad50;
    u16 f52;
    u16 pad54;
    u16 f56;
    u8 pad58[0x120];
} Part_u27;
typedef struct {
    u8 pad00[0x66];
    s16 rot_y;
    u8 pad68[0x1CC];
    Part_u27 *parts;
} Work_u27;
typedef struct {
    u8 pad00[0x19A4E];
    u16 f19A4E;
    u16 pad1;
    u16 f19A52;
    u16 pad2;
    u16 f19A56;
} GState_u27;
typedef struct {
    u8 pad0[0x66];
    s16 f66;
    u8 pad68[0x1CC];
    u8 *f234;
} Work_u28;
typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;
typedef struct {
    u8 pad00[0x107E];
    s16 f107E;
} SubWork;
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
        u8 pad1AB4[0x32];
        s16 f1AE6;
        u8 pad1AE8[0x1CC];
        SubWork *f1CB4;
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
    u8 pad34[0x10E];
    s16 f142;
    u8 pad144[2];
    s16 f146;
    u8 pad148[2];
    s16 f14A;
    u8 pad14C[0x122];
    u8 f26E;
    u8 pad26F[0x29];
    s32 f298;
    u8 pad29C[0x21];
    s8 f2BD;
    u8 f2BE;
    u8 pad2BF[2];
    s8 f2C1;
    u16 f2C2;
} Work_u1;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR_u2;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x1AA8];
        s32 f1AA8;
        s32 f1AAC;
        s32 f1AB0;
        u8 pad1AB4[0x32];
        u16 f1AE6;
        u8 pad1AE8[0x1CC];
        u8 *f1CB4;
    } s18000;
} GameState_u2;
typedef struct {
    u8 pad0[6];
    u8 f6;
    u8 pad7[0x21];
    s32 f28;
    u8 pad2C[4];
    s32 f30;
    u8 pad34[0x32];
    u16 f66;
    u8 pad68[0x180];
    s32 f1E8;
    u8 pad1EC[0xA];
    s16 f1F6;
    u8 pad1F8[8];
    s16 f200;
    u8 pad202[2];
    s16 f204;
    u8 pad206[0x56];
    s8 f25C;
    u8 pad25D[0x12];
    u8 f26F;
} Work_u2;
typedef struct {
    u8 pad0[0x19A5C];
    u32 f19A5C;
    u8 pad19A60[0x86];
    u16 f19AE6;
} GlobalC76B0_u2;
typedef struct {
    u8 pad00[0x19A3C];
    u32 f19A3C;
    u8 pad19A40[0x68];
    s32 f19AA8;
    s32 f19AAC;
    s32 f19AB0;
    u8 pad19AB4[0x1BE];
    s16 f19C72;
    u8 pad19C74[0x7B];
    u8 f19CEF;
} GState_u2;
typedef struct {
    u8 pad00[0xC];
    s16 f0C;
    u8 pad0E[0xA];
    s16 f18;
} Sub120_u2;
typedef struct {
    u8 pad00[0x120];
    Sub120_u2 *f120;
} Arg1;
typedef struct {
    u8 pad00[4];
    s32 f04;
    u8 pad08[0x1EA];
    s16 f1F2;
    u8 pad1F4[0x98];
    u32 f28C;
    u8 pad290[0x24];
    s8 f2B4;
    u8 f2B5;
    u8 pad2B6;
    s8 f2B7;
    s16 f2B8;
    s16 f2BA;
    u8 pad2BC[6];
    u16 f2C2;
    u8 pad2C4;
    u8 f2C5;
} Work_u12;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x1A84];
        u8 f1A84;
        u8 f1A85;
        u8 pad1A86[0x1EC];
        s16 f1C72;
        u8 pad1C74[0x40];
        u8 *f1CB4;
        u8 pad1CB8[0x18];
        void *f1CD0;
        u8 pad1CD4[0x1B];
        u8 f1CEF;
    } s18000;
} GameState_u13;
typedef struct {
    u8 pad0[0xC];
    s16 fC;
    u8 padE[0xA];
    s16 f18;
} Sub120_u15;
typedef struct {
    u8 pad0[0x120];
    Sub120_u15 *f120;
} Work2;
typedef struct {
    u8 pad0[1];
    u8 f1;
    u8 pad2[1];
    s8 f3;
    s16 f4;
    s16 f6;
    s8 f8;
} Sub2B4;
typedef struct {
    u8 pad0[0x2B4];
    Sub2B4 f2B4;
} Work_u15;
typedef struct {
    s16 x, y, z;
} SVec;
typedef struct {
    u8 pad0[0xC];
    s16 f0C;
    u8 pad0E[0xA];
    s16 f18;
} SubObj_u2;
typedef struct {
    u8 pad0[0x120];
    SubObj_u2 *f120;
} Arg1Work;
typedef struct {
    u8 pad0[0x66];
    s16 f66;
    u8 pad68[0x1CC];
    u8 *f234;
    u8 pad238[0x7D];
    u8 f2B5;
    u8 pad2B6[1];
    u8 f2B7;
    u16 f2B8;
    s16 f2BA;
} EnemyWork;
typedef struct {
    u8 pad0[0xC];
    s16 fC;
    u8 padE[0xA];
    s16 f18;
} Sub120_u17;
typedef struct {
    u8 pad0[0x120];
    Sub120_u17 *f120;
} Work2_u17;
typedef struct {
    u8 pad0[0x66];
    s16 f66;
    u8 pad68[0x1CC];
    u8 *f234;
    u8 pad238[0x7D];
    u8 f2B5;
    u8 pad2B6[1];
    s8 f2B7;
    s16 f2B8;
    s16 f2BA;
} Work_u17;
typedef struct {
    u8 pad[0x19D44];
    s32 *unk19D44;
    s32 *unk19D48;
    s32 *unk19D4C;
    s32 *unk19D50;
} S_800c76b0;
typedef struct {
    u8 pad[0x19D38];
    void *f19D38[16];
} S_800c76b0_u19;
typedef struct {
    u8 pad0[0x19A5C];
    s32 unk_19A5C;
} GlobalC76B0_u20;
typedef struct {
    s8 f00;
    s8 f01;
    s8 f02;
    s8 f03;
    s16 f04;
    s16 f06;
    s16 f08;
    s16 f0A;
    u8 pad0C[8];
    u8 f14;
    s8 f15;
    s8 f16;
    s8 f17;
    s8 f18;
    u8 pad19[3];
} Item32;
typedef struct {
    u8 pad0[0x178];
} Part32_u2;
typedef struct {
    u8 pad0[0x234];
    Part32_u2 *parts;
} Work32_u2;
typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR_u23;
typedef struct {
    u8 pad00[0x38];
    u8 f38[0x140];
} Part_u2_2;
typedef struct {
    u8 pad00[0x66];
    s16 f66;
    u8 pad68[0x181];
    u8 f1E9;
    u8 pad1EA[0x4A];
    Part_u2_2 *f234;
    u8 pad238[0x8A];
    u16 f2C2;
} Work_u23;

extern void (*k_birkin_g5_main_state_tbl[])(Work *, s32, s32);
extern s32 k_birkin_g5_ai_mode_tbl;
extern s32 k_birkin_g5_move_think_tbl;
extern s32 k_birkin_g5_move_exec_tbl;
extern s32 k_birkin_g5_tentacle_cmd_tbl[][2];
extern const Table4x4 k_birkin_g5_crawl_tentacle_order;
extern s16 g_birkin_g5_intro_base_x;
extern s32 g_player_state_word;
extern s32 k_gte_identity_mtx;
extern u8 k_birkin_g5_flinch_weight_tbl[];
extern SVECTOR_u2 k_birkin_g5_death_path_pts[];
extern s32 k_birkin_g5_attack_pl_hit_tbl;
extern s32 k_birkin_g5_pl_dead_tbl;
extern s32 g_birkin_g5_skin_joint_0;
extern s32 g_birkin_g5_skin_joint_1;
extern void (*k_birkin_g5_jaw_state_tbl[])(void *, void *);
extern s32 g_player_pos;
extern s16 k_birkin_g5_jaw_roar_curve[];
extern s32 g_em_eyeball_tex_slot;

extern void actor_trigger_anim_sfx(Work *);
extern void ik_calc_head_yaw_offset(Work *, s32, s16 *);
extern void col_actor_vs_actor(void *, Work *);
extern void col_update_actor_cylinders(Work *, void *);
extern void shadow_alloc_slot(void *, s32, s32, s32, void *);
extern void morph_anim_eval_part_and_bones(Enemy *, Part_u2 *, Part_u2 *);
extern void actor_sync_grapple_origin(void *, s32, s32, s32);
extern s32 actor_atan2_xz(s32, s32, s32, s32);
extern s32 pad_rumble_add_ramp();
extern void actor_turn_toward_yaw(void *, s32, s32);
extern void sndmgr_queue_sfx_3d(s32, void *);
extern s32 skin_alloc_joint_blend_bufs();
extern s32 skin_blend_joint_vertices();
extern s32 skin_submit_scaled_part_dl();
extern s32 gte_comp_matrix_asm();
extern s32 morph_anim_eval_verts_only();
extern s32 actor_within_xz_dist();
extern void actor_scroll_part_tex_uv(Part32_u2 *, s16, s16, s32);
typedef struct BirkinG5Actor BirkinG5Actor;
void birkin_g5_damage_flinch(void *arg0, s32 arg1, s32 arg2);
void birkin_g5_death_collapse(BirkinG5Actor *arg0, s32 arg1, s32 arg2);
void birkin_g5_player_hit_dispatch(void *arg0);
void birkin_g5_player_dead_dispatch(void *arg0);
s32 birkin_g5_init_morph(s32 arg0, s32 arg1);
void birkin_g5_step_morph(void *arg0);
void birkin_g5_jaw_dispatch(void *arg0, void *arg1);
void birkin_g5_command_all_tentacles(s32 arg0);
void birkin_g5_command_tentacle(s32 arg0, s32 arg1);
void birkin_g5_update_rumble(void *arg0);
void birkin_g5_set_eye_target(u8 arg0, s32 arg1, s32 arg2);
void birkin_g5_update_eye_uv(Work32_u2 *arg0, u8 arg1);
void birkin_g5_spawn_dying_blood(Work_u23 *arg0);

void birkin_g5_main(Work *arg0) {
    extern void gte_rot_matrix_yxz(void *, void *);

    extern u32 actor_rand_u8(void);
    extern S_c76b0 g_game_state;
    extern S_e1130 g_player_actor;

    s32 pad[2];
    s16 sp18;
    Part *p;

    if (g_game_state.f19A60 & 0x20000000) {
        return;
    }

    if (arg0->f26F & 0x7F) {
        arg0->f26F--;
    }

    if (arg0->f2C2 & 1) {
        if (--arg0->f2BD == 0xFF) {
            if (arg0->f2BE != 0) {
                arg0->f2BE--;
            }
            arg0->f2BD = 0xF;
            if (arg0->f2BE == 0) {
                arg0->f2C2 &= 0xFFFE;
            }
        }
    }

    k_birkin_g5_main_state_tbl[arg0->f04](arg0, arg0->f1A4, arg0->f218);

    if (arg0->f2C5 != 0) {
        arg0->f2C5--;
    }

    if (!(arg0->f2C2 & 8)) {
        if (!(arg0->f1E9 & 0xF)) {
            s32 a = 7 - (u8)((actor_rand_u8() & 0xFF) % 15U);
            s32 b = 7 - (u8)((actor_rand_u8() & 0xFF) % 15U);
            birkin_g5_set_eye_target(0, a, b);
        }
        if ((arg0->f1E9 & 0xF) == 7) {
            s32 a = 7 - (u8)((actor_rand_u8() & 0xFF) % 15U);
            s32 b = 7 - (u8)((actor_rand_u8() & 0xFF) % 15U);
            birkin_g5_set_eye_target(1, a, b);
        }
    }

    birkin_g5_update_eye_uv(arg0, 0);
    birkin_g5_update_eye_uv(arg0, 1);
    birkin_g5_update_rumble(arg0);
    birkin_g5_spawn_dying_blood(arg0);
    actor_trigger_anim_sfx(arg0);
    birkin_g5_jaw_dispatch(arg0, &arg0->f234[2]);

    sp18 = 0;
    arg0->f250 = &g_player_actor;
    ik_calc_head_yaw_offset(arg0, arg0->f66, &sp18);
    sp18 &= 0xFFF;
    if (sp18 > 0x800) {
        sp18 -= 0xFFF;
    }

    p = &arg0->f234[1];
    p->f5A += sp18;
    gte_rot_matrix_yxz(p->f58, p->f08);
    p->f5A -= sp18;

    col_update_actor_cylinders(arg0, &arg0->f28);
    arg0->f0D = 0xFF;
    col_actor_vs_actor(g_player_actor.f2B8, arg0);
}

void birkin_g5_morph_callback(void *arg0) {
    birkin_g5_step_morph(arg0);
}

void birkin_g5_init(Enemy *arg0, s32 arg1, s32 arg2) {
    extern Ovl32Entry g_birkin_g5_eye_uv_states[2];

    extern void skelanim_step_euler_keyframe(Enemy *, s32, s32, s32);
    extern GState g_game_state;

    s32 pad[10];
    Part_u2 *p;
    Part_u2 *p2;

    arg0->f04 = 0x01000000;
    arg0->f1F2 = 0x258;
    arg0->f26C = 0;
    arg0->f268 = 0;
    arg0->f264 = 0;
    arg0->f26F = 0;
    if (g_game_state.f19A3C & 0x20) {
        arg0->f1F2 = 0x190;
    }
    arg0->f1ED = -0x7E;
    arg0->f1EE = -0x7E;
    arg0->f1EF = -0x7E;
    arg0->f25C = 1;
    arg0->f25D = 1;
    arg0->f66 = 0;
    p = &arg0->f234[1];
    p->f134 = 8;
    p->f136 = 8;
    p->f138 = 0xD4;
    p->f13A = 0xD4;
    p->f130 = 0;
    p->f132 = 0;
    arg0->f28C = 0x7530;
    arg0->f2B4 = 0;
    arg0->f2B5 = 0;
    arg0->f2B6 = 0;
    arg0->f2B8 = 0;
    arg0->f2B7 = 0;
    arg0->f2BF = 0;
    arg0->f2C0 = 0;
    arg0->f2C1 = 0;
    arg0->f2C4 = 0;
    arg0->f2C5 = 0;
    g_birkin_g5_eye_uv_states[0].f00 = 0;
    g_birkin_g5_eye_uv_states[0].f01 = 0;
    g_birkin_g5_eye_uv_states[0].f02 = 0;
    g_birkin_g5_eye_uv_states[0].f03 = 0;
    g_birkin_g5_eye_uv_states[0].f04 = 0;
    g_birkin_g5_eye_uv_states[0].f06 = 0;
    g_birkin_g5_eye_uv_states[0].f08 = 0;
    g_birkin_g5_eye_uv_states[0].f0A = 0;
    g_birkin_g5_eye_uv_states[1].f00 = 0;
    g_birkin_g5_eye_uv_states[1].f01 = 0;
    g_birkin_g5_eye_uv_states[1].f02 = 0;
    g_birkin_g5_eye_uv_states[1].f03 = 0;
    g_birkin_g5_eye_uv_states[1].f04 = 0;
    g_birkin_g5_eye_uv_states[1].f06 = 0;
    g_birkin_g5_eye_uv_states[1].f08 = 0;
    g_birkin_g5_eye_uv_states[1].f0A = 0;
    arg0->f130 = -0x7D0;
    arg0->f134 = -0x5DC;
    arg0->f284 = 2;
    arg0->f132 = 0;
    arg0->f136 = 0x1770;
    arg0->f138 = 0x1770;
    arg0->f12C = 0x1770;
    arg0->f154 = -0x5DC;
    arg0->f13A = 0x5DC;
    arg0->f12E = 0x1770;
    arg0->f152 = 0;
    arg0->f150 = 0x898;
    arg0->f156 = 0x514;
    arg0->f158 = 0x514;
    arg0->f14C = 0x514;
    arg0->f14E = 0x514;
    arg0->f00 |= 8;
    arg0->f15A = 0x5DC;
    arg0->f00 |= 2;
    arg0->f28A = 0x1644;
    arg0->f1E8 = 0;
    arg0->f00 |= 0x0C000000;
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
    g_game_state.f18298[arg0->f08 - 0x10] = &birkin_g5_player_hit_dispatch;
    g_game_state.f18398[arg0->f08 - 0x10] = &birkin_g5_player_dead_dispatch;
    arg0->f00 |= 4;
    shadow_alloc_slot(arg0->f208, 0, 0x0FA00FA0, 0, (u8 *)arg0->f234 + 0x4C);
    arg0->f234->f00 |= 0x4000;
    if (g_game_state.f19D44->f2C == 0) {
        g_game_state.f18284 = birkin_g5_init_morph(arg0, g_game_state.f18284);
    }
    arg0->f2A4 = &birkin_g5_morph_callback;
    p = &arg0->f234[0];
    p->fCC = 0x808080FF;
    p = &arg0->f234[1];
    p->fCC = 0x808080FF;

    p = &arg0->f234[2];
    p->fCC = 0x808080FF;
    p2 = &arg0->f234[0];
    p->f00 = 1;
    p->f1C = 0x708;
    p->f20 = 0x1194;
    p->f24 = 0;
    p->f64 = p2->f38;
    p->f12C = p2;

    p = &arg0->f234[3];
    p->fCC = 0x808080FF;
    p2 = &arg0->f234[0];
    p->f00 = 1;
    p->f1C = 0x320;
    p->f20 = 0x1F4;
    p->f24 = 0;
    p->f64 = p2->f38;
    p->f12C = p2;

    p = &arg0->f234[4];
    p->fCC = 0x808080FF;
    p2 = &arg0->f234[2];
    p->f00 = 1;
    p->f1C = 0x6A2;
    p->f20 = -0x576;
    p->f24 = 0;
    p->f64 = p2->f38;
    p->f12C = p2;

    p = &arg0->f234[5];
    p->fCC = 0x808080FF;
    p->f00 = 1;
    p->f1C = 0x598;
    p->f20 = -0xA83;
    p->f64 = p2->f38;
    p->f12C = p2;
    p->f24 = 0x3FF;

    p = &arg0->f234[6];
    p->fCC = 0x808080FF;
    p->f00 = 1;
    p->f1C = 0x596;
    p->f20 = -0x8EC;
    p->f64 = p2->f38;
    p->f12C = p2;
    p->f24 = -0x81E;

    p = &arg0->f234[2];
    p->f120->f0C = 0;
    p->f120->f10 = 0;
    morph_anim_eval_part_and_bones(arg0, p, p2);
    ((u8 *)arg0)[5] = 2;
}

void birkin_g5_ai_dispatch(void *arg0, s32 arg1, s32 arg2) {
    ((s32 (*)()) (&k_birkin_g5_ai_mode_tbl)[(*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0x3F])();
}

void birkin_g5_state_dispatch(void *arg0, s32 arg1, s32 arg2) {
    if (((*(u16 *)((s8 *)(arg0) + (0x2C2))) & 6) == 4) {
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x03000000;
        return;
    }
    ((s32 (*)(void *)) (&k_birkin_g5_move_think_tbl)[(*(u8 *)((s8 *)(arg0) + (5)))])(arg0);
    ((s32 (*)(void *, s32, s32)) (&k_birkin_g5_move_exec_tbl)[(*(u8 *)((s8 *)(arg0) + (5)))])(arg0, arg1, arg2);
}

void birkin_g5_idle_think(void *arg0) {
    extern s16 actor_calc_turn_step_xz();
    extern void pl_apply_damage();

    extern GlobalC76B0 g_game_state;

    u32 dist;
    s16 hit;

    dist = *(u32 *)((u8 *)arg0 + 0x28C);
    hit = actor_calc_turn_step_xz(arg0, g_game_state.f_19AA8, g_game_state.f_19AB0, 0x80);
    if (*(s32 *)((u8 *)arg0 + 0x28) > 0x2328 && dist < 0x1770U && hit == 0 &&
        g_game_state.f_19CEF == 0 && g_game_state.f_19C72 <= 0 &&
        !(*(u16 *)((u8 *)arg0 + 0x2C2) & 4)) {
        *(s32 *)((u8 *)arg0 + 4) = 0x01040000;
        pl_apply_damage(0x1F4, 0);
        g_game_state.f_19CEF |= 0x80;
        *(s8 *)((u8 *)arg0 + 0x2B4) = 4;
        *(s8 *)((u8 *)arg0 + 0x2B5) = 0;
        g_game_state.f_19A3C |= 0x100;
    }
}

void birkin_g5_idle_command(Work32 *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_rand_u8(void);
    extern void sndmgr_queue_actor_sfx(s32, void *);
    extern s32 skelanim_step_euler_keyframe(void *, s32, s32, s32);

    u8 buf[4];
    s32 i;
    s32 n;
    u8 cnt;

    switch (arg0->f06) {
    case 0:
        arg0->f1E8 = 0x1F00;
        arg0->f06 = 1;
        arg0->f1F4 = (actor_rand_u8() & 0x1F) + 0x78;
        arg0->f207 = 0;
        if (arg0->f28 < 0x1F40 || arg0->f28C >= 0x2AF9U) {
            for (n = 4, i = 0, cnt = 0; n != 0; n--, i++) {
                if (!((arg0->f2C4 >> i) & 1) && !((arg0->f2C4 >> (i + 4)) & 1)) {
                    buf[cnt] = i;
                    cnt++;
                }
            }
            if (cnt == 4) {
                ((Work32Hdr *)arg0)->f04_32 = 0x01010000;
                return;
            }
            arg0->f207 = 1;
            arg0->f1F4 = 0xA;
        }
        arg0->f206 = ((actor_rand_u8() & 0xFF) >> (actor_rand_u8() & 3)) & 7;
        if (arg0->f28C < 0x1B58U) {
            arg0->f206 = 0;
        }
    case 1:
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80) != 0 && (actor_rand_u8() & 3)) {
            sndmgr_queue_actor_sfx(9, arg0);
        }
        if (!(arg0->f1F4 & 0xF)) {
            if (!(arg0->f207 & 1)) {
                for (n = 4, i = 0, cnt = 0; n != 0; n--, i++) {
                    if (!((arg0->f2C4 >> i) & 1) && !((arg0->f2C4 >> (i + 4)) & 1)) {
                        buf[cnt] = i;
                        cnt++;
                    }
                }
                if (cnt != 0) {
                    if (arg0->f28C < 0x1B58U) {
                        arg0->f206 = 0;
                    }
                    birkin_g5_command_tentacle(
                        buf[(actor_rand_u8() & 0xFF) % (u32)cnt],
                        k_birkin_g5_tentacle_cmd_tbl[arg0->f206][((actor_rand_u8() & 0xFF) >> (actor_rand_u8() & 3)) & 1]
                    );
                }
            }
        }
        if (arg0->f1F4 == 0 || --arg0->f1F4 == 0) {
            arg0->f207 |= 1;
            for (n = 4, i = 0, cnt = 0; n != 0; n--, i++) {
                if (!((arg0->f2C4 >> i) & 1) && ((arg0->f2C4 >> (i + 4)) & 1)) {
                    cnt++;
                }
            }
            if (cnt == 0) {
                ((Work32Hdr *)arg0)->f04_32 = 0x01030000;
                if ((actor_rand_u8() & 3) && arg0->f28 < 0x2710) {
                    ((Work32Hdr *)arg0)->f04_32 = 0x01010000;
                }
                if (arg0->f28C >= 0x2711U) {
                    ((Work32Hdr *)arg0)->f04_32 = 0x01010000;
                }
                if (arg0->f28 >= 0x2329 && !(actor_rand_u8() & 1)) {
                    ((Work32Hdr *)arg0)->f04_32 = 0x01030000;
                }
                if (arg0->f28 < 0x1B58 && !(actor_rand_u8() & 1)) {
                    ((Work32Hdr *)arg0)->f04_32 = 0x01010000;
                }
            }
        }
        break;
    }
}

void birkin_g5_advance_think_noop(void) {

}

typedef struct {
    u8 pad00[0xC];
    s16 jaw_open_w;
    u8 pad0E[6];
    s16 collapse_w;
    u8 pad16[2];
    union {
        s16 s;
        u16 u;
    } jaw_lunge_w;
} BirkinG5MorphTrack;

typedef struct {
    u32 flags;
    u8 pad04[0x1C];
    s32 trans_y;
    u8 pad24[0x14];
    union {
        u8 raw[0x28];
        struct {
            u8 pad00[0x1E];
            u16 pos_z_lo;
        } pos;
    } world_mtx;
    u32 tint_rgb;
    u8 pad64[0x68];
    u32 tint_rgba;
    u8 padD0[0x50];
    BirkinG5MorphTrack *morph;
    s16 scale_x;
    s16 scale_y;
    s16 scale_z;
    u8 pad12A[0x4E];
} BirkinG5Part;

struct BirkinG5Actor {
    u8 pad00[4];
    union {
        s32 word;
        struct {
            u8 main_state;
            u8 dmg_type;
            u8 sub_state;
            u8 sub_timer;
        } parts;
    } state;
    u8 pad08[0x20];
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } s;
        struct {
            u16 hi;
            u16 lo;
        } u;
    } pos_x;
    s32 pos_y;
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } s;
    } pos_z;
    u8 pad34[0x32];
    s16 yaw;
    u8 pad68[0xD8];
    union {
        s32 w;
        struct {
            u16 hi;
            u16 lo;
        } u;
    } jaw_x;
    union {
        s32 w;
        struct {
            u16 hi;
            u16 lo;
        } u;
    } jaw_y;
    union {
        s32 w;
        struct {
            u16 hi;
            u16 lo;
        } u;
    } jaw_z;
    u8 pad14C[4];
    s16 jaw_reach;
    u8 pad152[0x8E];
    union {
        s16 s;
        u16 u;
    } vel_x;
    u8 pad1E2[6];
    union {
        s32 word;
        struct {
            u8 anim_id;
            u8 frame;
            u8 flags;
            u8 step;
        } parts;
    } anim;
    u8 pad1EC[6];
    s16 hp;
    union {
        s16 s;
        u16 u;
    } timer_a;
    u16 timer_b;
    u8 pad1F8[0xE];
    s8 slither_phase;
    union {
        s8 s;
        u8 u;
    } step_idx;
    u8 pad208[0x2C];
    BirkinG5Part *parts;
    u8 pad238[0x24];
    u8 status_flags;
    u8 pad25D[0x11];
    u8 hit_zone;
    u8 invuln_flags;
    u16 event_flags;
    u8 pad272[0x1A];
    u32 player_dist;
    u8 pad290[8];
    s32 saved_state;
    u8 pad29C[0x18];
    s8 jaw_state;
    u8 jaw_sub_state;
    u8 pad2B6[1];
    union {
        s8 s;
        u8 u;
    } bite_blood_timer;
    union {
        s16 s;
        u16 u;
    } jaw_speed;
    union {
        s16 s;
        u16 u;
    } jaw_hold_timer;
    u8 pad2BC[5];
    u8 rumble_timer;
    u16 boss_flags;
    u8 tentacle_busy_mask;
    s8 jaw_cooldown;
};

void birkin_g5_advance_crawl(BirkinG5Actor *arg0, s32 arg1, s32 arg2) {
    extern void actor_apply_local_vel_xz(void *, s32);
    extern s32 actor_extract_anim_root_delta();
    extern u32 actor_rand_u8(void);
    extern void sndmgr_queue_actor_sfx();
    extern s32 skelanim_step_euler_keyframe();

    Table4x4 sp10 = k_birkin_g5_crawl_tentacle_order;

    arg0->boss_flags |= 2;
    switch (arg0->state.parts.sub_state) {
    case 0:
        arg0->anim.word = 0x05001F00;
        arg0->state.parts.sub_state = 1;
        birkin_g5_command_all_tentacles(0xB01);
        sndmgr_queue_actor_sfx(0xA, arg0);
        {
            u32 r = actor_rand_u8();
            arg0->step_idx.s = ((s32)(r & 0xFF) >> (actor_rand_u8() & 3)) & 3;
        }
    case 1:
        if (arg0->anim.parts.frame == 0) {
            birkin_g5_command_tentacle(sp10.b[arg0->step_idx.s][0], 0xB01);
        }
        if (arg0->anim.parts.frame == 7) {
            birkin_g5_command_tentacle(sp10.b[arg0->step_idx.s][1], 0xB01);
        }
        if (arg0->anim.parts.frame == 0xA) {
            birkin_g5_command_tentacle(sp10.b[arg0->step_idx.s][2], 0xB01);
        }
        if (arg0->anim.parts.frame == 0xF) {
            birkin_g5_command_tentacle(sp10.b[arg0->step_idx.s][3], 0xB01);
        }
        if (arg0->anim.parts.frame == 0x37) {
            birkin_g5_command_tentacle(sp10.b[arg0->step_idx.s][0], 0x70B01);
            birkin_g5_command_tentacle(sp10.b[arg0->step_idx.s][2], 0x70B01);
            sndmgr_queue_actor_sfx(9, arg0);
        }
        if (arg0->anim.parts.frame == 0x3D) {
            birkin_g5_command_tentacle(sp10.b[arg0->step_idx.s][1], 0x70B01);
            birkin_g5_command_tentacle(sp10.b[arg0->step_idx.s][3], 0x70B01);
        }
        if (arg0->anim.parts.frame == 0x5A) {
            sndmgr_queue_actor_sfx(0xB, arg0);
        }
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        arg0->vel_x.s += arg0->vel_x.s >> 1;
        arg0->state.parts.sub_state += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80);
        if (arg0->pos_x.w < 0x2EE0) {
            actor_apply_local_vel_xz(arg0, 0);
        }
        break;
    case 2:
        arg0->anim.word = 0x02001F00;
        arg0->state.parts.sub_state = 3;
        sndmgr_queue_actor_sfx(0xA, arg0);
    case 3:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80);
        if (arg0->anim.parts.frame == 0x55) {
            arg0->state.word = 0x01000000;
            arg0->boss_flags &= 0xFFFD;
        }
        if (arg0->anim.parts.frame == 0x19) {
            birkin_g5_command_tentacle(sp10.b[arg0->step_idx.s][0], 0x90B01);
            birkin_g5_command_tentacle(sp10.b[arg0->step_idx.s][2], 0x90B01);
            sndmgr_queue_actor_sfx(9, arg0);
        }
        if (arg0->anim.parts.frame == 0xF) {
            birkin_g5_command_tentacle(sp10.b[arg0->step_idx.s][1], 0x90B01);
            birkin_g5_command_tentacle(sp10.b[arg0->step_idx.s][3], 0x90B01);
        }
        break;
    }
}

void birkin_g5_intro_think_noop(void) {

}

void birkin_g5_intro_emerge(Work32_u10 *arg0, s32 arg1, s32 arg2) {
    extern void actor_apply_local_vel_xz(Work32_u10 *, s32);
    extern void actor_extract_anim_root_delta(Work32_u10 *, s32, s32, s32);
    extern void sndmgr_queue_actor_sfx(s32, Work32_u10 *);
    extern s32 skelanim_step_euler_keyframe(Work32_u10 *, s32, s32, s32);
    extern GameState g_game_state;

    GameState *pG = &g_game_state;
    Part32 *p;
    Work32_u10 *w;
    s32 d;

    switch (arg0->f04.b.b2) {
    case 0:
        arg0->f1E8 = 0x01001F00;
        p = &arg0->f234[2];
        arg0->f25C &= ~2;
        p->f120->f0C = 0;
        p->f120->f10 = 0;
        p->f120->f14 = 0;
        p->f120->f18 = 0;
        if (arg0->f270 & 1) {
            p = arg0->f234;
            arg0->f04.b.b2 = 1;
            arg0->f28 = -9000;
            arg0->f30 = -23400;
            arg0->f1F4 = 0;
            arg0->f00 &= ~2;
            g_birkin_g5_intro_base_x = p->f20.h.lo;
            arg0->f2B4 = 3;
            arg0->f2B5 = 0;
            sndmgr_queue_actor_sfx(10, arg0);
        }
        break;
    case 1:
        arg0->f1F4++;
        if (arg0->f1F4 == 10) {
            w = pG->f19D44;
            p = w->f234;
            w->f04.b.b2 = 1;
            p->f124 = 0;
        }
        if (arg0->f1F4 == 30) {
            w = pG->f19D4C;
            p = w->f234;
            w->f04.b.b2 = 1;
            p->f124 = 0;
        }
        if (arg0->f1F4 == 40) {
            w = pG->f19D50;
            p = w->f234;
            w->f04.b.b2 = 1;
            p->f124 = 0;
            sndmgr_queue_actor_sfx(9, arg0);
        }
        if (arg0->f1F4 == 90) {
            arg0->f04.b.b2 = 2;
            w = pG->f19D44; w->f04.b.b2 = 6;
            w = pG->f19D48; w->f04.b.b2 = 6;
            w = pG->f19D4C; w->f04.b.b2 = 6;
            w = pG->f19D50; w->f04.b.b2 = 6;
            sndmgr_queue_actor_sfx(11, arg0);
            sndmgr_queue_actor_sfx(10, arg0);
        }
        break;
    case 2:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        arg0->f04.b.b2 += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80);
        actor_apply_local_vel_xz(arg0, 0);
        p = arg0->f234;
        d = p->f20.w - g_birkin_g5_intro_base_x;
        d = (u32)(d * 0x113F) >> 11;
        p[2].f120->f10 = d;
        break;
    case 3:
        arg0->f1F4 = 0;
        arg0->f04.b.b2 = 4;
        arg0->f1E8 = 0x03001F00;
        sndmgr_queue_actor_sfx(9, arg0);
    case 4:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80);
        if (arg0->f1F4 == 30) {
            w = pG->f19D44; w->f04.b.b2 = 8;
            w = pG->f19D48; w->f04.b.b2 = 8;
            w = pG->f19D4C; w->f04.b.b2 = 8;
            w = pG->f19D50; w->f04.b.b2 = 8;
            sndmgr_queue_actor_sfx(0, arg0);
        }
        if (++arg0->f1F4 == 90) {
            arg0->f04.b.b2 = 5;
            arg0->f1F4 = 0;
            sndmgr_queue_actor_sfx(10, arg0);
        }
        break;
    case 5:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80);
        if (arg0->f1F4 == 20) {
            w = pG->f19D44; w->f04.w = 0x01090000;
            sndmgr_queue_actor_sfx(0, arg0);
        }
        if (arg0->f1F4 == 40) {
            w = pG->f19D48; w->f04.w = 0x01090000;
            sndmgr_queue_actor_sfx(0, arg0);
        }
        if (arg0->f1F4 == 45) {
            w = pG->f19D4C; w->f04.w = 0x01090000;
            sndmgr_queue_actor_sfx(0, arg0);
        }
        if (arg0->f1F4 == 56) {
            w = pG->f19D50; w->f04.w = 0x01090000;
            sndmgr_queue_actor_sfx(0, arg0);
        }
        if (++arg0->f1F4 == 110) {
            arg0->f04.b.b2 = 6;
            arg0->f1F4 = 0;
            arg0->f1E8 = 0x04001F00;
            w = pG->f19D44; w->f04.b.b2 = 7;
            w = pG->f19D48; w->f04.b.b2 = 7;
            w = pG->f19D4C; w->f04.b.b2 = 7;
            w = pG->f19D50; w->f04.b.b2 = 7;
            sndmgr_queue_actor_sfx(11, arg0);
        }
        break;
    case 6:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        arg0->f04.b.b2 += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80);
        actor_apply_local_vel_xz(arg0, 0);
        p = arg0->f234;
        d = p->f20.w - g_birkin_g5_intro_base_x;
        if (d != 0) {
            d = (d * 0x227E) >> 12;
        }
        p[2].f120->f10 = d;
        break;
    case 7:
        arg0->f234[2].f120->f10 = 0;
        arg0->f1E8 = 0x02001F00;
        arg0->f04.b.b2 = 8;
        w = pG->f19D44; w->f04.b.b2 = 9;
        w = pG->f19D48; w->f04.b.b2 = 9;
        w = pG->f19D4C; w->f04.b.b2 = 9;
        w = pG->f19D50; w->f04.b.b2 = 9;
        sndmgr_queue_actor_sfx(10, arg0);
    case 8:
        arg0->f04.b.b2 += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80);
        break;
    case 9:
        arg0->f1E8 = 0x1F00;
        arg0->f04.b.b2 = 10;
        arg0->f1F4 = 0;
        sndmgr_queue_actor_sfx(9, arg0);
    case 10:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80);
        if (arg0->f1F4 == 20) {
            w = pG->f19D44; w->f04.w = 0x010A0000;
            sndmgr_queue_actor_sfx(0, arg0);
        }
        if (arg0->f1F4 == 35) {
            w = pG->f19D4C; w->f04.w = 0x010A0000;
            sndmgr_queue_actor_sfx(0, arg0);
        }
        if (arg0->f1F4 == 40) {
            w = pG->f19D48; w->f04.w = 0x010A0000;
            sndmgr_queue_actor_sfx(0, arg0);
        }
        if (arg0->f1F4 == 50) {
            w = pG->f19D50; w->f04.w = 0x010A0000;
            sndmgr_queue_actor_sfx(0, arg0);
        }
        if (++arg0->f1F4 == 110) {
            arg0->f04.b.b2 = 11;
        }
        break;
    case 11:
        arg0->f1E8 = 0x02001F00;
        arg0->f04.b.b2 = 12;
        w = pG->f19D44; w->f04.w = 0x010A0400;
        w = pG->f19D4C; w->f04.w = 0x010A0400;
        sndmgr_queue_actor_sfx(10, arg0);
    case 12:
        arg0->f04.b.b2 += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80);
        break;
    case 13:
        arg0->f1E8 = 0x1F00;
        arg0->f04.b.b2 = 14;
        arg0->f2B4 = 0;
        arg0->f2B5 = 0;
        arg0->f1F4 = 60;
        sndmgr_queue_actor_sfx(9, arg0);
        birkin_g5_command_all_tentacles(0x601);
    case 14:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80);
        if (--arg0->f1F4 == -1) {
            arg0->f04.w = 0x01010000;
            arg0->f25C = 0;
            sndmgr_queue_actor_sfx(10, arg0);
            sndmgr_queue_actor_sfx(9, arg0);
        }
        break;
    }
}

void birkin_g5_retreat_think_noop(void) {

}

void birkin_g5_retreat_slither(BirkinG5Actor *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_rand_u8(void);
    extern s32 sndmgr_queue_actor_sfx();
    extern s32 skelanim_step_euler_keyframe();

    u8 arr[4];
    s32 i;
    u8 cnt;

    arg0->boss_flags |= 2;
    switch (arg0->state.parts.sub_state) {
    case 0:
        arg0->anim.word = 0x02001F00;
        arg0->state.parts.sub_state = 1;
        arg0->timer_a.u = 0;
        arg0->slither_phase = 0;
        sndmgr_queue_actor_sfx(0xB, arg0);
        arg0->timer_b = 0;
        arg0->step_idx.s = ((actor_rand_u8() & 0xFF) >> (actor_rand_u8() & 3)) & 7;
    case 1:
        if (arg0->slither_phase == 0) {
            arg0->timer_a.s += 1;
            if (arg0->timer_a.s == 0x32) {
                arg0->slither_phase |= 1;
                sndmgr_queue_actor_sfx(0xB, arg0);
            }
        }
        if (arg0->slither_phase == 1) {
            arg0->timer_a.s -= 1;
            if (arg0->timer_a.s == 0) {
                arg0->slither_phase = 2;
                sndmgr_queue_actor_sfx(0xA, arg0);
            }
        }
        arg0->vel_x.u = arg0->timer_a.u;
        if (arg0->pos_x.w > 0xFA0) {
            arg0->pos_x.w -= arg0->timer_a.s;
        }
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80) != 0) {
            arg0->state.word = 0x01000000;
            arg0->boss_flags &= 0xFFFD;
        }
        if (!(arg0->timer_b & 0x1F)) {
            s32 n = 4;
            cnt = i = 0;
            do {
                u8 v = arg0->tentacle_busy_mask;
                if (!((v >> i) & 1) && !((v >> (i + 4)) & 1)) {
                    arr[cnt] = i;
                    cnt++;
                }
                i++;
            } while (--n != 0);
            if (cnt != 0) {
                if (arg0->player_dist < 0x1B58U) {
                    arg0->step_idx.s = 0;
                }
                birkin_g5_command_tentacle(
                    arr[(u32)(actor_rand_u8() & 0xFF) % cnt],
                    k_birkin_g5_tentacle_cmd_tbl[arg0->step_idx.s][((actor_rand_u8() & 0xFF) >> (actor_rand_u8() & 3)) & 1]
                );
            }
        }
        arg0->timer_b += 1;
        break;
    }
}

void birkin_g5_devour_think_noop(void) {

}

void birkin_g5_devour_player(Work_u14 *arg0, s32 arg1, s32 arg2) {
    extern void actor_apply_grapple_offset(Work_u14 *, s32, s32, s32);

    extern u32 actor_rand_u8(void);
    extern void esp_spawn_basic(u32, s16, void *, SVECTOR *);
    extern void sndmgr_queue_actor_sfx(s32, Work_u14 *);
    extern s32 skelanim_step_euler_keyframe(Work_u14 *, s32, s32, s32);
    extern GState_u14 g_game_state;
    extern s32 g_player_actor;

    SVECTOR sp10;

    switch (arg0->f06) {
    case 0:
        arg0->f1E8.w = 0x09000700;
        arg0->f06 = 1;
        g_game_state.f19CD0 = arg0;
        actor_sync_grapple_origin(&g_player_actor, arg1, arg2, 0);
        g_player_state_word = 0x06000000;
        g_game_state.f19CA4 = arg0->f224;
        g_game_state.f19CA8 = arg0->f228;
        g_game_state.f19CEF |= 0x80;
        arg0->f26F |= 0x80;
        arg0->f00 |= 0x1000;
        g_game_state.f19A80 |= 0x1002;
        g_game_state.f19C76 = arg0->f66 + 0x800;
        sndmgr_queue_actor_sfx(6, arg0);
    case 1:
        if (arg0->f1E8.b.b1 == 0xA) {
            sndmgr_queue_actor_sfx(7, arg0);
        }
        if (arg0->f1E8.b.b1 >= 0x10 && arg0->f1E8.b.b1 < 0x1E) {
            Part_u14 *p = arg0->f234;
            u32 r;
            sp10.vx = 0x100 - (actor_rand_u8() & 0xFF) * 2;
            sp10.vy = 0x100 - (actor_rand_u8() & 0xFF) * 2;
            sp10.vz = 0x100 - (actor_rand_u8() & 0xFF) * 2;
            r = actor_rand_u8();
            esp_spawn_basic(((r & 1) << 16) | (((actor_rand_u8() & 0xFF) * 8) + 0x17D0), arg0->f66, &p[4].f38, &sp10);
        }
        actor_apply_grapple_offset(arg0, arg1, arg2, 0);
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200) != 0) {
            arg0->f06 = 2;
        }
        break;
    case 2:
        arg0->f1E8.w = 0x02000700;
        arg0->f06 = 3;
        sndmgr_queue_actor_sfx(0xA, arg0);
        arg0->f1F6 = 0x96;
    case 3:
        {
            Part_u14 *p;
            skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
            if (arg0->f1F6 != 0) {
                arg0->f1F6--;
            }
            p = &arg0->f234[2];
            if (arg0->f1F6 == 0 && p->f120->f0C < 0x1770) {
                arg0->f2B4 = 0;
                arg0->f2B5 = 0;
            }
        }
        break;
    }
}

void birkin_g5_unused_01_noop(void) {

}

void birkin_g5_unused_02_noop(void) {

}

void birkin_g5_unused_03_noop(void) {

}

void birkin_g5_unused_04_noop(void) {

}

void birkin_g5_unused_05_noop(void) {

}

void birkin_g5_unused_06_noop(void) {

}

void birkin_g5_unused_07_noop(void) {

}

void birkin_g5_unused_08_noop(void) {

}

void birkin_g5_unused_09_noop(void) {

}

void birkin_g5_unused_10_noop(void) {

}

void birkin_g5_fx_flame_hit(Work_u25 *arg0) {
    extern u32 actor_rand_u8(void);
    extern void esp_spawn_basic(u32, s16, void *, SVECTOR *);
    extern GState_u25 g_game_state;

    SVECTOR sp10;
    Part_u25 *p;
    void *m;

    p = &arg0->f234[2];
    sp10.vx = g_game_state.f19A4E - p->f4E;
    sp10.vy = g_game_state.f19A52 - p->f52;
    sp10.vz = g_game_state.f19A56 - p->f56;
    m = &p->f38;
    esp_spawn_basic(0x05042710, arg0->f66, m, &sp10);
    esp_spawn_basic(((actor_rand_u8() & 0xFF) * 4) | 0x040F1000, arg0->f66, m, &sp10);
    sp10.vx += 0x320;
    esp_spawn_basic(0x05042710, arg0->f66, m, &sp10);
    sp10.vx -= 0x320;
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1F40) | 0x05040000, arg0->f66, m, &sp10);
    sp10.vz -= 0x32C;
    sp10.vy = (sp10.vy + 0x100) - (actor_rand_u8() & 0xFF) * 2;
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1F40) | 0x05040000, arg0->f66, m, &sp10);
    sp10.vz -= 0x19C;
    sp10.vy = (sp10.vy + 0x100) - (actor_rand_u8() & 0xFF) * 2;
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0xFA0) | 0x05040000, arg0->f66, m, &sp10);
    sp10.vz += 0x7F4;
    sp10.vy = (sp10.vy + 0x100) - (actor_rand_u8() & 0xFF) * 2;
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1F40) | 0x05040000, arg0->f66, m, &sp10);
    sp10.vz += 0x19C;
    sp10.vy = (sp10.vy + 0x100) - (actor_rand_u8() & 0xFF) * 2;
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0xFA0) | 0x05040000, arg0->f66, m, &sp10);
}

void birkin_g5_fx_acid_hit(Work_u26 *arg0) {
    extern s32 actor_rand_u8(void);
    extern void esp_spawn_basic(s32, s16, void *, SVECTOR_u26 *);
    extern GState_u26 g_game_state;

    SVECTOR_u26 sp10;
    Part_u26 *p = &arg0->f234[2];
    sp10.vx = g_game_state.f19A4E - p->f4E;
    sp10.vy = g_game_state.f19A52 - p->f52;
    sp10.vz = g_game_state.f19A56 - p->f56;
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x2770) | 0x040F0000, arg0->f66, &p->mat, &sp10);
    sp10.vx += 0x320;
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x2710) | 0x040F0000, arg0->f66, &p->mat, &sp10);
    sp10.vx -= 0x320;
    sp10.vz -= 0x264;
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1F40) | 0x040F0000, arg0->f66, &p->mat, &sp10);
    sp10.vz += 0x4C8;
    sp10.vy = (s16)(sp10.vy + 0x100) - ((actor_rand_u8() & 0xFF) * 2);
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1F40) | 0x040F0000, arg0->f66, &p->mat, &sp10);
    sp10.vz = (s16)(sp10.vz - 0x364) + ((actor_rand_u8() & 0xFF) * 2);
    sp10.vy = (s16)(sp10.vy + 0x100) - ((actor_rand_u8() & 0xFF) * 2);
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1770) | 0x040F0000, arg0->f66, &p->mat, &sp10);
    sp10.vz = (s16)(sp10.vz + 0x100) - ((actor_rand_u8() & 0xFF) * 2);
    sp10.vy = (s16)(sp10.vy + 0x100) - ((actor_rand_u8() & 0xFF) * 2);
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1770) | 0x040F0000, arg0->f66, &p->mat, &sp10);
}

void birkin_g5_fx_explosive_hit(Work_u27 *arg0) {
    extern s32 actor_rand_u8(void);
    extern void esp_spawn_basic(s32, s32, void *, SVECTOR_u27 *);
    extern GState_u27 g_game_state;

    SVECTOR_u27 sv;
    Part_u27 *p;

    p = &arg0->parts[2];
    sv.vx = g_game_state.f19A4E - p->f4E;
    sv.vy = g_game_state.f19A52 - p->f52;
    sv.vz = g_game_state.f19A56 - p->f56;
    esp_spawn_basic(0x05042710, arg0->rot_y, p->f38, &sv);
    esp_spawn_basic(((actor_rand_u8() & 0xFF) << 2) | 0x040F1000, arg0->rot_y, p->f38, &sv);
}

void birkin_g5_fx_rocket_hit(Work_u28 *arg0) {
    extern s32 actor_rand_u8(void);
    extern void esp_spawn_basic(u32, s16, void *, SVECTOR *);

    SVECTOR sp10;
    u8 *p1;
    u8 *p2;

    p1 = arg0->f234;
    sp10.vx = 0x1091 - (actor_rand_u8() & 0xFF) * 2;
    sp10.vy = 0x934 - (actor_rand_u8() & 0xFF) * 2;
    sp10.vz = 0x100 - (actor_rand_u8() & 0xFF) * 2;
    p1 += 0x38;
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x2838) | 0x06000000, arg0->f66, p1, &sp10);
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1770) | 0x040F0000, arg0->f66, p1, &sp10);

    sp10.vx = 0x1091 - (actor_rand_u8() & 0xFF) * 2;
    sp10.vy = 0xEAC - (actor_rand_u8() & 0xFF) * 2;
    sp10.vz = 0x510 - (actor_rand_u8() & 0xFF) * 2;
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x2838) | 0x06000000, arg0->f66, p1, &sp10);

    sp10.vx = 0xD71 - (actor_rand_u8() & 0xFF) * 2;
    sp10.vy = 0xB28 - (actor_rand_u8() & 0xFF) * 2;
    sp10.vz = -0x450 - (actor_rand_u8() & 0xFF) * 2;
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x2838) | 0x06000000, arg0->f66, p1, &sp10);
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1770) | 0x040F0000, arg0->f66, p1, &sp10);

    sp10.vx = 0x6CD - (actor_rand_u8() & 0xFF) * 2;
    sp10.vy = 0x2F4 - (actor_rand_u8() & 0xFF) * 2;
    sp10.vz = 0xC4 - (actor_rand_u8() & 0xFF) * 2;
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x2838) | 0x06000000, arg0->f66, p1, &sp10);

    p2 = arg0->f234;
    sp10.vx = 0x6B8 - (actor_rand_u8() & 0xFF) * 2;
    sp10.vy = 0x2F4 - (actor_rand_u8() & 0xFF) * 2;
    sp10.vz = 0xC4 - (actor_rand_u8() & 0xFF) * 2;
    p2 += 0x1B0;
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1A28) | 0x06000000, arg0->f66, p2, &sp10);
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0xFA0) | 0x040F0000, arg0->f66, p2, &sp10);
}

void birkin_g5_damage_dispatch(Work_u1 *arg0, s32 arg1, s32 arg2) {
    extern GameState_u1 g_game_state;
    extern u32 actor_rand_u8(void);
    extern void esp_spawn_basic(u32, s32, void *, SVECTOR *);
    extern void gte_rot_matrix_yxz(SVECTOR *, MATRIX *);
    extern void gte_apply_matrix_sv_asm(MATRIX *, SVECTOR *, SVECTOR *);

    extern void sndmgr_queue_actor_sfx(s32, Work_u1 *);

    SVECTOR sv1;
    SVECTOR sv2;
    MATRIX mat;

    if (arg0->f04.b.b2 == 0) {
        s32 hit;
        s32 ang;

        sv1.vx = 0;
        sv1.vz = 0;
        sv1.vy = g_game_state.s18000.f1AE6;
        gte_rot_matrix_yxz(&sv1, &mat);
        sv1.vx = 0x1000;
        sv1.vy = 0;
        gte_apply_matrix_sv_asm(&mat, &sv1, &sv1);
        hit = 0;
        if (sv1.vx < -0x40 && arg0->f04.b.b1 != 0x10 && (arg0->f04.b.b1 < 9 || arg0->f04.b.b1 > 0xC)) {
            u32 r;
            s32 px = g_game_state.s18000.f1AA8.w - 0xC6F;
            sv2.vz = (sv1.vz * (arg0->f28.w - px)) / sv1.vx;
            sv2.vx = arg0->f28.h.lo + 0xC6F;
            sv2.vy = -0x578;
                if ((u8)(arg0->f26E % 3) == 0) {
                    sv1.vy = -0x2BC;
                }
                if ((u8)(arg0->f26E % 3) == 2) {
                    sv1.vy = -0x7D0;
                }
                sv2.vz += g_game_state.s18000.f1AB0.h.lo;
                if (sv2.vz >= -0x5013) {
                    sv2.vz = -0x5014;
                }
                if (sv2.vz < -0x6590) {
                    sv2.vz = -0x6590;
                }
                if (arg0->f04.b.b1 == 1) {
                    sv2.vz = g_game_state.s18000.f1CB4->f107E;
                }
                esp_spawn_basic(((actor_rand_u8() & 1) << 0x10) | (((actor_rand_u8() & 0xFF) * 8) + 0x1FA0), 0, &k_gte_identity_mtx, &sv2);
                sv2.vx += 0x1F4;
                sv2.vz -= (actor_rand_u8() & 0xFF) - 0x80;
                esp_spawn_basic(((actor_rand_u8() & 1) << 0x10) | (((actor_rand_u8() & 0xFF) * 4) + 0x1FA0), 0, &k_gte_identity_mtx, &sv2);
                if (sv2.vz < -0x57E4) {
                    if (sv2.vz >= -0x5DBF) {
                        hit = 1;
                    }
                }
        }
        ang = actor_atan2_xz(arg0->f28.h.lo, arg0->f30.h.lo, g_game_state.s18000.f1AA8.h.lo, g_game_state.s18000.f1AB0.h.lo);
        if (hit == 1) {
            sv2.vx = arg0->f142 + 0x1F4;
            sv2.vy = arg0->f146;
            sv2.vz = arg0->f14A;
            esp_spawn_basic(((actor_rand_u8() & 0xFF) * 8) + 0x1FA0, (s16)ang, &k_gte_identity_mtx, &sv2);
            sv1.vx += 0x1F4;
            esp_spawn_basic((((actor_rand_u8() & 0xFF) * 8) + 0x1FA0) | 0x10000, (s16)ang, &k_gte_identity_mtx, &sv2);
            if (arg0->f04.b.b1 != 1) {
                sndmgr_queue_actor_sfx(8, arg0);
            }
        }
        if (arg0->f04.b.b1 == 9 || arg0->f04.b.b1 == 0x11) {
            birkin_g5_fx_explosive_hit(arg0);
        }
        if (arg0->f04.b.b1 == 0xA) {
            birkin_g5_fx_flame_hit(arg0);
        }
        if (arg0->f04.b.b1 == 0xB) {
            birkin_g5_fx_acid_hit(arg0);
        }
        if (arg0->f04.b.b1 == 0xE) {
            birkin_g5_fx_rocket_hit(arg0);
        }
        if (k_birkin_g5_flinch_weight_tbl[arg0->f04.b.b1 - 1] >= 0xB) {
            arg0->f2C1 = 7;
        }
        if (arg0->f2C2 & 2) {
            arg0->f04.w = arg0->f298;
            if (arg0->f04.b.b0 == 1) {
                birkin_g5_ai_dispatch(arg0, arg1, arg2);
                return;
            }
        } else {
            arg0->f2BE += k_birkin_g5_flinch_weight_tbl[arg0->f04.b.b1 - 1];
            if (!(arg0->f2C2 & 1)) {
                arg0->f2C2 |= 1;
                arg0->f2BD = 0xF;
            }
            if (arg0->f2BE < 0xF) {
                arg0->f04.w = arg0->f298;
                birkin_g5_ai_dispatch(arg0, arg1, arg2);
                return;
            }
            arg0->f2BE = 0;
            arg0->f2BD = 0;
            arg0->f2C2 &= ~1;
        }
    }
    birkin_g5_damage_flinch(arg0, arg1, arg2);
}

void birkin_g5_damage_flinch(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_apply_local_vel_xz();
    extern s32 actor_extract_anim_root_delta();
    extern s32 skelanim_step_euler_keyframe();

    extern f32 sndmgr_queue_actor_sfx();

    (*(u16 *)((s8 *)(arg0) + (0x2C2))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x2C2))) | 2);
    switch ((*(u8 *)((s8 *)(arg0) + (6)))) {
    case 0:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x08001F00;
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        sndmgr_queue_actor_sfx(0xC, arg0);

    case 1:
        if ((*(u8 *)((s8 *)(arg0) + (0x1E9))) == 0xF) {
            sndmgr_queue_actor_sfx(9, arg0);
        }
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80) != 0) {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x01000000;
            (*(u16 *)((s8 *)(arg0) + (0x2C2))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x2C2))) & 0xFFFD);
        }
        actor_apply_local_vel_xz(arg0, 0);
        return;
    }
}

void birkin_g5_death_dispatch(BirkinG5Actor *arg0, s32 arg1, s32 arg2) {
    birkin_g5_death_collapse(arg0, arg1, arg2);
}

void birkin_g5_death_collapse(BirkinG5Actor *arg0, s32 arg1, s32 arg2) {
    extern u32 actor_rand_u8(void);
    extern s32 gte_apply_matrix_sv_asm();

    extern s32 esp_spawn_basic();
    extern void gte_rot_matrix_yxz(void *, void *);
    extern void pad_rumble_add_small(s32, s32);
    extern void pad_rumble_add_large(s32, s32, s32);
    extern s32 sndmgr_queue_actor_sfx();
    extern u32 camutil_bswap32(u32);
    extern s32 skelanim_step_euler_keyframe();
    extern GameState_u2 g_game_state;

    SVECTOR_u2 sp10;
    SVECTOR_u2 sp18;
    MATRIX sp20;
    u8 sp40[8];
    BirkinG5Part *p;
    s32 cnt;
    s32 tmp;
    s32 i;

    switch (arg0->state.parts.sub_state) {
    case 0: {
        s32 flag;
        sp18.vx = 0;
        sp18.vz = 0;
        sp18.vy = g_game_state.s18000.f1AE6;
        gte_rot_matrix_yxz(&sp18, &sp20);
        sp18.vx = 0x1000;
        sp18.vy = 0;
        gte_apply_matrix_sv_asm(&sp20, &sp18, &sp18);
        flag = 0;
        if (sp18.vx < -0x40) {
            u8 c = arg0->state.parts.dmg_type;
            if (c != 0x10 && (c < 9 || c >= 0xD)) {
                s32 px = g_game_state.s18000.f1AA8 - 0xC6F;
                s32 dz = (s32)(sp18.vz * (arg0->pos_x.w - px)) / sp18.vx;
                sp10.vz = dz;
                sp10.vx = arg0->pos_x.u.lo + 0xC6F;
                sp10.vy = -0x578;
                if ((u8)(arg0->hit_zone % 3U) == 0) {
                    sp18.vy = -0x2BC;
                }
                if ((u8)(arg0->hit_zone % 3U) == 2) {
                    sp18.vy = -0x7D0;
                }
                sp10.vz += (u16)g_game_state.s18000.f1AB0;
                if (sp10.vz >= -0x5013) {
                    sp10.vz = -0x5014;
                }
                if (sp10.vz < -0x6590) {
                    sp10.vz = -0x6590;
                }
                if (arg0->state.parts.dmg_type == 1) {
                    sp10.vz = ((BirkinG5Part *)g_game_state.s18000.f1CB4)[11].world_mtx.pos.pos_z_lo;
                }
                esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & 0xFF) * 8) + 0x1FA0), 0, &k_gte_identity_mtx, &sp10);
                sp10.vx += 0x1F4;
                sp10.vz = (u16)sp10.vz - ((actor_rand_u8() & 0xFF) - 0x80U);
                esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & 0xFF) * 4) + 0x1FA0), 0, &k_gte_identity_mtx, &sp10);
                if (sp10.vz < -0x57E4) {
                    if (sp10.vz >= -0x5DBF) {
                        flag = 1;
                    }
                }
            }
        }
        tmp = actor_atan2_xz(arg0->pos_x.s.lo, arg0->pos_z.s.lo, (s16)g_game_state.s18000.f1AA8, (s16)g_game_state.s18000.f1AB0);
        if (flag == 1) {
            sp10.vx = arg0->jaw_x.u.lo + 0x1F4;
            sp10.vy = arg0->jaw_y.u.lo;
            sp10.vz = arg0->jaw_z.u.lo;
            esp_spawn_basic(((actor_rand_u8() & 0xFF) * 8) + 0x1FA0, (s16)tmp, &k_gte_identity_mtx, &sp10);
            sp18.vx += 0x1F4;
            esp_spawn_basic((((actor_rand_u8() & 0xFF) * 8) + 0x1FA0) | 0x10000, (s16)tmp, &k_gte_identity_mtx, &sp10);
            if (arg0->state.parts.dmg_type != 1) {
                sndmgr_queue_actor_sfx(8, arg0);
            }
        }
        if (arg0->state.parts.dmg_type == 9 || arg0->state.parts.dmg_type == 0x11) {
            birkin_g5_fx_explosive_hit(arg0);
        }
        if (arg0->state.parts.dmg_type == 0xA) {
            birkin_g5_fx_flame_hit(arg0);
        }
        if (arg0->state.parts.dmg_type == 0xB) {
            birkin_g5_fx_acid_hit(arg0);
        }
        if (arg0->state.parts.dmg_type == 0xE) {
            birkin_g5_fx_rocket_hit(arg0);
        }
        arg0->rumble_timer = 0xF0;
        if (arg0->boss_flags & 2) {
            arg0->hp = 0;
            arg0->state.word = arg0->saved_state;
            arg0->boss_flags |= 4;
            if (arg0->state.parts.main_state == 1) {
                birkin_g5_ai_dispatch(arg0, arg1, arg2);
                return;
            }
            birkin_g5_damage_flinch(arg0, arg1, arg2);
            return;
        }
        arg0->hp = -1;
        arg0->anim.word = 0x06001F00;
        arg0->state.parts.sub_state = 1;
        arg0->event_flags |= 2;
        sndmgr_queue_actor_sfx(0xA, arg0);
        p = arg0->parts;
        arg0->invuln_flags |= 0x80;
        cnt = 7;
        do {
            esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & 0xFF) * 4) + 0x1FA0), arg0->yaw, p->world_mtx.raw, 0);
            p++;
        } while (--cnt != 0);
        arg0->jaw_state = 5;
        arg0->jaw_sub_state = 0;
        arg0->step_idx.u = 0;
        arg0->status_flags |= 2;
        sndmgr_queue_actor_sfx(0xD, arg0);
        pad_rumble_add_large(0xFA, 0xB4, 0);
        pad_rumble_add_ramp(0x96, 0xB4, 0, 0xFA);
        pad_rumble_add_ramp(0xA, 0xB4, 0xDC, 0x14);
        pad_rumble_add_ramp(0xA, 0xDC, 0xB4, 0x1E);
        pad_rumble_add_ramp(0xA, 0xB4, 0xDC, 0x28);
        pad_rumble_add_ramp(0xA, 0xDC, 0xB4, 0x32);
        pad_rumble_add_ramp(0xA, 0xB4, 0xDC, 0x41);
        pad_rumble_add_ramp(0xA, 0xDC, 0xB4, 0x4B);
        pad_rumble_add_ramp(0xA, 0xB4, 0xDC, 0xE6);
        pad_rumble_add_ramp(0xA, 0xDC, 0xB4, 0xF0);
    }
    case 1: {
        s32 idx;
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80) != 0) {
            arg0->state.parts.sub_state = 2;
            arg0->anim.word = 0x07001F00;
            arg0->timer_a.u = 0xFA;
        }
        idx = arg0->step_idx.s >> 4;
        if (idx < 3) {
            s32 next = idx + 1;
            s32 d0, d1, d2;
            sp10.vx = k_birkin_g5_death_path_pts[idx].vx;
            sp10.vy = k_birkin_g5_death_path_pts[idx].vy;
            sp10.vz = k_birkin_g5_death_path_pts[idx].vz;
            sp18.vx = k_birkin_g5_death_path_pts[next].vx - k_birkin_g5_death_path_pts[idx].vx;
            sp18.vy = k_birkin_g5_death_path_pts[next].vy - k_birkin_g5_death_path_pts[idx].vy;
            sp18.vz = k_birkin_g5_death_path_pts[next].vz - k_birkin_g5_death_path_pts[idx].vz;
            d0 = sp18.vx / 16;
            sp18.vx = (arg0->step_idx.u & 0xF) * d0;
            d1 = sp18.vy / 16;
            sp18.vy = (arg0->step_idx.u & 0xF) * d1;
            d2 = sp18.vz / 16;
            sp18.vz = (arg0->step_idx.u & 0xF) * d2;
            sp10.vx += sp18.vx;
            sp10.vy += sp18.vy;
            sp10.vz += sp18.vz;
            p = arg0->parts;
            esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & 0xFF) * 8) + 0x1FA0), arg0->yaw, p[2].world_mtx.raw, &sp10);
            arg0->step_idx.u += 1;
        }
        if (arg0->anim.parts.frame == 0x3C) {
            arg0->step_idx.u = 0;
        }
        if (!(arg0->anim.parts.frame & 3)) {
            u8 n;
            cnt = 4;
            i = 0;
            n = 0;
            do {
                if (!((arg0->tentacle_busy_mask >> i) & 1) && !((arg0->tentacle_busy_mask >> (i + 4)) & 1)) {
                    sp40[n] = i;
                    n++;
                }
                i++;
            } while (--cnt != 0);
            if (n != 0) {
                birkin_g5_command_tentacle(sp40[(actor_rand_u8() & 0xFF) % n], 0xE01);
                pad_rumble_add_small(3, 0);
                pad_rumble_add_large(0xF, 0xFA, 0);
            }
        }
        break;
    }
    case 2:
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80) != 0) {
            arg0->anim.word = 0x06001F00;
            if (!(actor_rand_u8() & 3)) {
                arg0->anim.word = 0x08001F00;
            }
        }
        arg0->timer_a.s -= 1;
        if (arg0->timer_a.s == -1) {
            BirkinG5Part *base;
            arg0->state.parts.sub_state = 3;
            arg0->boss_flags |= 8;
            birkin_g5_set_eye_target(0, 0, 0);
            birkin_g5_set_eye_target(1, 0, 0);
            base = arg0->parts;
            base[2].flags |= 0x400;
            p = &base[2];
            p->scale_x = 0x1000;
            p->scale_y = 0x1000;
            p->scale_z = 0x1000;
            arg0->anim.word = 0x0A001F00;
            pad_rumble_add_large(5, 0xC8, 0);
            pad_rumble_add_ramp(0xC8, 0xC8, 0, 5);
            pad_rumble_add_small(3, 0);
            pad_rumble_add_small(3, 5);
            pad_rumble_add_small(2, 0xF);
            pad_rumble_add_small(3, 0x3C);
            pad_rumble_add_small(3, 0x41);
            pad_rumble_add_small(2, 0x4B);
            pad_rumble_add_small(3, 0x5A);
            pad_rumble_add_small(3, 0x5F);
            pad_rumble_add_small(2, 0x69);
            pad_rumble_add_small(2, 0x6E);
            pad_rumble_add_small(2, 0x73);
            pad_rumble_add_small(1, 0x78);
        }
        if (!(arg0->anim.parts.frame & 3)) {
            u8 n;
            cnt = 4;
            i = 0;
            n = 0;
            do {
                if (!((arg0->tentacle_busy_mask >> i) & 1) && !((arg0->tentacle_busy_mask >> (i + 4)) & 1)) {
                    sp40[n] = i;
                    n++;
                }
                i++;
            } while (--cnt != 0);
            if (n != 0) {
                birkin_g5_command_tentacle(sp40[(actor_rand_u8() & 0xFF) % n], 0xE01);
                pad_rumble_add_small(3, 0);
                pad_rumble_add_large(0xF, 0xFA, 0);
            }
        }
        break;
    case 3:
        if (!(arg0->timer_a.u & 1)) {
            arg0->state.parts.sub_state += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80);
        }
    case 4: {
        s16 val;
        s32 y;
        arg0->timer_a.s += 1;
        if (arg0->timer_a.u & 1) {
            p = arg0->parts;
            if ((p->tint_rgb & 0xFF) != 0x30) {
                p->tint_rgb -= 1;
            }
            if ((p->tint_rgb & 0xFF00) != 0x3000) {
                p->tint_rgb -= 0x100;
            }
            if ((p->tint_rgb & 0xFF0000) != 0x400000) {
                p->tint_rgb -= 0x10000;
            }
            p->tint_rgba = camutil_bswap32(p->tint_rgb) | 0xFF;
            p = &arg0->parts[2];
            if ((p->tint_rgb & 0xFF) != 0x30) {
                p->tint_rgb -= 1;
            }
            if ((p->tint_rgb & 0xFF00) != 0x3000) {
                p->tint_rgb -= 0x100;
            }
            if ((p->tint_rgb & 0xFF0000) != 0x400000) {
                p->tint_rgb -= 0x10000;
            }
            p->tint_rgba = camutil_bswap32(p->tint_rgb) | 0xFF;
        }
        p = &arg0->parts[2];
        val = p->morph->collapse_w;
        tmp = 0x10;
        if (val >= 0xC01) {
            tmp = 4;
        } else if (val >= 0x801) {
            tmp = 8;
        } else if (val >= 0x401) {
            tmp = 0xC;
        }
        p->morph->collapse_w += tmp;
        if (p->morph->collapse_w >= 0x1001) {
            arg0->state.parts.sub_state = 5;
        }
        y = 0x1194 - ((s32)(p->morph->collapse_w * 0xB86) / 4096);
        p->trans_y = y;
        arg0->pos_y = 0x1194 - y;
        break;
    }
    case 5:
        break;
    }
}

void birkin_g5_attack_dispatch(void *arg0) {
    ((s32 (*)()) (&k_birkin_g5_attack_pl_hit_tbl)[(*(u8 *)((s8 *)(arg0) + (5)))])();
}

void birkin_g5_attack_noop(void) {

}

void birkin_g5_corpse_noop(void) {

}

void birkin_g5_player_hit_dispatch(void *arg0) {
    ((s32 (*)()) (&k_birkin_g5_attack_pl_hit_tbl)[(*(u8 *)((s8 *)(arg0) + (5)))])();
}

void birkin_g5_player_hit_noop(void) {

}

void birkin_g5_player_hit_alt_noop(void) {

}

void birkin_g5_player_dead_dispatch(void *arg0) {
    ((s32 (*)()) (&k_birkin_g5_pl_dead_tbl)[(*(u8 *)((s8 *)(arg0) + (5)))])();
}

void birkin_g5_player_dead_devour(Work_u2 *arg0, s32 arg1, s32 arg2) {
    extern void actor_apply_grapple_offset(void *, s32, s32, s32);

    extern s32 skelanim_step_euler_keyframe(void *, s32, s32, s32);
    extern GlobalC76B0_u2 g_game_state;

    s32 pad[2];

    switch (arg0->f6) {
    case 0:
        arg0->f1E8 = 0x700;
        arg0->f6 = 1;
        g_game_state.f19A5C |= 0x40;
        arg0->f25C = 1;
        arg0->f26F |= 0x80;
        sndmgr_queue_sfx_3d(0x04010001, &arg0->f28);
    case 1:
        arg0->f28 += (arg0->f200 - arg0->f28) >> 1;
        arg0->f30 += (arg0->f204 - arg0->f30) >> 1;
        actor_turn_toward_yaw(arg0, arg0->f1F6, 0x100);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        if (*((u8 *)arg0 + 0x1E9) == 8) {
            arg0->f6 = 2;
            arg0->f66 = arg0->f1F6;
            sndmgr_queue_sfx_3d(0x04010001, &arg0->f28);
        }
        break;
    case 2:
        g_game_state.f19AE6 += 0x800;
        actor_apply_grapple_offset(arg0, arg1, arg2, 0);
        g_game_state.f19AE6 -= 0x800;
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200) != 0) {
            arg0->f6 = 3;
        }
        break;
    }
}

s32 birkin_g5_init_morph(s32 arg0, s32 arg1) {
    return skin_alloc_joint_blend_bufs(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))), (s32) &g_birkin_g5_skin_joint_1, skin_alloc_joint_blend_bufs(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))), (s32) &g_birkin_g5_skin_joint_0, arg1));
}

void birkin_g5_step_morph(void *arg0) {
    extern s32 gte_rot_matrix_yxz();

    s32 pad[8];
    s32 temp_s0;
    s32 temp_s1;
    s32 temp_s1_2;

    temp_s1 = (s32)((unsigned char *)(arg0) + 0x14);
    temp_s0 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    gte_rot_matrix_yxz((unsigned char *)(arg0) + 0x64, temp_s1);
    temp_s1_2 = temp_s0 + 0x38;
    gte_comp_matrix_asm(temp_s1, temp_s0 + 8, temp_s1_2);
    gte_comp_matrix_asm(temp_s1_2, temp_s0 + 0x180, temp_s0 + 0x1B0);
    gte_comp_matrix_asm(temp_s1_2, temp_s0 + 0x2F8, temp_s0 + 0x328);
    gte_comp_matrix_asm(temp_s1_2, temp_s0 + 0x470, temp_s0 + 0x4A0);
    skin_blend_joint_vertices(arg0, temp_s0, &g_birkin_g5_skin_joint_0);
    skin_blend_joint_vertices(arg0, temp_s0, &g_birkin_g5_skin_joint_1);
    skin_submit_scaled_part_dl(arg0, temp_s0);
}

void birkin_g5_jaw_dispatch(void *arg0, void *arg1) {
    k_birkin_g5_jaw_state_tbl[(*(u8 *)((s8 *)(arg0) + (0x2B4)))](arg0, arg1);
    morph_anim_eval_verts_only(arg0, arg1, (*(s32 *)((s8 *)(arg1) + (0xB4))), (*(s32 *)((s8 *)(arg1) + (0x120))));
}

void birkin_g5_jaw_idle_chomp(Work_u12 *arg0, Arg1 *arg1) {
    extern u32 actor_rand_u8(void);
    extern s32 actor_calc_turn_step_xz(Work_u12 *, s32, s32, s32);

    extern void pl_apply_damage(s32, s32);
    extern GState_u2 g_game_state;

    switch (arg0->f2B5) {
    case 0:
        arg0->f2B5 = 1;
        arg0->f2B8 = (actor_rand_u8() & 0x1F) + 0xB4;
        arg0->f2BA = 6;
        arg0->f2B7 = 0;
    case 1:
        if (arg1->f120->f18 != 0) {
            arg1->f120->f18 >>= 1;
        }
        arg1->f120->f0C += arg0->f2BA;
        if (arg0->f2BA < 0xA2 && arg0->f2B7 == 0) {
            arg0->f2BA += 6;
            if (arg0->f2BA >= 0xA2) {
                arg0->f2B7 = 1;
                arg0->f2BA = 0xA2;
            }
        }
        if (arg1->f120->f0C > 8000) {
            arg0->f2BA -= 6;
            if (arg0->f2BA < 0) {
                arg0->f2B5 = 2;
                arg0->f2BA = 8;
                arg0->f2B7 = 0;
            }
        }
        break;
    case 2:
        arg1->f120->f0C -= arg0->f2BA;
        if (arg0->f2BA < 0xC0 && arg0->f2B7 == 0) {
            arg0->f2BA += 8;
            if (arg0->f2BA >= 0xC0) {
                arg0->f2B7 = 1;
                arg0->f2BA = 0xC0;
            }
        }
        if (arg1->f120->f0C < -0x224) {
            arg0->f2BA -= 8;
            if (arg0->f2BA < 0) {
                arg0->f2B5 = 1;
                arg0->f2BA = 6;
                arg0->f2B7 = 0;
            }
        }
        break;
    default:
        return;
    }

    if (arg0->f28C < 0x1770U && arg0->f2C5 == 0 &&
        actor_calc_turn_step_xz(arg0, g_game_state.f19AA8, g_game_state.f19AB0, 0x80) == 0 &&
        g_game_state.f19CEF == 0 && !(arg0->f2C2 & 4)) {
        arg0->f2B4 = 1;
        arg0->f2B5 = 0;
        if (g_game_state.f19C72 <= 0 && arg0->f1F2 >= 0) {
            arg0->f04 = 0x01040000;
            pl_apply_damage(0x1F4, 0);
            g_game_state.f19CEF |= 0x80;
            arg0->f2B4 = 4;
            arg0->f2B5 = 0;
            g_game_state.f19A3C |= 0x100;
        }
    }
}

void birkin_g5_jaw_bite_lunge(BirkinG5Actor *arg0, BirkinG5Part *arg1) {
    extern u32 actor_rand_u8(void);

    extern s32 esp_spawn_basic();
    extern s32 pad_rumble_add_small();
    extern s32 pad_rumble_add_large();
    extern s32 pl_apply_damage();
    extern s32 sndmgr_queue_actor_sfx();
    extern GameState_u13 g_game_state;

    SVECTOR_u2 sp10;

    switch (arg0->jaw_sub_state) {
    case 0:
        arg0->jaw_sub_state = 1;
        arg0->jaw_speed.u = 0;
        arg0->jaw_hold_timer.u = 0;
        arg0->bite_blood_timer.s = 0;
    case 1:
        if (arg1->morph->jaw_lunge_w.s != 0) {
            arg1->morph->jaw_lunge_w.s >>= 1;
        }
        arg1->morph->jaw_open_w -= arg0->jaw_speed.s;
        if (arg1->morph->jaw_open_w < -0xFD0) {
            arg0->jaw_sub_state = 2;
        }
        arg1->morph->jaw_lunge_w.s += arg0->jaw_speed.s >> 1;
        arg0->jaw_speed.u += 0x20;
        break;
    case 2:
        arg1->morph->jaw_open_w += arg0->jaw_speed.s;
        if (arg1->morph->jaw_open_w > 0) {
            arg1->morph->jaw_open_w = 0;
        }
        arg1->morph->jaw_lunge_w.s += arg0->jaw_speed.s;
        if (arg1->morph->jaw_lunge_w.s >= 0x15C5) {
            arg0->jaw_sub_state = 3;
            arg0->jaw_hold_timer.u = 0xF;
            sndmgr_queue_actor_sfx(6, arg0);
        }
        arg0->pos_x.w += arg0->jaw_speed.s >> 3;
        if (arg0->pos_x.w >= 0x2EE1) {
            arg0->pos_x.w -= arg0->jaw_speed.s >> 3;
        }
        if ((arg0->jaw_speed.s >> 3) >= 0xB) {
            arg0->rumble_timer = 4;
        }
        arg0->jaw_reach += 0x1F4;
        if (arg0->jaw_reach >= 0xE75) {
            arg0->jaw_reach = 0xE74;
        }
        arg0->jaw_x.w += 0x384;
        if (actor_within_xz_dist(&arg0->jaw_x.w, &g_player_pos, 0x5DC) != 0 &&
            (g_game_state.s18000.f1CEF == 0 ||
             (arg0->bite_blood_timer.s == 0 && g_game_state.s18000.f1C72 >= 0 &&
              g_game_state.s18000.f1A84 == 5 && g_game_state.s18000.f1A85 < 2))) {
            pl_apply_damage(0x28, 1);
            if ((((u32)arg1) << 1) & 1U) {
                pad_rumble_add_small(0, (s32)arg1);
            }
            g_player_state_word = 0x02020000;
            g_game_state.s18000.f1CD0 = arg0;
            g_game_state.s18000.f1CEF |= 0x80;
            arg0->bite_blood_timer.s = 0xA;
            sndmgr_queue_actor_sfx(0xE, arg0);
            pad_rumble_add_small(8, 0);
            pad_rumble_add_large(0xA, 0xFA, 4);
        }
        arg0->jaw_x.w -= 0x384;
        arg0->jaw_speed.u += 0x100;
        break;
    case 3:
        if (--arg0->jaw_hold_timer.s == -1) {
            arg0->jaw_sub_state = 4;
        }
        arg1->morph->jaw_lunge_w.s = (arg1->morph->jaw_lunge_w.u + 0x40) - ((arg0->jaw_hold_timer.u & 1) << 8);
        break;
    case 4:
        arg1->morph->jaw_lunge_w.s -= 0x40;
        arg0->jaw_x.w += 0x384;
        if (actor_within_xz_dist(&arg0->jaw_x.w, &g_player_pos, 0xBB8) != 0) {
            arg1->morph->jaw_lunge_w.s -= 0x20;
        }
        arg0->jaw_x.w -= 0x384;
        if (arg1->morph->jaw_lunge_w.s < 0) {
            arg1->morph->jaw_lunge_w.s = 0;
            arg0->jaw_state = 0;
            arg0->jaw_sub_state = 0;
            arg0->jaw_cooldown = 5;
        }
        arg0->jaw_reach -= 0xF;
        if (arg0->jaw_reach < 0x898) {
            arg0->jaw_reach = 0x898;
        }
        break;
    }
    if (arg0->bite_blood_timer.s != 0) {
        BirkinG5Part *p1 = arg0->parts;
        BirkinG5Part *p2;
        arg0->bite_blood_timer.u -= 1;
        sp10.vx = 0x4B0;
        sp10.vy = ((actor_rand_u8() & 0xFF) * 2) + 0x38;
        sp10.vz = (actor_rand_u8() & 0xFF) + 0x80;
        esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & 0xFF) * 4) + 0x2770), arg0->yaw, p1[4].world_mtx.raw, &sp10);
        sp10.vx = 0x578;
        sp10.vy = ((actor_rand_u8() & 0xFF) * 2) + 0x38;
        sp10.vz = (actor_rand_u8() & 0xFF) + 0x80;
        esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & 0xFF) * 4) + 0x2770), arg0->yaw, p1[4].world_mtx.raw, &sp10);
        p2 = (BirkinG5Part *)g_game_state.s18000.f1CB4;
        sp10.vx = 0x100 - ((actor_rand_u8() & 0xFF) * 2);
        sp10.vy = 0;
        sp10.vz = 0x100 - ((actor_rand_u8() & 0xFF) * 2);
        esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & 0xFF) * 4) + 0x17D0), 0, p2->world_mtx.raw, &sp10);
    }
}

void birkin_g5_jaw_recoil(void *arg0, void *arg1) {
    u8 temp_v1;
    void *temp_a0;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (0x2B5)));
    switch (temp_v1) {
    case 0:
        (*(u8 *)((s8 *)(arg0) + (0x2B5))) = 1U;
        (*(u16 *)((s8 *)(arg0) + (0x2B8))) = 0x24U;
        (*(u8 *)((s8 *)(arg0) + (0x2B7))) = 0xAU;
        (*(u8 *)((s8 *)(arg0) + (0x2BC))) = 0xAU;
        (*(s16 *)((s8 *)(arg0) + (0x2BA))) = 1;
    case 1:
        temp_a0 = (*(s32 **)((s8 *)(arg1) + (0x120)));
        (*(u16 *)((s8 *)(temp_a0) + (0x10))) += (*(u16 *)((s8 *)(arg0) + (0x2B8)));
        (*(u16 *)((s8 *)(arg0) + (0x2B8))) -= (*(s16 *)((s8 *)(arg0) + (0x2BA))) * 4;
        if (--(*(s8 *)((s8 *)(arg0) + (0x2B7))) == -1) {
            (*(s8 *)((s8 *)(arg0) + (0x2B7))) = (*(u8 *)((s8 *)(arg0) + (0x2BC)));
            (*(u8 *)((s8 *)(arg0) + (0x2BC))) -= 1;
            (*(s16 *)((s8 *)(arg0) + (0x2BA))) *= -1;
            if ((*(s8 *)((s8 *)(arg0) + (0x2B7))) == 0) {
                (*(s8 *)((s8 *)(arg0) + (0x2B4))) = 0;
                (*(u8 *)((s8 *)(arg0) + (0x2B5))) = 0U;
            }
        }
        break;
    }
}

void birkin_g5_jaw_intro_roar(Work_u15 *arg0, Work2 *arg1) {
    extern u32 actor_rand_u8(void);

    switch (arg0->f2B4.f1) {
    case 0:
        arg0->f2B4.f1 = 1;
        arg0->f2B4.f4 = (actor_rand_u8() & 0x1F) + 0x1E;
        arg0->f2B4.f6 = 6;
        arg0->f2B4.f3 = 0;
    case 1:
        if (arg1->f120->f18 != 0) {
            arg1->f120->f18 >>= 1;
        }
        arg1->f120->fC += arg0->f2B4.f6;
        if (arg0->f2B4.f6 < 0xA2 && arg0->f2B4.f3 == 0) {
            arg0->f2B4.f6 += 6;
            if (arg0->f2B4.f6 >= 0xA2) {
                arg0->f2B4.f3 = 1;
                arg0->f2B4.f6 = 0xA2;
            }
        }
        if (arg1->f120->fC >= 0x2135) {
            arg0->f2B4.f6 -= 6;
            if (arg0->f2B4.f6 < 0) {
                arg0->f2B4.f1 = 2;
                arg0->f2B4.f6 = 8;
                arg0->f2B4.f3 = 0;
            }
        }
        break;
    case 2:
        arg1->f120->fC -= arg0->f2B4.f6;
        if (arg0->f2B4.f6 < 0xC0 && arg0->f2B4.f3 == 0) {
            arg0->f2B4.f6 += 8;
            if (arg0->f2B4.f6 >= 0xC0) {
                arg0->f2B4.f3 = 1;
                arg0->f2B4.f6 = 0xC0;
            }
        }
        if (arg1->f120->fC < -0x418) {
            arg0->f2B4.f6 -= 8;
            if (arg0->f2B4.f6 < 0) {
                arg0->f2B4.f1 = 1;
                arg0->f2B4.f6 = 6;
                arg0->f2B4.f3 = 0;
            }
        }
        if ((u16)(arg1->f120->fC - 1) < 0x7FFU) {
            arg0->f2B4.f1 = 6;
        }
        if (arg0->f2B4.f4 != 0) {
            arg0->f2B4.f4--;
        }
        break;
    case 3:
        arg0->f2B4.f3 = (actor_rand_u8() & 3) + 7;
        arg0->f2B4.f1 = 4;
        arg0->f2B4.f6 = 0;
    case 4:
        arg1->f120->fC -= 0x858;
        if (--arg0->f2B4.f6 == -1) {
            arg0->f2B4.f6 = 2;
            arg0->f2B4.f1 = 5;
        }
        break;
    case 5:
        {
            Sub2B4 *p = &arg0->f2B4;
            arg1->f120->fC += 0x2C8;
            if ((p->f6 = arg0->f2B4.f6 - 1) == -1) {
                arg0->f2B4.f1 = 4;
                arg0->f2B4.f6 = 0;
                if ((p->f3 = arg0->f2B4.f3 - 1) == -1) {
                    arg0->f2B4.f1 = 0;
                }
            }
        }
        break;
    case 6:
        arg0->f2B4.f8 = 0;
        arg0->f2B4.f1 = 7;
    case 7:
        arg1->f120->fC = 0x1F40 - k_birkin_g5_jaw_roar_curve[arg0->f2B4.f8] * 0x18;
        if (++arg0->f2B4.f8 == 0x6E) {
            arg0->f2B4.f1 = 6;
        }
        break;
    }
}

void birkin_g5_jaw_devour_chew(EnemyWork *arg0, Arg1Work *arg1) {
    extern u32 actor_rand_u8(void);

    extern void esp_spawn_basic(s32, s16, u8 *, SVec *);
    extern void pad_rumble_add_small(s32, s32);
    extern void pad_rumble_add_large(s32, s32, s32);
    extern void sndmgr_queue_actor_sfx(s32, void *);

    SVec sv;
    u8 *p234;

    switch (arg0->f2B5) {
    case 0:
        arg0->f2B5 = 1;
        arg0->f2B8 = 0;
        arg0->f2BA = 0;
        arg0->f2B7 = 0;
        pad_rumble_add_small(0x1E, 0);
        pad_rumble_add_large(0x23, 0xFA, 0xF);
    case 1:
        if (arg1->f120->f18 != 0) {
            arg1->f120->f18 >>= 1;
            arg0->f2B8 = 0x400;
        }
        arg1->f120->f0C -= arg0->f2B8;
        if (arg1->f120->f0C < -0xFD0) {
            arg0->f2B5 = 2;
        }
        arg0->f2B8 += 0x20;
        break;
    case 2:
        arg1->f120->f0C += arg0->f2B8;
        if (arg1->f120->f0C >= 0x2711) {
            arg0->f2B5 = 3;
            arg0->f2B7 = (actor_rand_u8() & 0x3F) + 0x40;
            arg0->f2B8 = 0;
            arg0->f2BA = (actor_rand_u8() & 0xFF) + ((actor_rand_u8() & 0xFF) << 1) + ((actor_rand_u8() & 0xFF) << 2) + ((actor_rand_u8() & 0xFF) << 3) + ((actor_rand_u8() & 0xFF) << 4);
            sndmgr_queue_actor_sfx((actor_rand_u8() & 1) ? 6 : 0xE, arg0);
            p234 = arg0->f234;
            sv.x = 0;
            sv.y = 0x100 - ((actor_rand_u8() & 0xFF) << 1);
            sv.z = 0x100 - ((actor_rand_u8() & 0xFF) << 1);
            p234 += 0x618;
            esp_spawn_basic(((actor_rand_u8() & 0xFF) << 2) + 0x1FA0, arg0->f66, p234, &sv);
            sv.x = 0;
            sv.y = 0x100 - ((actor_rand_u8() & 0xFF) << 1);
            sv.z = 0x100 - ((actor_rand_u8() & 0xFF) << 1);
            esp_spawn_basic((((actor_rand_u8() & 0xFF) << 2) + 0x1FA0) | 0x10000, arg0->f66, p234, &sv);
            pad_rumble_add_small((actor_rand_u8() & 3) + 2, actor_rand_u8() & 3);
            pad_rumble_add_large((actor_rand_u8() & 3) + 3, 0xFA, actor_rand_u8() & 3);
        }
        break;
    case 3:
        arg1->f120->f0C -= arg0->f2B8;
        if (arg1->f120->f0C < arg0->f2BA) {
            arg0->f2B5 = 2;
            arg0->f2B8 = ((actor_rand_u8() & 0xFF) << 2) + 0x800;
        }
        arg0->f2B8 += (s8)arg0->f2B7;
        break;
    }
}

void birkin_g5_jaw_death_thrash(Work_u17 *arg0, Work2_u17 *arg1) {
    extern u32 actor_rand_u8(void);

    extern void esp_spawn_basic(s32, s32, void *, SVECTOR_u2 *);

    SVECTOR_u2 sv;
    s32 s4;
    u32 r1;
    u32 r2;
    u8 *p;

    switch (arg0->f2B5) {
    case 0:
        arg0->f2B5 = 1;
        arg0->f2B8 = 0;
        arg0->f2BA = 0;
        arg0->f2B7 = 0;
    case 1:
        if (arg1->f120->f18 != 0) {
            arg1->f120->f18 >>= 1;
        }
        arg1->f120->fC -= arg0->f2B8;
        if (arg1->f120->fC < -0xFD0) {
            arg0->f2B5 = 2;
        }
        arg0->f2B8 += 0x20;
        break;
    case 2:
        arg1->f120->fC += 0x20 + ((s32)((actor_rand_u8() & 0xFF) << 2) * (1 - ((arg0->f2BA & 1) << 1)));
        if (arg1->f120->fC > 0x1F40) {
            arg1->f120->fC = 0x1F40;
        }
        if (arg1->f120->fC < -0x1388) {
            arg1->f120->fC = -0x1388;
        }
        if (++arg0->f2BA > 300) {
            arg0->f2B5 = 3;
        }
        s4 = 0x1FA0;
        if (arg0->f2BA > 150) {
            s4 = 0x17D0;
        }
        if (arg0->f2BA > 250) {
            s4 = 0xFD0;
        }
        if (arg0->f2BA & 1) {
            p = arg0->f234;
            sv.vx = 0x80 - (actor_rand_u8() & 0xFF);
            sv.vy = 0x80 - (actor_rand_u8() & 0xFF);
            sv.vz = 0x80 - (actor_rand_u8() & 0xFF);
            r1 = actor_rand_u8();
            r2 = actor_rand_u8();
            esp_spawn_basic((((r1 & 1) + (r2 & 0x10)) << 16) | (s4 + ((actor_rand_u8() & 0xFF) << 2)), arg0->f66, p + 0x618, &sv);
        }
        break;
    case 3:
        arg1->f120->fC += 0x40;
        if (arg1->f120->fC > 12000) {
            arg0->f2B5 = 4;
        }
        break;
    case 4:
        arg1->f120->fC -= 0x80;
        if (arg1->f120->fC < 0) {
            arg0->f2B5 = 5;
        }
        break;
    case 5:
        break;
    }
}

void birkin_g5_command_all_tentacles(s32 arg0) {
    extern s32 camutil_bswap32();
    extern S_800c76b0 g_game_state;

    S_800c76b0 *g = &g_game_state;
    s32 temp_v0;

    temp_v0 = camutil_bswap32(arg0);
    g->unk19D44[1] = temp_v0;
    g->unk19D48[1] = temp_v0;
    g->unk19D4C[1] = temp_v0;
    g->unk19D50[1] = temp_v0;
}

void birkin_g5_command_tentacle(s32 arg0, s32 arg1) {
    extern s32 camutil_bswap32();
    extern S_800c76b0_u19 g_game_state;

    void *p = g_game_state.f19D38[arg0 + 3];
    *(s32 *)((u8 *)p + 4) = camutil_bswap32(arg1);
}

void birkin_g5_update_rumble(void *arg0) {
    extern s32 pad_rumble_add_large();
    extern GlobalC76B0_u20 g_game_state;

    *(u8 *)((s8 *)arg0 + 0x2BF) &= 0xFE;
    *(u8 *)((s8 *)arg0 + 0x2C0) &= 0xFE;
    if (*(u8 *)((s8 *)arg0 + 0x2C1) != 0) {
        *(u8 *)((s8 *)arg0 + 0x2C1) -= 1;
        *(u8 *)((s8 *)arg0 + 0x2BF) |= 1;
        pad_rumble_add_large(3, 0x64, 0);
        pad_rumble_add_ramp(0x14, 0x64, 0, 3);
    }
    if (*(s16 *)((s8 *)arg0 + 0x1E0) >= 0x79) {
        *(u8 *)((s8 *)arg0 + 0x2C0) |= 1;
        pad_rumble_add_large(3, 0x96, 0);
        pad_rumble_add_ramp(0x1E, 0x96, 0, 3);
    }
    if (*(s16 *)((s8 *)arg0 + 0x1E0) >= 0x15) {
        *(u8 *)((s8 *)arg0 + 0x2BF) |= 1;
        pad_rumble_add_large(3, 0x64, 0);
        pad_rumble_add_ramp(0x14, 0x64, 0, 3);
    }
    if (*(u8 *)((s8 *)arg0 + 0x2BF) == 0) {
        g_game_state.unk_19A5C &= ~8;
    } else {
        g_game_state.unk_19A5C |= 8;
    }
    if (*(u8 *)((s8 *)arg0 + 0x2C0) == 0) {
        g_game_state.unk_19A5C &= ~4;
    } else {
        g_game_state.unk_19A5C |= 4;
    }
}

void birkin_g5_set_eye_target(u8 arg0, s32 arg1, s32 arg2) {
    extern u8 g_birkin_g5_eye_uv_states;

    void *temp_v1;

    temp_v1 = (arg0 * 0x1C) + &g_birkin_g5_eye_uv_states;
    (*(s8 *)((s8 *)(temp_v1) + (2))) = arg1;
    (*(s8 *)((s8 *)(temp_v1) + (3))) = arg2;
}

static inline s32 my_abs(s32 x) {
    return x < 0 ? -x : x;
}

void birkin_g5_update_eye_uv(Work32_u2 *arg0, u8 arg1) {
    extern Item32 g_birkin_g5_eye_uv_states[];

    Item32 *p = &g_birkin_g5_eye_uv_states[arg1];
    s16 old08 = p->f08;
    s16 old0A = p->f0A;
    Part32_u2 *part = &arg0->parts[p->f14];
    s16 dx;
    s16 dy;

    if (p->f00 > p->f02) {
        p->f08 = -1;
    }
    if (p->f00 < p->f02) {
        p->f08 = 1;
    }
    if (p->f01 > p->f03) {
        p->f0A = -1;
    }
    if (p->f01 < p->f03) {
        p->f0A = 1;
    }
    if (-p->f08 == old08) {
        p->f04 = (p->f04 * 2) / 3;
    }
    if (-p->f0A == old0A) {
        p->f06 = (p->f06 * 2) / 3;
    }
    if (p->f00 == p->f02) {
        if (my_abs(p->f04) < 3) {
            p->f00 = p->f02;
            p->f08 = 0;
            p->f04 = 0;
        }
    }
    if (p->f01 == p->f03) {
        if (my_abs(p->f06) < 3) {
            p->f01 = p->f03;
            p->f0A = 0;
            p->f06 = 0;
        }
    }
    { u8 t = p->f00; old08 = (s8)t; old0A = p->f01; p->f04 += p->f08; p->f06 += p->f0A; p->f00 = t + p->f04; }
    p->f01 += p->f06;
    if (p->f00 > p->f15) {
        p->f00 = p->f15;
    }
    if (p->f00 < p->f16) {
        p->f00 = p->f16;
    }
    if (p->f01 > p->f17) {
        p->f01 = p->f17;
    }
    if (p->f01 < p->f18) {
        p->f01 = p->f18;
    }
    dx = p->f00 - old08;
    dy = p->f01 - old0A;
    actor_scroll_part_tex_uv(part, dy, dx, g_em_eyeball_tex_slot);
}

void birkin_g5_spawn_dying_blood(Work_u23 *arg0) {
    extern u32 actor_rand_u8(void);

    extern void esp_spawn_basic(s32, s32, void *, SVECTOR_u23 *);

    SVECTOR_u23 sv;
    Part_u2_2 *p;

    if (!(arg0->f2C2 & 4)) {
        return;
    }
    if (!(arg0->f2C2 & 2)) {
        return;
    }
    sv.vx = 0x80 - (actor_rand_u8() & 0xFF);
    sv.vy = 0x80 - (actor_rand_u8() & 0xFF);
    sv.vz = 0x80 - (actor_rand_u8() & 0xFF);
    if ((arg0->f1E9 & 7) == 0) {
        p = arg0->f234;
        esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & 0xFF) * 4) + 0x1FA0),
                      arg0->f66, p[0].f38, &sv);
        p = arg0->f234;
        esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & 0xFF) * 4) + 0x1FA0),
                      arg0->f66, p[4].f38, &sv);
        p = arg0->f234;
        esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & 0xFF) * 4) + 0x1FA0),
                      arg0->f66, p[5].f38, &sv);
    }
    if ((arg0->f1E9 & 7) == 4) {
        p = arg0->f234;
        esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & 0xFF) * 4) + 0x1FA0),
                      arg0->f66, p[6].f38, &sv);
        p = arg0->f234;
        sv.vx += 0x4B0;
        sv.vy += 0x190;
        esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & 0xFF) * 4) + 0x1FA0),
                      arg0->f66, p[1].f38, &sv);
    }
}

/* Merged Pure-C TU: ovl33/ovl33_mod_02 (3 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

typedef struct {
    u32 f00;
    u8 pad04[0x120];
    s16 f124;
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
    u8 pad34[0x30];
    s16 f64;
    s16 f66;
    s16 f68;
    u8 pad6A[0x17E];
    u32 f1E8;
    u8 pad1EC[0x8];
    s16 f1F4;
    u8 pad1F6[0x3E];
    Part *f234;
    u8 pad238[0x7C];
    u8 f2B4;
    u8 f2B5;
    u8 pad2B6[0x8];
    u8 f2BE;
} Work;
typedef struct {
    u8 b[4];
} Arr4;
typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR;
typedef struct {
    u8 pad00[6];
    u16 f06;
    u16 f08;
    u16 f0A;
} InitRot;
typedef struct {
    u32 f00;
    u8 pad04[0x4A];
    u16 f4E;
    u8 pad50[2];
    s16 f52;
    u8 pad54[2];
    s16 f56;
    u8 pad58[4];
    s16 f5C;
    u8 pad5E[0xC6];
    s16 f124;
    u8 pad126[0x52];
} Part_u2;
typedef struct {
    u8 pad00[6];
    u8 f06;
    u8 pad07[0x21];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x30];
    u16 f64;
    u16 f66;
    s16 f68;
    u8 pad6A[0x17E];
    s32 f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    s16 f1F6;
    u8 pad1F8[0xE];
    s8 f206;
    u8 pad207[0x2D];
    Part_u2 *f234;
    u8 pad238[0x4C];
    s32 f284;
    u8 pad288[0x2C];
    u8 f2B4;
    s8 f2B5;
    s16 f2B6;
    u16 f2B8;
    u16 f2BA;
    u8 pad2BC[2];
    s8 f2BE;
} Work_u2;
typedef struct {
    u8 pad00[6];
    u8 f06;
    u8 pad07[0x5D];
    s16 f64;
    s16 f66;
    s16 f68;
    u8 pad6A[0x17E];
    u32 f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    u8 pad1F6[0x3E];
    Part *f234;
    u8 pad238[0x7C];
    u8 f2B4;
    s8 f2B5;
} EnemyWork;
typedef struct {
    s16 f0;
    s16 f2;
    s16 f4;
    s16 pad[3];
} PosEntry;
typedef struct {
    u32 flags;
    u8 pad_04[0x34];
    u8 mtx[0x14];
    union {
        s32 w;
        struct {
            u16 hi;
            u16 lo;
        } u;
    } pos_x;
    union {
        s32 w;
        struct {
            u16 hi;
            u16 lo;
        } u;
    } pos_y;
    union {
        s32 w;
        struct {
            u16 hi;
            u16 lo;
        } u;
    } pos_z;
    u8 pad_58[4];
    union {
        u16 u;
        s16 s;
    } rot_z;
    u8 pad_5E[2];
    s32 tint_color;
    u8 pad_64[0x68];
    u32 rgba_color;
    u8 pad_D0[0x54];
    union {
        u16 u;
        s16 s;
    } scale_x;
    s16 scale_y;
    s16 scale_z;
    u8 pad_12A[0x4E];
} G5TentacleSegment;

typedef struct {
    u8 pad_00[0x2C4];
    u8 tentacle_mask;
} G5BossOwner;

typedef struct {
    u32 flags;
    union {
        s32 word;
        struct {
            u8 routine;
            u8 sub_routine;
            u8 step;
            u8 sub_step;
        } b;
    } state;
    u8 pad_08[0x20];
    union {
        s32 w;
        struct {
            u16 hi;
            u16 lo;
        } u;
    } pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad_34[0x30];
    union {
        u16 u;
        s16 s;
    } rot_x;
    union {
        u16 u;
        s16 s;
    } rot_y;
    union {
        u16 u;
        s16 s;
    } rot_z;
    u8 pad_6A[0x17E];
    union {
        s32 word;
        struct {
            u8 id;
            u8 frame;
            u8 blend;
            u8 flag;
        } b;
    } anim;
    u8 pad_1EC[8];
    union {
        u16 u;
        s16 s;
    } timer;
    union {
        u16 u;
        s16 s;
    } rot_speed;
    u8 pad_1F8[0xE];
    union {
        u8 u;
        s8 s;
    } phase_cnt;
    s8 hit_flag;
    u8 pad_208[0x1C];
    s32 motion_ptr_a;
    s32 motion_ptr_b;
    u8 pad_22C[8];
    G5TentacleSegment *parts;
    u8 pad_238[0x7C];
    u8 tentacle_idx;
    s8 active_flag;
    s16 anchor_x;
    union {
        u16 u;
        s16 s;
    } saved_scale;
    u8 pad_2BA[2];
    u16 hit_bits;
    s8 shake_timer;
    s8 shake_dir;
} G5TentacleActor;

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR_u6;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x1CA4];
        s32 f1CA4;
        s32 f1CA8;
        u8 pad1CAC[0x24];
        u8 *f1CD0;
        u8 pad1CD4[0x1B];
        u8 f1CEF;
        u8 pad1CF0[0x50];
        u8 *f1D40;
    } s18000;
} GameState;
typedef struct {
    u32 f0;
    u8 pad4[0x120];
    s16 f124;
} SubWork;
typedef struct {
    u8 pad0[4];
    s32 f4;
    u8 pad8[0x5C];
    s16 f64;
    s16 f66;
    u16 f68;
    u8 pad6A[0x17E];
    s32 f1E8;
    u8 pad1EC[0x48];
    SubWork *f234;
    u8 pad238[0x7C];
    u8 f2B4;
    u8 pad2B5[0xF];
    u8 f2C4;
} Work_u8;
typedef struct {
    u8 pad0[6];
    u8 f6;
} Work6;
typedef struct {
    u8 pad0[0x19D40];
    Work_u8 *f19D40;
} GlobalC76B0;
typedef struct {
    s16 f0;
    u16 f2;
    s16 f4;
} Table6;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x1AA8];
        s32 f1AA8;
        s32 pad1AAC;
        s32 f1AB0;
        u8 pad1AB4[0x1BE];
        s16 f1C72;
        u8 pad1C74[0x30];
        s32 f1CA4;
        s32 f1CA8;
        u8 pad1CAC[0x24];
        void *f1CD0;
        u8 pad1CD4[0x1B];
        u8 f1CEF;
        u8 pad1CF0[0x50];
        u8 *f1D40;
    } s18000;
} GameState_u10;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR_u12;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x1D38];
        u32 *f1D38[16];
    } s18000;
} GameState_u12;
typedef struct {
    u32 f00;
    u32 f04;
    u8 pad08[0x5C];
    s16 f64;
    s16 f66;
    s16 f68;
    u8 pad6A[0x17E];
    s32 f1E8;
    u8 pad1EC[0x48];
    void *f234;
    u8 pad238[0x38];
    u16 f270;
    u8 pad272[0x42];
    u8 f2B4;
    s8 f2B5;
} Work_u14;
typedef struct {
    u8 pad00[0x124];
    s16 f124;
} SubWork_u14;
typedef struct {
    u8 pad00[0x19D38];
    u32 *f19D38[32];
} GState;
typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;
typedef struct {
    u8 pad0[0x4];
    u8 f04;
    u8 f05;
    u8 f06;
    u8 f07;
    u8 pad8[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x170];
    s32 f1A4;
    u8 pad1A8[0x38];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    s16 f1E6;
    s32 f1E8;
    u8 pad1EC[0x2C];
    s32 f218;
    u8 pad21C[0x40];
    u8 f25C;
    u8 pad25D[0x12];
    u8 f26F;
} Work_u2_2;
typedef struct {
    u8 pad0[0x4];
    u32 f04_w;
    u8 pad8[0x20];
    union {
        s32 l;
        struct { s16 hi, lo; } s;
    } f28;
    s32 f2C;
    union {
        s32 l;
        struct { s16 hi, lo; } s;
    } f30;
} Work2;
typedef struct {
    u8 pad0[0x4];
    union {
        u32 w;
        struct { u8 b0, b1, b2, b3; } b;
    } state;
    u8 pad8[0x20];
    union {
        s32 l;
        struct { s16 hi, lo; } s;
    } x;
    s32 y;
    union {
        s32 l;
        struct { s16 hi, lo; } s;
    } z;
    u8 pad34[0x170];
    s32 f1A4;
    u8 pad1A8[0x38];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    s16 f1E6;
    s32 f1E8;
    u8 pad1EC[0x2C];
    s32 f218;
    u8 pad21C[0x40];
    u8 f25C;
    u8 pad25D[0x12];
    u8 f26F;
} EWork;
typedef struct {
    u8 pad0[0x19D40];
    EWork *f19D40;
} GState_u2;
typedef struct {
    u32 f00;
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f04;
    u8 pad08[0x20];
    s32 f28;
    u8 pad2C[0x178];
    s32 f1A4;
    u8 pad1A8[4];
    u32 f1AC;
    u8 pad1B0[0x30];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    s16 f1E6;
    s32 f1E8;
    u8 pad1EC[0x1A];
    s8 f206;
    u8 pad207[0x11];
    s32 f218;
    u8 pad21C[0x40];
    s8 f25C;
    u8 pad25D[0x12];
    u8 f26F;
} Work_u9;
typedef struct {
    u8 pad00[0x19A5C];
    u32 f19A5C;
} GState_u9;
typedef struct {
    u8 pad00[0x2A];
    s16 f2A;
    u8 pad2C[6];
    s16 f32;
} Target;
typedef struct {
    u8 pad00[0x19A5C];
    u32 f19A5C;
    u8 pad19A60[0x2E0];
    Target *f19D40;
} GState_u10;
typedef struct {
    u32 f00;
    s32 f04;
    u8 pad08[0x20];
    union {
        s32 w;
        struct { s16 hi, lo; } s;
    } f28;
    s32 f2C;
    union {
        s32 w;
        struct { s16 hi, lo; } s;
    } f30;
    u8 pad34[0x170];
    s32 f1A4;
    u8 pad1A8[0x38];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    u8 pad1E6[2];
    s32 f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    u8 pad1F6[0x22];
    s32 f218;
    u8 pad21C[0x40];
    u8 f25C;
    u8 pad25D[0x12];
    u8 f26F;
} Work_u10;
typedef struct {
    u32 f00;
    union {
        s32 word;
        struct {
            u8 routine;
            u8 sub_routine;
            u8 step;
            u8 sub_step;
        } b;
    } state;
    u8 pad08[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x170];
    s32 f1A4;
    u8 pad1A8[0x38];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    u8 pad1E6[2];
    s32 f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    u8 pad1F6[0x22];
    s32 f218;
    u8 pad21C[0x40];
    u8 f25C;
    u8 pad25D[0x12];
    u8 f26F;
} Work2_u10;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
} SVECTOR_u11;
typedef struct {
    u8 pad00[0x28];
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } h;
    } f28;
    s32 f2C;
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } h;
    } f30;
} Target_u11;
typedef struct {
    u32 f00;
    union {
        u32 word;
        struct {
            u8 f04;
            u8 f05;
            u8 f06;
            u8 f07;
        } b;
    } state;
    u8 pad08[0x20];
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } h;
    } f28;
    s32 f2C;
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } h;
    } f30;
    u8 pad34[0x170];
    s32 f1A4;
    u8 pad1A8[0x38];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    s16 pad1E6;
    union {
        u32 word;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } bytes;
    } f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    u8 pad1F6[0x22];
    s32 f218;
    u8 pad21C[0x40];
    u8 f25C;
    u8 pad25D[0x12];
    u8 f26F;
} EnemyWork_u2;
typedef struct {
    u8 pad0[0x19A5C];
    u32 f19A5C;
    u8 pad19A60[0x2E0];
    Target_u11 *f19D40;
} GState_u11;
typedef struct {
    u8 pad[0x1E4];
    s32 unk1E4;
} S_80131550;
typedef struct { u8 pad0[0x2E]; s16 f2E; u8 pad30[2]; u16 f32; u8 pad34[0x30]; u16 f64; } Obj;
typedef struct {
    u8 pad0[0x4C];
    s32 f4C;
    s32 f50;
    s32 f54;
    u8 pad58[0x120];
} Part_u2_2;
typedef union {
    s32 l;
    struct {
        s16 hi;
        s16 lo;
    } h;
} PosWord;
typedef struct {
    u8 pad0[0xD];
    u8 fD;
    u8 padE[0x112];
    PosWord f120;
    PosWord f124;
    PosWord f128;
    u8 pad12C[0x14];
    PosWord f140;
    PosWord f144;
    PosWord f148;
    u8 pad14C[0x14];
    s32 f160;
    s32 f164;
    s32 f168;
    u8 pad16C[0x14];
    s32 f180;
    s32 f184;
    s32 f188;
    u8 pad18C[0xA8];
    Part_u2_2 *f234;
    u8 pad238[0x84];
    u16 f2BC;
} Work_u18;
typedef struct {
    s16 x;
    s16 y;
    s16 z;
} SVec;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR_u19;
typedef struct {
    u8 pad0[0x19D38];
    void *unk_19D38[8];
} GlobalC76B0_u2;
typedef struct {
    u32 w[8];
} MATRIX_u20;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR_u20;
typedef struct {
    u32 f00;
    u32 f04;
    u8 f08;
    u8 f09;
    u8 pad0A[2];
    s8 f0C;
    u8 pad0D[7];
    u16 m[3][3];
    u8 pad26[2];
    s32 f28;
    s32 f2C;
    s32 f30;
    u16 f34;
    u16 f36;
    u16 f38;
    u8 pad3A[0x2A];
    s16 f64;
    s16 f66;
    s16 f68;
    u8 pad6A[2];
    u32 f6C;
    s32 f70;
    u8 pad74[0x50];
    s32 fC4;
    u8 padC8[4];
    s32 fCC;
    u8 padD0[0xC];
    u32 fDC;
    u8 padE0[0x40];
    MATRIX_u20 f120;
    MATRIX_u20 f140;
    MATRIX_u20 f160;
    u8 pad180[0x20];
    u8 f1A0;
    u8 f1A1;
    u8 f1A2;
    u8 pad1A3;
    s32 f1A4;
    u8 pad1A8[2];
    u16 f1AA;
    u8 pad1AC[0xC];
    MATRIX_u20 f1B8;
    SVECTOR_u20 f1D8;
    u8 pad1E0[6];
    s8 f1E6;
    u8 pad1E7[5];
    s8 f1EC;
    u8 pad1ED[3];
    s16 f1F0;
    u8 pad1F2[2];
    s16 f1F4;
    s16 f1F6;
    u8 pad1F8[0x1A];
    u16 f212;
    u8 pad214[4];
    s32 f218;
    s32 f21C;
    s32 f220;
    s32 f224;
    s32 f228;
    s32 f22C;
    s32 f230;
    u8 pad234[0x24];
    s32 f258;
    u8 pad25C[2];
    u16 f25E;
    u8 pad260[8];
    s16 f268;
    u8 f26A;
    u8 f26B;
    s16 f26C;
    u8 pad26E;
    s8 f26F;
    s16 f270;
    s16 f272;
    s16 f274;
    s16 f276;
    s16 f278;
    s16 f27A;
    u8 pad27C[4];
    s32 f280;
    s32 f284;
    u8 pad288[0x18];
    s32 f2A0;
    s32 f2A4;
    u8 pad2A8[0x58];
} Work33;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x284];
        Work33 *f284;
        u8 pad288[4];
        Work33 **f28C;
        u8 pad290[0x17E6];
        u8 f1A76;
    } s18000;
    u8 pad19A77[0x2C8];
    Work33 *f1D40[32];
} GameState_u2;
typedef struct {
    u8 pad0[0x2B4];
    u8 f2B4;
    u8 pad1[9];
    u8 f2BE;
    u8 f2BF;
} Work33_u21;
typedef struct {
    u8 pad0[0x19D40];
    Work33_u21 *unk19D40;
} S_800c76b0;

extern Arr4 k_g5_tentacle_anchor_anim_ids;
extern s32 g_player_actor;
extern s32 g_player_state_word;
extern SVECTOR_u6 k_g5_tentacle_wall_pull_rot_tbl[];
extern u16 k_g5_tentacle_lash_pitch_tbl[];
extern Table6 k_g5_tentacle_smash_param_tbl[];
extern void (*k_g5_tentacle_damage_react_tbl[][9])(void *, s32, s32);
extern s32 k_g5_tentacle_pl_dead_tbl;
extern s32 g_g5_tentacle_skin_joint_0;
extern s32 g_g5_tentacle_skin_joint_1;
extern s32 g_g5_tentacle_skin_joint_2;
extern S_80131550 g_gfx_camera_state;
extern u16 k_gte_identity_rot3x3[3][3];

extern u32 actor_rand_u8(void);
extern s32 actor_same_facing_hemi(void *, void *);
extern s32 actor_turn_toward_xz();
extern void esp_spawn_basic(s32, s32, void *, void *);
extern u32 camutil_bswap32(s32);
extern void sndmgr_queue_sfx_3d(s32, void *);
extern void actor_apply_local_vel_xz(Work_u9 *, s32);
extern void sndmgr_play_footstep_sfx(s32, s32, EnemyWork_u2 *);
extern s32 gte_comp_matrix_asm();
extern s32 skin_alloc_joint_blend_bufs();
extern s32 skin_blend_joint_vertices();
extern s32 skin_submit_scaled_part_dl();
extern s32 mdlutil_clone_model_instance(Work33 *, Work33 *, void *);
extern Work33 *skelanim_assign_part_buffer(Work33 *, s32);
extern void pad_rumble_add_ramp(s32, s32, s32, s32);
void g5_tentacle_update_chain_mtx(s32 arg0, s32 arg1);
void g5_tentacle_update_part_rot(s32 arg0, s32 arg1);

void g5_tentacle_anchor_thrust(Work *arg0, s32 arg1, s32 arg2) {
    extern void sndmgr_queue_actor_sfx(s32, Work *);
    extern s32 skelanim_step_euler_keyframe(Work *, s32, s32, s32);

    s32 pad[2];
    Arr4 tbl = k_g5_tentacle_anchor_anim_ids;
    Part *p = arg0->f234;

    switch (arg0->st.b.f06) {
    case 0:
        arg0->f1E8 = tbl.b[arg0->f2B4] << 24;
        p->f00 |= 1;
        if (arg0->f2B4 == 1) {
            p->f00 |= 0x4000;
            arg0->f2B5 = 2;
        }
        arg0->f64 = 0;
        arg0->f66 = 0;
        arg0->f68 = 0;
        p->f124 = 0;
        break;
    case 1:
        arg0->st.b.f06 = 2;
        arg0->f2B5 = 1;
        sndmgr_queue_actor_sfx(0, arg0);
    case 2:
        arg0->st.b.f06 += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        p->f124 += 0x100;
        if (p->f124 > 0x1000) {
            p->f124 = 0x1000;
        }
        break;
    case 3:
        arg0->f1E8 = 0x700;
        arg0->f1F4 = 0;
        arg0->st.b.f06 = 4;
        sndmgr_queue_actor_sfx(2, arg0);
        arg0->f2BE = 7;
    case 4:
        if (arg0->f1F4 < 5) {
            arg0->f28 -= arg0->f1F4 * 10;
        }
        if ((u16)(arg0->f1F4 - 6) < 0x1DU) {
            arg0->f28 += 10;
        }
        if (arg0->f1F4 == 0x24) {
            arg0->st.b.f06 = 5;
        }
        arg0->f1F4++;
        break;
    case 5:
        arg0->f1F4 = 0;
        break;
    case 6:
        if (arg0->f1F4 < 20) {
            arg0->f28 -= arg0->f1F4;
        }
        if ((u16)(arg0->f1F4 - 16) < 0xA4U) {
            arg0->f28 += (actor_rand_u8() & 0xF) * (1 - ((arg0->f1F4 & 1) << 1));
            arg0->f2C += (actor_rand_u8() & 0xF) * (1 - ((arg0->f1F4 & 1) << 1));
            arg0->f30 += (actor_rand_u8() & 0xF) * (1 - ((arg0->f1F4 & 1) << 1));
        }
        if (arg0->f1F4 > 160) {
            arg0->f28 += 5;
        }
        if (arg0->f1F4 == 180) {
            arg0->st.b.f06 = 7;
        }
        arg0->f1F4++;
        break;
    case 7:
        break;
    case 8:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        p->f124 -= 0x40;
        if (arg0->f2B4 >= 2) {
            arg0->f66 += 0x10;
        } else {
            arg0->f66 -= 0x10;
        }
        if (p->f124 < 0x800) {
            p->f124 = 0;
            arg0->st.b.f06 = 9;
            sndmgr_queue_actor_sfx(0, arg0);
        }
        break;
    case 9:
        break;
    }
}

void g5_tentacle_brace_think_noop(void) {

}

void g5_tentacle_brace_slam(Work_u2 *arg0, s32 arg1, s32 arg2) {
    extern void gte_apply_matrix_sv_asm(void *, SVECTOR *, SVECTOR *);
    extern void sndmgr_queue_actor_sfx(s32, Work_u2 *);
    extern void skelanim_step_euler_keyframe(Work_u2 *, s32, s32, s32);
    extern InitRot k_g5_tentacle_slam_rot_tbl[];

    SVECTOR sv;
    Part_u2 *parts;

    parts = arg0->f234;
    switch (arg0->f06) {
    case 0:
        arg0->f1E8 = 0;
        arg0->f64 = k_g5_tentacle_slam_rot_tbl[arg0->f2B4].f06;
        arg0->f66 = k_g5_tentacle_slam_rot_tbl[arg0->f2B4].f08;
        arg0->f68 = k_g5_tentacle_slam_rot_tbl[arg0->f2B4].f0A;
        arg0->f1F6 = 0x40;
        arg0->f2B5 = 2;
        arg0->f206 = 0;
        arg0->f1F4 = 0;
        arg0->f06 = 1;
        parts->f124 = 0;
        parts->f00 |= 1;
        arg0->f284 = 4;
        sndmgr_queue_actor_sfx(0, arg0);
    case 1:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x40);
        parts->f124 += arg0->f1F4;
        arg0->f1F4 += 8;
        if (parts->f124 >= 0xC01) {
            arg0->f06 = 2;
            arg0->f1E8 = 0x02001F00;
        }
        arg0->f68 -= arg0->f1F6;
        arg0->f1F6 -= 4;
        break;
    case 2:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80);
        parts->f124 += arg0->f1F4;
        arg0->f1F4 += 0x10;
        if (parts->f124 >= 0x1001) {
            parts->f124 = 0x1000;
            arg0->f06 = 3;
            sndmgr_queue_actor_sfx(0xF, arg0);
        }
    case 3:
        arg0->f68 -= arg0->f1F6;
        if (arg0->f06 == 3) {
            arg0->f1F6 -= 4;
        }
        g5_tentacle_update_chain_mtx(arg0, arg0->f234);
        parts = &arg0->f234[3];
        sv.vx = 0x5DC;
        sv.vy = 0;
        sv.vz = 0;
        gte_apply_matrix_sv_asm((u8 *)parts + 0x38, &sv, &sv);
        sv.vy += parts->f52;
        sv.vz += parts->f56;
        if (sv.vy > 0 && arg0->f206 == 0) {
            arg0->f06 = 4;
        }
        if (sv.vy < -0x1388 && arg0->f206 == 0) {
            arg0->f06 = 4;
        }
        if (sv.vz < -0x6978 && arg0->f206 == 0) {
            arg0->f06 = 4;
        }
        if (sv.vz >= -0x4D57 && arg0->f206 == 0) {
            arg0->f06 = 4;
        }
        break;
    case 4:
        arg0->f1F6 = 0x40;
        arg0->f1F4 = 0x3C;
        arg0->f06 = 5;
        arg0->f206 = 1;
        arg0->f2B5 = 1;
        sndmgr_queue_actor_sfx(2, arg0);
        arg0->f2BE = 7;
    case 5:
        if (--arg0->f1F4 == -1) {
            arg0->f06 = 6;
            arg0->f1E8 = 0x3F00;
            arg0->f1F4 = 8;
            arg0->f2B6 = parts[3].f4E - parts[0].f4E;
            arg0->f2B8 = parts[0].f124;
            arg0->f2BA = parts[0].f4E;
        }
        parts[0].f5C += arg0->f1F6;
        parts[1].f5C -= arg0->f1F6;
        parts[2].f5C -= arg0->f1F6;
        parts[3].f5C -= arg0->f1F6 >> 1;
        arg0->f1F6 -= arg0->f206 * 2;
        if (arg0->f1F6 == 0) {
            arg0->f1F4 = 0;
        }
        g5_tentacle_update_part_rot(arg0, arg0->f234);
        parts = arg0->f234;
        if ((u32)(((arg0->f68 + parts[0].f5C + parts[1].f5C + parts[2].f5C + parts[3].f5C) & 0xFFF) - 0x801) < 0x7FFU) {
            parts[0].f5C -= arg0->f1F6;
            parts[1].f5C += arg0->f1F6;
            parts[2].f5C += arg0->f1F6;
            parts[3].f5C += arg0->f1F6 >> 1;
            g5_tentacle_update_part_rot(arg0, arg0->f234);
            arg0->f1F6 = 0;
            arg0->f206 = 0;
        }
        break;
    case 6:
        arg0->f1F4 = 0;
        break;
    case 7:
        if (arg0->f1F4 < 0xA) {
            parts[0].f5C -= arg0->f1F4 * 2;
            parts[1].f5C += arg0->f1F4 * 2;
            parts[2].f5C += arg0->f1F4 * 2;
            parts[3].f5C += arg0->f1F4;
            g5_tentacle_update_part_rot(arg0, arg0->f234);
        }
        if ((u32)((u16)arg0->f1F4 - 8) < 0xA7U) {
            arg0->f28 += (actor_rand_u8() & 0xF) * (1 - ((arg0->f1F4 & 1) * 2));
            arg0->f2C += (actor_rand_u8() & 0xF) * (1 - ((arg0->f1F4 & 1) * 2));
            arg0->f30 += (actor_rand_u8() & 0xF) * (1 - ((arg0->f1F4 & 1) * 2));
        }
        if (arg0->f1F4 >= 0xA6) {
            parts[0].f5C += 4;
            parts[1].f5C -= 4;
            parts[2].f5C -= 4;
            parts[3].f5C -= 2;
            g5_tentacle_update_part_rot(arg0, arg0->f234);
        }
        if (arg0->f1F4 == 0xB4) {
            arg0->f06 = 8;
        }
        arg0->f1F4++;
        break;
    case 9:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x40);
        parts->f124 -= arg0->f1F4;
        arg0->f1F4 += 4;
        arg0->f68 += 8;
        if (parts->f124 < 0) {
            parts->f124 = 0;
            arg0->f06 = 0xA;
            sndmgr_queue_actor_sfx(0, arg0);
        }
        break;
    }
}

void g5_tentacle_sway_think_noop(void) {

}

void g5_tentacle_sway_flick(EnemyWork *arg0, s32 arg1, s32 arg2) {
    extern void sndmgr_queue_actor_sfx(s32, EnemyWork *);
    extern s32 skelanim_step_euler_keyframe(EnemyWork *, s32, s32, s32);
    extern PosEntry k_g5_tentacle_slam_rot_tbl[];

    Part *p;
    u8 r1;
    u8 r2;

    p = arg0->f234;
    switch (arg0->f06) {
        case 0:
            p = arg0->f234;
            arg0->f1E8 = 0;
            arg0->f06 = 1;
            p->f00 |= 1;
            arg0->f64 = k_g5_tentacle_slam_rot_tbl[arg0->f2B4].f0;
            arg0->f66 = k_g5_tentacle_slam_rot_tbl[arg0->f2B4].f2;
            arg0->f68 = k_g5_tentacle_slam_rot_tbl[arg0->f2B4].f4;
            arg0->f2B5 = 0;
            sndmgr_queue_actor_sfx(0, arg0);
        case 1:
            skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x40);
            p->f124 += 0x40;
            if (p->f124 > 0x800) {
                arg0->f06 = 2;
                arg0->f1E8 = (((u8)(arg0->f2B4 % 3) + 9) << 24) + 0x1F00;
            }
            break;
        case 2:
            skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80);
            p->f124 += 0x40;
            if (p->f124 > 0x1000) {
                p->f124 = 0x1000;
                arg0->f06 = 3;
                arg0->f1F4 = (actor_rand_u8() & 0xF) + 30;
            }
            break;
        case 3:
            skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x40);
            arg0->f1F4--;
            if (arg0->f1F4 == -1) {
                r1 = actor_rand_u8();
                r2 = actor_rand_u8();
                arg0->f1E8 = (((u8)(r1 % 3) + 9) << 24) + ((u8)(r2 % 90) << 16) + 0x3F00;
                arg0->f1F4 = (actor_rand_u8() & 0xF) + 60;
            }
            break;
        case 4:
            arg0->f06 = 5;
            arg0->f1E8 = (((actor_rand_u8() & 1) + 7) << 24) + 0x1F00;
        case 5:
            if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80) != 0) {
                arg0->f06 = 3;
                arg0->f1E8 = (((u8)((u8)actor_rand_u8() % 3) + 9) << 24) + 0x3F00;
                arg0->f1F4 = (actor_rand_u8() & 0xF) + 30;
            }
            break;
    }
}

void g5_tentacle_wall_pull_think_noop(void) {

}

void g5_tentacle_wall_pull(G5TentacleActor *arg0, s32 arg1, s32 arg2) {
    extern s32 gte_apply_matrix_sv_asm();
    extern void pad_rumble_add_small(s32, s32);
    extern void pad_rumble_add_large(s32, s32, s32);
    extern s32 pl_apply_damage(s32, s32);
    extern s32 sndmgr_queue_actor_sfx();
    extern s32 skelanim_step_euler_keyframe();
    extern GameState g_game_state;

    SVECTOR_u6 sp10;
    G5TentacleSegment *p = arg0->parts;
    s32 val;

    switch (arg0->state.b.step) {
    case 0: {
        s32 r;
        arg0->anim.word = 0;
        r = (actor_rand_u8() & 3) * 4;
        arg0->rot_x.u = k_g5_tentacle_wall_pull_rot_tbl[arg0->tentacle_idx + r].vx;
        arg0->rot_y.u = k_g5_tentacle_wall_pull_rot_tbl[arg0->tentacle_idx + r].vy;
        arg0->rot_z.u = k_g5_tentacle_wall_pull_rot_tbl[arg0->tentacle_idx + r].vz;
        arg0->rot_speed.u = 0x40;
        arg0->phase_cnt.s = 0;
        arg0->timer.u = 0;
        arg0->active_flag = 0;
        arg0->state.b.step = 1;
        p->scale_x.u = 0;
        p->flags |= 1;
        sndmgr_queue_actor_sfx(0, arg0);
        ((G5BossOwner *)g_game_state.s18000.f1D40)->tentacle_mask &= ~(1 << (arg0->tentacle_idx + 4));
    }
    case 1:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x40);
        p->scale_x.u += arg0->timer.u;
        arg0->timer.u += 8;
        if (p->scale_x.s >= 0xC01) {
            arg0->state.b.step = 2;
            arg0->anim.word = 0x02001F00;
        }
        arg0->rot_z.u -= arg0->rot_speed.u;
        arg0->rot_speed.u -= 4;
        break;
    case 2:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80);
        p->scale_x.u += arg0->timer.u;
        arg0->timer.u += 0x10;
        if (p->scale_x.s >= 0x1001) {
            p->scale_x.u = 0x1000;
            arg0->state.b.step = 3;
            sndmgr_queue_actor_sfx(0xF, arg0);
        }
    case 3:
        arg0->rot_z.u -= arg0->rot_speed.u;
        if (arg0->state.b.step == 3) {
            arg0->rot_speed.u -= 4;
        }
        g5_tentacle_update_chain_mtx(arg0, arg0->parts);
        {
            G5TentacleSegment *base = arg0->parts;
            p = &base[3];
            sp10.vx = 0x5DC;
            sp10.vy = 0;
            sp10.vz = 0;
            gte_apply_matrix_sv_asm(base[3].mtx, &sp10, &sp10);
        }
        sp10.vy += p->pos_y.u.lo;
        sp10.vz += p->pos_z.u.lo;
        if (sp10.vy > 0 && arg0->phase_cnt.s == 0) {
            arg0->state.b.step = 4;
        }
        if (sp10.vy < -0x1388 && arg0->phase_cnt.s == 0) {
            arg0->state.b.step = 4;
        }
        if (sp10.vz < -0x6978 && arg0->phase_cnt.s == 0) {
            arg0->state.b.step = 4;
        }
        if (sp10.vz >= -0x4D57 && arg0->phase_cnt.s == 0) {
            arg0->state.b.step = 4;
        }
        if ((arg0->hit_bits & 2) && g_game_state.s18000.f1CEF == 0) {
            s32 side;
            pl_apply_damage(0xF, 1);
            side = actor_same_facing_hemi(arg0, &g_player_actor);
            g_game_state.s18000.f1CD0 = (u8 *)arg0;
            g_game_state.s18000.f1CEF |= 0x80;
            g_game_state.s18000.f1CA4 = arg0->motion_ptr_a;
            g_game_state.s18000.f1CA8 = arg0->motion_ptr_b;
            g_player_state_word = ((~side & 1) << 16) + 0x05000000;
            pad_rumble_add_small(3, 0);
            pad_rumble_add_large(5, 0xFA, 0);
        }
        break;
    case 4:
        arg0->rot_speed.u = 0x40;
        arg0->timer.u = 0x3C;
        arg0->state.b.step = 5;
        arg0->phase_cnt.s = 1;
        sndmgr_queue_actor_sfx(2, arg0);
        arg0->shake_timer = 7;
        arg0->shake_dir = 1;
    case 5:
        arg0->timer.u -= 1;
        if (arg0->timer.s == -1) {
            arg0->state.b.step = 6;
            arg0->anim.word = 0x3F00;
            arg0->timer.u = 8;
            arg0->anchor_x = arg0->pos_x.u.lo + 0x2000;
            arg0->saved_scale.u = p->scale_x.u;
        }
        p[0].rot_z.u += arg0->rot_speed.u;
        p[1].rot_z.u -= arg0->rot_speed.u;
        p[2].rot_z.u -= arg0->rot_speed.u;
        p[3].rot_z.u -= arg0->rot_speed.s >> 1;
        arg0->rot_speed.u -= arg0->phase_cnt.s * 2;
        if (arg0->rot_speed.s == 0) {
            arg0->timer.u = 0;
        }
        g5_tentacle_update_part_rot(arg0, arg0->parts);
        p = arg0->parts;
        if ((u32)(((arg0->rot_z.s + p[0].rot_z.s + p[1].rot_z.s + p[2].rot_z.s + p[3].rot_z.s) & 0xFFF) - 0x801) < 0x7FFU) {
            p[0].rot_z.s -= arg0->rot_speed.u;
            p[1].rot_z.s += arg0->rot_speed.u;
            p[2].rot_z.s += arg0->rot_speed.u;
            p[3].rot_z.s += arg0->rot_speed.s >> 1;
            g5_tentacle_update_part_rot(arg0, arg0->parts);
            arg0->rot_speed.u = 0;
            arg0->phase_cnt.s = 0;
        }
        break;
    case 6:
        arg0->hit_bits |= 1;
        p[0].flags = (p[0].flags & ~0x400) | 0x2000;
        p[1].flags &= ~0x800;
        val = arg0->anchor_x - arg0->pos_x.w;
        p->scale_x.u = (((val << 8) / 0x2000) * arg0->saved_scale.s) >> 8;
        arg0->timer.u = 0;
        break;
    case 7:
        if (arg0->timer.s < 0xA) {
            p[0].rot_z.u -= arg0->timer.s * 2;
            p[1].rot_z.u += arg0->timer.s * 2;
            p[2].rot_z.u += arg0->timer.s * 2;
            p[3].rot_z.u += arg0->timer.u;
            g5_tentacle_update_part_rot(arg0, arg0->parts);
        }
        if ((u32)(arg0->timer.u - 6) < 0x4AU) {
            arg0->pos_x.w += (s32)(actor_rand_u8() & 0xF) * (1 - ((arg0->timer.u & 1) * 2));
            arg0->pos_y += (s32)(actor_rand_u8() & 0xF) * (1 - ((arg0->timer.u & 1) * 2));
            arg0->pos_z += (s32)(actor_rand_u8() & 0xF) * (1 - ((arg0->timer.u & 1) * 2));
        }
        if (arg0->timer.s >= 0x51) {
            p[0].rot_z.u += 4;
            p[1].rot_z.u -= 4;
            p[2].rot_z.u -= 4;
            p[3].rot_z.u -= 2;
            g5_tentacle_update_part_rot(arg0, arg0->parts);
        }
        if (arg0->timer.s == 0x5A) {
            arg0->state.b.step = 8;
        }
        val = arg0->anchor_x - arg0->pos_x.w;
        p->scale_x.u = (((val << 8) / 0x2000) * arg0->saved_scale.s) >> 8;
        arg0->timer.u += 1;
    case 8:
        arg0->phase_cnt.s = 0;
        arg0->anim.word = 0x3F00;
        val = arg0->anchor_x - arg0->pos_x.w;
        p->scale_x.u = (((val << 8) / 0x2000) * arg0->saved_scale.s) >> 8;
        break;
    case 9:
        arg0->rot_z.u -= 1;
        p->scale_x.u += 0x80;
        if (arg0->saved_scale.s < p->scale_x.s) {
            p->scale_x.u = arg0->saved_scale.u;
            p[0].flags = (p[0].flags | 0x400) & ~0x2000;
            p[1].flags |= 0x800;
            arg0->state.b.step = 0xA;
            arg0->hit_bits &= ~1;
            sndmgr_queue_actor_sfx(0, arg0);
        }
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x40);
        break;
    case 10:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x40);
        p->scale_x.u -= arg0->timer.u;
        arg0->timer.u += 1;
        arg0->rot_z.u -= 1;
        if (p->scale_x.s < 0) {
            p->scale_x.u = 0;
            arg0->state.word = 0x01000000;
        }
        break;
    }
}

void g5_tentacle_sweep_think_noop(void) {

}

void g5_tentacle_low_sweep(Work_u8 *arg0, s32 arg1, s32 arg2) {
    extern s32 skelanim_step_euler_keyframe(void *, s32, s32, s32);
    extern GlobalC76B0 g_game_state;

    SubWork *s1 = arg0->f234;

    switch (*((u8 *)arg0 + 6)) {
    case 0:
        s1 = arg0->f234;
        arg0->f1E8 = 0;
        *((u8 *)arg0 + 6) = 1;
        s1->f0 |= 1;
        arg0->f68 = 0x40;
        arg0->f66 = 0;
        arg0->f64 = k_g5_tentacle_lash_pitch_tbl[arg0->f2B4] - 0x400;
        g_game_state.f19D40->f2C4 |= (1 << (arg0->f2B4 + 4));
    case 1:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x40);
        s1->f124 += 0x40;
        if (s1->f124 > 0x1000) {
            *((u8 *)arg0 + 6) = 2;
            arg0->f1E8 = 0x16001F00;
            s1->f124 = 0x1000;
        }
        break;
    case 2:
        *((u8 *)arg0 + 6) += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80);
        arg0->f68 += 8;
        break;
    case 3:
        *((u8 *)arg0 + 6) = 4;
        arg0->f1E8 = 0x3F00;
    case 4:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x40);
        s1->f124 -= 0x80;
        if (s1->f124 < 0) {
            s1->f124 = 0;
            arg0->f4 = 0x01000000;
            g_game_state.f19D40->f2C4 &= ~(1 << (arg0->f2B4 + 4));
        }
        arg0->f68 -= 4;
        break;
    }
}

void g5_tentacle_smash_think_noop(void) {

}

void g5_tentacle_track_smash(G5TentacleActor *arg0, s32 arg1, s32 arg2) {
    extern s32 pad_rumble_add_small();
    extern s32 pad_rumble_add_large();
    extern s32 pl_apply_damage();
    extern s32 sndmgr_queue_actor_sfx();
    extern s32 skelanim_step_euler_keyframe();
    extern GameState_u10 g_game_state;

    G5TentacleSegment *p = arg0->parts;
    switch (arg0->state.b.step) {
    case 0:
        p = arg0->parts;
        arg0->anim.word = 0;
        arg0->state.b.step = 1;
        p->flags |= 1;
        arg0->rot_z.u = k_g5_tentacle_smash_param_tbl[arg0->tentacle_idx].f2;
        actor_turn_toward_xz(arg0, g_game_state.s18000.f1AA8, g_game_state.s18000.f1AB0, 0x10);
        arg0->rot_x.s = 0;
        {
            s32 bit = arg0->tentacle_idx + 4;
            G5BossOwner *q = (G5BossOwner *)g_game_state.s18000.f1D40;
            q->tentacle_mask |= 1 << bit;
            sndmgr_queue_actor_sfx(0, arg0, bit, q);
        }
        arg0->flags |= 0x100000;
    case 1:
        actor_turn_toward_xz(arg0, g_game_state.s18000.f1AA8, g_game_state.s18000.f1AB0, 0x10);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x40);
        p->scale_x.s += 0x40;
        if (p->scale_x.s >= 0xDF5) {
            arg0->state.b.step = 2;
            arg0->anim.word = (k_g5_tentacle_smash_param_tbl[arg0->tentacle_idx].f0 << 0x18) + 0x1F00;
            arg0->rot_speed.u = 0;
        }
        arg0->rot_z.u -= 8;
        break;
    case 2:
        p->scale_x.s += 0x40;
        if (p->scale_x.s >= 0x1001) {
            arg0->state.b.step = 3;
            p->scale_x.u = 0x1000;
        }
        arg0->hit_flag = 0;
    case 3:
        if (arg0->anim.b.frame >= 0x15) {
            arg0->rot_z.s += arg0->rot_speed.s;
            arg0->rot_speed.s += 8;
            if (arg0->rot_z.s > 0) {
                arg0->rot_z.s = 0;
            }
        }
        if ((u32)(arg0->anim.b.frame - 0x1A) < 7U && (arg0->hit_bits & 4)) {
            if (g_game_state.s18000.f1CEF == 0) {
                pl_apply_damage(0xF, 1);
                g_game_state.s18000.f1CD0 = arg0;
                g_game_state.s18000.f1CEF |= 0x80;
                g_game_state.s18000.f1CA4 = arg0->motion_ptr_a;
                g_game_state.s18000.f1CA8 = arg0->motion_ptr_b;
                g_player_state_word = 0x05030000;
                sndmgr_queue_actor_sfx(3, arg0, g_game_state.s18000.f1CA8);
                arg0->hit_flag = 1;
                pad_rumble_add_small(3, 0);
                pad_rumble_add_large(0xA, 0xFA, 0);
            }
            if ((arg0->hit_bits & 4) && g_game_state.s18000.f1CEF != 0 && arg0->hit_flag == 0 && g_game_state.s18000.f1C72 >= 0) {
                pl_apply_damage(0xA, 1);
                g_game_state.s18000.f1CD0 = arg0;
                g_game_state.s18000.f1CEF |= 0x80;
                g_game_state.s18000.f1CA4 = arg0->motion_ptr_a;
                g_game_state.s18000.f1CA8 = arg0->motion_ptr_b;
                g_player_state_word = 0x05040000;
                sndmgr_queue_actor_sfx(3, arg0, g_game_state.s18000.f1CA8);
                arg0->hit_flag = 1;
                pad_rumble_add_small(3, 0);
                pad_rumble_add_large(0xA, 0xFA, 0);
            }
        }
        arg0->state.b.step += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80);
        break;
    case 4:
        arg0->state.b.step = 5;
        arg0->anim.word = 0x3F00;
    case 5:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x40);
        p->scale_x.s -= 0x80;
        if (p->scale_x.s < 0) {
            p->scale_x.u = 0;
            arg0->state.word = 0x01000000;
            ((G5BossOwner *)g_game_state.s18000.f1D40)->tentacle_mask &= ~(1 << (arg0->tentacle_idx + 4));
            arg0->flags &= ~0x100000;
        }
        break;
    }
}

void g5_tentacle_death_think_noop(void) {

}

void g5_tentacle_death_thrash(G5TentacleActor *arg0, s32 arg1, s32 arg2) {
    extern void pad_rumble_add_small(s32, s32);
    extern void pad_rumble_add_large(s32, s32, s32);
    extern void sndmgr_queue_actor_sfx(s32, void *);
    extern s32 skelanim_step_euler_keyframe(void *, s32, s32, s32);
    extern GameState_u12 g_game_state;

    SVECTOR_u12 sv;
    G5TentacleSegment *p;

    p = arg0->parts;
    switch (arg0->state.b.step) {
    case 0:
        p = arg0->parts;
        arg0->anim.word = 0;
        arg0->state.b.step = 1;
        p->flags |= 1;
        arg0->rot_z.s = 0;
        arg0->rot_y.s = 0;
        arg0->rot_x.s = 0;
        ((G5BossOwner *)g_game_state.s18000.f1D38[2])->tentacle_mask |= 1 << (arg0->tentacle_idx + 4);
        arg0->flags |= 2;
        *g_game_state.s18000.f1D38[arg0->tentacle_idx + 7] |= 2;
        /* fallthrough */
    case 1:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x40);
        p->scale_x.s += 0x100;
        if (p->scale_x.s > 0x800) {
            arg0->state.b.step = 2;
            arg0->anim.word = (((actor_rand_u8() & 3) + 0x11) << 24) + 0x1F00;
        }
        if (!(arg0->anim.b.frame & 1)) {
            sv.vx = 0x80 - (actor_rand_u8() & 0xFF);
            sv.vy = 0x80 - (actor_rand_u8() & 0xFF);
            sv.vz = 0x80 - (actor_rand_u8() & 0xFF);
            esp_spawn_basic((((actor_rand_u8() & 1) + 0x10) << 16) | (((actor_rand_u8() & 0xFF) * 8) + 0x2770), arg0->rot_y.s, p[0].mtx, &sv);
        }
        break;
    case 2:
        arg0->state.b.step += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80);
        p->scale_x.s += 0x100;
        if (p->scale_x.s > 0x1000) {
            arg0->state.b.step = 3;
            arg0->anim.word = (((actor_rand_u8() & 1) + 0x11) << 24) + 0x1F00;
            arg0->active_flag = 1;
            arg0->timer.s = (actor_rand_u8() & 0x1F) + 0x64;
            arg0->rot_speed.s = 0;
            arg0->phase_cnt.u = 3;
        }
        if (!(arg0->anim.b.frame & 3)) {
            sv.vx = 0x80 - (actor_rand_u8() & 0xFF);
            sv.vy = 0x80 - (actor_rand_u8() & 0xFF);
            sv.vz = 0x80 - (actor_rand_u8() & 0xFF);
            esp_spawn_basic((((actor_rand_u8() & 1) + 0x10) << 16) | (((actor_rand_u8() & 0xFF) * 8) + 0x1FA0), arg0->rot_y.s, p[0].mtx, &sv);
        }
        break;
    case 3:
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80) != 0) {
            arg0->anim.word = (((actor_rand_u8() & 1) + 0x11) << 24) + 0x1F00;
        }
        if (--arg0->timer.s == -1) {
            arg0->state.b.step = 4;
            arg0->anim.word = (((actor_rand_u8() & 1) + 0x13) << 24) + 0x3F00;
            arg0->phase_cnt.u = 3;
        }
        if (!(arg0->anim.b.frame & 7)) {
            sv.vx = 0x80 - (actor_rand_u8() & 0xFF);
            sv.vy = 0x80 - (actor_rand_u8() & 0xFF);
            sv.vz = 0x80 - (actor_rand_u8() & 0xFF);
            esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & 0xFF) * 8) + 0x1FA0), arg0->rot_y.s, p[0].mtx, &sv);
        }
        break;
    case 4:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x40);
        arg0->pos_y += arg0->timer.s;
        arg0->timer.s += 2;
        if (arg0->timer.s > 0x3C) {
            arg0->timer.s += 0x1E;
        } else {
            if (!(arg0->anim.b.frame & 1)) {
                esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & 0xFF) * 8) + 0x1FA0), arg0->rot_y.s, p[0].mtx, NULL);
            }
            if (!(arg0->anim.b.frame & 7)) {
                sv.vx = 0x80 - (actor_rand_u8() & 0xFF);
                sv.vy = 0x80 - (actor_rand_u8() & 0xFF);
                sv.vz = 0x80 - (actor_rand_u8() & 0xFF);
                esp_spawn_basic((((actor_rand_u8() & 1) + 0x10) << 16) | (((actor_rand_u8() & 0xFF) * 8) + 0x1FA0), arg0->rot_y.s, p[0].mtx, &sv);
            }
        }
        if (arg0->pos_y >= -0x31) {
            arg0->pos_y -= arg0->timer.s;
            arg0->timer.s = (s16)(arg0->timer.s * -1) >> 4;
            if (--arg0->phase_cnt.s == -1) {
                arg0->state.b.step = 5;
                arg0->timer.s = 0x96;
            }
            esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & 0xFF) * 8) + 0x1FA0), arg0->rot_y.s, p[0].mtx, NULL);
            esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & 0xFF) * 8) + 0x1FA0), arg0->rot_y.s, p[1].mtx, NULL);
            esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & 0xFF) * 8) + 0x1FA0), arg0->rot_y.s, p[2].mtx, NULL);
            sndmgr_queue_actor_sfx(1, arg0);
            pad_rumble_add_small(3, 0);
            pad_rumble_add_large(0xA, 0xFA, 0);
        }
        break;
    case 5:
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x40) != 0) {
            arg0->anim.word = (((actor_rand_u8() & 1) + 0x13) << 24) + 0x3F00;
        }
        if (--arg0->timer.s == -1) {
            s32 r = (s32)(actor_rand_u8() & 0xFF) + (s32)(actor_rand_u8() & 0xFF);
            arg0->state.b.step = 6;
            arg0->anim.word = (((r % 3) + 9) << 24) + 0x7F00;
        }
        if (!(arg0->timer.u & 3)) {
            p->tint_color -= 0x010101;
            p->rgba_color = camutil_bswap32(p->tint_color) | 0xFF;
        }
        if (!(arg0->anim.b.frame & 1)) {
            sv.vx = 0x80 - (actor_rand_u8() & 0xFF);
            sv.vy = 0x80 - (actor_rand_u8() & 0xFF);
            sv.vz = 0x80 - (actor_rand_u8() & 0xFF);
            esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & 0xFF) * 8) + 0x1FA0), arg0->rot_y.s, p[0].mtx, &sv);
        }
        break;
    case 6:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x20);
        p->scale_x.s -= 6;
        p->scale_y -= 0x20;
        p->scale_z += 0x10;
        if ((p->tint_color & 0xFF) != 0x20) {
            p->tint_color -= 1;
        }
        if (p->tint_color & 0xFF00) {
            p->tint_color -= 0x100;
        }
        if ((p->tint_color & 0xFF0000) != 0x300000) {
            p->tint_color -= 0x10000;
        }
        p->rgba_color = camutil_bswap32(p->tint_color) | 0xFF;
        if (arg0->anim.b.blend == 0x40) {
            arg0->state.b.step = 7;
        }
        break;
    case 7:
        break;
    }
}

void g5_tentacle_dormant_think_noop(void) {

}

void g5_tentacle_dormant_pose(Work_u14 *arg0, s32 arg1, s32 arg2) {
    extern s32 skelanim_step_euler_keyframe(Work_u14 *, s32, s32, s32);
    extern GState g_game_state;

    SubWork_u14 *sub = (SubWork_u14 *)arg0->f234;

    switch (((u8 *)arg0)[6]) {
    case 0:
        arg0->f1E8 = 0x0D000000;
        arg0->f68 = 0;
        arg0->f66 = 0;
        arg0->f64 = 0;
        arg0->f00 |= 2;
        *g_game_state.f19D38[arg0->f2B4 + 7] |= 2;
        sub->f124 = 0x1000;
        if (arg0->f270 & 1) {
            ((u8 *)arg0)[6] = 1;
        }
        break;
    case 1:
        ((u8 *)arg0)[6] += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x40);
        break;
    case 2:
        arg0->f04 = 0x01080000;
        arg0->f2B5 = 0;
        sub->f124 = 0;
        arg0->f00 &= ~2;
        *g_game_state.f19D38[arg0->f2B4 + 7] &= ~2;
        break;
    }
}

void g5_tentacle_damage_dispatch(void *arg0, s32 arg1, s32 arg2) {
    k_g5_tentacle_damage_react_tbl[(*(u8 *)((s8 *)(arg0) + (5))) - 1][(*(u8 *)((s8 *)(arg0) + (0x26E)))](arg0, arg1, arg2);
}

void g5_tentacle_damage_a_noop(void) {

}

void g5_tentacle_damage_b_noop(void) {

}

void g5_tentacle_death_dispatch(void *arg0, s32 arg1, s32 arg2) {
    extern void (*k_g5_tentacle_death_hit_tbl[])(void *, s32, s32, s32);

    s32 row = *(u8 *)((u8 *)arg0 + 5) - 1;
    s32 col = *(u8 *)((u8 *)arg0 + 0x26E);

    k_g5_tentacle_death_hit_tbl[row * 9 + col](arg0, arg1, arg2, col);
}

void g5_tentacle_death_noop(void) {

}

void g5_tentacle_attack_dispatch(void *arg0) {
    extern s32 k_g5_tentacle_death_hit_tbl;

    ((s32 (*)()) (&k_g5_tentacle_death_hit_tbl)[(*(u8 *)((s8 *)(arg0) + (5)))])();
}

void g5_tentacle_attack_noop(void) {

}

void g5_tentacle_corpse_noop(void) {

}

void g5_tentacle_player_hit_dispatch(void *arg0) {
    extern s32 k_g5_tentacle_death_hit_tbl;

    ((s32 (*)()) (&k_g5_tentacle_death_hit_tbl)[(*(u8 *)((s8 *)(arg0) + (5)))])();
}

void g5_tentacle_player_hit_knockback(EWork *arg0) {
    extern s16 actor_atan2_xz(s16, s16, s16, s16);
    extern void gte_rot_matrix_yxz(SVECTOR *, MATRIX *);
    extern void gte_apply_matrix_sv_asm(MATRIX *, SVECTOR *, s16 *);
    extern s32 skelanim_step_euler_keyframe(EWork *, s32, s32, s32);
    extern GState_u2 g_game_state;

    MATRIX mtx;
    SVECTOR sv;

    switch (arg0->state.b.b2) {
    case 0:
        arg0->state.b.b2 = 1;
        arg0->f1E8 = (((arg0->state.b.b1 & 1) + 3) << 24) + 0x300;
        arg0->f26F |= 0x80;
        sndmgr_queue_sfx_3d((((arg0->state.b.b1 & 1) + 1) << 16) | 0x04000001, &arg0->x.l);
        arg0->f25C |= 0x12;
        sv.vy = actor_atan2_xz(arg0->x.s.lo, arg0->z.s.lo, g_game_state.f19D40->x.s.lo, g_game_state.f19D40->z.s.lo);
        sv.vx = 0;
        sv.vz = 0;
        gte_rot_matrix_yxz(&sv, &mtx);
        sv.vx = 0x320;
        sv.vy = 0;
        gte_apply_matrix_sv_asm(&mtx, &sv, &arg0->f1E0);
    case 1:
        arg0->state.b.b2 += skelanim_step_euler_keyframe(arg0, arg0->f1A4, arg0->f218, 0x200);
        arg0->x.l += arg0->f1E0;
        arg0->z.l += arg0->f1E4;
        arg0->f1E0 >>= 1;
        arg0->f1E4 >>= 1;
        break;
    case 2:
        arg0->state.w = 0x01000000;
        arg0->f26F = 0;
        arg0->f25C &= ~0x12;
        break;
    }
}

void g5_tentacle_player_hit_launch(Work_u9 *arg0, s32 arg1, s32 arg2) {
    extern void pad_rumble_add_small(s32, s32);

    extern void pad_rumble_add_large(s32, s32, s32);
    extern s32 skelanim_step_euler_keyframe(Work_u9 *, s32, s32, s32);
    extern GState_u9 g_game_state;

    switch (arg0->f04.b.b2) {
    case 0:
        arg0->f1E8 = 0x02060300;
        arg0->f04.b.b2 = 1;
        arg0->f1E0 = 0x320;
        arg0->f1E4 = 0;
        g_game_state.f19A5C |= 0x40;
        arg0->f25C = 1;
        arg0->f26F |= 0x80;
        arg0->f00 |= 2;
        sndmgr_queue_sfx_3d(0x04010001, &arg0->f28);
        arg0->f206 = 5;
    case 1:
        arg0->f04.b.b2 += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400);
    case 2:
        arg0->f28 -= 0x64;
        if (arg0->f206 != 0) {
            arg0->f206--;
        }
        if ((arg0->f1AC & 1) && arg0->f206 == 0) {
            arg0->f04.b.b2 = 3;
            arg0->f1E8 = 0x300;
            arg0->f1E0 = 0;
            sndmgr_queue_sfx_3d(0x04020001, &arg0->f28);
            sndmgr_queue_sfx_3d(0x02290001, &arg0->f28);
            pad_rumble_add_small(3, 0);
            pad_rumble_add_large(6, 0xFA, 0);
        }
        break;
    case 3:
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400) != 0) {
            arg0->f1E8 = 0x01000300;
            arg0->f04.b.b2 = 4;
        }
        break;
    case 4:
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400) != 0) {
            arg0->f1E8 = 0x06000700;
            arg0->f04.b.b2 = 5;
            arg0->f25C = 0;
            arg0->f00 &= ~2;
            arg0->f26F &= 0x7F;
            g_game_state.f19A5C &= ~0x40;
        }
        break;
    case 5:
        if (skelanim_step_euler_keyframe(arg0, arg0->f1A4, arg0->f218, 0x10200) != 0) {
            arg0->f04.w = 0x01000000;
        }
        break;
    }
    actor_apply_local_vel_xz(arg0, 0x800);
}

void g5_tentacle_player_hit_slam_a(Work2_u10 *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_atan2_xz(s32, s32, s32, s32);
    extern void gte_rot_matrix_yxz(SVECTOR *, MATRIX *);
    extern void gte_apply_matrix_sv_asm(MATRIX *, SVECTOR *, s16 *);
    extern s32 skelanim_step_euler_keyframe(Work2_u10 *, s32, s32, s32);
    extern GState_u10 g_game_state;

    MATRIX mtx;
    SVECTOR sv;

    switch (arg0->state.b.step) {
    case 0:
        arg0->f1E8 = 0x04070700;
        arg0->state.b.step = 1;
        arg0->f26F |= 0x80;
        sndmgr_queue_sfx_3d(0x04020001, &arg0->f28);
        arg0->f25C |= 0x12;
        sv.vy = actor_atan2_xz(((s16 *)&arg0->f28)[1], ((s16 *)&arg0->f30)[1], g_game_state.f19D40->f2A, g_game_state.f19D40->f32);
        sv.vx = 0;
        sv.vz = 0;
        gte_rot_matrix_yxz(&sv, &mtx);
        sv.vx = 0x258;
        sv.vy = 0;
        gte_apply_matrix_sv_asm(&mtx, &sv, &arg0->f1E0);
    case 1:
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100) != 0) {
            arg0->f1E8 = 0x03000300;
            arg0->state.b.step = 2;
            arg0->f1F4 = 0xF;
        }
        arg0->f28 += arg0->f1E0;
        arg0->f30 += arg0->f1E4;
        arg0->f1E0 >>= 1;
        arg0->f1E4 >>= 1;
        break;
    case 2:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400);
        if (--arg0->f1F4 == -1) {
            arg0->f1E8 = 0x01000300;
            arg0->state.b.step = 3;
        }
        break;
    case 3:
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400) != 0) {
            arg0->f1E8 = 0x06000700;
            arg0->state.b.step = 4;
            arg0->f25C = 0;
            arg0->f00 &= ~2;
            arg0->f26F &= 0x7F;
            g_game_state.f19A5C &= ~0x40;
        }
        break;
    case 4:
        if (skelanim_step_euler_keyframe(arg0, arg0->f1A4, arg0->f218, 0x10200) != 0) {
            arg0->state.word = 0x01000000;
        }
        break;
    }
}

void g5_tentacle_player_hit_slam_b(EnemyWork_u2 *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_atan2_xz(s32, s32, s32, s32);
    extern void gte_rot_matrix_yxz(SVECTOR_u11 *, MATRIX *);
    extern void gte_apply_matrix_sv_asm(MATRIX *, SVECTOR_u11 *, s16 *);
    extern s32 skelanim_step_euler_keyframe(EnemyWork_u2 *, s32, s32, s32);
    extern GState_u11 g_game_state;

    MATRIX sp10;
    SVECTOR_u11 sp30;

    switch (arg0->state.b.f06) {
        case 0:
            arg0->f1E8.word = 0x05000700;
            arg0->state.b.f06 = 1;
            arg0->f26F |= 0x80;
            sndmgr_queue_sfx_3d(0x04020001, &arg0->f28);
            arg0->f25C |= 0x12;
            sp30.vy = actor_atan2_xz(arg0->f28.h.lo, arg0->f30.h.lo, g_game_state.f19D40->f28.h.lo, g_game_state.f19D40->f30.h.lo);
            sp30.vx = 0;
            sp30.vz = 0;
            gte_rot_matrix_yxz(&sp30, &sp10);
            sp30.vx = 600;
            sp30.vy = 0;
            gte_apply_matrix_sv_asm(&sp10, &sp30, &arg0->f1E0);
        case 1:
            if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100) != 0) {
                arg0->f1E8.word = 0x03000300;
                arg0->state.b.f06 = 2;
                arg0->f1F4 = 15;
            }
            arg0->f28.w += arg0->f1E0;
            arg0->f30.w += arg0->f1E4;
            arg0->f1E0 >>= 1;
            arg0->f1E4 >>= 1;
            if (arg0->f1E8.bytes.b1 == 3 || arg0->f1E8.bytes.b1 == 11) {
                sndmgr_play_footstep_sfx(2, 0, arg0);
            }
            break;
        case 2:
            skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400);
            arg0->f1F4--;
            if (arg0->f1F4 == -1) {
                arg0->f1E8.word = 0x01000300;
                arg0->state.b.f06 = 3;
            }
            break;
        case 3:
            if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400) != 0) {
                arg0->f1E8.word = 0x06000700;
                arg0->state.b.f06 = 4;
                arg0->f25C = 0;
                arg0->f00 &= ~2;
                arg0->f26F &= 0x7F;
                g_game_state.f19A5C &= ~0x40;
            }
            break;
        case 4:
            if (skelanim_step_euler_keyframe(arg0, arg0->f1A4, arg0->f218, 0x10200) != 0) {
                arg0->state.word = 0x01000000;
            }
            break;
    }
}

void g5_tentacle_player_dead_dispatch(void *arg0) {
    ((s32 (*)()) (&k_g5_tentacle_pl_dead_tbl)[(*(u8 *)((s8 *)(arg0) + (5)))])();
}

void g5_tentacle_update_chain_mtx(s32 arg0, s32 arg1) {
    extern s32 gte_rot_matrix_yxz();

    s32 temp_s0;
    s32 temp_s0_2;
    s32 temp_s0_3;
    s32 temp_s0_4;

    temp_s0 = arg0 + 0x14;
    gte_rot_matrix_yxz(arg0 + 0x64, temp_s0);
    temp_s0_2 = arg1 + 0x38;
    gte_comp_matrix_asm(temp_s0, arg1 + 8, temp_s0_2);
    temp_s0_3 = arg1 + 0x1B0;
    gte_comp_matrix_asm(temp_s0_2, arg1 + 0x180, temp_s0_3);
    temp_s0_4 = arg1 + 0x328;
    gte_comp_matrix_asm(temp_s0_3, arg1 + 0x2F8, temp_s0_4);
    gte_comp_matrix_asm(temp_s0_4, arg1 + 0x470, arg1 + 0x4A0);
}

void g5_tentacle_update_part_rot(s32 arg0, s32 arg1) {
    extern s32 gte_rot_matrix_yxz();

    gte_rot_matrix_yxz(arg1 + 0x58, arg1 + 8);
    gte_rot_matrix_yxz(arg1 + 0x1D0, arg1 + 0x180);
    gte_rot_matrix_yxz(arg1 + 0x348, arg1 + 0x2F8);
    gte_rot_matrix_yxz(arg1 + 0x4C0, arg1 + 0x470);
}

s32 g5_tentacle_init_morph(s32 arg0, s32 arg1) {
    return skin_alloc_joint_blend_bufs(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))), (s32) &g_g5_tentacle_skin_joint_2, skin_alloc_joint_blend_bufs(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))), (s32) &g_g5_tentacle_skin_joint_1, skin_alloc_joint_blend_bufs(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))), (s32) &g_g5_tentacle_skin_joint_0, arg1)));
}

s32 g5_tentacle_step_morph(s32 arg0) {
    s32 temp_s0;
    s32 var_v1;
    s32 n;

    temp_s0 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    skin_blend_joint_vertices(arg0, temp_s0, (s32) &g_g5_tentacle_skin_joint_0);
    skin_blend_joint_vertices(arg0, temp_s0, (s32) &g_g5_tentacle_skin_joint_1);
    skin_blend_joint_vertices(arg0, temp_s0, (s32) &g_g5_tentacle_skin_joint_2);
    if (g_gfx_camera_state.unk1E4 != 0) {
        g_gfx_camera_state.unk1E4 += 1;
        if (g_gfx_camera_state.unk1E4 == 8) {
            g_gfx_camera_state.unk1E4 = 0;
        }
        n = (*(s16 *)((s8 *)((*(s32 **)((s8 *)((*(s32 **)((s8 *)(temp_s0) + (0xC8)))) + (4)))) + (0xE)));
        for (var_v1 = 0; var_v1 < n; var_v1++) {
        }
    }
    return skin_submit_scaled_part_dl(arg0, temp_s0);
}

void g5_tentacle_turn_pitch(Obj *arg0, s32 arg1, s32 arg2, s32 arg3) {
    extern s32 actor_atan2_xz(s32, s32, s32, s32);

    s32 target;
    s32 diff;
    u16 cur;

    target = actor_atan2_xz(arg0->f2E, (s16)(-arg0->f32), (s16)arg1, (s16)(-arg2));
    cur = arg0->f64;
    diff = (arg3 + (target - cur)) & 0xFFF;
    if (diff < ((s16)arg3 * 2)) {
        arg0->f64 = target;
    } else {
        arg0->f64 = cur - arg3;
        if ((u32)diff < 0x801U) {
            s32 d = arg3 * 2;
            arg0->f64 = (cur - arg3) + d;
            if (d & 1) {
                arg0->f64 = (u16)(arg3 ^ (arg3 >> 1) ^ (arg3 >> 2));
            }
        }
    }
}

void g5_tentacle_update_base_hitbox(Work_u18 *arg0) {
    extern s32 col_actor_vs_actor(void *, void *);

    SVec d;
    Part_u2_2 *p0 = arg0->f234;
    Part_u2_2 *p1 = &p0[1];

    arg0->f120.l = p1->f4C;
    arg0->f124.l = p1->f50;
    arg0->f128.l = p1->f54;
    arg0->f140.l = p0->f4C;
    arg0->f144.l = p0->f50;
    arg0->f148.l = p0->f54;
    d.x = arg0->f140.h.lo - arg0->f120.h.lo;
    d.y = arg0->f144.h.lo - arg0->f124.h.lo;
    d.z = arg0->f148.h.lo - arg0->f128.h.lo;
    arg0->f160 = arg0->f120.l + (d.x >> 2);
    arg0->f164 = arg0->f124.l + (d.y >> 2);
    arg0->f168 = arg0->f128.l + (d.z >> 2);
    arg0->f180 = arg0->f120.l + (d.x >> 1);
    arg0->f184 = arg0->f124.l + (d.y >> 1);
    arg0->f188 = arg0->f128.l + (d.z >> 1);
    arg0->fD = 0xFF;
    arg0->f2BC &= 0xFFF9;
    arg0->f2BC |= col_actor_vs_actor(&g_player_actor, arg0) << 1;
}

void g5_tentacle_update_tip_hitbox(void *arg0) {
    extern s32 col_actor_vs_actor();
    extern GlobalC76B0_u2 g_game_state;

    SVECTOR_u19 sp10;
    void *s0;
    G5TentacleSegment *v1;
    G5TentacleSegment *a1;

    s0 = g_game_state.unk_19D38[*(u8 *)((s8 *)arg0 + 0x2B4) - 1];
    v1 = *(G5TentacleSegment **)((s8 *)s0 + 0x234);
    a1 = &v1[3];
    *(s32 *)((s8 *)arg0 + 0x120) = a1->pos_x.w;
    *(s32 *)((s8 *)arg0 + 0x124) = a1->pos_y.w;
    *(s32 *)((s8 *)arg0 + 0x128) = a1->pos_z.w;
    a1 = &v1[2];
    *(s32 *)((s8 *)arg0 + 0x140) = a1->pos_x.w;
    *(s32 *)((s8 *)arg0 + 0x144) = a1->pos_y.w;
    *(s32 *)((s8 *)arg0 + 0x148) = a1->pos_z.w;
    a1 = &v1[1];
    *(s32 *)((s8 *)arg0 + 0x160) = a1->pos_x.w;
    *(s32 *)((s8 *)arg0 + 0x164) = a1->pos_y.w;
    *(s32 *)((s8 *)arg0 + 0x168) = a1->pos_z.w;
    sp10.vx = *(s16 *)((s8 *)arg0 + 0x142) - *(s16 *)((s8 *)arg0 + 0x162);
    sp10.vy = *(s16 *)((s8 *)arg0 + 0x146) - *(s16 *)((s8 *)arg0 + 0x166);
    sp10.vz = *(s16 *)((s8 *)arg0 + 0x14A) - *(s16 *)((s8 *)arg0 + 0x16A);
    *(s32 *)((s8 *)arg0 + 0x180) = *(s32 *)((s8 *)arg0 + 0x160) + (sp10.vx >> 1);
    *(s32 *)((s8 *)arg0 + 0x184) = *(s32 *)((s8 *)arg0 + 0x164) + (sp10.vy >> 1);
    *(s32 *)((s8 *)arg0 + 0x188) = *(s32 *)((s8 *)arg0 + 0x168) + (sp10.vz >> 1);
    *(u8 *)((s8 *)arg0 + 0xD) = 0xFF;
    *(u16 *)((s8 *)s0 + 0x2BC) &= 0xFFF9;
    *(u16 *)((s8 *)s0 + 0x2BC) |= col_actor_vs_actor(arg0, &g_player_actor) * 6;
}

Work33 *g5_tentacle_spawn_tip_hitbox(s32 arg0, Work33 *arg1) {
    extern GameState_u2 g_game_state;

    GameState_u2 *g = &g_game_state;
    Work33 **slot;
    Work33 *p;
    Work33 *dst;
    s32 cnt;
    s32 i;
    s32 j;
    s32 res;

    slot = g->f1D40;
    cnt = 32;
    while ((*slot)->f00 & 1) {
        cnt--;
        slot++;
        if (cnt == 0) {
            break;
        }
    }
    if (slot >= g->s18000.f28C) {
        g->s18000.f28C = slot + 1;
    }
    p = g->s18000.f284;
    *slot = p;
    g->s18000.f1A76++;
    dst = p;
    dst->f258 = arg1->f258;
    dst->f218 = arg1->f218;
    dst->f1A4 = arg1->f1A4;
    dst->f220 = arg1->f220;
    dst->f21C = arg1->f21C;
    dst->f228 = arg1->f228;
    dst->f224 = arg1->f224;
    dst->f230 = arg1->f230;
    dst->f22C = arg1->f22C;
    dst->fC4 = arg1->fC4;
    dst->f6C = 0x808080;
    dst->fDC = 0x808080FF;
    dst->f26B = arg1->f26B;
    dst->f1A1 = arg1->f1A1;
    dst->f1A0 = arg1->f1A0;
    dst->fCC = dst->fC4 + 0x1C;
    dst->f08 = arg1->f08;
    dst->f1AA = arg1->f1AA;
    dst->f1A2 = arg1->f1A2;
    dst->f25E = arg1->f25E;
    dst->f2A0 = arg1->f2A0;
    dst->f2A4 = arg1->f2A4;
    dst->f09 = arg1->f09;
    dst->f120 = arg1->f120;
    dst->f140 = arg1->f140;
    dst->f160 = arg1->f160;
    dst->f1B8 = arg1->f1B8;
    dst->f1D8 = arg1->f1D8;
    dst->f70 = arg1->f70;
    dst->f34 = arg1->f34;
    dst->f36 = arg1->f36;
    dst->f38 = arg1->f38;
    dst->f212 = arg1->f212;
    dst->f26A = arg1->f26A;
    dst->f284 = arg1->f284;
    res = mdlutil_clone_model_instance(arg1, p, (u8 *)dst + 0x300);
    dst->f28 = arg1->f28;
    dst->f2C = arg1->f2C;
    dst->f30 = arg1->f30;
    dst->f64 = 0;
    dst->f66 = 0;
    dst->f68 = 0;
    {
        u16 *d = &dst->m[0][0];
        u16 *s;
        i = 2;
        s = &k_gte_identity_rot3x3[0][0];
        do {
            u16 *dp = d;
            u16 *sp;
            j = 2;
            sp = s;
            do {
                *dp++ = *sp++;
            } while (--j != -1);
            d += 3;
            s += 3;
        } while (--i != -1);
    }
    dst->f00 = 1;
    dst->f0C = cnt;
    dst->f04 = 0;
    dst->f26C = 0;
    dst->f26F = 0;
    dst->f1F0 = 0;
    dst->f1E6 = 0;
    dst->f268 = 0;
    dst->f278 = 0;
    dst->f27A = 0x1000;
    dst->f270 = 0;
    dst->f272 = 0;
    dst->f274 = 0;
    dst->f276 = 0;
    dst->f1F4 = 0;
    dst->f1F6 = 0;
    dst->f1EC = g->s18000.f1A76 & 7;
    dst->f2A0 = 0;
    dst->f2A4 = 0;
    dst->f280 = 0;
    g->s18000.f284 = skelanim_assign_part_buffer(dst, res);
    if (((u32)dst << 1) & 1U) {
        s32 a = dst->f258;
        s32 b = dst->f218;
        p = (Work33 *)dst->f1A4;
        dst->f258 = a + b;
        dst->f1A4 = (s32)p;
        dst->f218 = a - b;
    }
    return dst;
}

void g5_tentacle_update_rumble(Work33_u21 *arg0) {
    extern void pad_rumble_add_large(s32, s32, s32, Work33_u21 *);
    extern S_800c76b0 g_game_state;

    Work33_u21 *p;
    u32 tmp;
    u32 f;

    g_game_state.unk19D40->f2BF &= ~(2 << arg0->f2B4);
    tmp = arg0->f2BE;
    if (tmp != 0) {
        arg0->f2BE = tmp - 1;
        p = g_game_state.unk19D40;
        tmp = arg0->f2B4;
        f = p->f2BF;
        f |= (2 << tmp);
        p->f2BF = f;
        pad_rumble_add_large(3, 0x82, 0, p);
        pad_rumble_add_ramp(0x19, 0x82, 0, 3);
    } else if ((((u32)arg0 << 1) & 1U) != 0) {
        f = arg0->f2B4;
        arg0->f2BF = f;
    }
}

void g5_tentacle_update_tip_vis(void *arg0) {
    switch ((*(u8 *)((s8 *)(arg0) + (0x2BF)))) {
    case 0:
        break;
    case 1:
        (*(s32 *)((*(u8 **)((s8 *)(arg0) + (0x234))) + 0x5E0)) =
            ((*(s32 *)((*(u8 **)((s8 *)(arg0) + (0x234))) + 0x5E0)) & ~0x4000) | 0x40;
        (*(u8 *)((s8 *)(arg0) + (0x2BF))) = 2U;
        (*(u16 *)((s8 *)(arg0) + (0x2C0))) = 0x96U;
    case 2:
        if (--(*(u16 *)((s8 *)(arg0) + (0x2C0))) == 0xFFFF) {
            (*(u8 *)((s8 *)(arg0) + (0x2BF))) = 3U;
        }
        break;
    case 3:
        (*(s32 *)((*(u8 **)((s8 *)(arg0) + (0x234))) + 0x5E0)) =
            ((*(s32 *)((*(u8 **)((s8 *)(arg0) + (0x234))) + 0x5E0)) | 0x4000) & ~0x40;
        (*(u8 *)((s8 *)(arg0) + (0x2BF))) = 0U;
        break;
    }
}

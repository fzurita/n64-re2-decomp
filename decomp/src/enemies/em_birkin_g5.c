/* enemies/em_birkin_g5.c (3 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

typedef enum BirkinG5IdleStep {
    G5_IDLE_INIT = 0,
    G5_IDLE_LOOP = 1
} BirkinG5IdleStep;

typedef enum BirkinG5CrawlStep {
    G5_CRAWL_PULL_INIT    = 0,
    G5_CRAWL_PULL         = 1,
    G5_CRAWL_RECOVER_INIT = 2,
    G5_CRAWL_RECOVER      = 3
} BirkinG5CrawlStep;

typedef enum BirkinG5IntroStep {
    G5_INTRO_WAIT            = 0,
    G5_INTRO_SPAWN_TENTACLES = 1,
    G5_INTRO_EMERGE_A        = 2,
    G5_INTRO_ROAR_A_INIT     = 3,
    G5_INTRO_ROAR_A          = 4,
    G5_INTRO_SLAM_TENTACLES  = 5,
    G5_INTRO_EMERGE_B        = 6,
    G5_INTRO_RETRACT_INIT    = 7,
    G5_INTRO_RETRACT         = 8,
    G5_INTRO_SWAY_INIT       = 9,
    G5_INTRO_SWAY            = 10,
    G5_INTRO_FLICK_INIT      = 11,
    G5_INTRO_FLICK           = 12,
    G5_INTRO_READY_INIT      = 13,
    G5_INTRO_READY           = 14
} BirkinG5IntroStep;

typedef enum BirkinG5RetreatStep {
    G5_RETREAT_INIT    = 0,
    G5_RETREAT_SLITHER = 1
} BirkinG5RetreatStep;

typedef enum BirkinG5DevourStep {
    G5_DEVOUR_GRAB_INIT = 0,
    G5_DEVOUR_GRAB      = 1,
    G5_DEVOUR_CHEW_INIT = 2,
    G5_DEVOUR_CHEW      = 3
} BirkinG5DevourStep;

typedef enum BirkinG5FlinchStep {
    G5_FLINCH_INIT = 0,
    G5_FLINCH_PLAY = 1
} BirkinG5FlinchStep;

typedef enum BirkinG5DeathStep {
    G5_DEATH_INIT           = 0,
    G5_DEATH_AGONY_A        = 1,
    G5_DEATH_AGONY_B        = 2,
    G5_DEATH_SLUMP_ANIM     = 3,
    G5_DEATH_COLLAPSE_MORPH = 4,
    G5_DEATH_DONE           = 5
} BirkinG5DeathStep;

typedef enum BirkinG5PlDevourStep {
    G5_PL_DEVOUR_INIT   = 0,
    G5_PL_DEVOUR_PULL   = 1,
    G5_PL_DEVOUR_FINISH = 2
} BirkinG5PlDevourStep;

typedef enum BirkinG5JawIdleStep {
    G5_JAW_IDLE_INIT  = 0,
    G5_JAW_IDLE_OPEN  = 1,
    G5_JAW_IDLE_CLOSE = 2
} BirkinG5JawIdleStep;

typedef enum BirkinG5JawBiteStep {
    G5_JAW_BITE_INIT    = 0,
    G5_JAW_BITE_WINDUP  = 1,
    G5_JAW_BITE_LUNGE   = 2,
    G5_JAW_BITE_HOLD    = 3,
    G5_JAW_BITE_RETRACT = 4
} BirkinG5JawBiteStep;

typedef enum BirkinG5JawRecoilStep {
    G5_JAW_RECOIL_INIT      = 0,
    G5_JAW_RECOIL_OSCILLATE = 1
} BirkinG5JawRecoilStep;

typedef enum BirkinG5JawRoarStep {
    G5_JAW_ROAR_INIT       = 0,
    G5_JAW_ROAR_OPEN       = 1,
    G5_JAW_ROAR_CLOSE      = 2,
    G5_JAW_ROAR_SNAP_INIT  = 3,
    G5_JAW_ROAR_SNAP_DOWN  = 4,
    G5_JAW_ROAR_SNAP_UP    = 5,
    G5_JAW_ROAR_CURVE_INIT = 6,
    G5_JAW_ROAR_CURVE_PLAY = 7
} BirkinG5JawRoarStep;

typedef enum BirkinG5JawChewStep {
    G5_JAW_CHEW_INIT   = 0,
    G5_JAW_CHEW_OPEN   = 1,
    G5_JAW_CHEW_CHOMP  = 2,
    G5_JAW_CHEW_REOPEN = 3
} BirkinG5JawChewStep;

typedef enum BirkinG5JawDeathStep {
    G5_JAW_DEATH_INIT      = 0,
    G5_JAW_DEATH_WIDE_OPEN = 1,
    G5_JAW_DEATH_THRASH    = 2,
    G5_JAW_DEATH_LOCK_OPEN = 3,
    G5_JAW_DEATH_SLACK     = 4,
    G5_JAW_DEATH_DONE      = 5
} BirkinG5JawDeathStep;

typedef struct {
    u8 pad00[0x8];
    u8 actor_id[0x50];
    u8 rot_xy_buf[0x2];
    s16 rot_y_5a;
    u8 pad5C[0x11C];
} BirkinG5MainPart;
typedef struct {
    u32 be_flg;
    u8 routine_0;
    u8 pad05[0x8];
    u8 actor_slot_idx;
    u8 pad0E[0x1A];
    s32 pos_x;
    u8 pad2C[0x3A];
    s16 rot_y;
    u8 pad68[0x13C];
    s32 ext_anim_tbl;
    u8 pad1A8[0x41];
    u8 move_cnt;
    u8 pad1EA[0x2E];
    s32 ext_anim_data;
    u8 pad21C[0x18];
    BirkinG5MainPart *parts_ptr;
    u8 pad238[0x18];
    void *target_actor;
    u8 pad254[0x1B];
    u8 dmg_type_flg;
    u8 pad270[0x4D];
    u8 flinch_cnt;
    u8 flinch_timer;
    u8 pad2BF[0x3];
    u16 blood_fx_timer;
    u8 pad2C4;
    u8 eye_target_idx;
} BirkinG5MainWork;
typedef struct {
    u8 pad[0x19A60];
    u32 game_status_flg1;
} BirkinG5GameStateMain;
typedef struct {
    u8 pad[0x2B8];
    void *jaw_timer;
} BirkinG5PlayerSlot;
typedef struct {
    u8 pad00[0xC];
    s16 morph_frame;
    u8 pad0E[2];
    s16 morph_rate;
} BirkinG5MorphCtrl;
typedef struct BirkinG5InitPart BirkinG5InitPart;
struct BirkinG5InitPart {
    u32 be_flg;
    u8 pad04[0x18];
    s32 trans_x;
    s32 trans_y;
    s32 trans_z;
    u8 pad28[0x10];
    union {
        u8 raw[0x2C];
        struct {
            u8 mat[0x14];
            s32 pos[3];
        } s;
    } world_mtx;
    void *parent_mtx;
    u8 pad68[0x64];
    u32 part_aux_flg;
    u8 padD0[0x50];
    BirkinG5MorphCtrl *morph_ctrl;
    u8 pad124[8];
    BirkinG5InitPart *child_or_col_x;
    s16 col_z_or_rot_x;
    s16 col_w_or_rot_y;
    s16 col_h_or_rot_z;
    s16 col_d_or_vel_x;
    s16 col_ofs_x;
    s16 col_ofs_z;
    u8 pad13C[0x3C];
};
typedef struct {
    u32 be_flg;
    u32 routine_0;
    u8 actor_id;
    u8 pad09[0x5D];
    s16 rot_y;
    u8 pad68[0xC4];
    s16 child_or_col_x;
    s16 col_y;
    s16 col_z_or_rot_x;
    s16 col_w_or_rot_y;
    s16 col_h_or_rot_z;
    s16 col_d_or_vel_x;
    s16 col_ofs_x;
    s16 col_ofs_z;
    u8 pad13C[0x10];
    s16 hit_cyl_x;
    s16 hit_cyl_y;
    s16 hit_cyl_z;
    s16 hit_cyl_r;
    s16 hit_cyl_h;
    s16 hit_cyl_p0;
    s16 hit_cyl_p1;
    s16 hit_cyl_p2;
    u8 pad15C[0x8C];
    s32 anim_ctrl;
    u8 pad1EC;
    s8 anim_aux_a;
    s8 anim_aux_b;
    s8 anim_aux_c;
    u8 pad1F0[2];
    s16 hp;
    u8 pad1F4[0x14];
    u8 col_work_buf[0x2C];
    BirkinG5InitPart *parts_ptr;
    u8 pad238[0x24];
    s8 boss_flg_a;
    s8 boss_flg_b;
    u8 pad25E[6];
    s16 init_param_a;
    u8 pad266[2];
    s16 init_param_b;
    u8 pad26A[2];
    s16 init_param_c;
    u8 pad26E;
    s8 dmg_type_flg;
    u8 pad270[0x14];
    s32 ai_mode_val;
    u8 pad288[2];
    s16 ai_dist_val;
    s32 phase_flags;
    u8 pad290[0x14];
    void (*morph_cb)(void *);
    u8 pad2A8[0xC];
    s8 jaw_work;
    s8 jaw_sub_state;
    s8 jaw_aux_b;
    s8 jaw_phase;
    s16 jaw_timer;
    u8 pad2BA[5];
    s8 tentacle_phase;
    s8 tentacle_idx;
    s8 hit_react_cnt;
    u8 pad2C2[2];
    s8 crawl_order_idx;
    s8 eye_target_idx;
} BirkinG5InitWork;
typedef struct {
    u8 be_flg;
    u8 eye_b1;
    u8 eye_b2;
    u8 eye_b3;
    s16 routine_0;
    s16 routine_2;
    s16 actor_id;
    s16 eye_target_v;
    u8 pad0C[0x10];
} BirkinG5PartInitEntry;
typedef struct {
    u8 pad00[0x2C];
    s32 pos_y;
} BirkinG5TentacleSlot;
typedef struct {
    u8 pad0[0x18284];
    s32 evt_anim_buf;
    u8 pad18288[0x10];
    void *grab_handler_tbl[0x40];
    void *spec_death_handler_tbl[0x40];
    u8 pad18498[0x19A3C - 0x18498];
    u32 sys_flg_0;
    u8 pad19A40[0x19D44 - 0x19A40];
    BirkinG5TentacleSlot *tentacle_0;
} BirkinG5GameStateInit;
typedef struct {
    u8 pad0[0x19A3C];
    s32 sys_flg_0;
    u8 pad1[0x19AA8 - 0x19A40];
    s32 pl_pos_x;
    s32 pl_pos_y;
    s32 pl_pos_z;
    u8 pad2[0x19C72 - 0x19AB4];
    s16 pl_hp;
    u8 pad3[0x19CEF - 0x19C74];
    u8 pl_status_flg;
} BirkinG5GameStateIdle;
typedef struct {
    u8 pad0[4];
    u8 routine_0;
    u8 routine_1;
    u8 routine_2;
    u8 routine_3;
    u8 pad08[0x20];
    s32 pos_x;
    u8 pad2C[0x1BC];
    s32 anim_ctrl;
    u8 pad1EC[8];
    s16 step_timer;
    u8 pad1F6[0x10];
    s8 crawl_step_a;
    u8 crawl_step_b;
    u8 pad208[0x84];
    u32 phase_flags;
    u8 pad290[0x34];
    u8 crawl_order_idx;
} BirkinG5IdleWork;
typedef struct {
    u8 pad0[4];
    s32 routine_word;
} BirkinG5IdleHdr;
typedef struct {
    u8 b[4][4];
} BirkinG5CrawlOrderTbl;
typedef struct {
    u8 pad0[0xC];
    s16 morph_frame;
    u8 pad0E[2];
    s16 morph_rate;
    u8 pad12[2];
    s16 eye_state_flg;
    u8 pad16[2];
    s16 morph_weight;
} BirkinG5IntroMorphCtrl;
typedef struct {
    u8 pad0[0x20];
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } h;
    } trans_y;
    u8 pad24[0xFC];
    BirkinG5IntroMorphCtrl *morph_ctrl;
    s16 morph_speed;
    u8 pad126[0x52];
} BirkinG5IntroPart;
typedef struct {
    u32 be_flg;
    union {
        u32 w;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } routine_0;
    u8 pad08[0x20];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x1B4];
    u32 anim_ctrl;
    u8 pad1EC[8];
    s16 step_timer;
    u8 pad1F6[0x3E];
    BirkinG5IntroPart *parts_ptr;
    u8 pad238[0x24];
    u8 boss_flg_a;
    u8 pad25D[0x13];
    u16 turn_step;
    u8 pad272[0x42];
    s8 jaw_work;
    s8 jaw_sub_state;
} BirkinG5IntroWork;
typedef struct {
    u8 pad0[0x19D44];
    BirkinG5IntroWork *tentacle_0;
    BirkinG5IntroWork *tentacle_1;
    BirkinG5IntroWork *tentacle_2;
    BirkinG5IntroWork *tentacle_3;
} BirkinG5GameStateIntro;
typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR;
typedef struct {
    u8 pad0[0xC];
    s16 morph_frame;
} BirkinG5DevourMorphCtrl;
typedef struct {
    u8 pad0[0x38];
    u8 world_mtx[0xE8];
    BirkinG5DevourMorphCtrl *morph_ctrl;
    u8 pad124[0x54];
} BirkinG5DevourPart;
typedef struct {
    u32 be_flg;
    u8 pad04[0x2];
    u8 routine_2;
    u8 pad07[0x5F];
    u16 rot_y;
    u8 pad68[0x180];
    union {
        s32 w;
        struct { u8 b0, b1, b2, b3; } b;
    } anim_ctrl;
    u8 pad1EC[0xA];
    s16 action_timer;
    u8 pad1F8[0x2C];
    s32 sec_anim_tbl;
    s32 sec_anim_data;
    u8 pad22C[0x8];
    BirkinG5DevourPart *parts_ptr;
    u8 pad238[0x37];
    u8 dmg_type_flg;
    u8 pad270[0x44];
    s8 jaw_work;
    s8 jaw_sub_state;
} BirkinG5DevourWork;
typedef struct {
    u8 pad0[0x19A80];
    u32 shadow_render_flg;
    u8 pad19A84[0x1F2];
    s16 pl_max_hp;
    u8 pad19C78[0x2C];
    s32 pl_anim_tbl;
    s32 pl_anim_data;
    u8 pad19CAC[0x24];
    BirkinG5DevourWork *pl_target_ptr;
    u8 pad19CD4[0x1B];
    u8 pl_status_flg;
} BirkinG5GameStateDevour;
typedef struct {
    u8 pad0[0x19A4E];
    u16 hit_pos_x_lo;
    u8 pad19A50[0x2];
    u16 hit_pos_y_lo;
    u8 pad19A54[0x2];
    u16 hit_pos_z_lo;
} BirkinG5GameStateHitPosA;
typedef struct {
    u8 pad0[0x38];
    u8 world_mtx[0x16];
    u16 world_tx_lo;
    u8 pad50[0x2];
    u16 world_ty_lo;
    u8 pad54[0x2];
    u16 world_tz_lo;
    u8 pad58[0x120];
} BirkinG5BloodPartA;
typedef struct {
    u8 pad0[0x66];
    s16 rot_y;
    u8 pad68[0x1CC];
    BirkinG5BloodPartA *parts_ptr;
} BirkinG5BloodWorkA;
typedef struct { s16 vx, vy, vz; } BirkinG5BloodSvecB;
typedef struct { u8 pad0[0x38]; u8 mat[0x16]; u16 world_tx_lo; u8 pad50[2]; u16 world_ty_lo; u8 pad54[2]; u16 world_tz_lo; u8 pad58[0x120]; } BirkinG5BloodPartB;
typedef struct { u8 pad0[0x66]; s16 rot_y; u8 pad68[0x1CC]; BirkinG5BloodPartB *parts_ptr; } BirkinG5BloodWorkB;
typedef struct { u8 pad0[0x19A4E]; u16 hit_pos_x_lo; u8 pad19A50[2]; u16 hit_pos_y_lo; u8 pad19A54[2]; u16 hit_pos_z_lo; } BirkinG5GameStateHitPosB;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} BirkinG5BloodSvecC;
typedef struct {
    u8 pad00[0x38];
    u8 world_mtx[0x16];
    u16 world_tx_lo;
    u16 pad50;
    u16 world_ty_lo;
    u16 pad54;
    u16 world_tz_lo;
    u8 pad58[0x120];
} BirkinG5BloodPartC;
typedef struct {
    u8 pad00[0x66];
    s16 rot_y;
    u8 pad68[0x1CC];
    BirkinG5BloodPartC *parts;
} BirkinG5BloodWorkC;
typedef struct {
    u8 pad00[0x19A4E];
    u16 hit_pos_x_lo;
    u16 pad1;
    u16 hit_pos_y_lo;
    u16 pad2;
    u16 hit_pos_z_lo;
} BirkinG5GameStateHitPosC;
typedef struct {
    u8 pad0[0x66];
    s16 rot_y;
    u8 pad68[0x1CC];
    u8 *parts_ptr;
} BirkinG5BloodWorkD;
typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;
typedef struct {
    u8 pad00[0x107E];
    s16 pl_foot_y_lo;
} BirkinG5PlayerPartRef;
typedef struct {
    u8 pad00[0x18000];
    struct {
        u8 pad00[0x1AA8];
        union {
            s32 w;
            struct { s16 hi, lo; } h;
        } pl_pos_x;
        s32 pl_pos_y;
        union {
            s32 w;
            struct { s16 hi, lo; } h;
        } pl_pos_z;
        u8 pad1AB4[0x32];
        s16 pl_rot_y;
        u8 pad1AE8[0x1CC];
        BirkinG5PlayerPartRef *pl_parts_ptr;
    } s18000;
} BirkinG5GameStateDmg;
typedef struct {
    u8 pad00[4];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } routine_0;
    u8 pad08[0x20];
    union {
        s32 w;
        struct { s16 hi, lo; } h;
    } pos_x;
    s32 pos_y;
    union {
        s32 w;
        struct { s16 hi, lo; } h;
    } pos_z;
    u8 pad34[0x10E];
    s16 dmg_col_a;
    u8 pad144[2];
    s16 dmg_col_b;
    u8 pad148[2];
    s16 dmg_col_c;
    u8 pad14C[0x122];
    u8 dmg_hit_zone;
    u8 pad26F[0x29];
    s32 dmg_accum;
    u8 pad29C[0x21];
    s8 flinch_cnt;
    u8 flinch_timer;
    u8 pad2BF[2];
    s8 hit_react_cnt;
    u16 blood_fx_timer;
} BirkinG5DmgWork;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} BirkinG5DeathPathSvec;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x1AA8];
        s32 pl_pos_x;
        s32 pl_pos_y;
        s32 pl_pos_z;
        u8 pad1AB4[0x32];
        u16 pl_rot_y;
        u8 pad1AE8[0x1CC];
        u8 *pl_parts_ptr;
    } s18000;
} BirkinG5GameStateDeath;
typedef struct {
    u8 pad0[6];
    u8 routine_2;
    u8 pad7[0x21];
    s32 pos_x;
    u8 pad2C[4];
    s32 pos_z;
    u8 pad34[0x32];
    u16 rot_y;
    u8 pad68[0x180];
    union {
        s32 w;
        struct {
            u8 b0;
            u8 anim_frame;
            u8 b2;
            u8 b3;
        } b;
    } anim_ctrl;
    u8 pad1EC[0xA];
    s16 action_timer;
    u8 pad1F8[8];
    s16 grapple_ofs_x;
    u8 pad202[2];
    s16 grapple_ofs_z;
    u8 pad206[0x56];
    s8 boss_flg_a;
    u8 pad25D[0x12];
    u8 dmg_type_flg;
} BirkinG5DeathWork;
typedef struct {
    u8 pad0[0x19A5C];
    u32 game_status_flg;
    u8 pad19A60[0x86];
    u16 pl_rot_y;
} BirkinG5GameStateDeathChk;
typedef struct {
    u8 pad00[0x19A3C];
    u32 sys_flg_0;
    u8 pad19A40[0x68];
    s32 pl_pos_x;
    s32 pl_pos_y;
    s32 pl_pos_z;
    u8 pad19AB4[0x1BE];
    s16 pl_hp;
    u8 pad19C74[0x7B];
    u8 pl_status_flg;
} BirkinG5GameStatePlHit;
typedef struct {
    u8 pad00[0xC];
    s16 morph_frame;
    u8 pad0E[0xA];
    s16 morph_weight;
} BirkinG5JawMorphCtrl;
typedef struct {
    u8 pad00[0x120];
    BirkinG5JawMorphCtrl *morph_ctrl;
} BirkinG5JawPart;
typedef struct {
    u8 pad00[4];
    s32 routine_0;
    u8 pad08[0x1EA];
    s16 hp;
    u8 pad1F4[0x98];
    u32 phase_flags;
    u8 pad290[0x24];
    s8 jaw_work;
    u8 jaw_sub_state;
    u8 pad2B6;
    s8 jaw_phase;
    s16 jaw_timer;
    s16 jaw_target_frame;
    u8 pad2BC[6];
    u16 blood_fx_timer;
    u8 pad2C4;
    u8 eye_target_idx;
} BirkinG5JawWork;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x1A84];
        u8 pl_move_no;
        u8 pl_move_cnt;
        u8 pad1A86[0x1EC];
        s16 pl_hp;
        u8 pad1C74[0x40];
        u8 *pl_parts_ptr;
        u8 pad1CB8[0x18];
        void *pl_target_ptr;
        u8 pad1CD4[0x1B];
        u8 pl_status_flg;
    } s18000;
} BirkinG5GameStateJaw;
typedef struct {
    u8 pad0[0xC];
    s16 morph_frame;
    u8 padE[0xA];
    s16 morph_weight;
} BirkinG5JawMorphCtrlB;
typedef struct {
    u8 pad0[0x120];
    BirkinG5JawMorphCtrlB *morph_ctrl;
} BirkinG5JawPartB;
typedef struct {
    u8 pad0[1];
    u8 jaw_sub_state;
    u8 pad2[1];
    s8 jaw_phase;
    s16 jaw_timer;
    s16 routine_2;
    s8 jaw_flags;
} BirkinG5JawState;
typedef struct {
    u8 pad0[0x2B4];
    BirkinG5JawState jaw_work;
} BirkinG5JawWorkB;
typedef struct {
    s16 x, y, z;
} SVec;
typedef struct {
    u8 pad0[0xC];
    s16 morph_frame;
    u8 pad0E[0xA];
    s16 morph_weight;
} BirkinG5JawMorphCtrlC;
typedef struct {
    u8 pad0[0x120];
    BirkinG5JawMorphCtrlC *morph_ctrl;
} BirkinG5JawPartC;
typedef struct {
    u8 pad0[0x66];
    s16 rot_y;
    u8 pad68[0x1CC];
    u8 *parts_ptr;
    u8 pad238[0x7D];
    u8 jaw_sub_state;
    u8 pad2B6[1];
    u8 jaw_phase;
    u16 jaw_timer;
    s16 jaw_target_frame;
} BirkinG5JawWorkC;
typedef struct {
    u8 pad0[0xC];
    s16 morph_frame;
    u8 padE[0xA];
    s16 morph_weight;
} BirkinG5JawMorphCtrlD;
typedef struct {
    u8 pad0[0x120];
    BirkinG5JawMorphCtrlD *morph_ctrl;
} BirkinG5JawPartD;
typedef struct {
    u8 pad0[0x66];
    s16 rot_y;
    u8 pad68[0x1CC];
    u8 *parts_ptr;
    u8 pad238[0x7D];
    u8 jaw_sub_state;
    u8 pad2B6[1];
    s8 jaw_phase;
    s16 jaw_timer;
    s16 jaw_target_frame;
} BirkinG5JawWorkD;
typedef struct {
    u8 pad[0x19D44];
    s32 *tentacle_0;
    s32 *tentacle_1;
    s32 *tentacle_2;
    s32 *tentacle_3;
} BirkinG5GameStateTentacle;
typedef struct {
    u8 pad00[0x08];
    u8 local_mtx[0x30];
    u8 world_mtx[0x140];
} BirkinG5SkinPart;
typedef struct {
    u8 pad00[0x10];
    u16 morph_angle;
} BirkinG5JawRecoilMorph;
typedef struct {
    u8 pad00[0xB4];
    s32 morph_verts;
    u8 padB8[0x68];
    BirkinG5JawRecoilMorph *morph_ctrl;
} BirkinG5JawPartDispatch;
typedef struct {
    u8 pad00[4];
    union {
        s32 w;
        struct {
            u8 routine_0, routine_1, routine_2, routine_3;
        } b;
    } routine;
    u8 pad08[0xC];
    u8 rot_mtx[0x14];
    s32 pos_x;
    u8 pad2C[0x38];
    s16 rot[3];
    u8 pad6A[0x140];
    u16 form_flags;
    u8 pad1AC[0x34];
    s16 speed_x;
    u8 pad1E2[6];
    union {
        s32 w;
        struct {
            u8 b0, anim_frame, b2, b3;
        } b;
    } anim_ctrl;
    u8 pad1EC[0x48];
    BirkinG5SkinPart *parts_ptr;
    u8 pad238[0x54];
    u32 dist_to_player;
    u8 pad290[0x24];
    u8 jaw_state;
    u8 jaw_sub_state;
    u8 pad2B6;
    s8 jaw_recoil_cnt;
    u16 jaw_recoil_vel;
    s16 jaw_recoil_dir;
    u8 jaw_recoil_max;
    u8 pad2BD[2];
    u8 rumble_low_flg;
    u8 rumble_high_flg;
    u8 rumble_timer;
    u16 boss_state_flg;
} BirkinG5StateWork;
typedef struct {
    u8 pad0[4];
    s32 routine_word;
} BirkinG5TentacleWork;
typedef struct {
    u8 pad[0x19D38];
    BirkinG5TentacleWork *enemy_work_ptrs[16];
} BirkinG5GameStateEnemyList;
typedef struct {
    u8 pad0[0x19A5C];
    s32 game_status_flg;
} BirkinG5GameStateRumble;
typedef struct {
    s8 be_flg;
    s8 eye_b1;
    s8 eye_b2;
    s8 eye_b3;
    s16 routine_0;
    s16 routine_2;
    s16 actor_id;
    s16 eye_target_v;
    u8 pad0C[8];
    u8 eye_state_flg;
    s8 eye_vel_u;
    s8 eye_vel_v;
    s8 eye_timer_a;
    s8 morph_weight;
    u8 pad19[3];
} BirkinG5EyeState;
typedef struct {
    u8 pad0[0x178];
} BirkinG5EyePart;
typedef struct {
    u8 pad0[0x234];
    BirkinG5EyePart *parts;
} BirkinG5EyeWork;
typedef struct {
    s16 vx, vy, vz, pad;
} BirkinG5DyingBloodSvec;
typedef struct {
    u8 pad00[0x38];
    u8 world_mtx[0x140];
} BirkinG5DyingBloodPart;
typedef struct {
    u8 pad00[0x66];
    s16 rot_y;
    u8 pad68[0x181];
    u8 move_cnt;
    u8 pad1EA[0x4A];
    BirkinG5DyingBloodPart *parts_ptr;
    u8 pad238[0x8A];
    u16 blood_fx_timer;
} BirkinG5DyingBloodWork;

extern void (*k_birkin_g5_main_state_tbl[])(BirkinG5MainWork *, s32, s32);
typedef s32 (*BirkinG5VoidFn)(void);
typedef s32 (*BirkinG5WorkFn)(void *);
typedef s32 (*BirkinG5StateFn)(void *, s32, s32);

extern BirkinG5VoidFn k_birkin_g5_ai_mode_tbl[];
extern BirkinG5WorkFn k_birkin_g5_move_think_tbl[];
extern BirkinG5StateFn k_birkin_g5_move_exec_tbl[];
extern s32 k_birkin_g5_tentacle_cmd_tbl[][2];
extern const BirkinG5CrawlOrderTbl k_birkin_g5_crawl_tentacle_order;
extern s16 g_birkin_g5_intro_base_x;
extern s32 g_player_state_word;
extern s32 k_gte_identity_mtx;
extern u8 k_birkin_g5_flinch_weight_tbl[];
extern BirkinG5DeathPathSvec k_birkin_g5_death_path_pts[];
extern BirkinG5VoidFn k_birkin_g5_attack_pl_hit_tbl[];
extern BirkinG5VoidFn k_birkin_g5_pl_dead_tbl[];
extern s32 g_birkin_g5_skin_joint_0;
extern s32 g_birkin_g5_skin_joint_1;
extern void (*k_birkin_g5_jaw_state_tbl[])(void *, void *);
extern s32 g_player_pos;
extern s16 k_birkin_g5_jaw_roar_curve[];
extern s32 g_em_eyeball_tex_slot;

extern void actor_trigger_anim_sfx(BirkinG5MainWork *);
extern void ik_calc_head_yaw_offset(BirkinG5MainWork *, s32, s16 *);
extern void col_actor_vs_actor(void *, BirkinG5MainWork *);
extern void col_update_actor_cylinders(BirkinG5MainWork *, void *);
extern void shadow_alloc_slot(void *, s32, s32, s32, void *);
extern void morph_anim_eval_part_and_bones(BirkinG5InitWork *, BirkinG5InitPart *, BirkinG5InitPart *);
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
extern void actor_scroll_part_tex_uv(BirkinG5EyePart *, s16, s16, s32);
extern u8 g_game_state[];
extern BirkinG5PlayerSlot g_player_actor;
extern BirkinG5PartInitEntry g_birkin_g5_eye_uv_states[2];

extern void actor_apply_grapple_offset(void *, s32, s32, s32);
extern void actor_apply_local_vel_xz(void *, s32);
extern s32 actor_calc_turn_step_xz(void *, s32, s32, s32);
extern void actor_extract_anim_root_delta(void *, s32, s32, s32);
extern u32 actor_rand_u8(void);
extern u32 camutil_bswap32(u32);
extern void esp_spawn_basic(u32, s16, void *, void *);
extern void gte_apply_matrix_sv_asm(void *, void *, void *);
extern void gte_rot_matrix_yxz(void *, void *);
extern void pad_rumble_add_large(s32, s32, s32);
extern void pad_rumble_add_small(s32, s32);
extern void pl_apply_damage(s32, s32);
extern s32 skelanim_step_euler_keyframe(void *, s32, s32, s32);
extern void sndmgr_queue_actor_sfx(s32, void *);
typedef struct BirkinG5Actor BirkinG5Actor;
void birkin_g5_damage_flinch(BirkinG5StateWork *actor, s32 anim_chunk, s32 anim_delta);
void birkin_g5_death_collapse(BirkinG5Actor *actor, s32 anim_chunk, s32 anim_delta);
void birkin_g5_player_hit_dispatch(void *actor);
void birkin_g5_player_dead_dispatch(void *actor);
s32 birkin_g5_init_morph(s32 actor, s32 buf_ptr);
void birkin_g5_step_morph(void *actor);
void birkin_g5_jaw_dispatch(void *actor, void *jaw_part);
void birkin_g5_command_all_tentacles(s32 cmd_word);
void birkin_g5_command_tentacle(s32 tentacle_idx, s32 cmd_word);
void birkin_g5_update_rumble(void *actor);
void birkin_g5_set_eye_target(u8 eye_idx, s32 target_u, s32 target_v);
void birkin_g5_update_eye_uv(BirkinG5EyeWork *actor, u8 eye_idx);
void birkin_g5_spawn_dying_blood(BirkinG5DyingBloodWork *actor);

void birkin_g5_main(BirkinG5MainWork *actor) {


    s32 pad[2];
    s16 head_yaw_ofs;
    BirkinG5MainPart *p;

    if (((BirkinG5GameStateMain *)g_game_state)->game_status_flg1 & 0x20000000) {
        return;
    }

    if (actor->dmg_type_flg & 0x7F) {
        actor->dmg_type_flg--;
    }

    if (actor->blood_fx_timer & 1) {
        if (--actor->flinch_cnt == 0xFF) {
            if (actor->flinch_timer != 0) {
                actor->flinch_timer--;
            }
            actor->flinch_cnt = 0xF;
            if (actor->flinch_timer == 0) {
                actor->blood_fx_timer &= 0xFFFE;
            }
        }
    }

    k_birkin_g5_main_state_tbl[actor->routine_0](actor, actor->ext_anim_tbl, actor->ext_anim_data);

    if (actor->eye_target_idx != 0) {
        actor->eye_target_idx--;
    }

    if (!(actor->blood_fx_timer & 8)) {
        if (!(actor->move_cnt & 0xF)) {
            s32 a = 7 - (u8)((actor_rand_u8() & 0xFF) % 15U);
            s32 b = 7 - (u8)((actor_rand_u8() & 0xFF) % 15U);
            birkin_g5_set_eye_target(0, a, b);
        }
        if ((actor->move_cnt & 0xF) == 7) {
            s32 a = 7 - (u8)((actor_rand_u8() & 0xFF) % 15U);
            s32 b = 7 - (u8)((actor_rand_u8() & 0xFF) % 15U);
            birkin_g5_set_eye_target(1, a, b);
        }
    }

    birkin_g5_update_eye_uv(actor, 0);
    birkin_g5_update_eye_uv(actor, 1);
    birkin_g5_update_rumble(actor);
    birkin_g5_spawn_dying_blood(actor);
    actor_trigger_anim_sfx(actor);
    birkin_g5_jaw_dispatch(actor, &actor->parts_ptr[2]);

    head_yaw_ofs = 0;
    actor->target_actor = &g_player_actor;
    ik_calc_head_yaw_offset(actor, actor->rot_y, &head_yaw_ofs);
    head_yaw_ofs &= 0xFFF;
    if (head_yaw_ofs > 0x800) {
        head_yaw_ofs -= 0xFFF;
    }

    p = &actor->parts_ptr[1];
    p->rot_y_5a += head_yaw_ofs;
    gte_rot_matrix_yxz(p->rot_xy_buf, p->actor_id);
    p->rot_y_5a -= head_yaw_ofs;

    col_update_actor_cylinders(actor, &actor->pos_x);
    actor->actor_slot_idx = 0xFF;
    col_actor_vs_actor(g_player_actor.jaw_timer, actor);
}

void birkin_g5_morph_callback(void *actor) {
    birkin_g5_step_morph(actor);
}

void birkin_g5_init(BirkinG5InitWork *actor, s32 anim_chunk, s32 anim_delta) {


    s32 pad[10];
    BirkinG5InitPart *p;
    BirkinG5InitPart *p2;

    actor->routine_0 = 0x01000000;
    actor->hp = 0x258;
    actor->init_param_c = 0;
    actor->init_param_b = 0;
    actor->init_param_a = 0;
    actor->dmg_type_flg = 0;
    if (((BirkinG5GameStateInit *)g_game_state)->sys_flg_0 & 0x20) {
        actor->hp = 0x190;
    }
    actor->anim_aux_a = -0x7E;
    actor->anim_aux_b = -0x7E;
    actor->anim_aux_c = -0x7E;
    actor->boss_flg_a = 1;
    actor->boss_flg_b = 1;
    actor->rot_y = 0;
    p = &actor->parts_ptr[1];
    p->col_h_or_rot_z = 8;
    p->col_d_or_vel_x = 8;
    p->col_ofs_x = 0xD4;
    p->col_ofs_z = 0xD4;
    p->col_z_or_rot_x = 0;
    p->col_w_or_rot_y = 0;
    actor->phase_flags = 0x7530;
    actor->jaw_work = 0;
    actor->jaw_sub_state = 0;
    actor->jaw_aux_b = 0;
    actor->jaw_timer = 0;
    actor->jaw_phase = 0;
    actor->tentacle_phase = 0;
    actor->tentacle_idx = 0;
    actor->hit_react_cnt = 0;
    actor->crawl_order_idx = 0;
    actor->eye_target_idx = 0;
    g_birkin_g5_eye_uv_states[0].be_flg = 0;
    g_birkin_g5_eye_uv_states[0].eye_b1 = 0;
    g_birkin_g5_eye_uv_states[0].eye_b2 = 0;
    g_birkin_g5_eye_uv_states[0].eye_b3 = 0;
    g_birkin_g5_eye_uv_states[0].routine_0 = 0;
    g_birkin_g5_eye_uv_states[0].routine_2 = 0;
    g_birkin_g5_eye_uv_states[0].actor_id = 0;
    g_birkin_g5_eye_uv_states[0].eye_target_v = 0;
    g_birkin_g5_eye_uv_states[1].be_flg = 0;
    g_birkin_g5_eye_uv_states[1].eye_b1 = 0;
    g_birkin_g5_eye_uv_states[1].eye_b2 = 0;
    g_birkin_g5_eye_uv_states[1].eye_b3 = 0;
    g_birkin_g5_eye_uv_states[1].routine_0 = 0;
    g_birkin_g5_eye_uv_states[1].routine_2 = 0;
    g_birkin_g5_eye_uv_states[1].actor_id = 0;
    g_birkin_g5_eye_uv_states[1].eye_target_v = 0;
    actor->col_z_or_rot_x = -0x7D0;
    actor->col_h_or_rot_z = -0x5DC;
    actor->ai_mode_val = 2;
    actor->col_w_or_rot_y = 0;
    actor->col_d_or_vel_x = 0x1770;
    actor->col_ofs_x = 0x1770;
    actor->child_or_col_x = 0x1770;
    actor->hit_cyl_h = -0x5DC;
    actor->col_ofs_z = 0x5DC;
    actor->col_y = 0x1770;
    actor->hit_cyl_r = 0;
    actor->hit_cyl_z = 0x898;
    actor->hit_cyl_p0 = 0x514;
    actor->hit_cyl_p1 = 0x514;
    actor->hit_cyl_x = 0x514;
    actor->hit_cyl_y = 0x514;
    actor->be_flg |= 8;
    actor->hit_cyl_p2 = 0x5DC;
    actor->be_flg |= 2;
    actor->ai_dist_val = 0x1644;
    actor->anim_ctrl = 0;
    actor->be_flg |= 0x0C000000;
    skelanim_step_euler_keyframe(actor, anim_chunk, anim_delta, 0x100);
    ((BirkinG5GameStateInit *)g_game_state)->grab_handler_tbl[actor->actor_id - 0x10] = &birkin_g5_player_hit_dispatch;
    ((BirkinG5GameStateInit *)g_game_state)->spec_death_handler_tbl[actor->actor_id - 0x10] = &birkin_g5_player_dead_dispatch;
    actor->be_flg |= 4;
    shadow_alloc_slot(actor->col_work_buf, 0, 0x0FA00FA0, 0, actor->parts_ptr->world_mtx.s.pos);
    actor->parts_ptr->be_flg |= 0x4000;
    if (((BirkinG5GameStateInit *)g_game_state)->tentacle_0->pos_y == 0) {
        ((BirkinG5GameStateInit *)g_game_state)->evt_anim_buf = birkin_g5_init_morph(actor, ((BirkinG5GameStateInit *)g_game_state)->evt_anim_buf);
    }
    actor->morph_cb = &birkin_g5_morph_callback;
    p = &actor->parts_ptr[0];
    p->part_aux_flg = 0x808080FF;
    p = &actor->parts_ptr[1];
    p->part_aux_flg = 0x808080FF;

    p = &actor->parts_ptr[2];
    p->part_aux_flg = 0x808080FF;
    p2 = &actor->parts_ptr[0];
    p->be_flg = 1;
    p->trans_x = 0x708;
    p->trans_y = 0x1194;
    p->trans_z = 0;
    p->parent_mtx = p2->world_mtx.raw;
    p->child_or_col_x = p2;

    p = &actor->parts_ptr[3];
    p->part_aux_flg = 0x808080FF;
    p2 = &actor->parts_ptr[0];
    p->be_flg = 1;
    p->trans_x = 0x320;
    p->trans_y = 0x1F4;
    p->trans_z = 0;
    p->parent_mtx = p2->world_mtx.raw;
    p->child_or_col_x = p2;

    p = &actor->parts_ptr[4];
    p->part_aux_flg = 0x808080FF;
    p2 = &actor->parts_ptr[2];
    p->be_flg = 1;
    p->trans_x = 0x6A2;
    p->trans_y = -0x576;
    p->trans_z = 0;
    p->parent_mtx = p2->world_mtx.raw;
    p->child_or_col_x = p2;

    p = &actor->parts_ptr[5];
    p->part_aux_flg = 0x808080FF;
    p->be_flg = 1;
    p->trans_x = 0x598;
    p->trans_y = -0xA83;
    p->parent_mtx = p2->world_mtx.raw;
    p->child_or_col_x = p2;
    p->trans_z = 0x3FF;

    p = &actor->parts_ptr[6];
    p->part_aux_flg = 0x808080FF;
    p->be_flg = 1;
    p->trans_x = 0x596;
    p->trans_y = -0x8EC;
    p->parent_mtx = p2->world_mtx.raw;
    p->child_or_col_x = p2;
    p->trans_z = -0x81E;

    p = &actor->parts_ptr[2];
    p->morph_ctrl->morph_frame = 0;
    p->morph_ctrl->morph_rate = 0;
    morph_anim_eval_part_and_bones(actor, p, p2);
    ((u8 *)actor)[5] = 2;
}

void birkin_g5_ai_dispatch(void *actor, s32 anim_chunk, s32 anim_delta) {
    BirkinG5StateWork *w = (BirkinG5StateWork *)actor;
    u32 idx = w->form_flags & 0x3F;
    k_birkin_g5_ai_mode_tbl[idx]();
}

void birkin_g5_state_dispatch(void *actor, s32 anim_chunk, s32 anim_delta) {
    BirkinG5StateWork *w = (BirkinG5StateWork *)actor;
    if ((w->boss_state_flg & 6) == 4) {
        w->routine.w = 0x03000000;
        return;
    }
    k_birkin_g5_move_think_tbl[w->routine.b.routine_1](actor);
    k_birkin_g5_move_exec_tbl[w->routine.b.routine_1](actor, anim_chunk, anim_delta);
}

void birkin_g5_idle_think(void *actor) {
    BirkinG5StateWork *w = (BirkinG5StateWork *)actor;
    u32 dist;
    s16 hit;

    dist = w->dist_to_player;
    hit = actor_calc_turn_step_xz(actor, ((BirkinG5GameStateIdle *)g_game_state)->pl_pos_x, ((BirkinG5GameStateIdle *)g_game_state)->pl_pos_z, 0x80);
    if (w->pos_x > 0x2328 && dist < 0x1770U && hit == 0 &&
        ((BirkinG5GameStateIdle *)g_game_state)->pl_status_flg == 0 && ((BirkinG5GameStateIdle *)g_game_state)->pl_hp <= 0 &&
        !(w->boss_state_flg & 4)) {
        w->routine.w = 0x01040000;
        pl_apply_damage(0x1F4, 0);
        ((BirkinG5GameStateIdle *)g_game_state)->pl_status_flg |= 0x80;
        w->jaw_state = 4;
        w->jaw_sub_state = 0;
        ((BirkinG5GameStateIdle *)g_game_state)->sys_flg_0 |= 0x100;
    }
}

void birkin_g5_idle_command(BirkinG5IdleWork *actor, s32 anim_chunk, s32 anim_delta) {

    u8 buf[4];
    s32 i;
    s32 n;
    u8 cnt;

    switch (actor->routine_2) {
    case G5_IDLE_INIT:
        actor->anim_ctrl = 0x1F00;
        actor->routine_2 = 1;
        actor->step_timer = (actor_rand_u8() & 0x1F) + 0x78;
        actor->crawl_step_b = 0;
        if (actor->pos_x < 0x1F40 || actor->phase_flags >= 0x2AF9U) {
            for (n = 4, i = 0, cnt = 0; n != 0; n--, i++) {
                if (!((actor->crawl_order_idx >> i) & 1) && !((actor->crawl_order_idx >> (i + 4)) & 1)) {
                    buf[cnt] = i;
                    cnt++;
                }
            }
            if (cnt == 4) {
                ((BirkinG5IdleHdr *)actor)->routine_word = 0x01010000;
                return;
            }
            actor->crawl_step_b = 1;
            actor->step_timer = 0xA;
        }
        actor->crawl_step_a = (((s32)actor_rand_u8() & 0xFF) >> (actor_rand_u8() & 3)) & 7;
        if (actor->phase_flags < 0x1B58U) {
            actor->crawl_step_a = 0;
        }
    case G5_IDLE_LOOP:
        if (skelanim_step_euler_keyframe(actor, anim_chunk, anim_delta, 0x80) != 0 && (actor_rand_u8() & 3)) {
            sndmgr_queue_actor_sfx(9, actor);
        }
        if (!(actor->step_timer & 0xF)) {
            if (!(actor->crawl_step_b & 1)) {
                for (n = 4, i = 0, cnt = 0; n != 0; n--, i++) {
                    if (!((actor->crawl_order_idx >> i) & 1) && !((actor->crawl_order_idx >> (i + 4)) & 1)) {
                        buf[cnt] = i;
                        cnt++;
                    }
                }
                if (cnt != 0) {
                    if (actor->phase_flags < 0x1B58U) {
                        actor->crawl_step_a = 0;
                    }
                    birkin_g5_command_tentacle(
                        buf[(actor_rand_u8() & 0xFF) % (u32)cnt],
                        k_birkin_g5_tentacle_cmd_tbl[actor->crawl_step_a][(((s32)actor_rand_u8() & 0xFF) >> (actor_rand_u8() & 3)) & 1]
                    );
                }
            }
        }
        if (actor->step_timer == 0 || --actor->step_timer == 0) {
            actor->crawl_step_b |= 1;
            for (n = 4, i = 0, cnt = 0; n != 0; n--, i++) {
                if (!((actor->crawl_order_idx >> i) & 1) && ((actor->crawl_order_idx >> (i + 4)) & 1)) {
                    cnt++;
                }
            }
            if (cnt == 0) {
                ((BirkinG5IdleHdr *)actor)->routine_word = 0x01030000;
                if ((actor_rand_u8() & 3) && actor->pos_x < 0x2710) {
                    ((BirkinG5IdleHdr *)actor)->routine_word = 0x01010000;
                }
                if (actor->phase_flags >= 0x2711U) {
                    ((BirkinG5IdleHdr *)actor)->routine_word = 0x01010000;
                }
                if (actor->pos_x >= 0x2329 && !(actor_rand_u8() & 1)) {
                    ((BirkinG5IdleHdr *)actor)->routine_word = 0x01030000;
                }
                if (actor->pos_x < 0x1B58 && !(actor_rand_u8() & 1)) {
                    ((BirkinG5IdleHdr *)actor)->routine_word = 0x01010000;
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

void birkin_g5_advance_crawl(BirkinG5Actor *actor, s32 anim_chunk, s32 anim_delta) {

    BirkinG5CrawlOrderTbl crawl_order = k_birkin_g5_crawl_tentacle_order;

    actor->boss_flags |= 2;
    switch (actor->state.parts.sub_state) {
    case G5_CRAWL_PULL_INIT:
        actor->anim.word = 0x05001F00;
        actor->state.parts.sub_state = 1;
        birkin_g5_command_all_tentacles(0xB01);
        sndmgr_queue_actor_sfx(0xA, actor);
        {
            u32 r = actor_rand_u8();
            actor->step_idx.s = ((s32)(r & 0xFF) >> (actor_rand_u8() & 3)) & 3;
        }
    case G5_CRAWL_PULL:
        if (actor->anim.parts.frame == 0) {
            birkin_g5_command_tentacle(crawl_order.b[actor->step_idx.s][0], 0xB01);
        }
        if (actor->anim.parts.frame == 7) {
            birkin_g5_command_tentacle(crawl_order.b[actor->step_idx.s][1], 0xB01);
        }
        if (actor->anim.parts.frame == 0xA) {
            birkin_g5_command_tentacle(crawl_order.b[actor->step_idx.s][2], 0xB01);
        }
        if (actor->anim.parts.frame == 0xF) {
            birkin_g5_command_tentacle(crawl_order.b[actor->step_idx.s][3], 0xB01);
        }
        if (actor->anim.parts.frame == 0x37) {
            birkin_g5_command_tentacle(crawl_order.b[actor->step_idx.s][0], 0x70B01);
            birkin_g5_command_tentacle(crawl_order.b[actor->step_idx.s][2], 0x70B01);
            sndmgr_queue_actor_sfx(9, actor);
        }
        if (actor->anim.parts.frame == 0x3D) {
            birkin_g5_command_tentacle(crawl_order.b[actor->step_idx.s][1], 0x70B01);
            birkin_g5_command_tentacle(crawl_order.b[actor->step_idx.s][3], 0x70B01);
        }
        if (actor->anim.parts.frame == 0x5A) {
            sndmgr_queue_actor_sfx(0xB, actor);
        }
        actor_extract_anim_root_delta(actor, anim_chunk, anim_delta, 0);
        actor->vel_x.s += actor->vel_x.s >> 1;
        actor->state.parts.sub_state += skelanim_step_euler_keyframe(actor, anim_chunk, anim_delta, 0x80);
        if (actor->pos_x.w < 0x2EE0) {
            actor_apply_local_vel_xz(actor, 0);
        }
        break;
    case G5_CRAWL_RECOVER_INIT:
        actor->anim.word = 0x02001F00;
        actor->state.parts.sub_state = 3;
        sndmgr_queue_actor_sfx(0xA, actor);
    case G5_CRAWL_RECOVER:
        skelanim_step_euler_keyframe(actor, anim_chunk, anim_delta, 0x80);
        if (actor->anim.parts.frame == 0x55) {
            actor->state.word = 0x01000000;
            actor->boss_flags &= 0xFFFD;
        }
        if (actor->anim.parts.frame == 0x19) {
            birkin_g5_command_tentacle(crawl_order.b[actor->step_idx.s][0], 0x90B01);
            birkin_g5_command_tentacle(crawl_order.b[actor->step_idx.s][2], 0x90B01);
            sndmgr_queue_actor_sfx(9, actor);
        }
        if (actor->anim.parts.frame == 0xF) {
            birkin_g5_command_tentacle(crawl_order.b[actor->step_idx.s][1], 0x90B01);
            birkin_g5_command_tentacle(crawl_order.b[actor->step_idx.s][3], 0x90B01);
        }
        break;
    }
}

void birkin_g5_intro_think_noop(void) {

}

void birkin_g5_intro_emerge(BirkinG5IntroWork *actor, s32 anim_chunk, s32 anim_delta) {

    BirkinG5GameStateIntro *pG = (BirkinG5GameStateIntro *)g_game_state;
    BirkinG5IntroPart *p;
    BirkinG5IntroWork *w;
    s32 d;

    switch (actor->routine_0.b.b2) {
    case G5_INTRO_WAIT:
        actor->anim_ctrl = 0x01001F00;
        p = &actor->parts_ptr[2];
        actor->boss_flg_a &= ~2;
        p->morph_ctrl->morph_frame = 0;
        p->morph_ctrl->morph_rate = 0;
        p->morph_ctrl->eye_state_flg = 0;
        p->morph_ctrl->morph_weight = 0;
        if (actor->turn_step & 1) {
            p = actor->parts_ptr;
            actor->routine_0.b.b2 = 1;
            actor->pos_x = -9000;
            actor->pos_z = -23400;
            actor->step_timer = 0;
            actor->be_flg &= ~2;
            g_birkin_g5_intro_base_x = p->trans_y.h.lo;
            actor->jaw_work = 3;
            actor->jaw_sub_state = 0;
            sndmgr_queue_actor_sfx(10, actor);
        }
        break;
    case G5_INTRO_SPAWN_TENTACLES:
        actor->step_timer++;
        if (actor->step_timer == 10) {
            w = pG->tentacle_0;
            p = w->parts_ptr;
            w->routine_0.b.b2 = 1;
            p->morph_speed = 0;
        }
        if (actor->step_timer == 30) {
            w = pG->tentacle_2;
            p = w->parts_ptr;
            w->routine_0.b.b2 = 1;
            p->morph_speed = 0;
        }
        if (actor->step_timer == 40) {
            w = pG->tentacle_3;
            p = w->parts_ptr;
            w->routine_0.b.b2 = 1;
            p->morph_speed = 0;
            sndmgr_queue_actor_sfx(9, actor);
        }
        if (actor->step_timer == 90) {
            actor->routine_0.b.b2 = 2;
            w = pG->tentacle_0; w->routine_0.b.b2 = 6;
            w = pG->tentacle_1; w->routine_0.b.b2 = 6;
            w = pG->tentacle_2; w->routine_0.b.b2 = 6;
            w = pG->tentacle_3; w->routine_0.b.b2 = 6;
            sndmgr_queue_actor_sfx(11, actor);
            sndmgr_queue_actor_sfx(10, actor);
        }
        break;
    case G5_INTRO_EMERGE_A:
        actor_extract_anim_root_delta(actor, anim_chunk, anim_delta, 0);
        actor->routine_0.b.b2 += skelanim_step_euler_keyframe(actor, anim_chunk, anim_delta, 0x80);
        actor_apply_local_vel_xz(actor, 0);
        p = actor->parts_ptr;
        d = p->trans_y.w - g_birkin_g5_intro_base_x;
        d = (u32)(d * 0x113F) >> 11;
        p[2].morph_ctrl->morph_rate = d;
        break;
    case G5_INTRO_ROAR_A_INIT:
        actor->step_timer = 0;
        actor->routine_0.b.b2 = 4;
        actor->anim_ctrl = 0x03001F00;
        sndmgr_queue_actor_sfx(9, actor);
    case G5_INTRO_ROAR_A:
        skelanim_step_euler_keyframe(actor, anim_chunk, anim_delta, 0x80);
        if (actor->step_timer == 30) {
            w = pG->tentacle_0; w->routine_0.b.b2 = 8;
            w = pG->tentacle_1; w->routine_0.b.b2 = 8;
            w = pG->tentacle_2; w->routine_0.b.b2 = 8;
            w = pG->tentacle_3; w->routine_0.b.b2 = 8;
            sndmgr_queue_actor_sfx(0, actor);
        }
        if (++actor->step_timer == 90) {
            actor->routine_0.b.b2 = 5;
            actor->step_timer = 0;
            sndmgr_queue_actor_sfx(10, actor);
        }
        break;
    case G5_INTRO_SLAM_TENTACLES:
        skelanim_step_euler_keyframe(actor, anim_chunk, anim_delta, 0x80);
        if (actor->step_timer == 20) {
            w = pG->tentacle_0; w->routine_0.w = 0x01090000;
            sndmgr_queue_actor_sfx(0, actor);
        }
        if (actor->step_timer == 40) {
            w = pG->tentacle_1; w->routine_0.w = 0x01090000;
            sndmgr_queue_actor_sfx(0, actor);
        }
        if (actor->step_timer == 45) {
            w = pG->tentacle_2; w->routine_0.w = 0x01090000;
            sndmgr_queue_actor_sfx(0, actor);
        }
        if (actor->step_timer == 56) {
            w = pG->tentacle_3; w->routine_0.w = 0x01090000;
            sndmgr_queue_actor_sfx(0, actor);
        }
        if (++actor->step_timer == 110) {
            actor->routine_0.b.b2 = 6;
            actor->step_timer = 0;
            actor->anim_ctrl = 0x04001F00;
            w = pG->tentacle_0; w->routine_0.b.b2 = 7;
            w = pG->tentacle_1; w->routine_0.b.b2 = 7;
            w = pG->tentacle_2; w->routine_0.b.b2 = 7;
            w = pG->tentacle_3; w->routine_0.b.b2 = 7;
            sndmgr_queue_actor_sfx(11, actor);
        }
        break;
    case G5_INTRO_EMERGE_B:
        actor_extract_anim_root_delta(actor, anim_chunk, anim_delta, 0);
        actor->routine_0.b.b2 += skelanim_step_euler_keyframe(actor, anim_chunk, anim_delta, 0x80);
        actor_apply_local_vel_xz(actor, 0);
        p = actor->parts_ptr;
        d = p->trans_y.w - g_birkin_g5_intro_base_x;
        if (d != 0) {
            d = (d * 0x227E) >> 12;
        }
        p[2].morph_ctrl->morph_rate = d;
        break;
    case G5_INTRO_RETRACT_INIT:
        actor->parts_ptr[2].morph_ctrl->morph_rate = 0;
        actor->anim_ctrl = 0x02001F00;
        actor->routine_0.b.b2 = 8;
        w = pG->tentacle_0; w->routine_0.b.b2 = 9;
        w = pG->tentacle_1; w->routine_0.b.b2 = 9;
        w = pG->tentacle_2; w->routine_0.b.b2 = 9;
        w = pG->tentacle_3; w->routine_0.b.b2 = 9;
        sndmgr_queue_actor_sfx(10, actor);
    case G5_INTRO_RETRACT:
        actor->routine_0.b.b2 += skelanim_step_euler_keyframe(actor, anim_chunk, anim_delta, 0x80);
        break;
    case G5_INTRO_SWAY_INIT:
        actor->anim_ctrl = 0x1F00;
        actor->routine_0.b.b2 = 10;
        actor->step_timer = 0;
        sndmgr_queue_actor_sfx(9, actor);
    case G5_INTRO_SWAY:
        skelanim_step_euler_keyframe(actor, anim_chunk, anim_delta, 0x80);
        if (actor->step_timer == 20) {
            w = pG->tentacle_0; w->routine_0.w = 0x010A0000;
            sndmgr_queue_actor_sfx(0, actor);
        }
        if (actor->step_timer == 35) {
            w = pG->tentacle_2; w->routine_0.w = 0x010A0000;
            sndmgr_queue_actor_sfx(0, actor);
        }
        if (actor->step_timer == 40) {
            w = pG->tentacle_1; w->routine_0.w = 0x010A0000;
            sndmgr_queue_actor_sfx(0, actor);
        }
        if (actor->step_timer == 50) {
            w = pG->tentacle_3; w->routine_0.w = 0x010A0000;
            sndmgr_queue_actor_sfx(0, actor);
        }
        if (++actor->step_timer == 110) {
            actor->routine_0.b.b2 = 11;
        }
        break;
    case G5_INTRO_FLICK_INIT:
        actor->anim_ctrl = 0x02001F00;
        actor->routine_0.b.b2 = 12;
        w = pG->tentacle_0; w->routine_0.w = 0x010A0400;
        w = pG->tentacle_2; w->routine_0.w = 0x010A0400;
        sndmgr_queue_actor_sfx(10, actor);
    case G5_INTRO_FLICK:
        actor->routine_0.b.b2 += skelanim_step_euler_keyframe(actor, anim_chunk, anim_delta, 0x80);
        break;
    case G5_INTRO_READY_INIT:
        actor->anim_ctrl = 0x1F00;
        actor->routine_0.b.b2 = 14;
        actor->jaw_work = 0;
        actor->jaw_sub_state = 0;
        actor->step_timer = 60;
        sndmgr_queue_actor_sfx(9, actor);
        birkin_g5_command_all_tentacles(0x601);
    case G5_INTRO_READY:
        skelanim_step_euler_keyframe(actor, anim_chunk, anim_delta, 0x80);
        if (--actor->step_timer == -1) {
            actor->routine_0.w = 0x01010000;
            actor->boss_flg_a = 0;
            sndmgr_queue_actor_sfx(10, actor);
            sndmgr_queue_actor_sfx(9, actor);
        }
        break;
    }
}

void birkin_g5_retreat_think_noop(void) {

}

void birkin_g5_retreat_slither(BirkinG5Actor *actor, s32 anim_chunk, s32 anim_delta) {

    u8 arr[4];
    s32 i;
    u8 cnt;

    actor->boss_flags |= 2;
    switch (actor->state.parts.sub_state) {
    case G5_RETREAT_INIT:
        actor->anim.word = 0x02001F00;
        actor->state.parts.sub_state = 1;
        actor->timer_a.u = 0;
        actor->slither_phase = 0;
        sndmgr_queue_actor_sfx(0xB, actor);
        actor->timer_b = 0;
        actor->step_idx.s = (((s32)actor_rand_u8() & 0xFF) >> (actor_rand_u8() & 3)) & 7;
    case G5_RETREAT_SLITHER:
        if (actor->slither_phase == 0) {
            actor->timer_a.s += 1;
            if (actor->timer_a.s == 0x32) {
                actor->slither_phase |= 1;
                sndmgr_queue_actor_sfx(0xB, actor);
            }
        }
        if (actor->slither_phase == 1) {
            actor->timer_a.s -= 1;
            if (actor->timer_a.s == 0) {
                actor->slither_phase = 2;
                sndmgr_queue_actor_sfx(0xA, actor);
            }
        }
        actor->vel_x.u = actor->timer_a.u;
        if (actor->pos_x.w > 0xFA0) {
            actor->pos_x.w -= actor->timer_a.s;
        }
        if (skelanim_step_euler_keyframe(actor, anim_chunk, anim_delta, 0x80) != 0) {
            actor->state.word = 0x01000000;
            actor->boss_flags &= 0xFFFD;
        }
        if (!(actor->timer_b & 0x1F)) {
            s32 n = 4;
            cnt = i = 0;
            do {
                u8 v = actor->tentacle_busy_mask;
                if (!((v >> i) & 1) && !((v >> (i + 4)) & 1)) {
                    arr[cnt] = i;
                    cnt++;
                }
                i++;
            } while (--n != 0);
            if (cnt != 0) {
                if (actor->player_dist < 0x1B58U) {
                    actor->step_idx.s = 0;
                }
                birkin_g5_command_tentacle(
                    arr[(u32)(actor_rand_u8() & 0xFF) % cnt],
                    k_birkin_g5_tentacle_cmd_tbl[actor->step_idx.s][(((s32)actor_rand_u8() & 0xFF) >> (actor_rand_u8() & 3)) & 1]
                );
            }
        }
        actor->timer_b += 1;
        break;
    }
}

void birkin_g5_devour_think_noop(void) {

}

void birkin_g5_devour_player(BirkinG5DevourWork *actor, s32 anim_chunk, s32 anim_delta) {


    SVECTOR fx_offset;

    switch (actor->routine_2) {
    case G5_DEVOUR_GRAB_INIT:
        actor->anim_ctrl.w = 0x09000700;
        actor->routine_2 = 1;
        ((BirkinG5GameStateDevour *)g_game_state)->pl_target_ptr = actor;
        actor_sync_grapple_origin(&g_player_actor, anim_chunk, anim_delta, 0);
        g_player_state_word = 0x06000000;
        ((BirkinG5GameStateDevour *)g_game_state)->pl_anim_tbl = actor->sec_anim_tbl;
        ((BirkinG5GameStateDevour *)g_game_state)->pl_anim_data = actor->sec_anim_data;
        ((BirkinG5GameStateDevour *)g_game_state)->pl_status_flg |= 0x80;
        actor->dmg_type_flg |= 0x80;
        actor->be_flg |= 0x1000;
        ((BirkinG5GameStateDevour *)g_game_state)->shadow_render_flg |= 0x1002;
        ((BirkinG5GameStateDevour *)g_game_state)->pl_max_hp = actor->rot_y + 0x800;
        sndmgr_queue_actor_sfx(6, actor);
    case G5_DEVOUR_GRAB:
        if (actor->anim_ctrl.b.b1 == 0xA) {
            sndmgr_queue_actor_sfx(7, actor);
        }
        if (actor->anim_ctrl.b.b1 >= 0x10 && actor->anim_ctrl.b.b1 < 0x1E) {
            BirkinG5DevourPart *p = actor->parts_ptr;
            u32 r;
            fx_offset.vx = 0x100 - (actor_rand_u8() & 0xFF) * 2;
            fx_offset.vy = 0x100 - (actor_rand_u8() & 0xFF) * 2;
            fx_offset.vz = 0x100 - (actor_rand_u8() & 0xFF) * 2;
            r = actor_rand_u8();
            esp_spawn_basic(((r & 1) << 16) | (((actor_rand_u8() & 0xFF) * 8) + 0x17D0), actor->rot_y, &p[4].world_mtx, &fx_offset);
        }
        actor_apply_grapple_offset(actor, anim_chunk, anim_delta, 0);
        if (skelanim_step_euler_keyframe(actor, anim_chunk, anim_delta, 0x200) != 0) {
            actor->routine_2 = 2;
        }
        break;
    case G5_DEVOUR_CHEW_INIT:
        actor->anim_ctrl.w = 0x02000700;
        actor->routine_2 = 3;
        sndmgr_queue_actor_sfx(0xA, actor);
        actor->action_timer = 0x96;
    case G5_DEVOUR_CHEW:
        {
            BirkinG5DevourPart *p;
            skelanim_step_euler_keyframe(actor, anim_chunk, anim_delta, 0x200);
            if (actor->action_timer != 0) {
                actor->action_timer--;
            }
            p = &actor->parts_ptr[2];
            if (actor->action_timer == 0 && p->morph_ctrl->morph_frame < 0x1770) {
                actor->jaw_work = 0;
                actor->jaw_sub_state = 0;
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

void birkin_g5_fx_flame_hit(BirkinG5BloodWorkA *actor) {

    SVECTOR fx_offset;
    BirkinG5BloodPartA *p;
    void *m;

    p = &actor->parts_ptr[2];
    fx_offset.vx = ((BirkinG5GameStateHitPosA *)g_game_state)->hit_pos_x_lo - p->world_tx_lo;
    fx_offset.vy = ((BirkinG5GameStateHitPosA *)g_game_state)->hit_pos_y_lo - p->world_ty_lo;
    fx_offset.vz = ((BirkinG5GameStateHitPosA *)g_game_state)->hit_pos_z_lo - p->world_tz_lo;
    m = &p->world_mtx;
    esp_spawn_basic(0x05042710, actor->rot_y, m, &fx_offset);
    esp_spawn_basic(((actor_rand_u8() & 0xFF) * 4) | 0x040F1000, actor->rot_y, m, &fx_offset);
    fx_offset.vx += 0x320;
    esp_spawn_basic(0x05042710, actor->rot_y, m, &fx_offset);
    fx_offset.vx -= 0x320;
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1F40) | 0x05040000, actor->rot_y, m, &fx_offset);
    fx_offset.vz -= 0x32C;
    fx_offset.vy = (fx_offset.vy + 0x100) - (actor_rand_u8() & 0xFF) * 2;
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1F40) | 0x05040000, actor->rot_y, m, &fx_offset);
    fx_offset.vz -= 0x19C;
    fx_offset.vy = (fx_offset.vy + 0x100) - (actor_rand_u8() & 0xFF) * 2;
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0xFA0) | 0x05040000, actor->rot_y, m, &fx_offset);
    fx_offset.vz += 0x7F4;
    fx_offset.vy = (fx_offset.vy + 0x100) - (actor_rand_u8() & 0xFF) * 2;
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1F40) | 0x05040000, actor->rot_y, m, &fx_offset);
    fx_offset.vz += 0x19C;
    fx_offset.vy = (fx_offset.vy + 0x100) - (actor_rand_u8() & 0xFF) * 2;
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0xFA0) | 0x05040000, actor->rot_y, m, &fx_offset);
}

void birkin_g5_fx_acid_hit(BirkinG5BloodWorkB *actor) {

    BirkinG5BloodSvecB fx_offset;
    BirkinG5BloodPartB *p = &actor->parts_ptr[2];
    fx_offset.vx = ((BirkinG5GameStateHitPosB *)g_game_state)->hit_pos_x_lo - p->world_tx_lo;
    fx_offset.vy = ((BirkinG5GameStateHitPosB *)g_game_state)->hit_pos_y_lo - p->world_ty_lo;
    fx_offset.vz = ((BirkinG5GameStateHitPosB *)g_game_state)->hit_pos_z_lo - p->world_tz_lo;
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x2770) | 0x040F0000, actor->rot_y, &p->mat, &fx_offset);
    fx_offset.vx += 0x320;
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x2710) | 0x040F0000, actor->rot_y, &p->mat, &fx_offset);
    fx_offset.vx -= 0x320;
    fx_offset.vz -= 0x264;
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1F40) | 0x040F0000, actor->rot_y, &p->mat, &fx_offset);
    fx_offset.vz += 0x4C8;
    fx_offset.vy = (s16)(fx_offset.vy + 0x100) - (((s32)actor_rand_u8() & 0xFF) * 2);
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1F40) | 0x040F0000, actor->rot_y, &p->mat, &fx_offset);
    fx_offset.vz = (s16)(fx_offset.vz - 0x364) + (((s32)actor_rand_u8() & 0xFF) * 2);
    fx_offset.vy = (s16)(fx_offset.vy + 0x100) - (((s32)actor_rand_u8() & 0xFF) * 2);
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1770) | 0x040F0000, actor->rot_y, &p->mat, &fx_offset);
    fx_offset.vz = (s16)(fx_offset.vz + 0x100) - (((s32)actor_rand_u8() & 0xFF) * 2);
    fx_offset.vy = (s16)(fx_offset.vy + 0x100) - (((s32)actor_rand_u8() & 0xFF) * 2);
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1770) | 0x040F0000, actor->rot_y, &p->mat, &fx_offset);
}

void birkin_g5_fx_explosive_hit(BirkinG5BloodWorkC *actor) {

    BirkinG5BloodSvecC sv;
    BirkinG5BloodPartC *p;

    p = &actor->parts[2];
    sv.vx = ((BirkinG5GameStateHitPosC *)g_game_state)->hit_pos_x_lo - p->world_tx_lo;
    sv.vy = ((BirkinG5GameStateHitPosC *)g_game_state)->hit_pos_y_lo - p->world_ty_lo;
    sv.vz = ((BirkinG5GameStateHitPosC *)g_game_state)->hit_pos_z_lo - p->world_tz_lo;
    esp_spawn_basic(0x05042710, actor->rot_y, p->world_mtx, &sv);
    esp_spawn_basic(((actor_rand_u8() & 0xFF) << 2) | 0x040F1000, actor->rot_y, p->world_mtx, &sv);
}

void birkin_g5_fx_rocket_hit(BirkinG5BloodWorkD *actor) {

    SVECTOR fx_offset;
    u8 *p1;
    u8 *p2;

    p1 = actor->parts_ptr;
    fx_offset.vx = 0x1091 - (actor_rand_u8() & 0xFF) * 2;
    fx_offset.vy = 0x934 - (actor_rand_u8() & 0xFF) * 2;
    fx_offset.vz = 0x100 - (actor_rand_u8() & 0xFF) * 2;
    p1 += 0x38;
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x2838) | 0x06000000, actor->rot_y, p1, &fx_offset);
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1770) | 0x040F0000, actor->rot_y, p1, &fx_offset);

    fx_offset.vx = 0x1091 - (actor_rand_u8() & 0xFF) * 2;
    fx_offset.vy = 0xEAC - (actor_rand_u8() & 0xFF) * 2;
    fx_offset.vz = 0x510 - (actor_rand_u8() & 0xFF) * 2;
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x2838) | 0x06000000, actor->rot_y, p1, &fx_offset);

    fx_offset.vx = 0xD71 - (actor_rand_u8() & 0xFF) * 2;
    fx_offset.vy = 0xB28 - (actor_rand_u8() & 0xFF) * 2;
    fx_offset.vz = -0x450 - ((s32)actor_rand_u8() & 0xFF) * 2;
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x2838) | 0x06000000, actor->rot_y, p1, &fx_offset);
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1770) | 0x040F0000, actor->rot_y, p1, &fx_offset);

    fx_offset.vx = 0x6CD - (actor_rand_u8() & 0xFF) * 2;
    fx_offset.vy = 0x2F4 - (actor_rand_u8() & 0xFF) * 2;
    fx_offset.vz = 0xC4 - (actor_rand_u8() & 0xFF) * 2;
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x2838) | 0x06000000, actor->rot_y, p1, &fx_offset);

    p2 = actor->parts_ptr;
    fx_offset.vx = 0x6B8 - (actor_rand_u8() & 0xFF) * 2;
    fx_offset.vy = 0x2F4 - (actor_rand_u8() & 0xFF) * 2;
    fx_offset.vz = 0xC4 - (actor_rand_u8() & 0xFF) * 2;
    p2 += 0x1B0;
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1A28) | 0x06000000, actor->rot_y, p2, &fx_offset);
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0xFA0) | 0x040F0000, actor->rot_y, p2, &fx_offset);
}

void birkin_g5_damage_dispatch(BirkinG5DmgWork *actor, s32 anim_chunk, s32 anim_delta) {


    SVECTOR sv1;
    SVECTOR sv2;
    MATRIX mat;

    if (actor->routine_0.b.b2 == 0) {
        s32 hit;
        s32 ang;

        sv1.vx = 0;
        sv1.vz = 0;
        sv1.vy = ((BirkinG5GameStateDmg *)g_game_state)->s18000.pl_rot_y;
        gte_rot_matrix_yxz(&sv1, &mat);
        sv1.vx = 0x1000;
        sv1.vy = 0;
        gte_apply_matrix_sv_asm(&mat, &sv1, &sv1);
        hit = 0;
        if (sv1.vx < -0x40 && actor->routine_0.b.b1 != 0x10 && (actor->routine_0.b.b1 < 9 || actor->routine_0.b.b1 > 0xC)) {
            u32 r;
            s32 px = ((BirkinG5GameStateDmg *)g_game_state)->s18000.pl_pos_x.w - 0xC6F;
            sv2.vz = (sv1.vz * (actor->pos_x.w - px)) / sv1.vx;
            sv2.vx = actor->pos_x.h.lo + 0xC6F;
            sv2.vy = -0x578;
                if ((u8)(actor->dmg_hit_zone % 3) == 0) {
                    sv1.vy = -0x2BC;
                }
                if ((u8)(actor->dmg_hit_zone % 3) == 2) {
                    sv1.vy = -0x7D0;
                }
                sv2.vz += ((BirkinG5GameStateDmg *)g_game_state)->s18000.pl_pos_z.h.lo;
                if (sv2.vz >= -0x5013) {
                    sv2.vz = -0x5014;
                }
                if (sv2.vz < -0x6590) {
                    sv2.vz = -0x6590;
                }
                if (actor->routine_0.b.b1 == 1) {
                    sv2.vz = ((BirkinG5GameStateDmg *)g_game_state)->s18000.pl_parts_ptr->pl_foot_y_lo;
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
        ang = actor_atan2_xz(actor->pos_x.h.lo, actor->pos_z.h.lo, ((BirkinG5GameStateDmg *)g_game_state)->s18000.pl_pos_x.h.lo, ((BirkinG5GameStateDmg *)g_game_state)->s18000.pl_pos_z.h.lo);
        if (hit == 1) {
            sv2.vx = actor->dmg_col_a + 0x1F4;
            sv2.vy = actor->dmg_col_b;
            sv2.vz = actor->dmg_col_c;
            esp_spawn_basic(((actor_rand_u8() & 0xFF) * 8) + 0x1FA0, (s16)ang, &k_gte_identity_mtx, &sv2);
            sv1.vx += 0x1F4;
            esp_spawn_basic((((actor_rand_u8() & 0xFF) * 8) + 0x1FA0) | 0x10000, (s16)ang, &k_gte_identity_mtx, &sv2);
            if (actor->routine_0.b.b1 != 1) {
                sndmgr_queue_actor_sfx(8, actor);
            }
        }
        if (actor->routine_0.b.b1 == 9 || actor->routine_0.b.b1 == 0x11) {
            birkin_g5_fx_explosive_hit(actor);
        }
        if (actor->routine_0.b.b1 == 0xA) {
            birkin_g5_fx_flame_hit(actor);
        }
        if (actor->routine_0.b.b1 == 0xB) {
            birkin_g5_fx_acid_hit(actor);
        }
        if (actor->routine_0.b.b1 == 0xE) {
            birkin_g5_fx_rocket_hit(actor);
        }
        if (k_birkin_g5_flinch_weight_tbl[actor->routine_0.b.b1 - 1] >= 0xB) {
            actor->hit_react_cnt = 7;
        }
        if (actor->blood_fx_timer & 2) {
            actor->routine_0.w = actor->dmg_accum;
            if (actor->routine_0.b.b0 == 1) {
                birkin_g5_ai_dispatch(actor, anim_chunk, anim_delta);
                return;
            }
        } else {
            actor->flinch_timer += k_birkin_g5_flinch_weight_tbl[actor->routine_0.b.b1 - 1];
            if (!(actor->blood_fx_timer & 1)) {
                actor->blood_fx_timer |= 1;
                actor->flinch_cnt = 0xF;
            }
            if (actor->flinch_timer < 0xF) {
                actor->routine_0.w = actor->dmg_accum;
                birkin_g5_ai_dispatch(actor, anim_chunk, anim_delta);
                return;
            }
            actor->flinch_timer = 0;
            actor->flinch_cnt = 0;
            actor->blood_fx_timer &= ~1;
        }
    }
    birkin_g5_damage_flinch((BirkinG5StateWork *)actor, anim_chunk, anim_delta);
}

void birkin_g5_damage_flinch(BirkinG5StateWork *actor, s32 anim_chunk, s32 anim_delta) {
    actor->boss_state_flg |= 2;
    switch (actor->routine.b.routine_2) {
    case G5_FLINCH_INIT:
        actor->anim_ctrl.w = 0x08001F00;
        actor->routine.b.routine_2 = 1U;
        sndmgr_queue_actor_sfx(0xC, actor);

    case G5_FLINCH_PLAY:
        if (actor->anim_ctrl.b.anim_frame == 0xF) {
            sndmgr_queue_actor_sfx(9, actor);
        }
        actor_extract_anim_root_delta(actor, anim_chunk, anim_delta, 0);
        if (skelanim_step_euler_keyframe(actor, anim_chunk, anim_delta, 0x80) != 0) {
            actor->routine.w = 0x01000000;
            actor->boss_state_flg &= 0xFFFD;
        }
        actor_apply_local_vel_xz(actor, 0);
        return;
    }
}

void birkin_g5_death_dispatch(BirkinG5Actor *actor, s32 anim_chunk, s32 anim_delta) {
    birkin_g5_death_collapse(actor, anim_chunk, anim_delta);
}

void birkin_g5_death_collapse(BirkinG5Actor *actor, s32 anim_chunk, s32 anim_delta) {


    BirkinG5DeathPathSvec fx_pos;
    BirkinG5DeathPathSvec aim_vec;
    MATRIX rot_mtx;
    u8 idle_tentacles[8];
    BirkinG5Part *p;
    s32 cnt;
    s32 tmp;
    s32 i;

    switch (actor->state.parts.sub_state) {
    case G5_DEATH_INIT: {
        s32 flag;
        aim_vec.vx = 0;
        aim_vec.vz = 0;
        aim_vec.vy = ((BirkinG5GameStateDeath *)g_game_state)->s18000.pl_rot_y;
        gte_rot_matrix_yxz(&aim_vec, &rot_mtx);
        aim_vec.vx = 0x1000;
        aim_vec.vy = 0;
        gte_apply_matrix_sv_asm(&rot_mtx, &aim_vec, &aim_vec);
        flag = 0;
        if (aim_vec.vx < -0x40) {
            u8 c = actor->state.parts.dmg_type;
            if (c != 0x10 && (c < 9 || c >= 0xD)) {
                s32 px = ((BirkinG5GameStateDeath *)g_game_state)->s18000.pl_pos_x - 0xC6F;
                s32 dz = (s32)(aim_vec.vz * (actor->pos_x.w - px)) / aim_vec.vx;
                fx_pos.vz = dz;
                fx_pos.vx = actor->pos_x.u.lo + 0xC6F;
                fx_pos.vy = -0x578;
                if ((u8)(actor->hit_zone % 3U) == 0) {
                    aim_vec.vy = -0x2BC;
                }
                if ((u8)(actor->hit_zone % 3U) == 2) {
                    aim_vec.vy = -0x7D0;
                }
                fx_pos.vz += (u16)((BirkinG5GameStateDeath *)g_game_state)->s18000.pl_pos_z;
                if (fx_pos.vz >= -0x5013) {
                    fx_pos.vz = -0x5014;
                }
                if (fx_pos.vz < -0x6590) {
                    fx_pos.vz = -0x6590;
                }
                if (actor->state.parts.dmg_type == 1) {
                    fx_pos.vz = ((BirkinG5Part *)((BirkinG5GameStateDeath *)g_game_state)->s18000.pl_parts_ptr)[11].world_mtx.pos.pos_z_lo;
                }
                esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & 0xFF) * 8) + 0x1FA0), 0, &k_gte_identity_mtx, &fx_pos);
                fx_pos.vx += 0x1F4;
                fx_pos.vz = (u16)fx_pos.vz - ((actor_rand_u8() & 0xFF) - 0x80U);
                esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & 0xFF) * 4) + 0x1FA0), 0, &k_gte_identity_mtx, &fx_pos);
                if (fx_pos.vz < -0x57E4) {
                    if (fx_pos.vz >= -0x5DBF) {
                        flag = 1;
                    }
                }
            }
        }
        tmp = actor_atan2_xz(actor->pos_x.s.lo, actor->pos_z.s.lo, (s16)((BirkinG5GameStateDeath *)g_game_state)->s18000.pl_pos_x, (s16)((BirkinG5GameStateDeath *)g_game_state)->s18000.pl_pos_z);
        if (flag == 1) {
            fx_pos.vx = actor->jaw_x.u.lo + 0x1F4;
            fx_pos.vy = actor->jaw_y.u.lo;
            fx_pos.vz = actor->jaw_z.u.lo;
            esp_spawn_basic(((actor_rand_u8() & 0xFF) * 8) + 0x1FA0, (s16)tmp, &k_gte_identity_mtx, &fx_pos);
            aim_vec.vx += 0x1F4;
            esp_spawn_basic((((actor_rand_u8() & 0xFF) * 8) + 0x1FA0) | 0x10000, (s16)tmp, &k_gte_identity_mtx, &fx_pos);
            if (actor->state.parts.dmg_type != 1) {
                sndmgr_queue_actor_sfx(8, actor);
            }
        }
        if (actor->state.parts.dmg_type == 9 || actor->state.parts.dmg_type == 0x11) {
            birkin_g5_fx_explosive_hit(actor);
        }
        if (actor->state.parts.dmg_type == 0xA) {
            birkin_g5_fx_flame_hit(actor);
        }
        if (actor->state.parts.dmg_type == 0xB) {
            birkin_g5_fx_acid_hit(actor);
        }
        if (actor->state.parts.dmg_type == 0xE) {
            birkin_g5_fx_rocket_hit(actor);
        }
        actor->rumble_timer = 0xF0;
        if (actor->boss_flags & 2) {
            actor->hp = 0;
            actor->state.word = actor->saved_state;
            actor->boss_flags |= 4;
            if (actor->state.parts.main_state == 1) {
                birkin_g5_ai_dispatch(actor, anim_chunk, anim_delta);
                return;
            }
            birkin_g5_damage_flinch((BirkinG5StateWork *)actor, anim_chunk, anim_delta);
            return;
        }
        actor->hp = -1;
        actor->anim.word = 0x06001F00;
        actor->state.parts.sub_state = 1;
        actor->event_flags |= 2;
        sndmgr_queue_actor_sfx(0xA, actor);
        p = actor->parts;
        actor->invuln_flags |= 0x80;
        cnt = 7;
        do {
            esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & 0xFF) * 4) + 0x1FA0), actor->yaw, p->world_mtx.raw, 0);
            p++;
        } while (--cnt != 0);
        actor->jaw_state = 5;
        actor->jaw_sub_state = 0;
        actor->step_idx.u = 0;
        actor->status_flags |= 2;
        sndmgr_queue_actor_sfx(0xD, actor);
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
    case G5_DEATH_AGONY_A: {
        s32 idx;
        if (skelanim_step_euler_keyframe(actor, anim_chunk, anim_delta, 0x80) != 0) {
            actor->state.parts.sub_state = 2;
            actor->anim.word = 0x07001F00;
            actor->timer_a.u = 0xFA;
        }
        idx = actor->step_idx.s >> 4;
        if (idx < 3) {
            s32 next = idx + 1;
            s32 d0, d1, d2;
            fx_pos.vx = k_birkin_g5_death_path_pts[idx].vx;
            fx_pos.vy = k_birkin_g5_death_path_pts[idx].vy;
            fx_pos.vz = k_birkin_g5_death_path_pts[idx].vz;
            aim_vec.vx = k_birkin_g5_death_path_pts[next].vx - k_birkin_g5_death_path_pts[idx].vx;
            aim_vec.vy = k_birkin_g5_death_path_pts[next].vy - k_birkin_g5_death_path_pts[idx].vy;
            aim_vec.vz = k_birkin_g5_death_path_pts[next].vz - k_birkin_g5_death_path_pts[idx].vz;
            d0 = aim_vec.vx / 16;
            aim_vec.vx = (actor->step_idx.u & 0xF) * d0;
            d1 = aim_vec.vy / 16;
            aim_vec.vy = (actor->step_idx.u & 0xF) * d1;
            d2 = aim_vec.vz / 16;
            aim_vec.vz = (actor->step_idx.u & 0xF) * d2;
            fx_pos.vx += aim_vec.vx;
            fx_pos.vy += aim_vec.vy;
            fx_pos.vz += aim_vec.vz;
            p = actor->parts;
            esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & 0xFF) * 8) + 0x1FA0), actor->yaw, p[2].world_mtx.raw, &fx_pos);
            actor->step_idx.u += 1;
        }
        if (actor->anim.parts.frame == 0x3C) {
            actor->step_idx.u = 0;
        }
        if (!(actor->anim.parts.frame & 3)) {
            u8 n;
            cnt = 4;
            i = 0;
            n = 0;
            do {
                if (!((actor->tentacle_busy_mask >> i) & 1) && !((actor->tentacle_busy_mask >> (i + 4)) & 1)) {
                    idle_tentacles[n] = i;
                    n++;
                }
                i++;
            } while (--cnt != 0);
            if (n != 0) {
                birkin_g5_command_tentacle(idle_tentacles[(actor_rand_u8() & 0xFF) % n], 0xE01);
                pad_rumble_add_small(3, 0);
                pad_rumble_add_large(0xF, 0xFA, 0);
            }
        }
        break;
    }
    case G5_DEATH_AGONY_B:
        if (skelanim_step_euler_keyframe(actor, anim_chunk, anim_delta, 0x80) != 0) {
            actor->anim.word = 0x06001F00;
            if (!(actor_rand_u8() & 3)) {
                actor->anim.word = 0x08001F00;
            }
        }
        actor->timer_a.s -= 1;
        if (actor->timer_a.s == -1) {
            BirkinG5Part *base;
            actor->state.parts.sub_state = 3;
            actor->boss_flags |= 8;
            birkin_g5_set_eye_target(0, 0, 0);
            birkin_g5_set_eye_target(1, 0, 0);
            base = actor->parts;
            base[2].flags |= 0x400;
            p = &base[2];
            p->scale_x = 0x1000;
            p->scale_y = 0x1000;
            p->scale_z = 0x1000;
            actor->anim.word = 0x0A001F00;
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
        if (!(actor->anim.parts.frame & 3)) {
            u8 n;
            cnt = 4;
            i = 0;
            n = 0;
            do {
                if (!((actor->tentacle_busy_mask >> i) & 1) && !((actor->tentacle_busy_mask >> (i + 4)) & 1)) {
                    idle_tentacles[n] = i;
                    n++;
                }
                i++;
            } while (--cnt != 0);
            if (n != 0) {
                birkin_g5_command_tentacle(idle_tentacles[(actor_rand_u8() & 0xFF) % n], 0xE01);
                pad_rumble_add_small(3, 0);
                pad_rumble_add_large(0xF, 0xFA, 0);
            }
        }
        break;
    case G5_DEATH_SLUMP_ANIM:
        if (!(actor->timer_a.u & 1)) {
            actor->state.parts.sub_state += skelanim_step_euler_keyframe(actor, anim_chunk, anim_delta, 0x80);
        }
    case G5_DEATH_COLLAPSE_MORPH: {
        s16 val;
        s32 y;
        actor->timer_a.s += 1;
        if (actor->timer_a.u & 1) {
            p = actor->parts;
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
            p = &actor->parts[2];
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
        p = &actor->parts[2];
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
            actor->state.parts.sub_state = 5;
        }
        y = 0x1194 - ((s32)(p->morph->collapse_w * 0xB86) / 4096);
        p->trans_y = y;
        actor->pos_y = 0x1194 - y;
        break;
    }
    case G5_DEATH_DONE:
        break;
    }
}

void birkin_g5_attack_dispatch(void *actor) {
    k_birkin_g5_attack_pl_hit_tbl[((BirkinG5StateWork *)actor)->routine.b.routine_1]();
}

void birkin_g5_attack_noop(void) {

}

void birkin_g5_corpse_noop(void) {

}

void birkin_g5_player_hit_dispatch(void *actor) {
    k_birkin_g5_attack_pl_hit_tbl[((BirkinG5StateWork *)actor)->routine.b.routine_1]();
}

void birkin_g5_player_hit_noop(void) {

}

void birkin_g5_player_hit_alt_noop(void) {

}

void birkin_g5_player_dead_dispatch(void *actor) {
    k_birkin_g5_pl_dead_tbl[((BirkinG5StateWork *)actor)->routine.b.routine_1]();
}

void birkin_g5_player_dead_devour(BirkinG5DeathWork *actor, s32 anim_chunk, s32 anim_delta) {


    s32 pad[2];

    switch (actor->routine_2) {
    case G5_PL_DEVOUR_INIT:
        actor->anim_ctrl.w = 0x700;
        actor->routine_2 = 1;
        ((BirkinG5GameStateDeathChk *)g_game_state)->game_status_flg |= 0x40;
        actor->boss_flg_a = 1;
        actor->dmg_type_flg |= 0x80;
        sndmgr_queue_sfx_3d(0x04010001, &actor->pos_x);
    case G5_PL_DEVOUR_PULL:
        actor->pos_x += (actor->grapple_ofs_x - actor->pos_x) >> 1;
        actor->pos_z += (actor->grapple_ofs_z - actor->pos_z) >> 1;
        actor_turn_toward_yaw(actor, actor->action_timer, 0x100);
        skelanim_step_euler_keyframe(actor, anim_chunk, anim_delta, 0x200);
        if (actor->anim_ctrl.b.anim_frame == 8) {
            actor->routine_2 = 2;
            actor->rot_y = actor->action_timer;
            sndmgr_queue_sfx_3d(0x04010001, &actor->pos_x);
        }
        break;
    case G5_PL_DEVOUR_FINISH:
        ((BirkinG5GameStateDeathChk *)g_game_state)->pl_rot_y += 0x800;
        actor_apply_grapple_offset(actor, anim_chunk, anim_delta, 0);
        ((BirkinG5GameStateDeathChk *)g_game_state)->pl_rot_y -= 0x800;
        if (skelanim_step_euler_keyframe(actor, anim_chunk, anim_delta, 0x200) != 0) {
            actor->routine_2 = 3;
        }
        break;
    }
}

s32 birkin_g5_init_morph(s32 actor, s32 buf_ptr) {
    BirkinG5StateWork *w = (BirkinG5StateWork *)actor;
    return skin_alloc_joint_blend_bufs((s32)w, (s32)w->parts_ptr, (s32) &g_birkin_g5_skin_joint_1, skin_alloc_joint_blend_bufs((s32)w, (s32)w->parts_ptr, (s32) &g_birkin_g5_skin_joint_0, buf_ptr));
}

void birkin_g5_step_morph(void *actor) {
    BirkinG5StateWork *w = (BirkinG5StateWork *)actor;
    s32 pad[8];
    BirkinG5SkinPart *parts;
    void *root_rot_mtx;
    void *base_world_mtx;

    root_rot_mtx = w->rot_mtx;
    parts = w->parts_ptr;
    gte_rot_matrix_yxz(w->rot, root_rot_mtx);
    base_world_mtx = parts[0].world_mtx;
    gte_comp_matrix_asm(root_rot_mtx, parts[0].local_mtx, base_world_mtx);
    gte_comp_matrix_asm(base_world_mtx, parts[1].local_mtx, parts[1].world_mtx);
    gte_comp_matrix_asm(base_world_mtx, parts[2].local_mtx, parts[2].world_mtx);
    gte_comp_matrix_asm(base_world_mtx, parts[3].local_mtx, parts[3].world_mtx);
    skin_blend_joint_vertices(w, parts, &g_birkin_g5_skin_joint_0);
    skin_blend_joint_vertices(w, parts, &g_birkin_g5_skin_joint_1);
    skin_submit_scaled_part_dl(w, parts);
}

void birkin_g5_jaw_dispatch(void *actor, void *jaw_part) {
    BirkinG5StateWork *w = (BirkinG5StateWork *)actor;
    BirkinG5JawPartDispatch *p = (BirkinG5JawPartDispatch *)jaw_part;
    k_birkin_g5_jaw_state_tbl[w->jaw_state](w, p);
    morph_anim_eval_verts_only(w, p, p->morph_verts, p->morph_ctrl);
}

void birkin_g5_jaw_idle_chomp(BirkinG5JawWork *actor, BirkinG5JawPart *jaw_part) {


    switch (actor->jaw_sub_state) {
    case G5_JAW_IDLE_INIT:
        actor->jaw_sub_state = 1;
        actor->jaw_timer = (actor_rand_u8() & 0x1F) + 0xB4;
        actor->jaw_target_frame = 6;
        actor->jaw_phase = 0;
    case G5_JAW_IDLE_OPEN:
        if (jaw_part->morph_ctrl->morph_weight != 0) {
            jaw_part->morph_ctrl->morph_weight >>= 1;
        }
        jaw_part->morph_ctrl->morph_frame += actor->jaw_target_frame;
        if (actor->jaw_target_frame < 0xA2 && actor->jaw_phase == 0) {
            actor->jaw_target_frame += 6;
            if (actor->jaw_target_frame >= 0xA2) {
                actor->jaw_phase = 1;
                actor->jaw_target_frame = 0xA2;
            }
        }
        if (jaw_part->morph_ctrl->morph_frame > 8000) {
            actor->jaw_target_frame -= 6;
            if (actor->jaw_target_frame < 0) {
                actor->jaw_sub_state = 2;
                actor->jaw_target_frame = 8;
                actor->jaw_phase = 0;
            }
        }
        break;
    case G5_JAW_IDLE_CLOSE:
        jaw_part->morph_ctrl->morph_frame -= actor->jaw_target_frame;
        if (actor->jaw_target_frame < 0xC0 && actor->jaw_phase == 0) {
            actor->jaw_target_frame += 8;
            if (actor->jaw_target_frame >= 0xC0) {
                actor->jaw_phase = 1;
                actor->jaw_target_frame = 0xC0;
            }
        }
        if (jaw_part->morph_ctrl->morph_frame < -0x224) {
            actor->jaw_target_frame -= 8;
            if (actor->jaw_target_frame < 0) {
                actor->jaw_sub_state = 1;
                actor->jaw_target_frame = 6;
                actor->jaw_phase = 0;
            }
        }
        break;
    default:
        return;
    }

    if (actor->phase_flags < 0x1770U && actor->eye_target_idx == 0 &&
        actor_calc_turn_step_xz(actor, ((BirkinG5GameStatePlHit *)g_game_state)->pl_pos_x, ((BirkinG5GameStatePlHit *)g_game_state)->pl_pos_z, 0x80) == 0 &&
        ((BirkinG5GameStatePlHit *)g_game_state)->pl_status_flg == 0 && !(actor->blood_fx_timer & 4)) {
        actor->jaw_work = 1;
        actor->jaw_sub_state = 0;
        if (((BirkinG5GameStatePlHit *)g_game_state)->pl_hp <= 0 && actor->hp >= 0) {
            actor->routine_0 = 0x01040000;
            pl_apply_damage(0x1F4, 0);
            ((BirkinG5GameStatePlHit *)g_game_state)->pl_status_flg |= 0x80;
            actor->jaw_work = 4;
            actor->jaw_sub_state = 0;
            ((BirkinG5GameStatePlHit *)g_game_state)->sys_flg_0 |= 0x100;
        }
    }
}

void birkin_g5_jaw_bite_lunge(BirkinG5Actor *actor, BirkinG5Part *jaw_part) {


    BirkinG5DeathPathSvec fx_offset;

    switch (actor->jaw_sub_state) {
    case G5_JAW_BITE_INIT:
        actor->jaw_sub_state = 1;
        actor->jaw_speed.u = 0;
        actor->jaw_hold_timer.u = 0;
        actor->bite_blood_timer.s = 0;
    case G5_JAW_BITE_WINDUP:
        if (jaw_part->morph->jaw_lunge_w.s != 0) {
            jaw_part->morph->jaw_lunge_w.s >>= 1;
        }
        jaw_part->morph->jaw_open_w -= actor->jaw_speed.s;
        if (jaw_part->morph->jaw_open_w < -0xFD0) {
            actor->jaw_sub_state = 2;
        }
        jaw_part->morph->jaw_lunge_w.s += actor->jaw_speed.s >> 1;
        actor->jaw_speed.u += 0x20;
        break;
    case G5_JAW_BITE_LUNGE:
        jaw_part->morph->jaw_open_w += actor->jaw_speed.s;
        if (jaw_part->morph->jaw_open_w > 0) {
            jaw_part->morph->jaw_open_w = 0;
        }
        jaw_part->morph->jaw_lunge_w.s += actor->jaw_speed.s;
        if (jaw_part->morph->jaw_lunge_w.s >= 0x15C5) {
            actor->jaw_sub_state = 3;
            actor->jaw_hold_timer.u = 0xF;
            sndmgr_queue_actor_sfx(6, actor);
        }
        actor->pos_x.w += actor->jaw_speed.s >> 3;
        if (actor->pos_x.w >= 0x2EE1) {
            actor->pos_x.w -= actor->jaw_speed.s >> 3;
        }
        if ((actor->jaw_speed.s >> 3) >= 0xB) {
            actor->rumble_timer = 4;
        }
        actor->jaw_reach += 0x1F4;
        if (actor->jaw_reach >= 0xE75) {
            actor->jaw_reach = 0xE74;
        }
        actor->jaw_x.w += 0x384;
        if (actor_within_xz_dist(&actor->jaw_x.w, &g_player_pos, 0x5DC) != 0 &&
            (((BirkinG5GameStateJaw *)g_game_state)->s18000.pl_status_flg == 0 ||
             (actor->bite_blood_timer.s == 0 && ((BirkinG5GameStateJaw *)g_game_state)->s18000.pl_hp >= 0 &&
              ((BirkinG5GameStateJaw *)g_game_state)->s18000.pl_move_no == 5 && ((BirkinG5GameStateJaw *)g_game_state)->s18000.pl_move_cnt < 2))) {
            pl_apply_damage(0x28, 1);
            if ((((u32)jaw_part) << 1) & 1U) {
                pad_rumble_add_small(0, (s32)jaw_part);
            }
            g_player_state_word = 0x02020000;
            ((BirkinG5GameStateJaw *)g_game_state)->s18000.pl_target_ptr = actor;
            ((BirkinG5GameStateJaw *)g_game_state)->s18000.pl_status_flg |= 0x80;
            actor->bite_blood_timer.s = 0xA;
            sndmgr_queue_actor_sfx(0xE, actor);
            pad_rumble_add_small(8, 0);
            pad_rumble_add_large(0xA, 0xFA, 4);
        }
        actor->jaw_x.w -= 0x384;
        actor->jaw_speed.u += 0x100;
        break;
    case G5_JAW_BITE_HOLD:
        if (--actor->jaw_hold_timer.s == -1) {
            actor->jaw_sub_state = 4;
        }
        jaw_part->morph->jaw_lunge_w.s = (jaw_part->morph->jaw_lunge_w.u + 0x40) - ((actor->jaw_hold_timer.u & 1) << 8);
        break;
    case G5_JAW_BITE_RETRACT:
        jaw_part->morph->jaw_lunge_w.s -= 0x40;
        actor->jaw_x.w += 0x384;
        if (actor_within_xz_dist(&actor->jaw_x.w, &g_player_pos, 0xBB8) != 0) {
            jaw_part->morph->jaw_lunge_w.s -= 0x20;
        }
        actor->jaw_x.w -= 0x384;
        if (jaw_part->morph->jaw_lunge_w.s < 0) {
            jaw_part->morph->jaw_lunge_w.s = 0;
            actor->jaw_state = 0;
            actor->jaw_sub_state = 0;
            actor->jaw_cooldown = 5;
        }
        actor->jaw_reach -= 0xF;
        if (actor->jaw_reach < 0x898) {
            actor->jaw_reach = 0x898;
        }
        break;
    }
    if (actor->bite_blood_timer.s != 0) {
        BirkinG5Part *p1 = actor->parts;
        BirkinG5Part *p2;
        actor->bite_blood_timer.u -= 1;
        fx_offset.vx = 0x4B0;
        fx_offset.vy = ((actor_rand_u8() & 0xFF) * 2) + 0x38;
        fx_offset.vz = (actor_rand_u8() & 0xFF) + 0x80;
        esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & 0xFF) * 4) + 0x2770), actor->yaw, p1[4].world_mtx.raw, &fx_offset);
        fx_offset.vx = 0x578;
        fx_offset.vy = ((actor_rand_u8() & 0xFF) * 2) + 0x38;
        fx_offset.vz = (actor_rand_u8() & 0xFF) + 0x80;
        esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & 0xFF) * 4) + 0x2770), actor->yaw, p1[4].world_mtx.raw, &fx_offset);
        p2 = (BirkinG5Part *)((BirkinG5GameStateJaw *)g_game_state)->s18000.pl_parts_ptr;
        fx_offset.vx = 0x100 - ((actor_rand_u8() & 0xFF) * 2);
        fx_offset.vy = 0;
        fx_offset.vz = 0x100 - ((actor_rand_u8() & 0xFF) * 2);
        esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & 0xFF) * 4) + 0x17D0), 0, p2->world_mtx.raw, &fx_offset);
    }
}

void birkin_g5_jaw_recoil(void *actor, void *jaw_part) {
    BirkinG5StateWork *w = (BirkinG5StateWork *)actor;
    BirkinG5JawPartDispatch *p = (BirkinG5JawPartDispatch *)jaw_part;
    u8 sub_state;
    BirkinG5JawRecoilMorph *morph_ctrl;

    sub_state = w->jaw_sub_state;
    switch (sub_state) {
    case G5_JAW_RECOIL_INIT:
        w->jaw_sub_state = 1U;
        w->jaw_recoil_vel = 0x24U;
        w->jaw_recoil_cnt = 0xAU;
        w->jaw_recoil_max = 0xAU;
        w->jaw_recoil_dir = 1;
    case G5_JAW_RECOIL_OSCILLATE:
        morph_ctrl = p->morph_ctrl;
        morph_ctrl->morph_angle += w->jaw_recoil_vel;
        w->jaw_recoil_vel -= w->jaw_recoil_dir * 4;
        if (--w->jaw_recoil_cnt == -1) {
            w->jaw_recoil_cnt = w->jaw_recoil_max;
            w->jaw_recoil_max -= 1;
            w->jaw_recoil_dir *= -1;
            if (w->jaw_recoil_cnt == 0) {
                w->jaw_state = 0;
                w->jaw_sub_state = 0U;
            }
        }
        break;
    }
}

void birkin_g5_jaw_intro_roar(BirkinG5JawWorkB *actor, BirkinG5JawPartB *jaw_part) {

    switch (actor->jaw_work.jaw_sub_state) {
    case G5_JAW_ROAR_INIT:
        actor->jaw_work.jaw_sub_state = 1;
        actor->jaw_work.jaw_timer = (actor_rand_u8() & 0x1F) + 0x1E;
        actor->jaw_work.routine_2 = 6;
        actor->jaw_work.jaw_phase = 0;
    case G5_JAW_ROAR_OPEN:
        if (jaw_part->morph_ctrl->morph_weight != 0) {
            jaw_part->morph_ctrl->morph_weight >>= 1;
        }
        jaw_part->morph_ctrl->morph_frame += actor->jaw_work.routine_2;
        if (actor->jaw_work.routine_2 < 0xA2 && actor->jaw_work.jaw_phase == 0) {
            actor->jaw_work.routine_2 += 6;
            if (actor->jaw_work.routine_2 >= 0xA2) {
                actor->jaw_work.jaw_phase = 1;
                actor->jaw_work.routine_2 = 0xA2;
            }
        }
        if (jaw_part->morph_ctrl->morph_frame >= 0x2135) {
            actor->jaw_work.routine_2 -= 6;
            if (actor->jaw_work.routine_2 < 0) {
                actor->jaw_work.jaw_sub_state = 2;
                actor->jaw_work.routine_2 = 8;
                actor->jaw_work.jaw_phase = 0;
            }
        }
        break;
    case G5_JAW_ROAR_CLOSE:
        jaw_part->morph_ctrl->morph_frame -= actor->jaw_work.routine_2;
        if (actor->jaw_work.routine_2 < 0xC0 && actor->jaw_work.jaw_phase == 0) {
            actor->jaw_work.routine_2 += 8;
            if (actor->jaw_work.routine_2 >= 0xC0) {
                actor->jaw_work.jaw_phase = 1;
                actor->jaw_work.routine_2 = 0xC0;
            }
        }
        if (jaw_part->morph_ctrl->morph_frame < -0x418) {
            actor->jaw_work.routine_2 -= 8;
            if (actor->jaw_work.routine_2 < 0) {
                actor->jaw_work.jaw_sub_state = 1;
                actor->jaw_work.routine_2 = 6;
                actor->jaw_work.jaw_phase = 0;
            }
        }
        if ((u16)(jaw_part->morph_ctrl->morph_frame - 1) < 0x7FFU) {
            actor->jaw_work.jaw_sub_state = 6;
        }
        if (actor->jaw_work.jaw_timer != 0) {
            actor->jaw_work.jaw_timer--;
        }
        break;
    case G5_JAW_ROAR_SNAP_INIT:
        actor->jaw_work.jaw_phase = (actor_rand_u8() & 3) + 7;
        actor->jaw_work.jaw_sub_state = 4;
        actor->jaw_work.routine_2 = 0;
    case G5_JAW_ROAR_SNAP_DOWN:
        jaw_part->morph_ctrl->morph_frame -= 0x858;
        if (--actor->jaw_work.routine_2 == -1) {
            actor->jaw_work.routine_2 = 2;
            actor->jaw_work.jaw_sub_state = 5;
        }
        break;
    case G5_JAW_ROAR_SNAP_UP:
        {
            BirkinG5JawState *p = &actor->jaw_work;
            jaw_part->morph_ctrl->morph_frame += 0x2C8;
            if ((p->routine_2 = actor->jaw_work.routine_2 - 1) == -1) {
                actor->jaw_work.jaw_sub_state = 4;
                actor->jaw_work.routine_2 = 0;
                if ((p->jaw_phase = actor->jaw_work.jaw_phase - 1) == -1) {
                    actor->jaw_work.jaw_sub_state = 0;
                }
            }
        }
        break;
    case G5_JAW_ROAR_CURVE_INIT:
        actor->jaw_work.jaw_flags = 0;
        actor->jaw_work.jaw_sub_state = 7;
    case G5_JAW_ROAR_CURVE_PLAY:
        jaw_part->morph_ctrl->morph_frame = 0x1F40 - k_birkin_g5_jaw_roar_curve[actor->jaw_work.jaw_flags] * 0x18;
        if (++actor->jaw_work.jaw_flags == 0x6E) {
            actor->jaw_work.jaw_sub_state = 6;
        }
        break;
    }
}

void birkin_g5_jaw_devour_chew(BirkinG5JawWorkC *actor, BirkinG5JawPartC *jaw_part) {


    SVec sv;
    u8 *p234;

    switch (actor->jaw_sub_state) {
    case G5_JAW_CHEW_INIT:
        actor->jaw_sub_state = 1;
        actor->jaw_timer = 0;
        actor->jaw_target_frame = 0;
        actor->jaw_phase = 0;
        pad_rumble_add_small(0x1E, 0);
        pad_rumble_add_large(0x23, 0xFA, 0xF);
    case G5_JAW_CHEW_OPEN:
        if (jaw_part->morph_ctrl->morph_weight != 0) {
            jaw_part->morph_ctrl->morph_weight >>= 1;
            actor->jaw_timer = 0x400;
        }
        jaw_part->morph_ctrl->morph_frame -= actor->jaw_timer;
        if (jaw_part->morph_ctrl->morph_frame < -0xFD0) {
            actor->jaw_sub_state = 2;
        }
        actor->jaw_timer += 0x20;
        break;
    case G5_JAW_CHEW_CHOMP:
        jaw_part->morph_ctrl->morph_frame += actor->jaw_timer;
        if (jaw_part->morph_ctrl->morph_frame >= 0x2711) {
            actor->jaw_sub_state = 3;
            actor->jaw_phase = (actor_rand_u8() & 0x3F) + 0x40;
            actor->jaw_timer = 0;
            actor->jaw_target_frame = (actor_rand_u8() & 0xFF) + ((actor_rand_u8() & 0xFF) << 1) + ((actor_rand_u8() & 0xFF) << 2) + ((actor_rand_u8() & 0xFF) << 3) + ((actor_rand_u8() & 0xFF) << 4);
            sndmgr_queue_actor_sfx((actor_rand_u8() & 1) ? 6 : 0xE, actor);
            p234 = actor->parts_ptr;
            sv.x = 0;
            sv.y = 0x100 - ((actor_rand_u8() & 0xFF) << 1);
            sv.z = 0x100 - ((actor_rand_u8() & 0xFF) << 1);
            p234 += 0x618;
            esp_spawn_basic(((actor_rand_u8() & 0xFF) << 2) + 0x1FA0, actor->rot_y, p234, &sv);
            sv.x = 0;
            sv.y = 0x100 - ((actor_rand_u8() & 0xFF) << 1);
            sv.z = 0x100 - ((actor_rand_u8() & 0xFF) << 1);
            esp_spawn_basic((((actor_rand_u8() & 0xFF) << 2) + 0x1FA0) | 0x10000, actor->rot_y, p234, &sv);
            pad_rumble_add_small((actor_rand_u8() & 3) + 2, actor_rand_u8() & 3);
            pad_rumble_add_large((actor_rand_u8() & 3) + 3, 0xFA, actor_rand_u8() & 3);
        }
        break;
    case G5_JAW_CHEW_REOPEN:
        jaw_part->morph_ctrl->morph_frame -= actor->jaw_timer;
        if (jaw_part->morph_ctrl->morph_frame < actor->jaw_target_frame) {
            actor->jaw_sub_state = 2;
            actor->jaw_timer = ((actor_rand_u8() & 0xFF) << 2) + 0x800;
        }
        actor->jaw_timer += (s8)actor->jaw_phase;
        break;
    }
}

void birkin_g5_jaw_death_thrash(BirkinG5JawWorkD *actor, BirkinG5JawPartD *jaw_part) {


    BirkinG5DeathPathSvec sv;
    s32 s4;
    u32 r1;
    u32 r2;
    u8 *p;

    switch (actor->jaw_sub_state) {
    case G5_JAW_DEATH_INIT:
        actor->jaw_sub_state = 1;
        actor->jaw_timer = 0;
        actor->jaw_target_frame = 0;
        actor->jaw_phase = 0;
    case G5_JAW_DEATH_WIDE_OPEN:
        if (jaw_part->morph_ctrl->morph_weight != 0) {
            jaw_part->morph_ctrl->morph_weight >>= 1;
        }
        jaw_part->morph_ctrl->morph_frame -= actor->jaw_timer;
        if (jaw_part->morph_ctrl->morph_frame < -0xFD0) {
            actor->jaw_sub_state = 2;
        }
        actor->jaw_timer += 0x20;
        break;
    case G5_JAW_DEATH_THRASH:
        jaw_part->morph_ctrl->morph_frame += 0x20 + ((s32)((actor_rand_u8() & 0xFF) << 2) * (1 - ((actor->jaw_target_frame & 1) << 1)));
        if (jaw_part->morph_ctrl->morph_frame > 0x1F40) {
            jaw_part->morph_ctrl->morph_frame = 0x1F40;
        }
        if (jaw_part->morph_ctrl->morph_frame < -0x1388) {
            jaw_part->morph_ctrl->morph_frame = -0x1388;
        }
        if (++actor->jaw_target_frame > 300) {
            actor->jaw_sub_state = 3;
        }
        s4 = 0x1FA0;
        if (actor->jaw_target_frame > 150) {
            s4 = 0x17D0;
        }
        if (actor->jaw_target_frame > 250) {
            s4 = 0xFD0;
        }
        if (actor->jaw_target_frame & 1) {
            p = actor->parts_ptr;
            sv.vx = 0x80 - (actor_rand_u8() & 0xFF);
            sv.vy = 0x80 - (actor_rand_u8() & 0xFF);
            sv.vz = 0x80 - (actor_rand_u8() & 0xFF);
            r1 = actor_rand_u8();
            r2 = actor_rand_u8();
            esp_spawn_basic((((r1 & 1) + (r2 & 0x10)) << 16) | (s4 + ((actor_rand_u8() & 0xFF) << 2)), actor->rot_y, p + 0x618, &sv);
        }
        break;
    case G5_JAW_DEATH_LOCK_OPEN:
        jaw_part->morph_ctrl->morph_frame += 0x40;
        if (jaw_part->morph_ctrl->morph_frame > 12000) {
            actor->jaw_sub_state = 4;
        }
        break;
    case G5_JAW_DEATH_SLACK:
        jaw_part->morph_ctrl->morph_frame -= 0x80;
        if (jaw_part->morph_ctrl->morph_frame < 0) {
            actor->jaw_sub_state = 5;
        }
        break;
    case G5_JAW_DEATH_DONE:
        break;
    }
}

void birkin_g5_command_all_tentacles(s32 cmd_word) {

    BirkinG5GameStateTentacle *g = (BirkinG5GameStateTentacle *)g_game_state;
    s32 swapped_cmd;

    swapped_cmd = camutil_bswap32(cmd_word);
    g->tentacle_0[1] = swapped_cmd;
    g->tentacle_1[1] = swapped_cmd;
    g->tentacle_2[1] = swapped_cmd;
    g->tentacle_3[1] = swapped_cmd;
}

void birkin_g5_command_tentacle(s32 tentacle_idx, s32 cmd_word) {
    BirkinG5TentacleWork *p = ((BirkinG5GameStateEnemyList *)g_game_state)->enemy_work_ptrs[tentacle_idx + 3];
    p->routine_word = camutil_bswap32(cmd_word);
}

void birkin_g5_update_rumble(void *actor) {
    BirkinG5StateWork *w = (BirkinG5StateWork *)actor;

    w->rumble_low_flg &= 0xFE;
    w->rumble_high_flg &= 0xFE;
    if (w->rumble_timer != 0) {
        w->rumble_timer -= 1;
        w->rumble_low_flg |= 1;
        pad_rumble_add_large(3, 0x64, 0);
        pad_rumble_add_ramp(0x14, 0x64, 0, 3);
    }
    if (w->speed_x >= 0x79) {
        w->rumble_high_flg |= 1;
        pad_rumble_add_large(3, 0x96, 0);
        pad_rumble_add_ramp(0x1E, 0x96, 0, 3);
    }
    if (w->speed_x >= 0x15) {
        w->rumble_low_flg |= 1;
        pad_rumble_add_large(3, 0x64, 0);
        pad_rumble_add_ramp(0x14, 0x64, 0, 3);
    }
    if (w->rumble_low_flg == 0) {
        ((BirkinG5GameStateRumble *)g_game_state)->game_status_flg &= ~8;
    } else {
        ((BirkinG5GameStateRumble *)g_game_state)->game_status_flg |= 8;
    }
    if (w->rumble_high_flg == 0) {
        ((BirkinG5GameStateRumble *)g_game_state)->game_status_flg &= ~4;
    } else {
        ((BirkinG5GameStateRumble *)g_game_state)->game_status_flg |= 4;
    }
}

void birkin_g5_set_eye_target(u8 eye_idx, s32 target_u, s32 target_v) {
    BirkinG5EyeState *eye_state;

    eye_state = &((BirkinG5EyeState *)g_birkin_g5_eye_uv_states)[eye_idx];
    eye_state->eye_b2 = target_u;
    eye_state->eye_b3 = target_v;
}

static inline s32 my_abs(s32 x) {
    return x < 0 ? -x : x;
}

void birkin_g5_update_eye_uv(BirkinG5EyeWork *actor, u8 eye_idx) {

    BirkinG5EyeState *p = &((BirkinG5EyeState *)g_birkin_g5_eye_uv_states)[eye_idx];
    s16 old08 = p->actor_id;
    s16 old0A = p->eye_target_v;
    BirkinG5EyePart *part = &actor->parts[p->eye_state_flg];
    s16 dx;
    s16 dy;

    if (p->be_flg > p->eye_b2) {
        p->actor_id = -1;
    }
    if (p->be_flg < p->eye_b2) {
        p->actor_id = 1;
    }
    if (p->eye_b1 > p->eye_b3) {
        p->eye_target_v = -1;
    }
    if (p->eye_b1 < p->eye_b3) {
        p->eye_target_v = 1;
    }
    if (-p->actor_id == old08) {
        p->routine_0 = (p->routine_0 * 2) / 3;
    }
    if (-p->eye_target_v == old0A) {
        p->routine_2 = (p->routine_2 * 2) / 3;
    }
    if (p->be_flg == p->eye_b2) {
        if (my_abs(p->routine_0) < 3) {
            p->be_flg = p->eye_b2;
            p->actor_id = 0;
            p->routine_0 = 0;
        }
    }
    if (p->eye_b1 == p->eye_b3) {
        if (my_abs(p->routine_2) < 3) {
            p->eye_b1 = p->eye_b3;
            p->eye_target_v = 0;
            p->routine_2 = 0;
        }
    }
    { u8 t = p->be_flg; old08 = (s8)t; old0A = p->eye_b1; p->routine_0 += p->actor_id; p->routine_2 += p->eye_target_v; p->be_flg = t + p->routine_0; }
    p->eye_b1 += p->routine_2;
    if (p->be_flg > p->eye_vel_u) {
        p->be_flg = p->eye_vel_u;
    }
    if (p->be_flg < p->eye_vel_v) {
        p->be_flg = p->eye_vel_v;
    }
    if (p->eye_b1 > p->eye_timer_a) {
        p->eye_b1 = p->eye_timer_a;
    }
    if (p->eye_b1 < p->morph_weight) {
        p->eye_b1 = p->morph_weight;
    }
    dx = p->be_flg - old08;
    dy = p->eye_b1 - old0A;
    actor_scroll_part_tex_uv(part, dy, dx, g_em_eyeball_tex_slot);
}

void birkin_g5_spawn_dying_blood(BirkinG5DyingBloodWork *actor) {


    BirkinG5DyingBloodSvec sv;
    BirkinG5DyingBloodPart *p;

    if (!(actor->blood_fx_timer & 4)) {
        return;
    }
    if (!(actor->blood_fx_timer & 2)) {
        return;
    }
    sv.vx = 0x80 - (actor_rand_u8() & 0xFF);
    sv.vy = 0x80 - (actor_rand_u8() & 0xFF);
    sv.vz = 0x80 - (actor_rand_u8() & 0xFF);
    if ((actor->move_cnt & 7) == 0) {
        p = actor->parts_ptr;
        esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & 0xFF) * 4) + 0x1FA0),
                      actor->rot_y, p[0].world_mtx, &sv);
        p = actor->parts_ptr;
        esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & 0xFF) * 4) + 0x1FA0),
                      actor->rot_y, p[4].world_mtx, &sv);
        p = actor->parts_ptr;
        esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & 0xFF) * 4) + 0x1FA0),
                      actor->rot_y, p[5].world_mtx, &sv);
    }
    if ((actor->move_cnt & 7) == 4) {
        p = actor->parts_ptr;
        esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & 0xFF) * 4) + 0x1FA0),
                      actor->rot_y, p[6].world_mtx, &sv);
        p = actor->parts_ptr;
        sv.vx += 0x4B0;
        sv.vy += 0x190;
        esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & 0xFF) * 4) + 0x1FA0),
                      actor->rot_y, p[1].world_mtx, &sv);
    }
}

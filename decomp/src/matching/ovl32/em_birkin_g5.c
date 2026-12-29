/* Merged Pure-C TU: ovl32/ovl32_mod_01 (3 TUs, profile=gcc281_o2_asn64) */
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
    u8 world_mtx[0x2C];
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
    s32 anim_ctrl;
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
    u8 pad[0x19D38];
    void *enemy_work_ptrs[16];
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
extern s32 k_birkin_g5_ai_mode_tbl;
extern s32 k_birkin_g5_move_think_tbl;
extern s32 k_birkin_g5_move_exec_tbl;
extern s32 k_birkin_g5_tentacle_cmd_tbl[][2];
extern const BirkinG5CrawlOrderTbl k_birkin_g5_crawl_tentacle_order;
extern s16 g_birkin_g5_intro_base_x;
extern s32 g_player_state_word;
extern s32 k_gte_identity_mtx;
extern u8 k_birkin_g5_flinch_weight_tbl[];
extern BirkinG5DeathPathSvec k_birkin_g5_death_path_pts[];
extern s32 k_birkin_g5_attack_pl_hit_tbl;
extern s32 k_birkin_g5_pl_dead_tbl;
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
void birkin_g5_update_eye_uv(BirkinG5EyeWork *arg0, u8 arg1);
void birkin_g5_spawn_dying_blood(BirkinG5DyingBloodWork *arg0);

void birkin_g5_main(BirkinG5MainWork *arg0) {
    extern void gte_rot_matrix_yxz(void *, void *);

    extern u32 actor_rand_u8(void);
    extern BirkinG5GameStateMain g_game_state;
    extern BirkinG5PlayerSlot g_player_actor;

    s32 pad[2];
    s16 sp18;
    BirkinG5MainPart *p;

    if (g_game_state.game_status_flg1 & 0x20000000) {
        return;
    }

    if (arg0->dmg_type_flg & 0x7F) {
        arg0->dmg_type_flg--;
    }

    if (arg0->blood_fx_timer & 1) {
        if (--arg0->flinch_cnt == 0xFF) {
            if (arg0->flinch_timer != 0) {
                arg0->flinch_timer--;
            }
            arg0->flinch_cnt = 0xF;
            if (arg0->flinch_timer == 0) {
                arg0->blood_fx_timer &= 0xFFFE;
            }
        }
    }

    k_birkin_g5_main_state_tbl[arg0->routine_0](arg0, arg0->ext_anim_tbl, arg0->ext_anim_data);

    if (arg0->eye_target_idx != 0) {
        arg0->eye_target_idx--;
    }

    if (!(arg0->blood_fx_timer & 8)) {
        if (!(arg0->move_cnt & 0xF)) {
            s32 a = 7 - (u8)((actor_rand_u8() & 0xFF) % 15U);
            s32 b = 7 - (u8)((actor_rand_u8() & 0xFF) % 15U);
            birkin_g5_set_eye_target(0, a, b);
        }
        if ((arg0->move_cnt & 0xF) == 7) {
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
    birkin_g5_jaw_dispatch(arg0, &arg0->parts_ptr[2]);

    sp18 = 0;
    arg0->target_actor = &g_player_actor;
    ik_calc_head_yaw_offset(arg0, arg0->rot_y, &sp18);
    sp18 &= 0xFFF;
    if (sp18 > 0x800) {
        sp18 -= 0xFFF;
    }

    p = &arg0->parts_ptr[1];
    p->rot_y_5a += sp18;
    gte_rot_matrix_yxz(p->rot_xy_buf, p->actor_id);
    p->rot_y_5a -= sp18;

    col_update_actor_cylinders(arg0, &arg0->pos_x);
    arg0->actor_slot_idx = 0xFF;
    col_actor_vs_actor(g_player_actor.jaw_timer, arg0);
}

void birkin_g5_morph_callback(void *arg0) {
    birkin_g5_step_morph(arg0);
}

void birkin_g5_init(BirkinG5InitWork *arg0, s32 arg1, s32 arg2) {
    extern BirkinG5PartInitEntry g_birkin_g5_eye_uv_states[2];

    extern void skelanim_step_euler_keyframe(BirkinG5InitWork *, s32, s32, s32);
    extern BirkinG5GameStateInit g_game_state;

    s32 pad[10];
    BirkinG5InitPart *p;
    BirkinG5InitPart *p2;

    arg0->routine_0 = 0x01000000;
    arg0->hp = 0x258;
    arg0->init_param_c = 0;
    arg0->init_param_b = 0;
    arg0->init_param_a = 0;
    arg0->dmg_type_flg = 0;
    if (g_game_state.sys_flg_0 & 0x20) {
        arg0->hp = 0x190;
    }
    arg0->anim_aux_a = -0x7E;
    arg0->anim_aux_b = -0x7E;
    arg0->anim_aux_c = -0x7E;
    arg0->boss_flg_a = 1;
    arg0->boss_flg_b = 1;
    arg0->rot_y = 0;
    p = &arg0->parts_ptr[1];
    p->col_h_or_rot_z = 8;
    p->col_d_or_vel_x = 8;
    p->col_ofs_x = 0xD4;
    p->col_ofs_z = 0xD4;
    p->col_z_or_rot_x = 0;
    p->col_w_or_rot_y = 0;
    arg0->phase_flags = 0x7530;
    arg0->jaw_work = 0;
    arg0->jaw_sub_state = 0;
    arg0->jaw_aux_b = 0;
    arg0->jaw_timer = 0;
    arg0->jaw_phase = 0;
    arg0->tentacle_phase = 0;
    arg0->tentacle_idx = 0;
    arg0->hit_react_cnt = 0;
    arg0->crawl_order_idx = 0;
    arg0->eye_target_idx = 0;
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
    arg0->col_z_or_rot_x = -0x7D0;
    arg0->col_h_or_rot_z = -0x5DC;
    arg0->ai_mode_val = 2;
    arg0->col_w_or_rot_y = 0;
    arg0->col_d_or_vel_x = 0x1770;
    arg0->col_ofs_x = 0x1770;
    arg0->child_or_col_x = 0x1770;
    arg0->hit_cyl_h = -0x5DC;
    arg0->col_ofs_z = 0x5DC;
    arg0->col_y = 0x1770;
    arg0->hit_cyl_r = 0;
    arg0->hit_cyl_z = 0x898;
    arg0->hit_cyl_p0 = 0x514;
    arg0->hit_cyl_p1 = 0x514;
    arg0->hit_cyl_x = 0x514;
    arg0->hit_cyl_y = 0x514;
    arg0->be_flg |= 8;
    arg0->hit_cyl_p2 = 0x5DC;
    arg0->be_flg |= 2;
    arg0->ai_dist_val = 0x1644;
    arg0->anim_ctrl = 0;
    arg0->be_flg |= 0x0C000000;
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
    g_game_state.grab_handler_tbl[arg0->actor_id - 0x10] = &birkin_g5_player_hit_dispatch;
    g_game_state.spec_death_handler_tbl[arg0->actor_id - 0x10] = &birkin_g5_player_dead_dispatch;
    arg0->be_flg |= 4;
    shadow_alloc_slot(arg0->col_work_buf, 0, 0x0FA00FA0, 0, (u8 *)arg0->parts_ptr + 0x4C);
    arg0->parts_ptr->be_flg |= 0x4000;
    if (g_game_state.tentacle_0->pos_y == 0) {
        g_game_state.evt_anim_buf = birkin_g5_init_morph(arg0, g_game_state.evt_anim_buf);
    }
    arg0->morph_cb = &birkin_g5_morph_callback;
    p = &arg0->parts_ptr[0];
    p->part_aux_flg = 0x808080FF;
    p = &arg0->parts_ptr[1];
    p->part_aux_flg = 0x808080FF;

    p = &arg0->parts_ptr[2];
    p->part_aux_flg = 0x808080FF;
    p2 = &arg0->parts_ptr[0];
    p->be_flg = 1;
    p->trans_x = 0x708;
    p->trans_y = 0x1194;
    p->trans_z = 0;
    p->parent_mtx = p2->world_mtx;
    p->child_or_col_x = p2;

    p = &arg0->parts_ptr[3];
    p->part_aux_flg = 0x808080FF;
    p2 = &arg0->parts_ptr[0];
    p->be_flg = 1;
    p->trans_x = 0x320;
    p->trans_y = 0x1F4;
    p->trans_z = 0;
    p->parent_mtx = p2->world_mtx;
    p->child_or_col_x = p2;

    p = &arg0->parts_ptr[4];
    p->part_aux_flg = 0x808080FF;
    p2 = &arg0->parts_ptr[2];
    p->be_flg = 1;
    p->trans_x = 0x6A2;
    p->trans_y = -0x576;
    p->trans_z = 0;
    p->parent_mtx = p2->world_mtx;
    p->child_or_col_x = p2;

    p = &arg0->parts_ptr[5];
    p->part_aux_flg = 0x808080FF;
    p->be_flg = 1;
    p->trans_x = 0x598;
    p->trans_y = -0xA83;
    p->parent_mtx = p2->world_mtx;
    p->child_or_col_x = p2;
    p->trans_z = 0x3FF;

    p = &arg0->parts_ptr[6];
    p->part_aux_flg = 0x808080FF;
    p->be_flg = 1;
    p->trans_x = 0x596;
    p->trans_y = -0x8EC;
    p->parent_mtx = p2->world_mtx;
    p->child_or_col_x = p2;
    p->trans_z = -0x81E;

    p = &arg0->parts_ptr[2];
    p->morph_ctrl->morph_frame = 0;
    p->morph_ctrl->morph_rate = 0;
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

    extern BirkinG5GameStateIdle g_game_state;

    u32 dist;
    s16 hit;

    dist = *(u32 *)((u8 *)arg0 + 0x28C);
    hit = actor_calc_turn_step_xz(arg0, g_game_state.pl_pos_x, g_game_state.pl_pos_z, 0x80);
    if (*(s32 *)((u8 *)arg0 + 0x28) > 0x2328 && dist < 0x1770U && hit == 0 &&
        g_game_state.pl_status_flg == 0 && g_game_state.pl_hp <= 0 &&
        !(*(u16 *)((u8 *)arg0 + 0x2C2) & 4)) {
        *(s32 *)((u8 *)arg0 + 4) = 0x01040000;
        pl_apply_damage(0x1F4, 0);
        g_game_state.pl_status_flg |= 0x80;
        *(s8 *)((u8 *)arg0 + 0x2B4) = 4;
        *(s8 *)((u8 *)arg0 + 0x2B5) = 0;
        g_game_state.sys_flg_0 |= 0x100;
    }
}

void birkin_g5_idle_command(BirkinG5IdleWork *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_rand_u8(void);
    extern void sndmgr_queue_actor_sfx(s32, void *);
    extern s32 skelanim_step_euler_keyframe(void *, s32, s32, s32);

    u8 buf[4];
    s32 i;
    s32 n;
    u8 cnt;

    switch (arg0->routine_2) {
    case G5_IDLE_INIT:
        arg0->anim_ctrl = 0x1F00;
        arg0->routine_2 = 1;
        arg0->step_timer = (actor_rand_u8() & 0x1F) + 0x78;
        arg0->crawl_step_b = 0;
        if (arg0->pos_x < 0x1F40 || arg0->phase_flags >= 0x2AF9U) {
            for (n = 4, i = 0, cnt = 0; n != 0; n--, i++) {
                if (!((arg0->crawl_order_idx >> i) & 1) && !((arg0->crawl_order_idx >> (i + 4)) & 1)) {
                    buf[cnt] = i;
                    cnt++;
                }
            }
            if (cnt == 4) {
                ((BirkinG5IdleHdr *)arg0)->routine_word = 0x01010000;
                return;
            }
            arg0->crawl_step_b = 1;
            arg0->step_timer = 0xA;
        }
        arg0->crawl_step_a = ((actor_rand_u8() & 0xFF) >> (actor_rand_u8() & 3)) & 7;
        if (arg0->phase_flags < 0x1B58U) {
            arg0->crawl_step_a = 0;
        }
    case G5_IDLE_LOOP:
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80) != 0 && (actor_rand_u8() & 3)) {
            sndmgr_queue_actor_sfx(9, arg0);
        }
        if (!(arg0->step_timer & 0xF)) {
            if (!(arg0->crawl_step_b & 1)) {
                for (n = 4, i = 0, cnt = 0; n != 0; n--, i++) {
                    if (!((arg0->crawl_order_idx >> i) & 1) && !((arg0->crawl_order_idx >> (i + 4)) & 1)) {
                        buf[cnt] = i;
                        cnt++;
                    }
                }
                if (cnt != 0) {
                    if (arg0->phase_flags < 0x1B58U) {
                        arg0->crawl_step_a = 0;
                    }
                    birkin_g5_command_tentacle(
                        buf[(actor_rand_u8() & 0xFF) % (u32)cnt],
                        k_birkin_g5_tentacle_cmd_tbl[arg0->crawl_step_a][((actor_rand_u8() & 0xFF) >> (actor_rand_u8() & 3)) & 1]
                    );
                }
            }
        }
        if (arg0->step_timer == 0 || --arg0->step_timer == 0) {
            arg0->crawl_step_b |= 1;
            for (n = 4, i = 0, cnt = 0; n != 0; n--, i++) {
                if (!((arg0->crawl_order_idx >> i) & 1) && ((arg0->crawl_order_idx >> (i + 4)) & 1)) {
                    cnt++;
                }
            }
            if (cnt == 0) {
                ((BirkinG5IdleHdr *)arg0)->routine_word = 0x01030000;
                if ((actor_rand_u8() & 3) && arg0->pos_x < 0x2710) {
                    ((BirkinG5IdleHdr *)arg0)->routine_word = 0x01010000;
                }
                if (arg0->phase_flags >= 0x2711U) {
                    ((BirkinG5IdleHdr *)arg0)->routine_word = 0x01010000;
                }
                if (arg0->pos_x >= 0x2329 && !(actor_rand_u8() & 1)) {
                    ((BirkinG5IdleHdr *)arg0)->routine_word = 0x01030000;
                }
                if (arg0->pos_x < 0x1B58 && !(actor_rand_u8() & 1)) {
                    ((BirkinG5IdleHdr *)arg0)->routine_word = 0x01010000;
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

    BirkinG5CrawlOrderTbl sp10 = k_birkin_g5_crawl_tentacle_order;

    arg0->boss_flags |= 2;
    switch (arg0->state.parts.sub_state) {
    case G5_CRAWL_PULL_INIT:
        arg0->anim.word = 0x05001F00;
        arg0->state.parts.sub_state = 1;
        birkin_g5_command_all_tentacles(0xB01);
        sndmgr_queue_actor_sfx(0xA, arg0);
        {
            u32 r = actor_rand_u8();
            arg0->step_idx.s = ((s32)(r & 0xFF) >> (actor_rand_u8() & 3)) & 3;
        }
    case G5_CRAWL_PULL:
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
    case G5_CRAWL_RECOVER_INIT:
        arg0->anim.word = 0x02001F00;
        arg0->state.parts.sub_state = 3;
        sndmgr_queue_actor_sfx(0xA, arg0);
    case G5_CRAWL_RECOVER:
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

void birkin_g5_intro_emerge(BirkinG5IntroWork *arg0, s32 arg1, s32 arg2) {
    extern void actor_apply_local_vel_xz(BirkinG5IntroWork *, s32);
    extern void actor_extract_anim_root_delta(BirkinG5IntroWork *, s32, s32, s32);
    extern void sndmgr_queue_actor_sfx(s32, BirkinG5IntroWork *);
    extern s32 skelanim_step_euler_keyframe(BirkinG5IntroWork *, s32, s32, s32);
    extern BirkinG5GameStateIntro g_game_state;

    BirkinG5GameStateIntro *pG = &g_game_state;
    BirkinG5IntroPart *p;
    BirkinG5IntroWork *w;
    s32 d;

    switch (arg0->routine_0.b.b2) {
    case G5_INTRO_WAIT:
        arg0->anim_ctrl = 0x01001F00;
        p = &arg0->parts_ptr[2];
        arg0->boss_flg_a &= ~2;
        p->morph_ctrl->morph_frame = 0;
        p->morph_ctrl->morph_rate = 0;
        p->morph_ctrl->eye_state_flg = 0;
        p->morph_ctrl->morph_weight = 0;
        if (arg0->turn_step & 1) {
            p = arg0->parts_ptr;
            arg0->routine_0.b.b2 = 1;
            arg0->pos_x = -9000;
            arg0->pos_z = -23400;
            arg0->step_timer = 0;
            arg0->be_flg &= ~2;
            g_birkin_g5_intro_base_x = p->trans_y.h.lo;
            arg0->jaw_work = 3;
            arg0->jaw_sub_state = 0;
            sndmgr_queue_actor_sfx(10, arg0);
        }
        break;
    case G5_INTRO_SPAWN_TENTACLES:
        arg0->step_timer++;
        if (arg0->step_timer == 10) {
            w = pG->tentacle_0;
            p = w->parts_ptr;
            w->routine_0.b.b2 = 1;
            p->morph_speed = 0;
        }
        if (arg0->step_timer == 30) {
            w = pG->tentacle_2;
            p = w->parts_ptr;
            w->routine_0.b.b2 = 1;
            p->morph_speed = 0;
        }
        if (arg0->step_timer == 40) {
            w = pG->tentacle_3;
            p = w->parts_ptr;
            w->routine_0.b.b2 = 1;
            p->morph_speed = 0;
            sndmgr_queue_actor_sfx(9, arg0);
        }
        if (arg0->step_timer == 90) {
            arg0->routine_0.b.b2 = 2;
            w = pG->tentacle_0; w->routine_0.b.b2 = 6;
            w = pG->tentacle_1; w->routine_0.b.b2 = 6;
            w = pG->tentacle_2; w->routine_0.b.b2 = 6;
            w = pG->tentacle_3; w->routine_0.b.b2 = 6;
            sndmgr_queue_actor_sfx(11, arg0);
            sndmgr_queue_actor_sfx(10, arg0);
        }
        break;
    case G5_INTRO_EMERGE_A:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        arg0->routine_0.b.b2 += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80);
        actor_apply_local_vel_xz(arg0, 0);
        p = arg0->parts_ptr;
        d = p->trans_y.w - g_birkin_g5_intro_base_x;
        d = (u32)(d * 0x113F) >> 11;
        p[2].morph_ctrl->morph_rate = d;
        break;
    case G5_INTRO_ROAR_A_INIT:
        arg0->step_timer = 0;
        arg0->routine_0.b.b2 = 4;
        arg0->anim_ctrl = 0x03001F00;
        sndmgr_queue_actor_sfx(9, arg0);
    case G5_INTRO_ROAR_A:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80);
        if (arg0->step_timer == 30) {
            w = pG->tentacle_0; w->routine_0.b.b2 = 8;
            w = pG->tentacle_1; w->routine_0.b.b2 = 8;
            w = pG->tentacle_2; w->routine_0.b.b2 = 8;
            w = pG->tentacle_3; w->routine_0.b.b2 = 8;
            sndmgr_queue_actor_sfx(0, arg0);
        }
        if (++arg0->step_timer == 90) {
            arg0->routine_0.b.b2 = 5;
            arg0->step_timer = 0;
            sndmgr_queue_actor_sfx(10, arg0);
        }
        break;
    case G5_INTRO_SLAM_TENTACLES:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80);
        if (arg0->step_timer == 20) {
            w = pG->tentacle_0; w->routine_0.w = 0x01090000;
            sndmgr_queue_actor_sfx(0, arg0);
        }
        if (arg0->step_timer == 40) {
            w = pG->tentacle_1; w->routine_0.w = 0x01090000;
            sndmgr_queue_actor_sfx(0, arg0);
        }
        if (arg0->step_timer == 45) {
            w = pG->tentacle_2; w->routine_0.w = 0x01090000;
            sndmgr_queue_actor_sfx(0, arg0);
        }
        if (arg0->step_timer == 56) {
            w = pG->tentacle_3; w->routine_0.w = 0x01090000;
            sndmgr_queue_actor_sfx(0, arg0);
        }
        if (++arg0->step_timer == 110) {
            arg0->routine_0.b.b2 = 6;
            arg0->step_timer = 0;
            arg0->anim_ctrl = 0x04001F00;
            w = pG->tentacle_0; w->routine_0.b.b2 = 7;
            w = pG->tentacle_1; w->routine_0.b.b2 = 7;
            w = pG->tentacle_2; w->routine_0.b.b2 = 7;
            w = pG->tentacle_3; w->routine_0.b.b2 = 7;
            sndmgr_queue_actor_sfx(11, arg0);
        }
        break;
    case G5_INTRO_EMERGE_B:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        arg0->routine_0.b.b2 += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80);
        actor_apply_local_vel_xz(arg0, 0);
        p = arg0->parts_ptr;
        d = p->trans_y.w - g_birkin_g5_intro_base_x;
        if (d != 0) {
            d = (d * 0x227E) >> 12;
        }
        p[2].morph_ctrl->morph_rate = d;
        break;
    case G5_INTRO_RETRACT_INIT:
        arg0->parts_ptr[2].morph_ctrl->morph_rate = 0;
        arg0->anim_ctrl = 0x02001F00;
        arg0->routine_0.b.b2 = 8;
        w = pG->tentacle_0; w->routine_0.b.b2 = 9;
        w = pG->tentacle_1; w->routine_0.b.b2 = 9;
        w = pG->tentacle_2; w->routine_0.b.b2 = 9;
        w = pG->tentacle_3; w->routine_0.b.b2 = 9;
        sndmgr_queue_actor_sfx(10, arg0);
    case G5_INTRO_RETRACT:
        arg0->routine_0.b.b2 += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80);
        break;
    case G5_INTRO_SWAY_INIT:
        arg0->anim_ctrl = 0x1F00;
        arg0->routine_0.b.b2 = 10;
        arg0->step_timer = 0;
        sndmgr_queue_actor_sfx(9, arg0);
    case G5_INTRO_SWAY:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80);
        if (arg0->step_timer == 20) {
            w = pG->tentacle_0; w->routine_0.w = 0x010A0000;
            sndmgr_queue_actor_sfx(0, arg0);
        }
        if (arg0->step_timer == 35) {
            w = pG->tentacle_2; w->routine_0.w = 0x010A0000;
            sndmgr_queue_actor_sfx(0, arg0);
        }
        if (arg0->step_timer == 40) {
            w = pG->tentacle_1; w->routine_0.w = 0x010A0000;
            sndmgr_queue_actor_sfx(0, arg0);
        }
        if (arg0->step_timer == 50) {
            w = pG->tentacle_3; w->routine_0.w = 0x010A0000;
            sndmgr_queue_actor_sfx(0, arg0);
        }
        if (++arg0->step_timer == 110) {
            arg0->routine_0.b.b2 = 11;
        }
        break;
    case G5_INTRO_FLICK_INIT:
        arg0->anim_ctrl = 0x02001F00;
        arg0->routine_0.b.b2 = 12;
        w = pG->tentacle_0; w->routine_0.w = 0x010A0400;
        w = pG->tentacle_2; w->routine_0.w = 0x010A0400;
        sndmgr_queue_actor_sfx(10, arg0);
    case G5_INTRO_FLICK:
        arg0->routine_0.b.b2 += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80);
        break;
    case G5_INTRO_READY_INIT:
        arg0->anim_ctrl = 0x1F00;
        arg0->routine_0.b.b2 = 14;
        arg0->jaw_work = 0;
        arg0->jaw_sub_state = 0;
        arg0->step_timer = 60;
        sndmgr_queue_actor_sfx(9, arg0);
        birkin_g5_command_all_tentacles(0x601);
    case G5_INTRO_READY:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80);
        if (--arg0->step_timer == -1) {
            arg0->routine_0.w = 0x01010000;
            arg0->boss_flg_a = 0;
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
    case G5_RETREAT_INIT:
        arg0->anim.word = 0x02001F00;
        arg0->state.parts.sub_state = 1;
        arg0->timer_a.u = 0;
        arg0->slither_phase = 0;
        sndmgr_queue_actor_sfx(0xB, arg0);
        arg0->timer_b = 0;
        arg0->step_idx.s = ((actor_rand_u8() & 0xFF) >> (actor_rand_u8() & 3)) & 7;
    case G5_RETREAT_SLITHER:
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

void birkin_g5_devour_player(BirkinG5DevourWork *arg0, s32 arg1, s32 arg2) {
    extern void actor_apply_grapple_offset(BirkinG5DevourWork *, s32, s32, s32);

    extern u32 actor_rand_u8(void);
    extern void esp_spawn_basic(u32, s16, void *, SVECTOR *);
    extern void sndmgr_queue_actor_sfx(s32, BirkinG5DevourWork *);
    extern s32 skelanim_step_euler_keyframe(BirkinG5DevourWork *, s32, s32, s32);
    extern BirkinG5GameStateDevour g_game_state;
    extern s32 g_player_actor;

    SVECTOR sp10;

    switch (arg0->routine_2) {
    case G5_DEVOUR_GRAB_INIT:
        arg0->anim_ctrl.w = 0x09000700;
        arg0->routine_2 = 1;
        g_game_state.pl_target_ptr = arg0;
        actor_sync_grapple_origin(&g_player_actor, arg1, arg2, 0);
        g_player_state_word = 0x06000000;
        g_game_state.pl_anim_tbl = arg0->sec_anim_tbl;
        g_game_state.pl_anim_data = arg0->sec_anim_data;
        g_game_state.pl_status_flg |= 0x80;
        arg0->dmg_type_flg |= 0x80;
        arg0->be_flg |= 0x1000;
        g_game_state.shadow_render_flg |= 0x1002;
        g_game_state.pl_max_hp = arg0->rot_y + 0x800;
        sndmgr_queue_actor_sfx(6, arg0);
    case G5_DEVOUR_GRAB:
        if (arg0->anim_ctrl.b.b1 == 0xA) {
            sndmgr_queue_actor_sfx(7, arg0);
        }
        if (arg0->anim_ctrl.b.b1 >= 0x10 && arg0->anim_ctrl.b.b1 < 0x1E) {
            BirkinG5DevourPart *p = arg0->parts_ptr;
            u32 r;
            sp10.vx = 0x100 - (actor_rand_u8() & 0xFF) * 2;
            sp10.vy = 0x100 - (actor_rand_u8() & 0xFF) * 2;
            sp10.vz = 0x100 - (actor_rand_u8() & 0xFF) * 2;
            r = actor_rand_u8();
            esp_spawn_basic(((r & 1) << 16) | (((actor_rand_u8() & 0xFF) * 8) + 0x17D0), arg0->rot_y, &p[4].world_mtx, &sp10);
        }
        actor_apply_grapple_offset(arg0, arg1, arg2, 0);
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200) != 0) {
            arg0->routine_2 = 2;
        }
        break;
    case G5_DEVOUR_CHEW_INIT:
        arg0->anim_ctrl.w = 0x02000700;
        arg0->routine_2 = 3;
        sndmgr_queue_actor_sfx(0xA, arg0);
        arg0->action_timer = 0x96;
    case G5_DEVOUR_CHEW:
        {
            BirkinG5DevourPart *p;
            skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
            if (arg0->action_timer != 0) {
                arg0->action_timer--;
            }
            p = &arg0->parts_ptr[2];
            if (arg0->action_timer == 0 && p->morph_ctrl->morph_frame < 0x1770) {
                arg0->jaw_work = 0;
                arg0->jaw_sub_state = 0;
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

void birkin_g5_fx_flame_hit(BirkinG5BloodWorkA *arg0) {
    extern u32 actor_rand_u8(void);
    extern void esp_spawn_basic(u32, s16, void *, SVECTOR *);
    extern BirkinG5GameStateHitPosA g_game_state;

    SVECTOR sp10;
    BirkinG5BloodPartA *p;
    void *m;

    p = &arg0->parts_ptr[2];
    sp10.vx = g_game_state.hit_pos_x_lo - p->world_tx_lo;
    sp10.vy = g_game_state.hit_pos_y_lo - p->world_ty_lo;
    sp10.vz = g_game_state.hit_pos_z_lo - p->world_tz_lo;
    m = &p->world_mtx;
    esp_spawn_basic(0x05042710, arg0->rot_y, m, &sp10);
    esp_spawn_basic(((actor_rand_u8() & 0xFF) * 4) | 0x040F1000, arg0->rot_y, m, &sp10);
    sp10.vx += 0x320;
    esp_spawn_basic(0x05042710, arg0->rot_y, m, &sp10);
    sp10.vx -= 0x320;
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1F40) | 0x05040000, arg0->rot_y, m, &sp10);
    sp10.vz -= 0x32C;
    sp10.vy = (sp10.vy + 0x100) - (actor_rand_u8() & 0xFF) * 2;
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1F40) | 0x05040000, arg0->rot_y, m, &sp10);
    sp10.vz -= 0x19C;
    sp10.vy = (sp10.vy + 0x100) - (actor_rand_u8() & 0xFF) * 2;
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0xFA0) | 0x05040000, arg0->rot_y, m, &sp10);
    sp10.vz += 0x7F4;
    sp10.vy = (sp10.vy + 0x100) - (actor_rand_u8() & 0xFF) * 2;
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1F40) | 0x05040000, arg0->rot_y, m, &sp10);
    sp10.vz += 0x19C;
    sp10.vy = (sp10.vy + 0x100) - (actor_rand_u8() & 0xFF) * 2;
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0xFA0) | 0x05040000, arg0->rot_y, m, &sp10);
}

void birkin_g5_fx_acid_hit(BirkinG5BloodWorkB *arg0) {
    extern s32 actor_rand_u8(void);
    extern void esp_spawn_basic(s32, s16, void *, BirkinG5BloodSvecB *);
    extern BirkinG5GameStateHitPosB g_game_state;

    BirkinG5BloodSvecB sp10;
    BirkinG5BloodPartB *p = &arg0->parts_ptr[2];
    sp10.vx = g_game_state.hit_pos_x_lo - p->world_tx_lo;
    sp10.vy = g_game_state.hit_pos_y_lo - p->world_ty_lo;
    sp10.vz = g_game_state.hit_pos_z_lo - p->world_tz_lo;
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x2770) | 0x040F0000, arg0->rot_y, &p->mat, &sp10);
    sp10.vx += 0x320;
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x2710) | 0x040F0000, arg0->rot_y, &p->mat, &sp10);
    sp10.vx -= 0x320;
    sp10.vz -= 0x264;
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1F40) | 0x040F0000, arg0->rot_y, &p->mat, &sp10);
    sp10.vz += 0x4C8;
    sp10.vy = (s16)(sp10.vy + 0x100) - ((actor_rand_u8() & 0xFF) * 2);
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1F40) | 0x040F0000, arg0->rot_y, &p->mat, &sp10);
    sp10.vz = (s16)(sp10.vz - 0x364) + ((actor_rand_u8() & 0xFF) * 2);
    sp10.vy = (s16)(sp10.vy + 0x100) - ((actor_rand_u8() & 0xFF) * 2);
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1770) | 0x040F0000, arg0->rot_y, &p->mat, &sp10);
    sp10.vz = (s16)(sp10.vz + 0x100) - ((actor_rand_u8() & 0xFF) * 2);
    sp10.vy = (s16)(sp10.vy + 0x100) - ((actor_rand_u8() & 0xFF) * 2);
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1770) | 0x040F0000, arg0->rot_y, &p->mat, &sp10);
}

void birkin_g5_fx_explosive_hit(BirkinG5BloodWorkC *arg0) {
    extern s32 actor_rand_u8(void);
    extern void esp_spawn_basic(s32, s32, void *, BirkinG5BloodSvecC *);
    extern BirkinG5GameStateHitPosC g_game_state;

    BirkinG5BloodSvecC sv;
    BirkinG5BloodPartC *p;

    p = &arg0->parts[2];
    sv.vx = g_game_state.hit_pos_x_lo - p->world_tx_lo;
    sv.vy = g_game_state.hit_pos_y_lo - p->world_ty_lo;
    sv.vz = g_game_state.hit_pos_z_lo - p->world_tz_lo;
    esp_spawn_basic(0x05042710, arg0->rot_y, p->world_mtx, &sv);
    esp_spawn_basic(((actor_rand_u8() & 0xFF) << 2) | 0x040F1000, arg0->rot_y, p->world_mtx, &sv);
}

void birkin_g5_fx_rocket_hit(BirkinG5BloodWorkD *arg0) {
    extern s32 actor_rand_u8(void);
    extern void esp_spawn_basic(u32, s16, void *, SVECTOR *);

    SVECTOR sp10;
    u8 *p1;
    u8 *p2;

    p1 = arg0->parts_ptr;
    sp10.vx = 0x1091 - (actor_rand_u8() & 0xFF) * 2;
    sp10.vy = 0x934 - (actor_rand_u8() & 0xFF) * 2;
    sp10.vz = 0x100 - (actor_rand_u8() & 0xFF) * 2;
    p1 += 0x38;
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x2838) | 0x06000000, arg0->rot_y, p1, &sp10);
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1770) | 0x040F0000, arg0->rot_y, p1, &sp10);

    sp10.vx = 0x1091 - (actor_rand_u8() & 0xFF) * 2;
    sp10.vy = 0xEAC - (actor_rand_u8() & 0xFF) * 2;
    sp10.vz = 0x510 - (actor_rand_u8() & 0xFF) * 2;
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x2838) | 0x06000000, arg0->rot_y, p1, &sp10);

    sp10.vx = 0xD71 - (actor_rand_u8() & 0xFF) * 2;
    sp10.vy = 0xB28 - (actor_rand_u8() & 0xFF) * 2;
    sp10.vz = -0x450 - (actor_rand_u8() & 0xFF) * 2;
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x2838) | 0x06000000, arg0->rot_y, p1, &sp10);
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1770) | 0x040F0000, arg0->rot_y, p1, &sp10);

    sp10.vx = 0x6CD - (actor_rand_u8() & 0xFF) * 2;
    sp10.vy = 0x2F4 - (actor_rand_u8() & 0xFF) * 2;
    sp10.vz = 0xC4 - (actor_rand_u8() & 0xFF) * 2;
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x2838) | 0x06000000, arg0->rot_y, p1, &sp10);

    p2 = arg0->parts_ptr;
    sp10.vx = 0x6B8 - (actor_rand_u8() & 0xFF) * 2;
    sp10.vy = 0x2F4 - (actor_rand_u8() & 0xFF) * 2;
    sp10.vz = 0xC4 - (actor_rand_u8() & 0xFF) * 2;
    p2 += 0x1B0;
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1A28) | 0x06000000, arg0->rot_y, p2, &sp10);
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0xFA0) | 0x040F0000, arg0->rot_y, p2, &sp10);
}

void birkin_g5_damage_dispatch(BirkinG5DmgWork *arg0, s32 arg1, s32 arg2) {
    extern BirkinG5GameStateDmg g_game_state;
    extern u32 actor_rand_u8(void);
    extern void esp_spawn_basic(u32, s32, void *, SVECTOR *);
    extern void gte_rot_matrix_yxz(SVECTOR *, MATRIX *);
    extern void gte_apply_matrix_sv_asm(MATRIX *, SVECTOR *, SVECTOR *);

    extern void sndmgr_queue_actor_sfx(s32, BirkinG5DmgWork *);

    SVECTOR sv1;
    SVECTOR sv2;
    MATRIX mat;

    if (arg0->routine_0.b.b2 == 0) {
        s32 hit;
        s32 ang;

        sv1.vx = 0;
        sv1.vz = 0;
        sv1.vy = g_game_state.s18000.pl_rot_y;
        gte_rot_matrix_yxz(&sv1, &mat);
        sv1.vx = 0x1000;
        sv1.vy = 0;
        gte_apply_matrix_sv_asm(&mat, &sv1, &sv1);
        hit = 0;
        if (sv1.vx < -0x40 && arg0->routine_0.b.b1 != 0x10 && (arg0->routine_0.b.b1 < 9 || arg0->routine_0.b.b1 > 0xC)) {
            u32 r;
            s32 px = g_game_state.s18000.pl_pos_x.w - 0xC6F;
            sv2.vz = (sv1.vz * (arg0->pos_x.w - px)) / sv1.vx;
            sv2.vx = arg0->pos_x.h.lo + 0xC6F;
            sv2.vy = -0x578;
                if ((u8)(arg0->dmg_hit_zone % 3) == 0) {
                    sv1.vy = -0x2BC;
                }
                if ((u8)(arg0->dmg_hit_zone % 3) == 2) {
                    sv1.vy = -0x7D0;
                }
                sv2.vz += g_game_state.s18000.pl_pos_z.h.lo;
                if (sv2.vz >= -0x5013) {
                    sv2.vz = -0x5014;
                }
                if (sv2.vz < -0x6590) {
                    sv2.vz = -0x6590;
                }
                if (arg0->routine_0.b.b1 == 1) {
                    sv2.vz = g_game_state.s18000.pl_parts_ptr->pl_foot_y_lo;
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
        ang = actor_atan2_xz(arg0->pos_x.h.lo, arg0->pos_z.h.lo, g_game_state.s18000.pl_pos_x.h.lo, g_game_state.s18000.pl_pos_z.h.lo);
        if (hit == 1) {
            sv2.vx = arg0->dmg_col_a + 0x1F4;
            sv2.vy = arg0->dmg_col_b;
            sv2.vz = arg0->dmg_col_c;
            esp_spawn_basic(((actor_rand_u8() & 0xFF) * 8) + 0x1FA0, (s16)ang, &k_gte_identity_mtx, &sv2);
            sv1.vx += 0x1F4;
            esp_spawn_basic((((actor_rand_u8() & 0xFF) * 8) + 0x1FA0) | 0x10000, (s16)ang, &k_gte_identity_mtx, &sv2);
            if (arg0->routine_0.b.b1 != 1) {
                sndmgr_queue_actor_sfx(8, arg0);
            }
        }
        if (arg0->routine_0.b.b1 == 9 || arg0->routine_0.b.b1 == 0x11) {
            birkin_g5_fx_explosive_hit(arg0);
        }
        if (arg0->routine_0.b.b1 == 0xA) {
            birkin_g5_fx_flame_hit(arg0);
        }
        if (arg0->routine_0.b.b1 == 0xB) {
            birkin_g5_fx_acid_hit(arg0);
        }
        if (arg0->routine_0.b.b1 == 0xE) {
            birkin_g5_fx_rocket_hit(arg0);
        }
        if (k_birkin_g5_flinch_weight_tbl[arg0->routine_0.b.b1 - 1] >= 0xB) {
            arg0->hit_react_cnt = 7;
        }
        if (arg0->blood_fx_timer & 2) {
            arg0->routine_0.w = arg0->dmg_accum;
            if (arg0->routine_0.b.b0 == 1) {
                birkin_g5_ai_dispatch(arg0, arg1, arg2);
                return;
            }
        } else {
            arg0->flinch_timer += k_birkin_g5_flinch_weight_tbl[arg0->routine_0.b.b1 - 1];
            if (!(arg0->blood_fx_timer & 1)) {
                arg0->blood_fx_timer |= 1;
                arg0->flinch_cnt = 0xF;
            }
            if (arg0->flinch_timer < 0xF) {
                arg0->routine_0.w = arg0->dmg_accum;
                birkin_g5_ai_dispatch(arg0, arg1, arg2);
                return;
            }
            arg0->flinch_timer = 0;
            arg0->flinch_cnt = 0;
            arg0->blood_fx_timer &= ~1;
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
    case G5_FLINCH_INIT:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x08001F00;
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        sndmgr_queue_actor_sfx(0xC, arg0);

    case G5_FLINCH_PLAY:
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
    extern BirkinG5GameStateDeath g_game_state;

    BirkinG5DeathPathSvec sp10;
    BirkinG5DeathPathSvec sp18;
    MATRIX sp20;
    u8 sp40[8];
    BirkinG5Part *p;
    s32 cnt;
    s32 tmp;
    s32 i;

    switch (arg0->state.parts.sub_state) {
    case G5_DEATH_INIT: {
        s32 flag;
        sp18.vx = 0;
        sp18.vz = 0;
        sp18.vy = g_game_state.s18000.pl_rot_y;
        gte_rot_matrix_yxz(&sp18, &sp20);
        sp18.vx = 0x1000;
        sp18.vy = 0;
        gte_apply_matrix_sv_asm(&sp20, &sp18, &sp18);
        flag = 0;
        if (sp18.vx < -0x40) {
            u8 c = arg0->state.parts.dmg_type;
            if (c != 0x10 && (c < 9 || c >= 0xD)) {
                s32 px = g_game_state.s18000.pl_pos_x - 0xC6F;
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
                sp10.vz += (u16)g_game_state.s18000.pl_pos_z;
                if (sp10.vz >= -0x5013) {
                    sp10.vz = -0x5014;
                }
                if (sp10.vz < -0x6590) {
                    sp10.vz = -0x6590;
                }
                if (arg0->state.parts.dmg_type == 1) {
                    sp10.vz = ((BirkinG5Part *)g_game_state.s18000.pl_parts_ptr)[11].world_mtx.pos.pos_z_lo;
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
        tmp = actor_atan2_xz(arg0->pos_x.s.lo, arg0->pos_z.s.lo, (s16)g_game_state.s18000.pl_pos_x, (s16)g_game_state.s18000.pl_pos_z);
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
    case G5_DEATH_AGONY_A: {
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
    case G5_DEATH_AGONY_B:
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
    case G5_DEATH_SLUMP_ANIM:
        if (!(arg0->timer_a.u & 1)) {
            arg0->state.parts.sub_state += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80);
        }
    case G5_DEATH_COLLAPSE_MORPH: {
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
    case G5_DEATH_DONE:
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

void birkin_g5_player_dead_devour(BirkinG5DeathWork *arg0, s32 arg1, s32 arg2) {
    extern void actor_apply_grapple_offset(void *, s32, s32, s32);

    extern s32 skelanim_step_euler_keyframe(void *, s32, s32, s32);
    extern BirkinG5GameStateDeathChk g_game_state;

    s32 pad[2];

    switch (arg0->routine_2) {
    case G5_PL_DEVOUR_INIT:
        arg0->anim_ctrl = 0x700;
        arg0->routine_2 = 1;
        g_game_state.game_status_flg |= 0x40;
        arg0->boss_flg_a = 1;
        arg0->dmg_type_flg |= 0x80;
        sndmgr_queue_sfx_3d(0x04010001, &arg0->pos_x);
    case G5_PL_DEVOUR_PULL:
        arg0->pos_x += (arg0->grapple_ofs_x - arg0->pos_x) >> 1;
        arg0->pos_z += (arg0->grapple_ofs_z - arg0->pos_z) >> 1;
        actor_turn_toward_yaw(arg0, arg0->action_timer, 0x100);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        if (*((u8 *)arg0 + 0x1E9) == 8) {
            arg0->routine_2 = 2;
            arg0->rot_y = arg0->action_timer;
            sndmgr_queue_sfx_3d(0x04010001, &arg0->pos_x);
        }
        break;
    case G5_PL_DEVOUR_FINISH:
        g_game_state.pl_rot_y += 0x800;
        actor_apply_grapple_offset(arg0, arg1, arg2, 0);
        g_game_state.pl_rot_y -= 0x800;
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200) != 0) {
            arg0->routine_2 = 3;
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

void birkin_g5_jaw_idle_chomp(BirkinG5JawWork *arg0, BirkinG5JawPart *arg1) {
    extern u32 actor_rand_u8(void);
    extern s32 actor_calc_turn_step_xz(BirkinG5JawWork *, s32, s32, s32);

    extern void pl_apply_damage(s32, s32);
    extern BirkinG5GameStatePlHit g_game_state;

    switch (arg0->jaw_sub_state) {
    case G5_JAW_IDLE_INIT:
        arg0->jaw_sub_state = 1;
        arg0->jaw_timer = (actor_rand_u8() & 0x1F) + 0xB4;
        arg0->jaw_target_frame = 6;
        arg0->jaw_phase = 0;
    case G5_JAW_IDLE_OPEN:
        if (arg1->morph_ctrl->morph_weight != 0) {
            arg1->morph_ctrl->morph_weight >>= 1;
        }
        arg1->morph_ctrl->morph_frame += arg0->jaw_target_frame;
        if (arg0->jaw_target_frame < 0xA2 && arg0->jaw_phase == 0) {
            arg0->jaw_target_frame += 6;
            if (arg0->jaw_target_frame >= 0xA2) {
                arg0->jaw_phase = 1;
                arg0->jaw_target_frame = 0xA2;
            }
        }
        if (arg1->morph_ctrl->morph_frame > 8000) {
            arg0->jaw_target_frame -= 6;
            if (arg0->jaw_target_frame < 0) {
                arg0->jaw_sub_state = 2;
                arg0->jaw_target_frame = 8;
                arg0->jaw_phase = 0;
            }
        }
        break;
    case G5_JAW_IDLE_CLOSE:
        arg1->morph_ctrl->morph_frame -= arg0->jaw_target_frame;
        if (arg0->jaw_target_frame < 0xC0 && arg0->jaw_phase == 0) {
            arg0->jaw_target_frame += 8;
            if (arg0->jaw_target_frame >= 0xC0) {
                arg0->jaw_phase = 1;
                arg0->jaw_target_frame = 0xC0;
            }
        }
        if (arg1->morph_ctrl->morph_frame < -0x224) {
            arg0->jaw_target_frame -= 8;
            if (arg0->jaw_target_frame < 0) {
                arg0->jaw_sub_state = 1;
                arg0->jaw_target_frame = 6;
                arg0->jaw_phase = 0;
            }
        }
        break;
    default:
        return;
    }

    if (arg0->phase_flags < 0x1770U && arg0->eye_target_idx == 0 &&
        actor_calc_turn_step_xz(arg0, g_game_state.pl_pos_x, g_game_state.pl_pos_z, 0x80) == 0 &&
        g_game_state.pl_status_flg == 0 && !(arg0->blood_fx_timer & 4)) {
        arg0->jaw_work = 1;
        arg0->jaw_sub_state = 0;
        if (g_game_state.pl_hp <= 0 && arg0->hp >= 0) {
            arg0->routine_0 = 0x01040000;
            pl_apply_damage(0x1F4, 0);
            g_game_state.pl_status_flg |= 0x80;
            arg0->jaw_work = 4;
            arg0->jaw_sub_state = 0;
            g_game_state.sys_flg_0 |= 0x100;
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
    extern BirkinG5GameStateJaw g_game_state;

    BirkinG5DeathPathSvec sp10;

    switch (arg0->jaw_sub_state) {
    case G5_JAW_BITE_INIT:
        arg0->jaw_sub_state = 1;
        arg0->jaw_speed.u = 0;
        arg0->jaw_hold_timer.u = 0;
        arg0->bite_blood_timer.s = 0;
    case G5_JAW_BITE_WINDUP:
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
    case G5_JAW_BITE_LUNGE:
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
            (g_game_state.s18000.pl_status_flg == 0 ||
             (arg0->bite_blood_timer.s == 0 && g_game_state.s18000.pl_hp >= 0 &&
              g_game_state.s18000.pl_move_no == 5 && g_game_state.s18000.pl_move_cnt < 2))) {
            pl_apply_damage(0x28, 1);
            if ((((u32)arg1) << 1) & 1U) {
                pad_rumble_add_small(0, (s32)arg1);
            }
            g_player_state_word = 0x02020000;
            g_game_state.s18000.pl_target_ptr = arg0;
            g_game_state.s18000.pl_status_flg |= 0x80;
            arg0->bite_blood_timer.s = 0xA;
            sndmgr_queue_actor_sfx(0xE, arg0);
            pad_rumble_add_small(8, 0);
            pad_rumble_add_large(0xA, 0xFA, 4);
        }
        arg0->jaw_x.w -= 0x384;
        arg0->jaw_speed.u += 0x100;
        break;
    case G5_JAW_BITE_HOLD:
        if (--arg0->jaw_hold_timer.s == -1) {
            arg0->jaw_sub_state = 4;
        }
        arg1->morph->jaw_lunge_w.s = (arg1->morph->jaw_lunge_w.u + 0x40) - ((arg0->jaw_hold_timer.u & 1) << 8);
        break;
    case G5_JAW_BITE_RETRACT:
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
        p2 = (BirkinG5Part *)g_game_state.s18000.pl_parts_ptr;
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
    case G5_JAW_RECOIL_INIT:
        (*(u8 *)((s8 *)(arg0) + (0x2B5))) = 1U;
        (*(u16 *)((s8 *)(arg0) + (0x2B8))) = 0x24U;
        (*(u8 *)((s8 *)(arg0) + (0x2B7))) = 0xAU;
        (*(u8 *)((s8 *)(arg0) + (0x2BC))) = 0xAU;
        (*(s16 *)((s8 *)(arg0) + (0x2BA))) = 1;
    case G5_JAW_RECOIL_OSCILLATE:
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

void birkin_g5_jaw_intro_roar(BirkinG5JawWorkB *arg0, BirkinG5JawPartB *arg1) {
    extern u32 actor_rand_u8(void);

    switch (arg0->jaw_work.jaw_sub_state) {
    case G5_JAW_ROAR_INIT:
        arg0->jaw_work.jaw_sub_state = 1;
        arg0->jaw_work.jaw_timer = (actor_rand_u8() & 0x1F) + 0x1E;
        arg0->jaw_work.routine_2 = 6;
        arg0->jaw_work.jaw_phase = 0;
    case G5_JAW_ROAR_OPEN:
        if (arg1->morph_ctrl->morph_weight != 0) {
            arg1->morph_ctrl->morph_weight >>= 1;
        }
        arg1->morph_ctrl->morph_frame += arg0->jaw_work.routine_2;
        if (arg0->jaw_work.routine_2 < 0xA2 && arg0->jaw_work.jaw_phase == 0) {
            arg0->jaw_work.routine_2 += 6;
            if (arg0->jaw_work.routine_2 >= 0xA2) {
                arg0->jaw_work.jaw_phase = 1;
                arg0->jaw_work.routine_2 = 0xA2;
            }
        }
        if (arg1->morph_ctrl->morph_frame >= 0x2135) {
            arg0->jaw_work.routine_2 -= 6;
            if (arg0->jaw_work.routine_2 < 0) {
                arg0->jaw_work.jaw_sub_state = 2;
                arg0->jaw_work.routine_2 = 8;
                arg0->jaw_work.jaw_phase = 0;
            }
        }
        break;
    case G5_JAW_ROAR_CLOSE:
        arg1->morph_ctrl->morph_frame -= arg0->jaw_work.routine_2;
        if (arg0->jaw_work.routine_2 < 0xC0 && arg0->jaw_work.jaw_phase == 0) {
            arg0->jaw_work.routine_2 += 8;
            if (arg0->jaw_work.routine_2 >= 0xC0) {
                arg0->jaw_work.jaw_phase = 1;
                arg0->jaw_work.routine_2 = 0xC0;
            }
        }
        if (arg1->morph_ctrl->morph_frame < -0x418) {
            arg0->jaw_work.routine_2 -= 8;
            if (arg0->jaw_work.routine_2 < 0) {
                arg0->jaw_work.jaw_sub_state = 1;
                arg0->jaw_work.routine_2 = 6;
                arg0->jaw_work.jaw_phase = 0;
            }
        }
        if ((u16)(arg1->morph_ctrl->morph_frame - 1) < 0x7FFU) {
            arg0->jaw_work.jaw_sub_state = 6;
        }
        if (arg0->jaw_work.jaw_timer != 0) {
            arg0->jaw_work.jaw_timer--;
        }
        break;
    case G5_JAW_ROAR_SNAP_INIT:
        arg0->jaw_work.jaw_phase = (actor_rand_u8() & 3) + 7;
        arg0->jaw_work.jaw_sub_state = 4;
        arg0->jaw_work.routine_2 = 0;
    case G5_JAW_ROAR_SNAP_DOWN:
        arg1->morph_ctrl->morph_frame -= 0x858;
        if (--arg0->jaw_work.routine_2 == -1) {
            arg0->jaw_work.routine_2 = 2;
            arg0->jaw_work.jaw_sub_state = 5;
        }
        break;
    case G5_JAW_ROAR_SNAP_UP:
        {
            BirkinG5JawState *p = &arg0->jaw_work;
            arg1->morph_ctrl->morph_frame += 0x2C8;
            if ((p->routine_2 = arg0->jaw_work.routine_2 - 1) == -1) {
                arg0->jaw_work.jaw_sub_state = 4;
                arg0->jaw_work.routine_2 = 0;
                if ((p->jaw_phase = arg0->jaw_work.jaw_phase - 1) == -1) {
                    arg0->jaw_work.jaw_sub_state = 0;
                }
            }
        }
        break;
    case G5_JAW_ROAR_CURVE_INIT:
        arg0->jaw_work.jaw_flags = 0;
        arg0->jaw_work.jaw_sub_state = 7;
    case G5_JAW_ROAR_CURVE_PLAY:
        arg1->morph_ctrl->morph_frame = 0x1F40 - k_birkin_g5_jaw_roar_curve[arg0->jaw_work.jaw_flags] * 0x18;
        if (++arg0->jaw_work.jaw_flags == 0x6E) {
            arg0->jaw_work.jaw_sub_state = 6;
        }
        break;
    }
}

void birkin_g5_jaw_devour_chew(BirkinG5JawWorkC *arg0, BirkinG5JawPartC *arg1) {
    extern u32 actor_rand_u8(void);

    extern void esp_spawn_basic(s32, s16, u8 *, SVec *);
    extern void pad_rumble_add_small(s32, s32);
    extern void pad_rumble_add_large(s32, s32, s32);
    extern void sndmgr_queue_actor_sfx(s32, void *);

    SVec sv;
    u8 *p234;

    switch (arg0->jaw_sub_state) {
    case G5_JAW_CHEW_INIT:
        arg0->jaw_sub_state = 1;
        arg0->jaw_timer = 0;
        arg0->jaw_target_frame = 0;
        arg0->jaw_phase = 0;
        pad_rumble_add_small(0x1E, 0);
        pad_rumble_add_large(0x23, 0xFA, 0xF);
    case G5_JAW_CHEW_OPEN:
        if (arg1->morph_ctrl->morph_weight != 0) {
            arg1->morph_ctrl->morph_weight >>= 1;
            arg0->jaw_timer = 0x400;
        }
        arg1->morph_ctrl->morph_frame -= arg0->jaw_timer;
        if (arg1->morph_ctrl->morph_frame < -0xFD0) {
            arg0->jaw_sub_state = 2;
        }
        arg0->jaw_timer += 0x20;
        break;
    case G5_JAW_CHEW_CHOMP:
        arg1->morph_ctrl->morph_frame += arg0->jaw_timer;
        if (arg1->morph_ctrl->morph_frame >= 0x2711) {
            arg0->jaw_sub_state = 3;
            arg0->jaw_phase = (actor_rand_u8() & 0x3F) + 0x40;
            arg0->jaw_timer = 0;
            arg0->jaw_target_frame = (actor_rand_u8() & 0xFF) + ((actor_rand_u8() & 0xFF) << 1) + ((actor_rand_u8() & 0xFF) << 2) + ((actor_rand_u8() & 0xFF) << 3) + ((actor_rand_u8() & 0xFF) << 4);
            sndmgr_queue_actor_sfx((actor_rand_u8() & 1) ? 6 : 0xE, arg0);
            p234 = arg0->parts_ptr;
            sv.x = 0;
            sv.y = 0x100 - ((actor_rand_u8() & 0xFF) << 1);
            sv.z = 0x100 - ((actor_rand_u8() & 0xFF) << 1);
            p234 += 0x618;
            esp_spawn_basic(((actor_rand_u8() & 0xFF) << 2) + 0x1FA0, arg0->rot_y, p234, &sv);
            sv.x = 0;
            sv.y = 0x100 - ((actor_rand_u8() & 0xFF) << 1);
            sv.z = 0x100 - ((actor_rand_u8() & 0xFF) << 1);
            esp_spawn_basic((((actor_rand_u8() & 0xFF) << 2) + 0x1FA0) | 0x10000, arg0->rot_y, p234, &sv);
            pad_rumble_add_small((actor_rand_u8() & 3) + 2, actor_rand_u8() & 3);
            pad_rumble_add_large((actor_rand_u8() & 3) + 3, 0xFA, actor_rand_u8() & 3);
        }
        break;
    case G5_JAW_CHEW_REOPEN:
        arg1->morph_ctrl->morph_frame -= arg0->jaw_timer;
        if (arg1->morph_ctrl->morph_frame < arg0->jaw_target_frame) {
            arg0->jaw_sub_state = 2;
            arg0->jaw_timer = ((actor_rand_u8() & 0xFF) << 2) + 0x800;
        }
        arg0->jaw_timer += (s8)arg0->jaw_phase;
        break;
    }
}

void birkin_g5_jaw_death_thrash(BirkinG5JawWorkD *arg0, BirkinG5JawPartD *arg1) {
    extern u32 actor_rand_u8(void);

    extern void esp_spawn_basic(s32, s32, void *, BirkinG5DeathPathSvec *);

    BirkinG5DeathPathSvec sv;
    s32 s4;
    u32 r1;
    u32 r2;
    u8 *p;

    switch (arg0->jaw_sub_state) {
    case G5_JAW_DEATH_INIT:
        arg0->jaw_sub_state = 1;
        arg0->jaw_timer = 0;
        arg0->jaw_target_frame = 0;
        arg0->jaw_phase = 0;
    case G5_JAW_DEATH_WIDE_OPEN:
        if (arg1->morph_ctrl->morph_weight != 0) {
            arg1->morph_ctrl->morph_weight >>= 1;
        }
        arg1->morph_ctrl->morph_frame -= arg0->jaw_timer;
        if (arg1->morph_ctrl->morph_frame < -0xFD0) {
            arg0->jaw_sub_state = 2;
        }
        arg0->jaw_timer += 0x20;
        break;
    case G5_JAW_DEATH_THRASH:
        arg1->morph_ctrl->morph_frame += 0x20 + ((s32)((actor_rand_u8() & 0xFF) << 2) * (1 - ((arg0->jaw_target_frame & 1) << 1)));
        if (arg1->morph_ctrl->morph_frame > 0x1F40) {
            arg1->morph_ctrl->morph_frame = 0x1F40;
        }
        if (arg1->morph_ctrl->morph_frame < -0x1388) {
            arg1->morph_ctrl->morph_frame = -0x1388;
        }
        if (++arg0->jaw_target_frame > 300) {
            arg0->jaw_sub_state = 3;
        }
        s4 = 0x1FA0;
        if (arg0->jaw_target_frame > 150) {
            s4 = 0x17D0;
        }
        if (arg0->jaw_target_frame > 250) {
            s4 = 0xFD0;
        }
        if (arg0->jaw_target_frame & 1) {
            p = arg0->parts_ptr;
            sv.vx = 0x80 - (actor_rand_u8() & 0xFF);
            sv.vy = 0x80 - (actor_rand_u8() & 0xFF);
            sv.vz = 0x80 - (actor_rand_u8() & 0xFF);
            r1 = actor_rand_u8();
            r2 = actor_rand_u8();
            esp_spawn_basic((((r1 & 1) + (r2 & 0x10)) << 16) | (s4 + ((actor_rand_u8() & 0xFF) << 2)), arg0->rot_y, p + 0x618, &sv);
        }
        break;
    case G5_JAW_DEATH_LOCK_OPEN:
        arg1->morph_ctrl->morph_frame += 0x40;
        if (arg1->morph_ctrl->morph_frame > 12000) {
            arg0->jaw_sub_state = 4;
        }
        break;
    case G5_JAW_DEATH_SLACK:
        arg1->morph_ctrl->morph_frame -= 0x80;
        if (arg1->morph_ctrl->morph_frame < 0) {
            arg0->jaw_sub_state = 5;
        }
        break;
    case G5_JAW_DEATH_DONE:
        break;
    }
}

void birkin_g5_command_all_tentacles(s32 arg0) {
    extern s32 camutil_bswap32();
    extern BirkinG5GameStateTentacle g_game_state;

    BirkinG5GameStateTentacle *g = &g_game_state;
    s32 temp_v0;

    temp_v0 = camutil_bswap32(arg0);
    g->tentacle_0[1] = temp_v0;
    g->tentacle_1[1] = temp_v0;
    g->tentacle_2[1] = temp_v0;
    g->tentacle_3[1] = temp_v0;
}

void birkin_g5_command_tentacle(s32 arg0, s32 arg1) {
    extern s32 camutil_bswap32();
    extern BirkinG5GameStateEnemyList g_game_state;

    void *p = g_game_state.enemy_work_ptrs[arg0 + 3];
    *(s32 *)((u8 *)p + 4) = camutil_bswap32(arg1);
}

void birkin_g5_update_rumble(void *arg0) {
    extern s32 pad_rumble_add_large();
    extern BirkinG5GameStateRumble g_game_state;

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
        g_game_state.game_status_flg &= ~8;
    } else {
        g_game_state.game_status_flg |= 8;
    }
    if (*(u8 *)((s8 *)arg0 + 0x2C0) == 0) {
        g_game_state.game_status_flg &= ~4;
    } else {
        g_game_state.game_status_flg |= 4;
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

void birkin_g5_update_eye_uv(BirkinG5EyeWork *arg0, u8 arg1) {
    extern BirkinG5EyeState g_birkin_g5_eye_uv_states[];

    BirkinG5EyeState *p = &g_birkin_g5_eye_uv_states[arg1];
    s16 old08 = p->actor_id;
    s16 old0A = p->eye_target_v;
    BirkinG5EyePart *part = &arg0->parts[p->eye_state_flg];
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

void birkin_g5_spawn_dying_blood(BirkinG5DyingBloodWork *arg0) {
    extern u32 actor_rand_u8(void);

    extern void esp_spawn_basic(s32, s32, void *, BirkinG5DyingBloodSvec *);

    BirkinG5DyingBloodSvec sv;
    BirkinG5DyingBloodPart *p;

    if (!(arg0->blood_fx_timer & 4)) {
        return;
    }
    if (!(arg0->blood_fx_timer & 2)) {
        return;
    }
    sv.vx = 0x80 - (actor_rand_u8() & 0xFF);
    sv.vy = 0x80 - (actor_rand_u8() & 0xFF);
    sv.vz = 0x80 - (actor_rand_u8() & 0xFF);
    if ((arg0->move_cnt & 7) == 0) {
        p = arg0->parts_ptr;
        esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & 0xFF) * 4) + 0x1FA0),
                      arg0->rot_y, p[0].world_mtx, &sv);
        p = arg0->parts_ptr;
        esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & 0xFF) * 4) + 0x1FA0),
                      arg0->rot_y, p[4].world_mtx, &sv);
        p = arg0->parts_ptr;
        esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & 0xFF) * 4) + 0x1FA0),
                      arg0->rot_y, p[5].world_mtx, &sv);
    }
    if ((arg0->move_cnt & 7) == 4) {
        p = arg0->parts_ptr;
        esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & 0xFF) * 4) + 0x1FA0),
                      arg0->rot_y, p[6].world_mtx, &sv);
        p = arg0->parts_ptr;
        sv.vx += 0x4B0;
        sv.vy += 0x190;
        esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & 0xFF) * 4) + 0x1FA0),
                      arg0->rot_y, p[1].world_mtx, &sv);
    }
}

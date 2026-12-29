/* enemies/em_crow.c (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
} VECTOR;
typedef struct {
    u8 pad0[0x4];
    u8 routine_0;
    u8 pad5[0x23];
    VECTOR pos;
    u8 pad34[0x100];
    s16 col_ofs_y;
    u8 pad136[0x6E];
    s32 anim_ptr_a;
    u8 pad1A8[0x70];
    s32 anim_ptr_b;
    u8 pad21C[0x53];
    u8 invuln_timer;
    u8 pad270[0x1C];
    u32 dist_to_player;
    u8 pad290[0x36];
    u16 crow_flags;
} CrowUpdateActor;
typedef struct {
    u8 pad0[0x19A60];
    s32 game_status_flg;
    u8 pad19A64[0x44];
    VECTOR pos;
} CrowUpdateGameState;
typedef struct {
    u8 pad[0x182DC];
    s32 (*em_pl_crow_cb)();
} CrowInitGameState;
typedef struct {
    u8 pad[0x19C72];
    s16 player_hp_state;
} CrowAiGameState;
typedef struct {
    u8 pad0[5];
    u8 routine_1;
    u8 pad6[0x1A4];
    u16 attr_flags;
    u8 pad1AC[0x10F];
    u8 roam_zone_id;
    u8 roam_timer;
    s8 alert_timer;
    u8 pad2BE[8];
    u16 crow_flags;
} CrowAiActor;
typedef void (*CrowThinkFn)(CrowAiActor *);
typedef void (*CrowActionFn)(CrowAiActor *, s32, s32);
typedef struct {
    u8 pad0[0x19A7A];
    u16 player_action_flg;
    u8 pad1[0x19C72 - 0x19A7C];
    s16 player_hp_state;
} CrowPerchGameState;
typedef struct {
    u32 flags;
    union {
        u32 w;
        struct {
            u8 r0;
            u8 r1;
            u8 r2;
            u8 r3;
        } b;
    } routine;
    u8 pad08[0x20];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x1B4];
    union {
        u32 w;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } anim_cmd;
    u8 pad1EC[0xC8];
    u8 next_step;
    u8 action_timer;
    u8 pad2B6[0xA];
    s16 swoop_target_y;
    s16 saved_pos_z;
    u8 pad2C4[0x2];
    u16 crow_flags;
} CrowPerchActor;
typedef struct {
    u8 pad0[0x6];
    u8 step;
    u8 pad7[0x21];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x1AC];
    s16 vel_x;
    s16 vel_y;
    u8 pad1E4[4];
    s32 anim_cmd;
    u8 pad1EC[0xC8];
    u8 next_step;
    u8 action_timer;
    u8 pad2B6[3];
    s8 wall_hit_cnt;
    u8 pad2BA[0xC];
    u16 crow_flags;
} CrowTakeoffUpActor;
typedef struct {
    u8 pad0[0x19AA8];
    s32 player_pos_x;
    s32 pad19AAC;
    s32 player_pos_z;
} CrowTakeoffUpGameState;
typedef struct {
    u32 flags;
    u8 pad04[2];
    u8 step;
    u8 pad07[0x1A3];
    u16 attr_flags;
    u8 pad1AC[0x34];
    s16 vel_x;
    s16 vel_y;
    u8 pad1E4[4];
    s32 anim_cmd;
    u8 pad1EC[0x83];
    u8 invuln_timer;
    u8 pad270[0x44];
    u8 next_step;
    u8 action_timer;
    u8 turn_step;
    u8 pad2B7[2];
    s8 wall_hit_cnt;
    u8 pad2BA[0xC];
    u16 crow_flags;
} CrowTakeoffDropActor;
typedef struct {
    u8 pad00[0x19AA8];
    s32 player_pos_x;
    s32 pad19AAC;
    s32 player_pos_z;
} CrowTakeoffDropGameState;
typedef struct {
    u8 pad0[0x19C72];
    s16 player_hp_state;
    u8 pad1[0x19CDE - 0x19C74];
    s16 player_ground_y;
} CrowFlyGameState;
typedef struct {
    u8 pad00[0x2C];
    s32 pos_y;
    u8 pad30[0x1C4];
    s16 phase_timer;
    u8 pad1F6[0xC7];
    s8 alert_timer;
} CrowClimbActor;
typedef struct {
    u8 pad00[0x19C72];
    s16 player_hp_state;
    u8 pad19C74[0x6A];
    s16 player_ground_y;
} CrowClimbGameState;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;
typedef struct {
    u8 pad00[4];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } routine;
    u8 pad08[0x20];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x1AC];
    s16 vel_x;
    s16 vel_y;
    u8 pad1E4[4];
    s32 anim_cmd;
    u8 pad1EC[8];
    s16 phase_timer;
    u8 pad1F6[0x68];
    s16 ground_y;
    s16 target_x;
    s16 target_z;
    u8 pad264[0x50];
    u8 next_step;
    u8 action_timer;
    u8 pad2B6[3];
    s8 wall_hit_cnt;
    u8 pad2BA[3];
    s8 alert_timer;
} CrowLandActor;
typedef struct {
    u8 pad00[0x19C72];
    s16 player_hp_state;
} CrowLandGameState;
typedef struct {
    u8 pad[0x19AA8];
    s32 player_pos_x;
    s32 pad2;
    s32 player_pos_z;
} CrowSwoopCheckGameState;
typedef struct {
    u8 pad0[0x6];
    u8 step;
    u8 pad7[0x6];
    u8 col_slot;
    u8 padE[0x1E];
    s32 pos_y;
    u8 pad30[0x1B0];
    s16 vel_x;
    s16 vel_y;
    u8 pad1E4[4];
    s32 anim_cmd;
    u8 pad1EC[0xC8];
    u8 next_step;
    u8 action_timer;
    s8 turn_step;
    u8 pad2B7[4];
    s8 roam_zone_id;
    s8 roam_timer;
    u8 pad2BD[3];
    s16 swoop_target_y;
} CrowSwoopShoveActor;
typedef struct {
    u8 pad0[0x19AA8];
    s32 player_pos_x;
    s32 pad19AAC;
    s32 player_pos_z;
    u8 pad19AB4[0x22A];
    u16 player_ground_y;
} CrowSwoopShoveGameState;
typedef struct {
    s16 vx, vy, vz, pad;
} CrowImpactVec3s;
typedef struct {
    u8 pad00[6];
    u8 step;
    u8 pad07[0x23];
    u16 pos_x_lo;
    s32 pos_y;
    u16 pos_z_hi;
    u16 pos_z_lo;
    u8 pad34[0x1AC];
    s16 vel_x;
    s16 vel_y;
    u8 pad1E4[4];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } anim_cmd;
    u8 pad1EC[8];
    s16 phase_timer;
    u8 pad1F6[0x68];
    s16 ground_y;
    s16 target_x;
    s16 target_z;
    u8 pad264[0x51];
    u8 action_timer;
    u8 pad2B6[4];
    s8 player_bump_cnt;
    u8 pad2BB[5];
    s16 swoop_target_y;
} CrowSwoopImpactActor;
typedef struct {
    u8 pad[0x19AA8];
    s32 player_pos_x;
    s32 player_pos_y;
    s32 player_pos_z;
} CrowPeckCheckGameState;
typedef struct {
    u8 pad00[6];
    u8 step;
    u8 pad07[0x25];
    s32 pos_y;
    u8 pad30[0x34];
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
    u8 pad6A[0x176];
    s16 vel_x;
    s16 vel_y;
    s16 vel_z;
    s16 vel_pad;
    s32 anim_cmd;
    u8 pad1EC[0xA0];
    u32 dist_to_player;
    u8 pad290[0x24];
    s8 next_step;
    u8 action_timer;
    s8 turn_step;
    u8 pad2B7[9];
    s16 swoop_target_y;
    u8 pad2C2[4];
    u16 crow_flags;
} CrowSwoopPeckActor;
typedef struct {
    u8 pad00[0x19A5C];
    s32 event_flags;
    u8 pad19A60[0x48];
    s32 player_pos_x;
    s32 player_pos_y;
    s32 player_pos_z;
    u8 pad19AB4[0x19CDE - 0x19AB4];
    s16 player_ground_y;
} CrowSwoopPeckGameState;
typedef struct {
    s16 vx, vy, vz, pad;
} CrowPeckVec3s;
typedef struct {
    u8 pad00[0x18000];
    struct {
        u8 pad00[0x1A86];
        s8 player_routine_2;
        u8 pad1A87[0x21];
        s32 player_pos_x;
        s32 player_pos_y;
        s32 player_pos_z;
        u8 pad1AB4[0x1BE];
        s16 player_hp_state;
        u8 pad1C74[0x30];
        s32 player_grapple_anim_a;
        s32 player_grapple_anim_b;
        u8 pad1CAC[0x24];
        void *player_grabber_actor;
    } player_block;
} CrowPeckGameState;
typedef struct {
    u8 pad00[6];
    u8 step;
    u8 pad07[0x23];
    u16 pos_x_lo;
    union {
        s32 full;
        struct {
            u16 hi;
            u16 lo;
        } half;
    } pos_y;
    u8 pad30[2];
    u16 pos_z_lo;
    u8 pad34[0x30];
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
    u8 pad6A[0x176];
    s16 vel_x;
    s16 vel_y;
    s16 vel_z;
    u8 pad1E6[2];
    s32 anim_cmd;
    u8 pad1EC[0x38];
    s32 grapple_anim_a;
    s32 grapple_anim_b;
    u8 pad22C[0x88];
    u8 peck_state[4];
    u8 pad2B8[3];
    s8 roam_zone_id;
    s8 roam_timer;
    u8 pad2BD[3];
    s16 swoop_target_y;
    u8 pad2C2[4];
    u16 crow_flags;
} CrowPeckAttackActor;
typedef struct {
    u8 phase_idx;
    u8 feather_cnt_a;
    u8 feather_cnt_b;
    u8 pad03[2];
    s8 wall_cnt;
    u8 pad06[6];
    s16 fall_vel_y;
    s16 knock_yaw;
    s16 roll_vel;
} CrowDamageSubState;
typedef struct {
    u8 pad0[6];
    u8 step;
    u8 pad07[0x21];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x32];
    s16 rot_y;
    s16 rot_z;
    u8 pad6A[0x176];
    s16 vel_x;
    s16 vel_y;
    u8 pad1E4[4];
    union {
        u32 word;
        struct {
            u8 id;
            u8 frame;
            u8 blend;
            u8 flag;
        } b;
    } anim_cmd;
    u8 pad1EC[6];
    s16 hp;
    s16 phase_timer;
    u8 pad1F6[0x68];
    s16 ground_y;
    s16 target_x;
    s16 target_z;
    u8 pad264[0x50];
    CrowDamageSubState sub;
} CrowDamageFallActor;
typedef struct {
    u8 pad0[0x18288];
    CrowDamageFallActor *player_actor;
    u8 pad1828C[0x181C];
    s32 player_pos_x;
    s32 player_pos_y;
    s32 player_pos_z;
} CrowDamageFallGameState;
typedef struct {
    s16 x, y, z;
} CrowVec3s;
typedef struct {
    u8 pad00[0x178];
} CrowBodyPartSlot;
typedef struct {
    u8 pad00[0x2A];
    s16 pos_x_lo;
    u8 pad2C[6];
    s16 pos_z_lo;
    u8 pad34[0x1AE];
    s16 vel_y;
    u8 pad1E4[0x50];
    CrowBodyPartSlot *parts;
} CrowGibBurstActor;
typedef struct {
    u8 pad00[0x19AAA];
    s16 player_pos_x_lo;
    u8 pad19AAC[6];
    s16 player_pos_z_lo;
} CrowGibBurstGameState;
typedef struct {
    u8 pad[0x21962];
    u8 gore_config_flg;
} CrowDetachGibGameState;
typedef struct {
    u8 pad[0x21962];
    u8 gore_config_flg;
} CrowScatterGibGameState;
typedef struct {
    u32 flags;
    u8 pad04[2];
    u8 step;
    u8 pad07[0x21];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x30];
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
    u8 pad6A[0x142];
    u32 move_flags;
    u8 pad1B0[0x30];
    s16 vel_x;
    s16 vel_y;
    s16 vel_z;
    u8 pad1E6[2];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } anim_cmd;
    u8 pad1EC[6];
    s16 hp;
    u8 pad1F4[0x6A];
    s16 ground_y;
    u8 pad260[0x55];
    u8 action_timer;
} CrowSpiralFallActor;
typedef struct {
    u8 pad00[0x19AE6];
    u16 player_rot_y;
} CrowBlastThrowGameState;
typedef struct {
    u8 pad00[6];
    u8 step;
    u8 pad07[0x25];
    s32 pos_y;
    u8 pad30[0x36];
    u16 rot_y;
    u8 pad68[0x144];
    u32 move_flags;
    u8 pad1B0[0x30];
    s16 vel_x;
    s16 vel_y;
    u8 pad1E4[4];
    s32 anim_cmd;
    u8 pad1EC[6];
    s16 hp;
    u8 pad1F4[0x6A];
    s16 ground_y;
    u8 pad260[0x55];
    u8 action_timer;
} CrowBlastThrowActor;
typedef struct {
    u8 pad[0x19A7A];
    u16 player_action_flg;
} CrowEventWaitGameState;
typedef struct {
    u8 pad00[4];
    union {
        s32 size_word;
        struct {
            u16 radius_x;
            u16 radius_z;
        } half;
    } radius;
    u8 pad08[6];
    s8 flags;
} CrowShadowSlot;
typedef struct {
    s32 flags;
    u8 pad04[0x24];
    s16 scatter_yaw;
    s16 scatter_pitch;
    s16 scatter_vel_y;
    s16 scatter_vel_z;
    s16 scatter_spin;
    s16 scatter_roll;
    u8 pad34[0x2C];
    s32 tint_rgb;
    u8 pad64[0xAD];
    s8 bounce_timer;
    u8 pad112[0x0C];
    s16 gib_angle;
    u8 pad120[0x10];
    s16 spring_rot_x;
    s16 spring_rot_y;
    s16 spring_vel_x;
    s16 spring_vel_y;
    s16 spring_limit_x;
    s16 spring_limit_y;
    s16 spring_gravity;
    u8 pad13E[0x3A];
} CrowPart;
typedef struct {
    union {
        s8 s;
        u8 u;
    } next_step;
    union {
        s8 s;
        u8 u;
    } action_timer;
    union {
        s8 s;
        u8 u;
    } turn_step;
    u8 pad03;
    s8 attack_cooldown;
    union {
        s8 s;
        u8 u;
    } wall_hit_cnt;
    u8 pad06;
    s8 roam_zone_id;
    union {
        s8 s;
        u8 u;
    } roam_timer;
    s8 alert_timer;
    u8 pad0A[2];
    s16 swoop_target_y;
    u8 pad0E[4];
    u16 crow_flags;
} CrowSubFields;
typedef struct {
    s32 flags;
    union {
        s32 word;
        struct {
            union {
                s8 s;
                u8 u;
            } r0;
            union {
                s8 s;
                u8 u;
            } r1;
            union {
                s16 pair;
                struct {
                    u8 r2;
                    u8 r3;
                } b;
            } lo;
        } s;
    } routine;
    u8 enemy_id;
    u8 pad09[0x1F];
    union {
        s32 full;
        struct {
            s16 hi;
            union {
                s16 s;
                u16 u;
            } lo;
        } half;
    } pos_x;
    union {
        s32 full;
        struct {
            s16 hi;
            union {
                s16 s;
                u16 u;
            } lo;
        } half;
    } pos_y;
    union {
        s32 full;
        struct {
            s16 hi;
            union {
                s16 s;
                u16 u;
            } lo;
        } half;
    } pos_z;
    u8 pad34[0x32];
    union {
        s16 s;
        u16 u;
    } rot_y;
    s16 rot_z;
    u8 pad6A[0xC2];
    s16 col_radius_x;
    s16 col_radius_z;
    s16 col_off_x;
    s16 col_off_z;
    s16 col_off_y;
    s16 col_width_x;
    s16 col_width_z;
    s16 col_height;
    u8 pad13C[0x6E];
    union {
        u16 flags;
        struct {
            u8 hi;
            u8 lo;
        } bytes;
    } attr;
    s32 move_flags;
    s32 wall_hit_box;
    u8 pad1B4[0x2C];
    union {
        s16 s;
        u16 u;
    } vel_x;
    s16 vel_y;
    s16 vel_z;
    u8 pad1E6[2];
    union {
        s32 word;
        struct {
            u8 id;
            u8 frame;
            u8 blend;
            u8 flag;
        } bytes;
    } anim_cmd;
    u8 pad1EC[6];
    s16 hp;
    union {
        s16 s;
        u16 u;
        struct {
            u8 hi;
            u8 lo;
        } bytes;
    } phase_timer;
    s16 sub_timer;
    u8 pad1F8[0x10];
    CrowShadowSlot *shadow_slot;
    u8 pad20C[0x28];
    CrowPart *parts;
    u8 pad238[0x24];
    s8 col_flag;
    s8 sound_bank;
    s16 ground_y;
    s16 target_x;
    s16 target_z;
    s16 hit_off_x;
    u8 pad266[2];
    s16 hit_off_y;
    u8 pad26A[2];
    s16 hit_off_z;
    u8 pad26E;
    u8 invuln_timer;
    union {
        s16 s;
        u16 u;
    } event_flags;
    s16 event_param_1;
    s16 event_param_2;
    s16 event_param_3;
    u8 pad278[0x0C];
    s32 col_cyl_count;
    u8 pad288[2];
    s16 col_radius;
    u32 dist_to_player;
    u8 pad290[0x24];
    union {
        s32 words[8];
        CrowSubFields f;
    } sub;
} CrowActor;
typedef struct {
    u32 flags;
    u8 pad04[2];
    u8 step;
    u8 pad07[0x25];
    s32 pos_y;
    u8 pad30[0x34];
    s16 rot_x;
    s16 pad66;
    s16 rot_z;
    u8 pad6A[0x178];
    s16 vel_y;
    u8 pad1E4[4];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } anim_cmd;
    u8 pad1EC[8];
    union {
        s16 h;
        struct {
            u8 b0, b1;
        } b;
    } phase_timer;
    s16 sub_timer;
    u8 pad1F8[0x10];
    CrowShadowSlot *shadow_slot;
    u8 pad20C[0x52];
    s16 ground_y;
    u8 pad260[0xF];
    u8 invuln_timer;
    u8 pad270[0x45];
    u8 action_timer;
    u8 turn_step;
} CrowDeadFlutterActor;
typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;
typedef struct {
    u8 pad0[0x8];
    MATRIX local_mtx;
    u8 pad28[0x10];
    MATRIX world_mtx;
    u8 pad58[0x120];
} CrowPartMtx;
typedef struct {
    u8 pad0[0x14];
    MATRIX actor_mtx;
    u8 pad34[0x30];
    s16 rot_x;
    u8 pad66[0x1CE];
    CrowPartMtx *parts;
} CrowPerchSyncActor;
typedef struct {
    u8 pad00[0xD];
    u8 col_slot;
    u8 pad0E[0x1D2];
    s16 vel_x;
    u8 pad1E2[0xAA];
    u32 dist_to_player;
    u8 pad290[0x28];
    u8 attack_cooldown;
    u8 pad2B9;
    u8 player_bump_cnt;
    s8 roam_zone_id;
    s8 roam_timer;
    u8 pad2BD[7];
    union {
        u32 w;
        struct {
            u16 h0;
            u16 h2;
        } h;
    } flock_word;
} CrowAttackTriggerActor;
typedef struct {
    s32 blood_color;
} CrowBloodColorGameState;
typedef struct {
    s32 flags;
    u8 pad04[2];
    u8 step;
    u8 pad07[0x1E1];
    union {
        s32 word;
        struct {
            u8 id;
            u8 frame;
            u8 blend;
            u8 flag;
        } bytes;
    } anim_cmd;
    u8 pad1EC[8];
    union {
        s16 h;
        struct {
            u8 hi;
            u8 lo;
        } bytes;
    } phase_timer;
    s16 sub_timer;
    u8 pad1F8[0x10];
    CrowShadowSlot *shadow_slot;
    u8 pad20C[0x63];
    u8 invuln_timer;
    u8 pad270[0x45];
    u8 action_timer;
    u8 turn_step;
} CrowDeadBleedActor;
typedef struct {
    u8 pad00[0x19A78];
    u16 flock_attack_lock;
    u8 pad19A7A[0x19AA8 - 0x19A7A];
    s32 player_pos_x;
    s32 player_pos_y;
    s32 player_pos_z;
    u8 pad19AB4[0x19C72 - 0x19AB4];
    s16 player_hp_state;
} CrowAttackTriggerGameState;
typedef struct {
    u8 pad[0x19A78];
    u16 flock_attack_lock;
} CrowReleaseLockGameState;
typedef struct {
    u8 pad0[0x1828C];
    CrowActor **enemy_ptr_end;
} CrowAlertFlockGameState;
typedef struct {
    s16 x, y, z, pad;
} CrowBloodVec3s;
typedef struct {
    u8 pad0[0x2A];
    u16 pos_x_lo;
    u8 pad2C[2];
    u16 pos_y_lo;
    u8 pad30[2];
    u16 pos_z_lo;
} CrowBloodFxActor;
typedef struct {
    s16 x, y, z, pad;
} CrowFeatherVec3s;
typedef struct {
    u8 pad0[0x2A];
    u16 pos_x_lo;
    u8 pad2C[2];
    u16 pos_y_lo;
    u8 pad30[2];
    u16 pos_z_lo;
} CrowFeatherFxActor;
typedef struct {
    u8 pad0[0x19A84];
    s8 player_routine_0;
    s8 player_routine_1;
    s8 player_routine_2;
    s8 player_routine_3;
    u8 pad1[0x1EA];
    s16 player_hp_state;
} CrowPlayerPeckedGameState;

extern s32 g_player_pos;
extern CrowThinkFn k_crow_flock_think_tbl[];
extern CrowActionFn k_crow_flock_action_tbl[];
extern CrowThinkFn k_crow_solo_think_tbl[];
extern CrowActionFn k_crow_solo_action_tbl[];
extern s32 k_gte_identity_mtx;
extern s32 k_crow_damage_state_tbl;
extern s32 k_crow_event_state_tbl;
extern s32 k_crow_dead_state_tbl;
extern CrowActor *g_enemy_ptr_list[];
extern s32 k_crow_pl_pecked_state_tbl;

extern void col_resolve_actor_all(CrowUpdateActor *);
extern void col_check_actor_bg(CrowUpdateActor *, s32);
extern s32 sca_raycast_los(VECTOR *, VECTOR *, s32, s32);
extern s32 shadow_alloc_slot();
extern s32 sca_query_floor_ceil_y();
extern u32 actor_same_facing_hemi(CrowSwoopImpactActor *, CrowSwoopImpactActor *);
extern void pad_rumble_add_small(s32, s32);
extern void pad_rumble_add_large(s32, s32, s32);
extern s32 actor_check_struggle_input(void);
extern s32 pl_apply_damage(s32, s32);
extern s32 shadow_set_slot_color();
extern void gte_rot_matrix_yxz(void *, MATRIX *);
extern void gte_comp_matrix_asm(MATRIX *, void *, MATRIX *);
extern s32 sca_get_box_edge_dir();
void crow_update_shadow_scale(CrowActor *arg0);
void crow_detach_part_gib(CrowPart *arg0, s32 arg1);
void crow_scatter_part_gib(CrowPart *arg0, s32 arg1);
void crow_sync_perch_pos(CrowPerchSyncActor *arg0);
void crow_set_state(CrowActor *arg0, s8 arg1, s8 arg2);
void crow_set_substate(CrowActor *arg0, s8 arg1);
void crow_check_wall_avoid(CrowActor *arg0);
void crow_check_attack_trigger(CrowAttackTriggerActor *arg0);
void crow_check_scatter_flag(CrowActor *arg0);
void crow_check_player_dead_land(CrowActor *arg0);
void crow_release_attack_lock(CrowActor *arg0);
void crow_alert_flock(s32 arg0);
void crow_spawn_blood_fx(CrowBloodFxActor *arg0);
void crow_spawn_feathers_fx(CrowFeatherFxActor *arg0, s32 arg1);
void crow_set_collision_radius(CrowActor *arg0, s16 arg1);
void crow_pl_pecked_dispatch(CrowActor *arg0);

typedef void (*CrowMainStateFn)(void *, s32, s32);
typedef s32 (*CrowStateExecFn)(s32, s32, s32);
typedef s32 (*CrowVoidFn)(void);

extern u8 g_game_state[];
extern u8 g_player_actor[];
extern CrowMainStateFn k_crow_main_state_tbl[];

extern void actor_apply_local_vel_xz(void *, s32);
extern void actor_apply_local_vel_yz(void *, s32, s32);
extern s16 actor_atan2_xz(s16, s16, s16, s16);
extern s32 actor_calc_turn_step_xz(void *, s32, s32, s32);
extern u32 actor_rand_u8(void);
extern void actor_set_defeated_flag(void *);
extern void actor_turn_toward_xz(void *, s32, s32, s32);
extern s32 blk_path_pick_random_zone(void);
extern void blk_path_update_enemy_route(void *, void *, u32, s32);
extern void esp_spawn_basic(u32, s32, void *, void *);
extern s32 skelanim_step_euler_keyframe(void *, s32, s32, s32);
extern void sndmgr_queue_actor_sfx(s32, void *);

void crow_update(CrowUpdateActor *arg0) {
    VECTOR sp10;
    VECTOR sp20;

    if (((CrowUpdateGameState *)g_game_state)->game_status_flg & 0x20000000) {
        return;
    }
    if (arg0->invuln_timer & 0x7F) {
        arg0->invuln_timer--;
    }
    sp10.vx = arg0->pos.vx;
    sp10.vy = arg0->pos.vy;
    sp10.vz = arg0->pos.vz;
    sp20.vx = ((CrowUpdateGameState *)g_game_state)->pos.vx;
    sp20.vy = ((CrowUpdateGameState *)g_game_state)->pos.vy;
    sp20.vz = ((CrowUpdateGameState *)g_game_state)->pos.vz;
    if (sca_raycast_los(&sp10, &sp20, 0x8400, 0) != 0) {
        arg0->crow_flags &= ~2;
    } else {
        arg0->crow_flags |= 2;
    }
    if (arg0->dist_to_player < 0x384U) {
        arg0->col_ofs_y = -0x15E;
    } else {
        arg0->col_ofs_y = 0;
    }
    k_crow_main_state_tbl[arg0->routine_0](arg0, arg0->anim_ptr_a, arg0->anim_ptr_b);
    crow_update_shadow_scale((CrowActor *)arg0);
    crow_release_attack_lock((CrowActor *)arg0);
    col_resolve_actor_all(arg0);
    col_check_actor_bg(arg0, 0x400);
}

void crow_update_shadow_scale(CrowActor *arg0) {
    s32 temp_a1;
    s32 temp_lo;

    if (arg0->routine.s.r0.u != 7) {
        temp_a1 = arg0->ground_y - arg0->pos_y.full;
        if ((temp_a1 - 0xFA) > 0) {
            temp_lo = 0x57E40 / (s32) ((s32) (temp_a1 + 0x60E) >> 1);
            arg0->shadow_slot->radius.size_word = (s32) (temp_lo | (temp_lo << 0x10));
            return;
        }
        arg0->shadow_slot->radius.size_word = 0x01900190;
    }
}

void crow_init(CrowActor *arg0, s32 arg1, s32 arg2) {
    void *temp_s0;
    CrowPart *temp_v0;

    arg0->routine.word = 0x01000000;
    arg0->hit_off_z = 0;
    arg0->hit_off_y = 0;
    arg0->hit_off_x = 0;
    arg0->vel_x.s = 0;
    arg0->vel_y = 0;
    arg0->vel_z = 0;
    arg0->hp = 0xA;
    arg0->sub.words[0] = 0;
    arg0->sub.words[1] = 0;
    arg0->sub.words[2] = 0;
    arg0->sub.words[3] = 0;
    arg0->sub.words[4] = 0;
    arg0->sub.words[5] = 0;
    arg0->sub.words[6] = 0;
    arg0->sub.words[7] = 0;
    arg0->event_flags.s = 0;
    arg0->event_param_1 = 0;
    arg0->event_param_2 = 0;
    arg0->event_param_3 = 0;
    arg0->anim_cmd.word = 0;
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
    arg0->sound_bank = 8;
    arg0->col_flag = 0;
    temp_v0 = &arg0->parts[2];
    temp_v0->spring_vel_x = 0x60;
    temp_v0->spring_vel_y = 0x60;
    temp_v0->spring_limit_x = 0x200;
    temp_v0->spring_rot_x = 0;
    temp_v0->spring_rot_y = 0;
    temp_v0->spring_limit_y = 0x138;
    arg0->col_cyl_count = 1;
    arg0->col_off_y = -0x15E;
    arg0->col_off_x = 0;
    arg0->col_off_z = 0;
    arg0->col_height = 0x212;
    crow_set_collision_radius(arg0, 0x15E);
    temp_s0 = &arg0->pos_x;
    arg0->col_radius = 0x12C;
    arg0->ground_y = sca_query_floor_ceil_y(temp_s0, 0xFA, 0x400, 0);
    shadow_alloc_slot(&arg0->shadow_slot, 0, 0xC800C8, 0, temp_s0);
    arg0->flags |= 0x08000000;
    if (arg0->attr.flags & 0x4000) {
        arg0->routine.s.r0.u = 4;
        arg0->attr.flags = (u16) (arg0->attr.flags & 0xBFFF);
        arg0->routine.s.r1.s = (s8) (arg0->attr.bytes.lo & 0xF);
        arg0->sub.f.crow_flags = (u16) (arg0->sub.f.crow_flags | 1);
        k_crow_main_state_tbl[arg0->routine.s.r0.u](arg0, arg1, arg2);
    }
    if (arg0->attr.flags & 0x40) {
        arg0->invuln_timer = 0x80;
        arg0->flags |= 8;
    }
    ((CrowInitGameState *)g_game_state)->em_pl_crow_cb = (s32 (*)())crow_pl_pecked_dispatch;
}

void crow_ai_dispatch(CrowAiActor *arg0, s32 arg1, s32 arg2) {
    s32 flag = 0;

    if (arg0->roam_timer == 0) {
        if ((actor_rand_u8() & 0x1F) == 0) {
            arg0->roam_timer = actor_rand_u8() & 0x7F;
            arg0->roam_zone_id = blk_path_pick_random_zone();
        }
    }
    if (((CrowAiGameState *)g_game_state)->player_hp_state < 0) {
        if (arg0->alert_timer != 0) {
            if (arg0->roam_timer != 0) {
                flag = 1;
            }
            arg0->alert_timer--;
        }
    } else if (!(arg0->crow_flags & 0x40) && arg0->roam_timer != 0) {
        flag = 1;
    }
    if (flag != 0) {
        blk_path_update_enemy_route(arg0, &g_player_pos, arg0->roam_zone_id, 1);
        if (--arg0->roam_timer == 0xFF) {
            arg0->roam_zone_id = 0;
        }
    } else {
        blk_path_update_enemy_route(arg0, &g_player_pos, 0, 0);
    }
    if (arg0->attr_flags & 0x80) {
        k_crow_solo_think_tbl[arg0->routine_1](arg0);
        k_crow_solo_action_tbl[arg0->routine_1](arg0, arg1, arg2);
    } else {
        k_crow_flock_think_tbl[arg0->routine_1](arg0);
        k_crow_flock_action_tbl[arg0->routine_1](arg0, arg1, arg2);
    }
}

void crow_perch_check(CrowActor *arg0) {
    s32 var_a1;
    u16 temp_v0;
    u32 temp_a2;

    var_a1 = 0;
    if ((((CrowPerchGameState *)g_game_state)->player_hp_state >= 0) || (arg0->sub.f.alert_timer > 0) || (arg0->dist_to_player >= 0x708U)) {
        temp_a2 = arg0->dist_to_player;
        if (temp_a2 < 0x709U) {
            var_a1 = 1;
        }
        if ((((CrowPerchGameState *)g_game_state)->player_action_flg & 4) && (temp_a2 < 0x1519U)) {
            var_a1 = 1;
        }
        if (((CrowPerchGameState *)g_game_state)->player_action_flg & 1) {
            var_a1 = 1;
        }
        if (arg0->sub.f.crow_flags & 1) {
            temp_v0 = arg0->phase_timer.u - 1;
            arg0->phase_timer.u = temp_v0;
            if ((s16)temp_v0 == -1) {
                var_a1 = 1;
            }
        }
        if (var_a1 != 0) {
            crow_set_substate(arg0, 1);
        }
    }
}

enum CrowTwoStep {
    CROW_STEP_INIT = 0,
    CROW_STEP_RUN  = 1
};

enum CrowPerchStep {
    CROW_PERCH_WAIT_INIT      = 0,
    CROW_PERCH_CAW_INIT       = 1,
    CROW_PERCH_LOOK_FWD_INIT  = 2,
    CROW_PERCH_LOOK_REV_INIT  = 3,
    CROW_PERCH_LOOK_HOLD_INIT = 4,
    CROW_PERCH_RUFFLE_INIT    = 5,
    CROW_PERCH_HOP_INIT       = 6,
    CROW_PERCH_IDLE_TIMER     = 7,
    CROW_PERCH_PLAY_ANIM      = 8,
    CROW_PERCH_PLAY_ANIM_REV  = 9,
    CROW_PERCH_CAW_DELAY      = 10,
    CROW_PERCH_LOOK_OPEN      = 11,
    CROW_PERCH_LOOK_PAUSE     = 12,
    CROW_PERCH_HOP_OUT        = 13,
    CROW_PERCH_HOP_RETURN     = 14
};

enum CrowTakeoffUpStep {
    CROW_TAKEOFF_UP_INIT        = 0,
    CROW_TAKEOFF_UP_BOOST_1     = 1,
    CROW_TAKEOFF_UP_BOOST_2     = 2,
    CROW_TAKEOFF_UP_BOOST_3     = 3,
    CROW_TAKEOFF_UP_CLIMB_FINAL = 4,
    CROW_TAKEOFF_UP_STEP        = 5
};

enum CrowTakeoffDropStep {
    CROW_TAKEOFF_DROP_INIT = 0,
    CROW_TAKEOFF_DROP_DIVE = 1,
    CROW_TAKEOFF_DROP_STEP = 2,
    CROW_TAKEOFF_DROP_DONE = 3
};

enum CrowLandStep {
    CROW_LAND_APPROACH_INIT = 0,
    CROW_LAND_DESCEND       = 1,
    CROW_LAND_FLARE_INIT    = 2,
    CROW_LAND_FLARE_MID     = 3,
    CROW_LAND_TOUCHDOWN     = 4,
    CROW_LAND_FLARE_STEP    = 5,
    CROW_LAND_SETTLE_TURN   = 6
};

enum CrowStunStep {
    CROW_STUN_INIT        = 0,
    CROW_STUN_AIR_ANIM    = 1,
    CROW_STUN_FALL        = 2,
    CROW_STUN_GROUND_DAZE = 3,
    CROW_STUN_RECOVER     = 4
};

enum CrowPeckAttackStep {
    CROW_PECK_ATTACH_INIT = 0,
    CROW_PECK_STRIKE      = 1,
    CROW_PECK_HOLD        = 2,
    CROW_PECK_RISE        = 3,
    CROW_PECK_DIP         = 4,
    CROW_PECK_RELEASE     = 5
};

enum CrowDamageFallStep {
    CROW_DMG_FALL_INIT        = 0,
    CROW_DMG_FALL_AIR_ANIM    = 1,
    CROW_DMG_FALL_DROP        = 2,
    CROW_DMG_FALL_GROUND_DAZE = 3,
    CROW_DMG_FALL_RECOVER     = 4,
    CROW_DMG_FALL_DIE         = 5
};

enum CrowSpiralFallStep {
    CROW_SPIRAL_INIT     = 0,
    CROW_SPIRAL_AIR_ANIM = 1,
    CROW_SPIRAL_DROP     = 2,
    CROW_SPIRAL_SLIDE    = 3,
    CROW_SPIRAL_SETTLE   = 4,
    CROW_SPIRAL_DONE     = 5
};

enum CrowBlastThrowStep {
    CROW_BLAST_INIT        = 0,
    CROW_BLAST_LAUNCH_ANIM = 1,
    CROW_BLAST_FLY         = 2,
    CROW_BLAST_SLIDE       = 3,
    CROW_BLAST_WALL_DROP   = 4
};

enum CrowEventWaitStep {
    CROW_EV_WAIT_SILENT_INIT = 0,
    CROW_EV_WAIT_SILENT_POLL = 1,
    CROW_EV_WAIT_NOISE_INIT  = 2,
    CROW_EV_WAIT_NOISE_POLL  = 3
};

enum CrowEventWindowStep {
    CROW_EV_WINDOW_WAIT     = 0,
    CROW_EV_WINDOW_ENTRY    = 1,
    CROW_EV_WINDOW_FLY_ROOM = 2
};

enum CrowEventFlyInStep {
    CROW_EV_FLYIN_HIDE  = 0,
    CROW_EV_FLYIN_WAIT  = 1,
    CROW_EV_FLYIN_GLIDE = 2
};

enum CrowCorpseBleedStep {
    CROW_CORPSE_BLEED_INIT   = 0,
    CROW_CORPSE_BLEED_WAIT   = 1,
    CROW_CORPSE_BLEED_TWITCH = 2
};

enum CrowDeadFlutterStep {
    CROW_FLUTTER_INIT   = 0,
    CROW_FLUTTER_WAIT   = 1,
    CROW_FLUTTER_FLAP   = 2,
    CROW_FLUTTER_FALL   = 3,
    CROW_FLUTTER_SETTLE = 4,
    CROW_FLUTTER_DONE   = 5
};

enum CrowDeadPoolStep {
    CROW_POOL_INIT = 0,
    CROW_POOL_GROW = 1,
    CROW_POOL_DONE = 2
};

enum CrowPlayerPeckedStep {
    CROW_PL_PECKED_INIT         = 0,
    CROW_PL_PECKED_ENTER        = 1,
    CROW_PL_PECKED_LOOP         = 2,
    CROW_PL_PECKED_RELEASE_INIT = 3,
    CROW_PL_PECKED_RECOVER      = 4,
    CROW_PL_PECKED_DONE         = 5
};

void crow_perch_update(CrowPerchActor *arg0, s32 arg1, s32 arg2) {
    switch (arg0->routine.b.r2) {
    case CROW_PERCH_WAIT_INIT:
        arg0->action_timer = (actor_rand_u8() & 0xFF) % 100U;
        arg0->routine.b.r2 = 7;
        break;
    case CROW_PERCH_CAW_INIT:
        arg0->anim_cmd.w = (((u8)((actor_rand_u8() & 0xFF) % 5U)) << 16) + 0x700;
        arg0->action_timer = 5;
        arg0->routine.b.r2 = 10;
        break;
    case CROW_PERCH_LOOK_FWD_INIT:
        arg0->anim_cmd.w = 0x01000700;
        arg0->routine.b.r2 = 8;
        break;
    case CROW_PERCH_LOOK_REV_INIT:
        arg0->anim_cmd.w = 0x01000700;
        arg0->routine.b.r2 = 9;
        break;
    case CROW_PERCH_LOOK_HOLD_INIT:
        arg0->anim_cmd.w = 0x01000700;
        arg0->routine.b.r2 = 11;
        break;
    case CROW_PERCH_RUFFLE_INIT:
        arg0->anim_cmd.w = (((u8)((actor_rand_u8() & 0xFF) % 7U)) << 16) + 0x02000700;
        arg0->routine.b.r2 = 8;
        break;
    case CROW_PERCH_HOP_INIT:
        arg0->anim_cmd.w = 0x0A000700;
        arg0->action_timer = ((actor_rand_u8() & 0xFF) % 5U) + 15;
        arg0->routine.b.r2 = 13;
        arg0->swoop_target_y = arg0->pos_x;
        arg0->saved_pos_z = arg0->pos_z;
        break;
    case CROW_PERCH_IDLE_TIMER:
        if (arg0->action_timer == 0) {
            arg0->next_step = (actor_rand_u8() & 0xFF) % 7U;
            if (arg0->next_step == 6) {
                if (!(actor_rand_u8() & 0xF)) {
                    arg0->routine.b.r2 = 6;
                } else {
                    arg0->routine.b.r2 = 0;
                }
            } else {
                arg0->routine.b.r2 = arg0->next_step;
            }
        }
        arg0->action_timer--;
        break;
    case CROW_PERCH_PLAY_ANIM_REV:
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x10200)) {
            arg0->routine.b.r2 = 0;
        }
        break;
    case CROW_PERCH_CAW_DELAY:
        if (--arg0->action_timer == 0xFF && !(arg0->crow_flags & 0x20) && (actor_rand_u8() & 1)) {
            sndmgr_queue_actor_sfx(6, arg0);
        }
    case CROW_PERCH_PLAY_ANIM:
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200)) {
            arg0->routine.b.r2 = 0;
        }
        break;
    case CROW_PERCH_LOOK_OPEN:
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200)) {
            arg0->routine.b.r2 = 12;
            arg0->action_timer = (actor_rand_u8() & 0xFF) % 100U;
        }
        break;
    case CROW_PERCH_LOOK_PAUSE:
        if (arg0->action_timer == 0) {
            arg0->routine.b.r2 = 3;
        }
        arg0->action_timer--;
        break;
    case CROW_PERCH_HOP_OUT:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x10200);
        crow_sync_perch_pos(arg0);
        if (arg0->anim_cmd.b.b1 == arg0->action_timer) {
            arg0->routine.b.r2 = 14;
            arg0->anim_cmd.w = ((0x27 - arg0->action_timer) << 16) + 0x0A000700;
        }
        break;
    case CROW_PERCH_HOP_RETURN:
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200)) {
            arg0->routine.b.r2 = 0;
            arg0->pos_x = arg0->swoop_target_y;
            arg0->pos_z = arg0->saved_pos_z;
        } else {
            crow_sync_perch_pos(arg0);
        }
        break;
    }
}

void crow_takeoff_delay_check(void) {
}

void crow_takeoff_delay_update(CrowActor *arg0) {
    u8 temp_v0;
    switch (arg0->routine.s.lo.b.r2) {
    case CROW_STEP_INIT:
        arg0->sub.f.action_timer.u = (u8) (actor_rand_u8() & 7);
    case CROW_STEP_RUN:
        temp_v0 = arg0->sub.f.action_timer.u - 1;
        arg0->sub.f.action_timer.u = temp_v0;
        if (temp_v0 == 0xFF) {
            if (arg0->attr.flags & 0x40) {
                crow_set_substate(arg0, 3);
            } else {
                crow_set_substate(arg0, 2);
            }
        }
        break;
    }
}

void crow_takeoff_up_check(void) {
}

void crow_takeoff_up_update(CrowTakeoffUpActor *arg0, s32 arg1, s32 arg2) {
    s32 pad[2];
    s32 r;

    switch (arg0->step) {
    case CROW_TAKEOFF_UP_INIT:
        r = actor_rand_u8() & 7;
        if (actor_rand_u8() & 1) {
            sndmgr_queue_actor_sfx(1, arg0);
        }
        if (!(actor_rand_u8() & 7)) {
            crow_spawn_feathers_fx(arg0, 1);
        }
        arg0->anim_cmd = (r << 16) + 0x07000700;
        arg0->wall_hit_cnt = 0;
        arg0->vel_x = (actor_rand_u8() & 0x1F) + 0x64;
        arg0->vel_y = -10;
        arg0->action_timer = 9 - r;
        arg0->next_step = 1;
        arg0->step = 5;
        arg0->crow_flags |= 1;
        goto case_5;
    case CROW_TAKEOFF_UP_BOOST_1:
        arg0->vel_y = -0x50;
        arg0->action_timer = 6;
        arg0->next_step = 2;
        arg0->step = 5;
        goto case_5;
    case CROW_TAKEOFF_UP_BOOST_2:
        if (actor_rand_u8() & 1) {
            sndmgr_queue_actor_sfx(1, arg0);
        }
        arg0->vel_y = -0x3C;
        arg0->action_timer = 4;
        arg0->next_step = 3;
        arg0->step = 5;
        goto case_5;
    case CROW_TAKEOFF_UP_BOOST_3:
        arg0->vel_y = -0x64;
        arg0->action_timer = 9;
        arg0->next_step = 4;
        arg0->step = 5;
        goto case_5;
    case CROW_TAKEOFF_UP_CLIMB_FINAL:
        if (!(actor_rand_u8() & 7)) {
            crow_spawn_feathers_fx(arg0, 1);
        }
        arg0->vel_y = -0x50;
        arg0->action_timer = 0xFF;
        arg0->step = 5;
    case CROW_TAKEOFF_UP_STEP:
    case_5:
        if (--arg0->action_timer == 0) {
            arg0->step = arg0->next_step;
        }
        if (actor_rand_u8() & 1) {
            s32 ax = arg0->pos_x;
            s32 x = ((CrowTakeoffUpGameState *)g_game_state)->player_pos_x - ax;
            s32 az = arg0->pos_z;
            actor_turn_toward_xz(arg0, x, ((CrowTakeoffUpGameState *)g_game_state)->player_pos_z - az, 0x20);
        } else {
            actor_turn_toward_xz(arg0, ((CrowTakeoffUpGameState *)g_game_state)->player_pos_x, ((CrowTakeoffUpGameState *)g_game_state)->player_pos_z, 0x20);
        }
        actor_apply_local_vel_yz(arg0, 0, 0);
        if (arg0->vel_x < 0x12C) {
            arg0->vel_x++;
        }
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200) != 0) {
            crow_set_substate((CrowActor *)arg0, 4);
        }
        break;
    }
}

void crow_takeoff_drop_check(void) {
}

void crow_takeoff_drop_update(CrowTakeoffDropActor *arg0, s32 arg1, s32 arg2) {
    switch (arg0->step) {
    case CROW_TAKEOFF_DROP_INIT:
        arg0->attr_flags &= ~0x40;
        if (actor_rand_u8() & 1) {
            sndmgr_queue_actor_sfx(1, arg0);
        }
        arg0->anim_cmd = ((actor_rand_u8() & 7) << 16) + 0x06000700;
        arg0->wall_hit_cnt = 0;
        arg0->vel_x = (actor_rand_u8() & 7) + 0x3C;
        arg0->action_timer = 0xC;
        arg0->vel_y = 0;
        arg0->turn_step = 0;
        arg0->next_step = 1;
        arg0->step = 2;
        arg0->crow_flags |= 1;
        goto case_2;
    case CROW_TAKEOFF_DROP_DIVE:
        arg0->flags &= ~8;
        arg0->invuln_timer &= ~0x80;
        arg0->vel_x = (actor_rand_u8() & 7) | 0x50;
        arg0->vel_y = 0x50;
        arg0->action_timer = 0xFF;
        arg0->turn_step = 0x20;
        arg0->step = 2;
    case CROW_TAKEOFF_DROP_STEP:
    case_2:
        actor_turn_toward_xz(arg0, ((CrowTakeoffDropGameState *)g_game_state)->player_pos_x, ((CrowTakeoffDropGameState *)g_game_state)->player_pos_z, arg0->turn_step);
        actor_apply_local_vel_yz(arg0, 0, 0);
        if (arg0->vel_x < 0x12C) {
            arg0->vel_x++;
        }
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200) != 0) {
            arg0->step = 3;
        }
        if (--arg0->action_timer == 0xFF) {
            arg0->step = arg0->next_step;
        }
        break;
    case CROW_TAKEOFF_DROP_DONE:
        crow_set_substate((CrowActor *)arg0, 4);
        break;
    }
}

void crow_fly_level_check(CrowActor *arg0) {
    if (arg0->dist_to_player >= 0x1C21U) {
        if (actor_rand_u8() & 1) {
            crow_set_substate(arg0, 7);
        } else {
            crow_set_substate(arg0, 8);
        }
    }
    if (!(actor_rand_u8() & 0xF)) {
        arg0->phase_timer.s = actor_rand_u8() & 0x3F;
        if (((CrowFlyGameState *)g_game_state)->player_ground_y - 0xE10 < arg0->pos_y.full) {
            crow_set_substate(arg0, 5);
        } else {
            crow_set_substate(arg0, 6);
        }
    }
    crow_check_wall_avoid(arg0);
    if (((CrowFlyGameState *)g_game_state)->player_hp_state < 0 && arg0->sub.f.alert_timer <= 0) {
        crow_check_player_dead_land(arg0);
    } else {
        crow_check_attack_trigger((CrowAttackTriggerActor *)arg0);
        crow_check_scatter_flag(arg0);
    }
}

void crow_fly_level_update(CrowActor *arg0, s32 arg1, s32 arg2) {
    s32 pad[2];

    switch (arg0->routine.s.lo.b.r2) {
    case CROW_STEP_INIT:
        if (actor_rand_u8() & 1) {
            arg0->anim_cmd.word = 0x03000700;
            arg0->sub.f.next_step.u = 2;
        } else {
            arg0->anim_cmd.word = 0x04000700;
            if (!(actor_rand_u8() & 7)) {
                crow_spawn_feathers_fx((CrowFeatherFxActor *)arg0, 1);
            }
            arg0->sub.f.next_step.u = 3;
        }
        arg0->sub.f.action_timer.u = actor_rand_u8() & 0x1F;
        arg0->vel_y = 0;
        arg0->routine.s.lo.b.r2 = 1;
    case CROW_STEP_RUN:
        actor_turn_toward_xz(arg0, arg0->target_x, arg0->target_z, 0x20);
        actor_apply_local_vel_yz(arg0, 0, 0);
        if (arg0->vel_x.s < 0x12C) {
            arg0->vel_x.s += arg0->sub.f.next_step.u;
        }
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        if (--arg0->sub.f.action_timer.u == 0xFF) {
            arg0->routine.s.lo.b.r2 = 0;
        }
        break;
    }
}

void crow_fly_climb_check(CrowClimbActor *arg0) {
    if (arg0->pos_y < ((CrowClimbGameState *)g_game_state)->player_ground_y - 0x12C0) {
        crow_set_substate((CrowActor *)arg0, 4);
    }
    if (--arg0->phase_timer == -1) {
        crow_set_substate((CrowActor *)arg0, 4);
    }
    crow_check_wall_avoid((CrowActor *)arg0);
    if (((CrowClimbGameState *)g_game_state)->player_hp_state < 0 && arg0->alert_timer <= 0) {
        crow_check_player_dead_land((CrowActor *)arg0);
        return;
    }
    crow_check_attack_trigger((CrowAttackTriggerActor *)arg0);
    crow_check_scatter_flag((CrowActor *)arg0);
}

void crow_fly_climb_update(CrowActor *arg0, s32 arg1, s32 arg2) {
    u8 temp_v0;
    u8 temp_v1;

    temp_v1 = arg0->routine.s.lo.b.r2;
    switch (temp_v1) {
    case CROW_STEP_INIT:
        arg0->anim_cmd.word = 0x04000700;
        arg0->vel_y = -0x28;
        arg0->sub.f.action_timer.u = 0U;
        arg0->routine.s.lo.b.r2 = 1U;

    case CROW_STEP_RUN:
        temp_v0 = arg0->sub.f.action_timer.u - 1;
        arg0->sub.f.action_timer.u = temp_v0;
        if (temp_v0 == 0xFF) {
            arg0->sub.f.action_timer.u = 9U;
        }
        actor_turn_toward_xz(arg0, arg0->target_x, arg0->target_z, 0x20);
        actor_apply_local_vel_yz(arg0, 0, 0);
        if (arg0->vel_x.s < 0x12C) {
            arg0->vel_x.s = (s16) (arg0->vel_x.u + 2);
        }
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        return;
    }
}

void crow_fly_descend_check(CrowActor *arg0) {
    if (((CrowFlyGameState *)g_game_state)->player_ground_y - 0x708 < arg0->pos_y.full) {
        crow_set_substate(arg0, 4);
    }
    if (--arg0->phase_timer.s == -1) {
        crow_set_substate(arg0, 4);
    }
    crow_check_wall_avoid(arg0);
    if (((CrowFlyGameState *)g_game_state)->player_hp_state < 0 && arg0->sub.f.alert_timer <= 0) {
        crow_check_player_dead_land(arg0);
    } else {
        crow_check_attack_trigger((CrowAttackTriggerActor *)arg0);
        crow_check_scatter_flag(arg0);
    }
}

void crow_fly_descend_update(CrowActor *arg0, s32 arg1, s32 arg2) {
    u8 temp_v0;
    u8 temp_v1;

    temp_v1 = arg0->routine.s.lo.b.r2;
    switch (temp_v1) {
    case CROW_STEP_INIT:
        arg0->anim_cmd.word = 0x03000700;
        arg0->vel_y = 0x28;
        arg0->sub.f.action_timer.u = 0U;
        arg0->routine.s.lo.b.r2 = 1U;

    case CROW_STEP_RUN:
        temp_v0 = arg0->sub.f.action_timer.u - 1;
        arg0->sub.f.action_timer.u = temp_v0;
        if (temp_v0 == 0xFF) {
            arg0->sub.f.action_timer.u = 0xFU;
        }
        actor_turn_toward_xz(arg0, arg0->target_x, arg0->target_z, 0x20);
        actor_apply_local_vel_yz(arg0, 0, 0);
        if (arg0->vel_x.s < 0x12C) {
            arg0->vel_x.s = (s16) (arg0->vel_x.u + 1);
        }
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        return;
    }
}

void crow_land_check(void) {
}

void crow_land_update(CrowLandActor *arg0, s32 arg1, s32 arg2) {
    SVECTOR sv;

    switch (arg0->routine.b.b2) {
    case CROW_LAND_APPROACH_INIT:
        arg0->anim_cmd = 0x03000700;
        arg0->vel_x = 0x32;
        arg0->vel_y = 0x78;
        arg0->wall_hit_cnt = 0;
        arg0->action_timer = 0;
        arg0->routine.b.b2 = 1;
    case CROW_LAND_DESCEND:
        if (--arg0->action_timer == 0xFF) {
            if (actor_rand_u8() & 1) {
                sndmgr_queue_actor_sfx(1, arg0);
            }
            arg0->action_timer = 0xF;
        }
        sv.vx = arg0->pos_x;
        sv.vy = arg0->pos_y;
        sv.vz = arg0->pos_z;
        actor_apply_local_vel_yz(arg0, 0, 0);
        {
            s32 y = arg0->ground_y - 0xFA;
            if (arg0->pos_y - y >= -0x12B) {
                arg0->routine.b.b2 = 2;
            }
        }
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        break;
    case CROW_LAND_FLARE_INIT:
        arg0->anim_cmd = 0x0A000700;
        if (actor_rand_u8() & 1) {
            sndmgr_queue_actor_sfx(1, arg0);
        }
        arg0->vel_x = 0x32;
        arg0->vel_y = 0xF;
        arg0->action_timer = 0xF;
        arg0->next_step = 3;
        arg0->routine.b.b2 = 5;
        goto lbl_5;
    case CROW_LAND_FLARE_MID:
        if (actor_rand_u8() & 1) {
            sndmgr_queue_actor_sfx(1, arg0);
        }
        arg0->action_timer = 5;
        arg0->next_step = 4;
        arg0->routine.b.b2 = 5;
        goto lbl_5;
    case CROW_LAND_TOUCHDOWN:
        arg0->vel_x = 0xA;
        arg0->action_timer = 0xFF;
        arg0->vel_y = 0;
        arg0->routine.b.b2 = 5;
        arg0->pos_y = arg0->ground_y - 0xFA;
    case CROW_LAND_FLARE_STEP:
    lbl_5:
        if (--arg0->action_timer == 0) {
            arg0->routine.b.b2 = arg0->next_step;
        }
        sv.vx = arg0->pos_x;
        sv.vy = arg0->pos_y;
        sv.vz = arg0->pos_z;
        actor_apply_local_vel_yz(arg0, 0, 0);
        if (arg0->pos_y > arg0->ground_y - 0xFA) {
            arg0->pos_y = arg0->ground_y - 0xFA;
        }
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200) != 0) {
            arg0->vel_x = 0xA;
            arg0->routine.b.b2 = 6;
            arg0->anim_cmd = 0x08000700;
        }
        break;
    case CROW_LAND_SETTLE_TURN:
        actor_turn_toward_xz(arg0, arg0->target_x, arg0->target_z, 0x60);
        actor_apply_local_vel_yz(arg0, 0, 0);
        arg0->pos_y = arg0->ground_y - 0xFA;
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200) != 0) {
            if (((CrowLandGameState *)g_game_state)->player_hp_state < 0 && arg0->alert_timer <= 0) {
                crow_set_substate((CrowActor *)arg0, 0);
            } else {
                arg0->phase_timer = (actor_rand_u8() & 0xFF) * 2;
                crow_set_substate((CrowActor *)arg0, 2);
            }
        }
        break;
    }
}

void crow_circle_check(CrowActor *arg0) {
    crow_check_scatter_flag(arg0);
}

void crow_circle_update(CrowActor *arg0, s32 arg1, s32 arg2) {
    s32 pad[2];
    s32 var_s1;
    s8 temp_v0;
    s8 temp_v0_2;
    CrowSubFields *var_s2;

    switch (arg0->routine.s.lo.b.r2) {
    case CROW_STEP_INIT:
        if (!(actor_rand_u8() & 7)) {
            crow_spawn_feathers_fx((CrowFeatherFxActor *)arg0, 1);
        }
        arg0->anim_cmd.word = 0x04000700;
        arg0->sub.f.action_timer.u = (u8) (actor_rand_u8() & 0x3F);
        arg0->sub.f.turn_step.u = 0U;
        arg0->sub.f.wall_hit_cnt.s = 0;
        arg0->vel_y = 0;
        arg0->routine.s.lo.b.r2 = 1U;
    case CROW_STEP_RUN:
        var_s2 = &arg0->sub.f;
        temp_v0 = arg0->sub.f.turn_step.u - 1;
        var_s2->turn_step.s = temp_v0;
        if ((temp_v0 & 0xFF) == 0xFF) {
            arg0->sub.f.turn_step.u = 0xEU;
        }
        actor_turn_toward_xz(arg0, arg0->target_x, arg0->target_z, 0x60);
        var_s1 = 0;
        arg0->rot_y.u = (u16) (arg0->rot_y.u + arg0->sub.f.next_step.s);
        actor_apply_local_vel_yz(arg0, 0, 0);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        if ((actor_calc_turn_step_xz(arg0, arg0->target_x, arg0->target_z, 0x60) == 0) || (temp_v0_2 = arg0->sub.f.action_timer.u - 1, var_s2->action_timer.s = temp_v0_2, ((temp_v0_2 & 0xFF) == 0xFF))) {
            var_s1 = 1;
        }
        if (var_s1 != 0) {
            crow_set_substate(arg0, 4);
        }
        break;
    }
}

void crow_recover_perch_check(void) {
}

void crow_recover_perch_update(CrowActor *arg0, s32 arg1, s32 arg2) {
    u8 temp_v1;

    temp_v1 = arg0->routine.s.lo.b.r2;
    switch (temp_v1) {
    case CROW_STEP_INIT:
        arg0->anim_cmd.word = 0x08000700;
        arg0->routine.s.lo.b.r2 = 1U;

    case CROW_STEP_RUN:
        actor_turn_toward_xz(arg0, arg0->target_x, arg0->target_z, 0x60);
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200) != 0) {
            arg0->phase_timer.s = (s16) (actor_rand_u8() & 0xF);
            crow_set_substate(arg0, 0);
        }
        return;
    }
}

void crow_wall_stun_check(void) {
}

void crow_wall_stun_update(CrowActor *arg0, s32 arg1, s32 arg2) {
    SVECTOR sp10;
    s32 tmp;

    switch (arg0->routine.s.lo.b.r2) {
    case CROW_STUN_INIT:
        sndmgr_queue_actor_sfx(3, arg0);
        arg0->anim_cmd.word = 0x09000700;
        arg0->vel_y = 0;
        arg0->vel_x.s = 0;
        arg0->sub.f.swoop_target_y = 0;
        arg0->sub.f.wall_hit_cnt.s = 0;
        arg0->routine.s.lo.b.r2 = 1;
    case CROW_STUN_AIR_ANIM:
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200) != 0) {
            arg0->routine.s.lo.b.r2 = 2;
        }
    case CROW_STUN_FALL:
        arg0->sub.f.swoop_target_y += 0x14;
        arg0->pos_y.full += arg0->sub.f.swoop_target_y;
        sp10.vx = arg0->pos_x.half.lo.s;
        sp10.vy = arg0->pos_y.half.lo.s;
        sp10.vz = arg0->pos_z.half.lo.s;
        tmp = arg0->ground_y - 0xFA;
        if (tmp < arg0->pos_y.full) {
            sndmgr_queue_actor_sfx(5, arg0);
            arg0->pos_y.full = tmp;
            arg0->anim_cmd.word = 0x0B000700;
            arg0->sub.f.action_timer.u = actor_rand_u8() & 0xF;
            arg0->rot_z = 0;
            arg0->routine.s.lo.b.r2 = 3;
        }
        break;
    case CROW_STUN_GROUND_DAZE:
        if (--arg0->sub.f.action_timer.u == 0xFF) {
            arg0->routine.s.lo.b.r2 = 4;
        }
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        arg0->anim_cmd.bytes.frame -= 1;
        break;
    case CROW_STUN_RECOVER:
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200) != 0) {
            crow_set_state(arg0, 1, 9);
        }
        break;
    }
}

void crow_swoop_shove_check(CrowActor *arg0) {
    if ((actor_calc_turn_step_xz(arg0, ((CrowSwoopCheckGameState *)g_game_state)->player_pos_x, ((CrowSwoopCheckGameState *)g_game_state)->player_pos_z, 0x60) != 0) || !(arg0->sub.f.crow_flags & 2)) {
        crow_set_substate(arg0, 4);
    }
    crow_check_scatter_flag(arg0);
}

void crow_swoop_shove_update(CrowSwoopShoveActor *arg0, s32 arg1, s32 arg2) {
    switch (arg0->step) {
    case CROW_STEP_INIT:
        arg0->anim_cmd = 0x04000700;
        {
            s16 t = ((CrowSwoopShoveGameState *)g_game_state)->player_ground_y - 0xA8C;
            s32 d = t - arg0->pos_y;
            do { arg0->swoop_target_y = t; } while (0);
            if (d < 0) {
                arg0->next_step = 0;
            } else {
                arg0->next_step = 1;
            }
        }
        arg0->vel_y = 0;
        arg0->action_timer = 0;
        arg0->step = 1;
    case CROW_STEP_RUN:
        if (--arg0->action_timer == 0xFF) {
            sndmgr_queue_actor_sfx(1, arg0);
            arg0->turn_step = 0xE;
        }
        actor_turn_toward_xz(arg0, ((CrowSwoopShoveGameState *)g_game_state)->player_pos_x, ((CrowSwoopShoveGameState *)g_game_state)->player_pos_z, 0x60);
        if (arg0->vel_x < 0x12C) {
            arg0->vel_x += 5;
        }
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        if (arg0->next_step == 0) {
            if (arg0->pos_y > arg0->swoop_target_y) {
                arg0->pos_y -= 0x28;
            }
        } else {
            if (arg0->pos_y < arg0->swoop_target_y) {
                arg0->pos_y += 0x28;
            }
        }
        if (arg0->col_slot == 0) {
            s32 c0 = arg0->swoop_target_y;
            if (c0 - arg0->pos_y > -0x168 && c0 - arg0->pos_y < 0x168) {
                if (arg0->vel_x >= 0xE7) {
                    crow_set_substate((CrowActor *)arg0, 0xC);
                    return;
                }
                arg0->roam_timer = actor_rand_u8() & 0x7F;
                arg0->roam_zone_id = blk_path_pick_random_zone();
                crow_set_substate((CrowActor *)arg0, 8);
                return;
            }
            if ((((u32)arg0) << 1) & 1U) {
                c0 = arg0->swoop_target_y;
                arg0->swoop_target_y = c0;
            }
        } else {
            actor_apply_local_vel_yz(arg0, 0, 0);
        }
        break;
    }
}

void crow_swoop_impact_check(CrowActor *arg0) {
    crow_check_scatter_flag(arg0);
}

void crow_swoop_impact_update(CrowSwoopImpactActor *arg0, s32 arg1, s32 arg2) {
    CrowImpactVec3s sv;
    s32 y;

    switch (arg0->step) {
    case CROW_STUN_INIT:
        if ((u8)actor_same_facing_hemi(arg0, ((CrowSwoopImpactActor *)g_player_actor)) != 0) {
            crow_set_state((CrowActor *)g_player_actor, 2, 1);
        } else {
            crow_set_state((CrowActor *)g_player_actor, 2, 0);
        }
        pad_rumble_add_small(4, 0);
        pad_rumble_add_large(0xA, 0x96, 0);
        sndmgr_queue_actor_sfx(4, arg0);
        arg0->anim_cmd.w = 0x09000700;
        arg0->vel_y = 0;
        arg0->vel_x = 0;
        arg0->player_bump_cnt = 0;
        arg0->swoop_target_y = 0;
        arg0->step = 1;
    case CROW_STUN_AIR_ANIM:
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200) != 0) {
            arg0->step = 2;
        }
    case CROW_STUN_FALL:
        arg0->swoop_target_y += 0x14;
        arg0->pos_y += arg0->swoop_target_y;
        sv.vx = arg0->pos_x_lo;
        sv.vy = (u16)(arg0->pos_y & 0xFFFF);
        sv.vz = arg0->pos_z_lo;
        y = arg0->ground_y - 0xFA;
        if (y < arg0->pos_y) {
            sndmgr_queue_actor_sfx(5, arg0);
            arg0->pos_y = y;
            arg0->anim_cmd.w = 0x0B000700;
            arg0->action_timer = actor_rand_u8() & 0xF;
            arg0->step = 3;
        }
        break;
    case CROW_STUN_GROUND_DAZE:
        if (--arg0->action_timer == 0xFF) {
            arg0->step = 4;
        }
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        arg0->anim_cmd.b.b1--;
        break;
    case CROW_STUN_RECOVER:
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200) != 0) {
            if (actor_calc_turn_step_xz(arg0, arg0->target_x, arg0->target_z, 0x400) == 0) {
                crow_set_substate((CrowActor *)arg0, 9);
            } else {
                arg0->phase_timer = actor_rand_u8() & 0xF;
                crow_set_substate((CrowActor *)arg0, 0);
            }
        }
        break;
    }
}

void crow_swoop_peck_check(CrowActor *arg0) {
    if ((actor_calc_turn_step_xz(arg0, ((CrowPeckCheckGameState *)g_game_state)->player_pos_x, ((CrowPeckCheckGameState *)g_game_state)->player_pos_z, 0xC0) != 0) || !(arg0->sub.f.crow_flags & 2)) {
        crow_set_collision_radius(arg0, 0x15E);
        crow_set_substate(arg0, 4);
    }
    crow_check_scatter_flag(arg0);
}

void crow_swoop_peck_update(CrowSwoopPeckActor *arg0, s32 arg1, s32 arg2) {
    s32 d;

    switch (arg0->step) {
    case CROW_STEP_INIT:
        arg0->anim_cmd = 0x04000700;
        arg0->swoop_target_y = ((CrowSwoopPeckGameState *)g_game_state)->player_ground_y - ((((CrowSwoopPeckGameState *)g_game_state)->event_flags >= 0) ? 0xB40 : 0xA8C);
        if (arg0->swoop_target_y - arg0->pos_y < 0) {
            arg0->next_step = 0;
        } else {
            arg0->next_step = 1;
        }
        arg0->vel_x = 0;
        arg0->vel_y = 0;
        arg0->vel_z = 0;
        arg0->rot_x = 0;
        arg0->rot_z = 0;
        arg0->action_timer = 0;
        arg0->step = 1;
    case CROW_STEP_RUN:
        if (--arg0->action_timer == 0xFF) {
            sndmgr_queue_actor_sfx(1, arg0);
            arg0->turn_step = 0xE;
        }
        if (arg0->crow_flags & 4) {
            actor_turn_toward_xz(arg0, ((CrowSwoopPeckGameState *)g_game_state)->player_pos_x, ((CrowSwoopPeckGameState *)g_game_state)->player_pos_z, 0x60);
            if (arg0->vel_x < 0x12C) {
                arg0->vel_x += 4;
            }
        } else {
            actor_turn_toward_xz(arg0, ((CrowSwoopPeckGameState *)g_game_state)->player_pos_x, ((CrowSwoopPeckGameState *)g_game_state)->player_pos_z, 0x180);
            if (arg0->vel_x < 0x12C) {
                arg0->vel_x += 0xC;
            }
        }
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        d = arg0->swoop_target_y - arg0->pos_y;
        if (d < -0x3C || d > 0x3C) {
            if (d < -0x3C) {
                arg0->pos_y -= 0x3C;
            } else if (d > 0x3C) {
                arg0->pos_y += 0x3C;
            }
        }
        if (arg0->dist_to_player < 0x384U) {
            crow_set_collision_radius((CrowActor *)arg0, 0x64);
        }
        if (arg0->dist_to_player < 0x28AU) {
            d = arg0->swoop_target_y;
            if (d - arg0->pos_y > -100 && d - arg0->pos_y < 100) {
                crow_set_substate((CrowActor *)arg0, 0xE);
            }
        } else {
            actor_apply_local_vel_yz(arg0, 0, 0);
        }
        break;
    }
}

void crow_peck_attack_check(CrowActor *arg0) {
    crow_check_scatter_flag(arg0);
}

void crow_peck_attack_update(CrowPeckAttackActor *arg0, s32 arg1, s32 arg2) {
    CrowPeckVec3s pos;
    s32 r;

    if (((CrowPeckGameState *)g_game_state)->player_block.player_hp_state <= 0) {
        arg0->peck_state[0] = 0;
    } else {
        arg0->peck_state[0] = 1;
    }

    switch (arg0->step) {
    case CROW_PECK_ATTACH_INIT:
        if (((CrowPeckGameState *)g_game_state)->player_block.player_hp_state < 0) {
            goto case_5;
        }
        arg0->vel_x = 0;
        arg0->vel_y = 0;
        arg0->vel_z = 0;
        arg0->rot_x = 0;
        arg0->rot_z = 0;
        if (arg0->crow_flags & 4) {
            crow_alert_flock(8);
            crow_alert_flock(0x40);
            crow_set_state((CrowActor *)g_player_actor, 5, 0);
            ((CrowPeckGameState *)g_game_state)->player_block.player_grabber_actor = arg0;
            ((CrowPeckGameState *)g_game_state)->player_block.player_grapple_anim_a = arg0->grapple_anim_a;
            ((CrowPeckGameState *)g_game_state)->player_block.player_grapple_anim_b = arg0->grapple_anim_b;
        }
        arg0->pos_y.full = arg0->swoop_target_y;
        actor_turn_toward_xz(arg0, ((CrowPeckGameState *)g_game_state)->player_block.player_pos_x, ((CrowPeckGameState *)g_game_state)->player_block.player_pos_z, 0x800);
        arg0->anim_cmd = 0x05000700;
        arg0->peck_state[1] = 0x64;
        arg0->vel_x = 0x12C;
        arg0->peck_state[2] = 0;
        arg0->step = 1;
    case CROW_PECK_STRIKE:
        if (arg0->crow_flags & 4) {
            pad_rumble_add_small(6, 0);
            pad_rumble_add_large(4, 0x96, 1);
            pos.vx = arg0->pos_x_lo;
            pos.vy = arg0->pos_y.half.lo + 0x1F4;
            pos.vz = arg0->pos_z_lo;
            esp_spawn_basic(0x11000, arg0->rot_y, &k_gte_identity_mtx, &pos);
            if (!(actor_rand_u8() & 3)) {
                crow_spawn_feathers_fx((CrowFeatherFxActor *)arg0, 1);
            }
            sndmgr_queue_actor_sfx(2, arg0);
            r = pl_apply_damage(5, arg0->peck_state[0]);
            if (r == 1) {
                goto case_5;
            }
            if (r == 2) {
                crow_alert_flock(0x80);
                goto case_5;
            }
        } else {
            if (!(actor_rand_u8() & 7)) {
                crow_spawn_feathers_fx((CrowFeatherFxActor *)arg0, 1);
            }
        }
        arg0->peck_state[3] = 4;
        arg0->step = 2;
    case CROW_PECK_HOLD:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        {
            s32 n = actor_check_struggle_input();
            arg0->peck_state[1]--;
            arg0->peck_state[1] -= n * 3;
        }
        if ((s8)arg0->peck_state[1] < 0) {
            goto case_5;
        }
        {
            u8 *p = arg0->peck_state;
            if ((p[3] = arg0->peck_state[3] - 1) == 0xFF) {
                arg0->swoop_target_y = 0x96;
                arg0->peck_state[3] = p[2] = (actor_rand_u8() & 7) + 2;
                arg0->step = 3;
            }
        }
        break;
    case CROW_PECK_RISE:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        {
            s32 n = actor_check_struggle_input();
            arg0->peck_state[1]--;
            arg0->peck_state[1] -= n * 3;
        }
        if ((s8)arg0->peck_state[1] < 0) {
            goto case_5;
        }
        arg0->pos_y.full -= arg0->swoop_target_y;
        arg0->swoop_target_y -= 0xF;
        if (--arg0->peck_state[2] == 0xFF) {
            arg0->step = 4;
        }
        break;
    case CROW_PECK_DIP:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        {
            s32 n = actor_check_struggle_input();
            arg0->peck_state[1]--;
            arg0->peck_state[1] -= n * 3;
        }
        if ((s8)arg0->peck_state[1] < 0) {
            goto case_5;
        }
        arg0->swoop_target_y += 0xF;
        arg0->pos_y.full += arg0->swoop_target_y;
        if (--arg0->peck_state[3] == 0xFF) {
            arg0->anim_cmd = 0x05000700;
            arg0->step = 1;
            arg0->peck_state[2] = 7;
        }
        break;
    case CROW_PECK_RELEASE:
    case_5:
        arg0->roam_timer = actor_rand_u8() & 0x7F;
        arg0->roam_zone_id = blk_path_pick_random_zone();
        crow_set_substate((CrowActor *)arg0, 4);
        if (arg0->crow_flags & 4) {
            crow_set_collision_radius((CrowActor *)arg0, 0x15E);
            crow_alert_flock(0x10);
            ((CrowPeckGameState *)g_game_state)->player_block.player_routine_2 = 3;
        }
        break;
    }
}

s32 crow_damage_dispatch(CrowActor *arg0, s32 arg1, s32 arg2) {
    blk_path_update_enemy_route(arg0, &g_player_pos, 0, 0);
    return ((CrowStateExecFn) (&k_crow_damage_state_tbl)[arg0->routine.s.r1.u])((s32)arg0, arg1, arg2);
}

void crow_damage_fall(CrowDamageFallActor *arg0, s32 arg1, s32 arg2) {
    CrowVec3s sv;
    s32 tmp;

    switch (arg0->step) {
    case CROW_DMG_FALL_INIT:
        sndmgr_queue_actor_sfx(3, arg0);
        arg0->anim_cmd.word = 0x09000700;
        arg0->vel_y = 0;
        arg0->vel_x = 0;
        arg0->sub.wall_cnt = 0;
        arg0->sub.fall_vel_y = 0;
        tmp = (s16)actor_atan2_xz(((CrowDamageFallGameState *)g_game_state)->player_pos_x, ((CrowDamageFallGameState *)g_game_state)->player_pos_z, arg0->pos_x, arg0->pos_z);
        arg0->sub.knock_yaw = tmp - arg0->rot_y;
        ((CrowDamageFallGameState *)g_game_state)->player_actor->vel_x = 0x64;
        if (actor_rand_u8() & 1) {
            arg0->sub.roll_vel = 0xC8;
        } else {
            arg0->sub.roll_vel = -0xC8;
        }
        crow_spawn_blood_fx(arg0);
        crow_spawn_feathers_fx(arg0, (actor_rand_u8() & 1) | 2);
        arg0->sub.feather_cnt_a = 3;
        arg0->sub.feather_cnt_b = 3;
        arg0->step = 1;
    case CROW_DMG_FALL_AIR_ANIM:
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200) != 0) {
            arg0->step = 2;
        }
    case CROW_DMG_FALL_DROP:
        {
            CrowDamageSubState *p = &arg0->sub;
            s8 t;
            t = arg0->sub.feather_cnt_a - 1;
            p->feather_cnt_a = t;
            if ((t & 0xFF) == 0xFF) {
                crow_spawn_feathers_fx((CrowFeatherFxActor *)arg0, 1);
            }
            t = arg0->sub.feather_cnt_b - 1;
            p->feather_cnt_b = t;
            if ((t & 0xFF) == 0xFF) {
                crow_spawn_feathers_fx((CrowFeatherFxActor *)arg0, 1);
            }
        }
        arg0->sub.fall_vel_y += 0x14;
        arg0->pos_y += arg0->sub.fall_vel_y;
        actor_apply_local_vel_xz(((CrowDamageFallGameState *)g_game_state)->player_actor, arg0->sub.knock_yaw);
        if (arg0->sub.roll_vel < 0) {
            if (arg0->rot_z >= -0x7FF) {
                arg0->rot_z += arg0->sub.roll_vel;
            }
        } else {
            if (arg0->rot_z < 0x800) {
                arg0->rot_z += arg0->sub.roll_vel;
            }
        }
        sv.x = arg0->pos_x;
        sv.y = arg0->pos_y;
        sv.z = arg0->pos_z;
        tmp = arg0->ground_y - 0xFA;
        if (tmp < arg0->pos_y) {
            sndmgr_queue_actor_sfx(5, arg0);
            arg0->pos_y = tmp;
            arg0->anim_cmd.word = 0x0B000700;
            arg0->sub.feather_cnt_a = actor_rand_u8() & 0xF;
            arg0->rot_z = 0;
            if (arg0->hp < 0) {
                arg0->sub.feather_cnt_a = 0xB;
                actor_set_defeated_flag(arg0);
                arg0->step = 5;
            } else {
                arg0->step = 3;
            }
        }
        break;
    case CROW_DMG_FALL_GROUND_DAZE:
        if (--arg0->sub.feather_cnt_a == 0xFF) {
            arg0->step = 4;
        }
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        arg0->anim_cmd.b.frame--;
        break;
    case CROW_DMG_FALL_RECOVER:
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200) != 0) {
            if (actor_calc_turn_step_xz(arg0, arg0->target_x, arg0->target_z, 0x400) != 0) {
                crow_set_state((CrowActor *)arg0, 1, 9);
            } else {
                arg0->phase_timer = actor_rand_u8() & 0xF;
                crow_set_state((CrowActor *)arg0, 1, 0);
            }
        }
        break;
    case CROW_DMG_FALL_DIE:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        if (--arg0->sub.feather_cnt_a == 0xFF) {
            crow_set_state((CrowActor *)arg0, 7, 0);
        }
        break;
    }
}

void crow_die_gib_burst(CrowGibBurstActor *arg0) {
    s32 pad[2];
    s32 ang;
    u32 r;

    arg0->vel_y = 0;
    ang = actor_atan2_xz(((CrowGibBurstGameState *)g_game_state)->player_pos_x_lo, ((CrowGibBurstGameState *)g_game_state)->player_pos_z_lo, arg0->pos_x_lo, arg0->pos_z_lo);
    r = (u8)actor_rand_u8();
    crow_detach_part_gib((CrowPart *)&arg0->parts[0], ang);
    if (r & 1) {
        crow_detach_part_gib((CrowPart *)&arg0->parts[1], ang);
        crow_detach_part_gib((CrowPart *)&arg0->parts[2], ang);
    } else {
        crow_scatter_part_gib((CrowPart *)&arg0->parts[1], ang);
        crow_scatter_part_gib((CrowPart *)&arg0->parts[2], ang);
    }
    if (r & 2) {
        crow_detach_part_gib((CrowPart *)&arg0->parts[3], ang);
        crow_detach_part_gib((CrowPart *)&arg0->parts[4], ang);
        crow_detach_part_gib((CrowPart *)&arg0->parts[5], ang);
    } else {
        crow_scatter_part_gib((CrowPart *)&arg0->parts[3], ang);
        crow_scatter_part_gib((CrowPart *)&arg0->parts[4], ang);
        crow_scatter_part_gib((CrowPart *)&arg0->parts[5], ang);
    }
    if (r & 4) {
        crow_detach_part_gib((CrowPart *)&arg0->parts[6], ang);
        crow_detach_part_gib((CrowPart *)&arg0->parts[7], ang);
        crow_detach_part_gib((CrowPart *)&arg0->parts[8], ang);
    } else {
        crow_scatter_part_gib((CrowPart *)&arg0->parts[6], ang);
        crow_scatter_part_gib((CrowPart *)&arg0->parts[7], ang);
        crow_scatter_part_gib((CrowPart *)&arg0->parts[8], ang);
    }
    crow_detach_part_gib((CrowPart *)&arg0->parts[9], ang);
    crow_detach_part_gib((CrowPart *)&arg0->parts[10], ang);
    if (r & 8) {
        crow_detach_part_gib((CrowPart *)&arg0->parts[11], ang);
    } else {
        crow_scatter_part_gib((CrowPart *)&arg0->parts[11], ang);
    }
    if (r & 0x10) {
        crow_detach_part_gib((CrowPart *)&arg0->parts[12], ang);
    } else {
        crow_scatter_part_gib((CrowPart *)&arg0->parts[12], ang);
    }
    crow_spawn_blood_fx((CrowBloodFxActor *)arg0);
    crow_spawn_blood_fx((CrowBloodFxActor *)arg0);
    crow_spawn_blood_fx((CrowBloodFxActor *)arg0);
    crow_spawn_feathers_fx((CrowFeatherFxActor *)arg0, (actor_rand_u8() & 3) | 8);
    actor_set_defeated_flag(arg0);
    crow_set_state((CrowActor *)arg0, 7, 1);
}

void crow_detach_part_gib(CrowPart *arg0, s32 arg1) {
    if (((CrowDetachGibGameState *)g_game_state)->gore_config_flg & 8) {
        arg0->flags |= 0x4A;
    } else {
        arg0->flags = 0;
    }
    arg0->spring_vel_x = 0x320;
    arg0->spring_vel_y = 0xA;
    arg0->spring_rot_x = (s16) arg1;
    arg0->spring_limit_x = 0;
    arg0->spring_rot_y = 0;
    arg0->spring_gravity = -0x64;
    arg0->tint_rgb = 0x101040;
}

void crow_scatter_part_gib(CrowPart *arg0, s32 arg1) {
    if (((CrowScatterGibGameState *)g_game_state)->gore_config_flg & 8) {
        arg0->flags |= 0x1062;
    } else {
        arg0->flags = 0;
    }
    arg0->scatter_yaw = (s16) (arg1 + ((actor_rand_u8() & 0xFF) * 4));
    arg0->gib_angle = 0;
    arg0->scatter_vel_y = (s16) ((actor_rand_u8() & 0x7F) + 0x64);
    arg0->scatter_pitch = 0;
    arg0->bounce_timer = 0x14;
    arg0->scatter_vel_z = 0;
    arg0->scatter_spin = (s16) ((actor_rand_u8() & 0xFF) * 0x10);
    arg0->scatter_roll = 0;
}

void crow_die_spiral_fall(CrowSpiralFallActor *arg0, s32 arg1, s32 arg2) {
    s32 pad[2];
    s32 y;

    switch (arg0->step) {
    case CROW_SPIRAL_INIT:
        actor_set_defeated_flag(arg0);
        sndmgr_queue_actor_sfx(3, arg0);
        crow_set_collision_radius((CrowActor *)arg0, 0x64);
        arg0->hp = -1;
        crow_spawn_blood_fx((CrowBloodFxActor *)arg0);
        crow_spawn_feathers_fx((CrowFeatherFxActor *)arg0, (actor_rand_u8() & 3) + 3);
        arg0->anim_cmd.w = 0x09000700;
        arg0->step = 1;
        arg0->vel_x >>= 1;
        arg0->vel_z >>= 1;
    case CROW_SPIRAL_AIR_ANIM:
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200) != 0) {
            arg0->step = 2;
        }
    case CROW_SPIRAL_DROP:
        arg0->pos_x += arg0->vel_x;
        arg0->pos_y += arg0->vel_y;
        arg0->pos_z += arg0->vel_z;
        arg0->vel_y += 0x14;
        y = arg0->ground_y - 0xFA;
        if (y < arg0->pos_y) {
            arg0->action_timer = 8;
            arg0->pos_y = y;
            arg0->rot_z = 0;
            arg0->step = 3;
        }
        if (arg0->move_flags & 1) {
            if (arg0->flags & 0x4000) {
                arg0->rot_x = ((actor_rand_u8() & 1) << 11) + 0x400;
                arg0->rot_y = (actor_rand_u8() & 0xFF) * 0x10;
                arg0->rot_z = 0;
            } else {
                arg0->rot_z = ((actor_rand_u8() & 1) << 11) + 0x400;
                arg0->rot_x = (actor_rand_u8() & 0xFF) * 0x10;
                arg0->rot_y = 0;
            }
            arg0->anim_cmd.w = 0x04000000;
            arg0->anim_cmd.b.b1 = 3;
            skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
            crow_set_state((CrowActor *)arg0, 7, 2);
        }
        break;
    case CROW_SPIRAL_SLIDE:
        arg0->pos_x += arg0->vel_x;
        arg0->pos_z += arg0->vel_z;
        arg0->vel_x >>= 1;
        arg0->vel_z >>= 1;
        if (--arg0->action_timer == 0xFF) {
            arg0->anim_cmd.w = 0x0B000700;
            arg0->action_timer = 0xB;
            arg0->step = 4;
        }
        break;
    case CROW_SPIRAL_SETTLE:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        if (--arg0->action_timer == 0xFF) {
            crow_set_state((CrowActor *)arg0, 7, 0);
        }
        break;
    case CROW_SPIRAL_DONE:
        break;
    }
}

void crow_die_blast_throw(CrowBlastThrowActor *arg0, s32 arg1, s32 arg2) {
    s32 pad[2];
    s32 y;

    switch (arg0->step) {
    case CROW_BLAST_INIT:
        actor_set_defeated_flag(arg0);
        sndmgr_queue_actor_sfx(3, arg0);
        crow_set_collision_radius((CrowActor *)arg0, 0xA);
        arg0->hp = -1;
        crow_spawn_blood_fx((CrowBloodFxActor *)arg0);
        crow_spawn_feathers_fx((CrowFeatherFxActor *)arg0, (actor_rand_u8() & 3) + 5);
        {
            u16 ang = ((CrowBlastThrowGameState *)g_game_state)->player_rot_y;
            arg0->vel_x = 0x258;
            arg0->anim_cmd = 0x09000700;
            arg0->step = 1;
            arg0->rot_y = ang;
        }
    case CROW_BLAST_LAUNCH_ANIM:
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200) != 0) {
            arg0->step = 2;
        }
    case CROW_BLAST_FLY:
        actor_apply_local_vel_xz(arg0, 0);
        arg0->pos_y += arg0->vel_y;
        arg0->vel_y += 0x14;
        y = arg0->ground_y - 0xFA;
        if (y < arg0->pos_y) {
            sndmgr_queue_actor_sfx(5, arg0);
            arg0->action_timer = 0x10;
            arg0->pos_y = y;
            arg0->vel_y = 0;
            arg0->step = 3;
        }
        if (arg0->move_flags & 1) {
            sndmgr_queue_actor_sfx(3, arg0);
            crow_spawn_blood_fx(arg0);
            arg0->vel_x = 0x14;
            arg0->vel_y = 0;
            arg0->step = 4;
            arg0->rot_y += 0x800;
        }
        break;
    case CROW_BLAST_SLIDE:
        actor_apply_local_vel_xz(arg0, 0);
        arg0->vel_x >>= 1;
        if (--arg0->action_timer == 0xFF) {
            crow_set_state((CrowActor *)arg0, 7, 3);
        }
        break;
    case CROW_BLAST_WALL_DROP:
        arg0->pos_y += arg0->vel_y;
        arg0->vel_y += 0x14;
        actor_apply_local_vel_xz(arg0, 0);
        y = arg0->ground_y - 0xFA;
        if (y < arg0->pos_y) {
            crow_set_collision_radius((CrowActor *)arg0, 0x15E);
            sndmgr_queue_actor_sfx(5, arg0);
            arg0->pos_y = y;
            arg0->vel_y = 0;
            crow_set_state((CrowActor *)arg0, 7, 3);
        }
        break;
    }
}

void crow_unused_stub(void) {
}

s32 crow_event_dispatch(CrowActor *arg0, s32 arg1, s32 arg2) {
    blk_path_update_enemy_route(arg0, &g_player_pos, 0, 0);
    return ((CrowStateExecFn) (&k_crow_event_state_tbl)[arg0->routine.s.r1.u])((s32)arg0, arg1, arg2);
}

void crow_event_wait_trigger(CrowActor *arg0, s32 arg1, s32 arg2) {
    crow_perch_update((CrowPerchActor *)arg0, arg1, arg2);
    switch (arg0->routine.s.lo.b.r3) {
    case CROW_EV_WAIT_SILENT_INIT:
        arg0->sub.f.crow_flags |= 0x20;
        arg0->routine.s.lo.b.r3++;
    case CROW_EV_WAIT_SILENT_POLL:
        if (arg0->event_flags.u & 1) {
            arg0->event_flags.u = 0U;
            crow_set_state(arg0, 1, 1);
        }
        break;
    case CROW_EV_WAIT_NOISE_INIT:
        arg0->sub.f.crow_flags &= 0xFFDF;
        arg0->routine.s.lo.b.r3++;
    case CROW_EV_WAIT_NOISE_POLL:
        if ((arg0->event_flags.u & 1) || (((CrowEventWaitGameState *)g_game_state)->player_action_flg & 1)) {
            arg0->event_flags.u = 0U;
            crow_set_state(arg0, 1, 1);
        }
        break;
    }
}

void crow_event_window_crash(CrowActor *arg0, s32 arg1, s32 arg2) {
    u8 temp_v0;
    u8 temp_v0_2;
    u8 temp_v1;

    temp_v1 = arg0->routine.s.lo.b.r2;
    switch (temp_v1) {
    case CROW_EV_WINDOW_WAIT:
        if (arg0->event_flags.u & 2) {
            arg0->event_flags.u = 0U;
            crow_set_collision_radius(arg0, 0x32);
            arg0->anim_cmd.word = 0x04000700;
            arg0->vel_x.s = 0x12C;
            arg0->vel_y = -0x14;
            arg0->sub.f.action_timer.u = 3U;
            arg0->routine.s.lo.b.r2 = 1U;
            sndmgr_queue_actor_sfx(1, arg0);
            return;
        }
        return;
    case CROW_EV_WINDOW_ENTRY:
        actor_turn_toward_xz(arg0, -0x30D4, -0x3234, 0x60);
        actor_apply_local_vel_yz(arg0, 0, 0);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        temp_v0 = arg0->sub.f.action_timer.u - 1;
        arg0->sub.f.action_timer.u = temp_v0;
        if (temp_v0 == 0xFF) {
            sndmgr_queue_actor_sfx(1, arg0);
            arg0->sub.f.action_timer.u = 0x3CU;
            arg0->sub.f.turn_step.s = 5;
            arg0->routine.s.lo.b.r2 = 2U;
            return;
        }
        break;
    case CROW_EV_WINDOW_FLY_ROOM:
        actor_turn_toward_xz(arg0, -0xF4F, -0x3000, 0x60);
        actor_apply_local_vel_yz(arg0, 0, 0);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        temp_v0_2 = arg0->sub.f.action_timer.u - 1;
        arg0->sub.f.action_timer.u = temp_v0_2;
        if (temp_v0_2 == 0xFF) {
            arg0->sub.f.roam_timer.u = 0xFF;
            arg0->sub.f.roam_zone_id = 0;
            crow_set_collision_radius(arg0, 0x15E);
            crow_set_state(arg0, 1, 4);
        }
        break;
    }
}

void crow_event_fly_in(CrowActor *arg0, s32 arg1, s32 arg2) {
    u8 temp_v1;
    u8 temp_v1_2;

    temp_v1 = arg0->routine.s.lo.b.r2;
    switch (temp_v1) {
    case CROW_EV_FLYIN_HIDE:
        arg0->routine.s.lo.b.r2 = 1U;
        arg0->flags |= 0x80008;
        arg0->attr.flags = (u16) (arg0->attr.flags | 0x4000);
    case CROW_EV_FLYIN_WAIT:
        if (arg0->event_flags.u & 4) {
            arg0->anim_cmd.word = 0x04000700;
            arg0->vel_x.u = 0x12CU;
            arg0->sub.f.action_timer.u = 6U;
            arg0->routine.s.lo.b.r2 = 2U;
            arg0->event_flags.u = 0U;
            arg0->vel_y = 0;
            arg0->flags &= 0xFFF7FFFF;
            arg0->attr.flags = (u16) (arg0->attr.flags & 0xBFFF);
            return;
        }
        return;
    case CROW_EV_FLYIN_GLIDE:
        actor_apply_local_vel_yz(arg0, 0, 0);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        arg0->vel_x.u = (u16) (arg0->vel_x.u - 0xA);
        temp_v1_2 = arg0->sub.f.action_timer.u - 1;
        arg0->sub.f.action_timer.u = temp_v1_2;
        if (temp_v1_2 == 0xFF) {
            arg0->flags &= ~8;
            crow_set_state(arg0, 1, 4);
        }
        break;
    }
}

void crow_dead_dispatch(CrowActor *arg0) {
    ((CrowVoidFn) (&k_crow_dead_state_tbl)[arg0->routine.s.r1.u])();
}

void crow_dead_corpse_bleed(CrowDeadBleedActor *arg0, s32 arg1, s32 arg2) {
    s32 var_v1;
    u8 temp_v0_2;
    s32 temp_v0_3;
    u8 temp_v1;
    CrowShadowSlot *temp_v1_2;
    CrowShadowSlot *temp_v1_3;

    temp_v1 = arg0->step;
    switch (temp_v1) {
    case CROW_CORPSE_BLEED_INIT:
        arg0->invuln_timer = 0x80;
        arg0->anim_cmd.word = 0x0B000700;
        arg0->flags |= 2;
        arg0->action_timer = (actor_rand_u8() & 0x1F) + 0x19;
        arg0->phase_timer.h = arg0->action_timer;
        shadow_set_slot_color(arg0->shadow_slot, ((CrowBloodColorGameState *)g_game_state)->blood_color);
        arg0->shadow_slot->radius.half.radius_x = 0x190U;
        arg0->shadow_slot->radius.half.radius_z = 0x190U;
        arg0->sub_timer = 0x3C;
        arg0->step = 1U;

    case CROW_CORPSE_BLEED_WAIT:
        temp_v0_2 = arg0->action_timer - 1;
        arg0->action_timer = temp_v0_2;
        if (temp_v0_2 == 0xFF) {
            if (arg0->phase_timer.h >= 0x5B) {
                arg0->anim_cmd.bytes.frame = 0xBU;
                arg0->action_timer = 6;
            } else {
                if (actor_rand_u8() & 1) {
                    arg0->anim_cmd.bytes.frame = 0U;
                    arg0->action_timer = 0xC;
                } else {
                    arg0->anim_cmd.bytes.frame = 0xBU;
                    arg0->action_timer = 7;
                }
            }
            arg0->step = 2U;
        }
        if (arg0->sub_timer != 0) {
            temp_v1_2 = arg0->shadow_slot;
            arg0->sub_timer -= 1;
            temp_v1_2->radius.half.radius_x += 0xA;
            temp_v1_3 = arg0->shadow_slot;
            temp_v1_3->radius.half.radius_z += 0xA;
            return;
        }
        return;
    case CROW_CORPSE_BLEED_TWITCH:
        var_v1 = 1;
        if (arg0->phase_timer.h >= 0x5B) {
            temp_v0_3 = arg0->turn_step + 1;
            arg0->turn_step = temp_v0_3;
            var_v1 = ((temp_v0_3 & var_v1) == 0);
        }
        if (var_v1 != 0) {
            if ((arg0->anim_cmd.bytes.frame == 0) && (actor_rand_u8() & 1)) {
                if (arg0->phase_timer.h < 0x5A) {
                    sndmgr_queue_actor_sfx(3, arg0);
                }
            }
            skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
            arg0->action_timer -= 1;
        }
        if (arg0->action_timer == 0) {
            s32 r = (actor_rand_u8() & 0xF) + 0xA;
            arg0->phase_timer.h += r;
            if (arg0->phase_timer.h >= 0x97) {
                arg0->step = 3U;
                return;
            }
            arg0->step = 1U;
            arg0->action_timer = arg0->phase_timer.bytes.lo;
        }
        break;
    }
}

void crow_dead_gibbed(CrowActor *arg0) {
    if (arg0->routine.s.lo.b.r2 == 0) {
        arg0->invuln_timer = 0x80;
        arg0->flags |= 2;
        arg0->shadow_slot->flags = 0;
        arg0->routine.s.lo.b.r2 = 1U;
    }
}

void crow_dead_flutter(CrowDeadFlutterActor *arg0, s32 arg1, s32 arg2) {
    s32 y;

    switch (arg0->step) {
    case CROW_FLUTTER_INIT:
        arg0->invuln_timer = 0x80;
        arg0->step = 1;
        arg0->flags |= 2;
        arg0->action_timer = (actor_rand_u8() & 0x1F) + 0x19;
        arg0->phase_timer.h = arg0->action_timer;
        arg0->shadow_slot->flags = 0;
        arg0->sub_timer = 0x3C;
        arg0->step = 1;
    case CROW_FLUTTER_WAIT:
        if (--arg0->action_timer == 0xFF) {
            arg0->anim_cmd.w = 0x04000700;
            if (arg0->phase_timer.h >= 0x79) {
                arg0->action_timer = ((actor_rand_u8() & 1) * 5) + 10;
            } else {
                arg0->action_timer = ((actor_rand_u8() & 7) * 5) + 5;
            }
            arg0->step = 2;
        }
        break;
    case CROW_FLUTTER_FLAP:
        y = 1;
        if (arg0->phase_timer.h >= 0x65) {
            if (++arg0->turn_step & 1) {
                y = 0;
            }
        }
        if (y != 0) {
            skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
            if (arg0->phase_timer.h < 0x64) {
                arg0->anim_cmd.b.b1++;
            }
            arg0->action_timer--;
        }
        if (arg0->action_timer == 0) {
            s32 r = (actor_rand_u8() & 0xF) + 10;
            arg0->phase_timer.h += r;
            if (arg0->phase_timer.h >= 0x97) {
                arg0->vel_y = 0;
                arg0->step = 3;
            } else {
                arg0->step = 1;
                arg0->action_timer = arg0->phase_timer.b.b1;
            }
        }
        break;
    case CROW_FLUTTER_FALL:
        arg0->pos_y += arg0->vel_y;
        arg0->vel_y += 0x14;
        y = arg0->ground_y - 0xFA;
        if (y < arg0->pos_y) {
            crow_set_collision_radius((CrowActor *)arg0, 0x15E);
            sndmgr_queue_actor_sfx(5, arg0);
            arg0->anim_cmd.w = 0x0B000700;
            arg0->action_timer = 0xB;
            arg0->rot_z = 0;
            arg0->rot_x = 0;
            arg0->pos_y = y;
            arg0->step = 4;
        }
        break;
    case CROW_FLUTTER_SETTLE:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        if (--arg0->action_timer == 0xFF) {
            arg0->step = 5;
        }
        break;
    case CROW_FLUTTER_DONE:
        break;
    }
}

void crow_dead_pool_only(CrowDeadBleedActor *arg0, s32 arg1, s32 arg2) {
    switch (arg0->step) {
    case CROW_POOL_INIT:
        arg0->invuln_timer = 0x80;
        arg0->anim_cmd.word = 0x0B000700;
        arg0->flags |= 2;
        shadow_set_slot_color(arg0->shadow_slot, ((CrowBloodColorGameState *)g_game_state)->blood_color);
        arg0->shadow_slot->radius.half.radius_x = 0x190U;
        arg0->shadow_slot->radius.half.radius_z = 0x190U;
        arg0->sub_timer = 0x3C;
        arg0->action_timer = 0xBU;
        arg0->step = 1U;
    case CROW_POOL_GROW:
        if (arg0->action_timer != 0) {
            arg0->action_timer--;
            skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        }
        if (arg0->sub_timer != 0) {
            arg0->sub_timer--;
            arg0->shadow_slot->radius.half.radius_x += 0xA;
            arg0->shadow_slot->radius.half.radius_z += 0xA;
        } else {
            arg0->step = 2U;
        }
        break;
    case CROW_POOL_DONE:
        break;
    }
}

void crow_sync_perch_pos(CrowPerchSyncActor *arg0) {
    MATRIX mat;
    MATRIX *m = &arg0->actor_mtx;
    CrowPartMtx *parts = arg0->parts;

    gte_rot_matrix_yxz(&arg0->rot_x, m);
    gte_comp_matrix_asm(m, &parts[0].local_mtx, &mat);
    gte_comp_matrix_asm(&mat, &parts[11].local_mtx, &mat);
    arg0->actor_mtx.t[0] -= mat.t[0] - parts[11].world_mtx.t[0];
    arg0->actor_mtx.t[2] -= mat.t[2] - parts[11].world_mtx.t[2];
}

void crow_set_state(CrowActor *arg0, s8 arg1, s8 arg2) {
    arg0->routine.s.r0.s = arg1;
    arg0->routine.s.r1.s = arg2;
    arg0->routine.s.lo.pair = 0;
}

void crow_set_substate(CrowActor *arg0, s8 arg1) {
    arg0->routine.s.r1.s = arg1;
    arg0->routine.s.lo.pair = 0;
}

void crow_check_wall_avoid(CrowActor *arg0) {
    SVECTOR sv;
    s32 temp_v1;
    s32 temp_v1_2;
    u32 temp_s1;

    temp_s1 = arg0->rot_y.u & 0xFFF;
    if (arg0->move_flags & 1) {
        if (arg0->sub.f.wall_hit_cnt.u == 0) {
            if (arg0->vel_x.s >= 0xE7) {
                sv.vx = arg0->pos_x.half.lo.s;
                sv.vy = arg0->pos_y.half.lo.s;
                sv.vz = arg0->pos_z.half.lo.s;
                temp_v1 = sca_get_box_edge_dir(&sv, arg0->wall_hit_box) & 0xFFFF;
                if (temp_v1 == 2) {
                    if ((u32) (temp_s1 - 0x80) >= 0xF01U) {
                        crow_set_substate(arg0, 0xA);
                    }
                } else {
                    temp_v1_2 = temp_v1 << 0xA;
                    if (((u32) ((temp_v1_2 + 0x780) & 0xFFF) < temp_s1) && (temp_s1 < (u32) ((temp_v1_2 + 0x880) & 0xFFF))) {
                        crow_set_substate(arg0, 0xA);
                    }
                }
            }
        }
        if (arg0->sub.f.wall_hit_cnt.u >= 0xBU) {
            if ((actor_rand_u8() & 0x7F) == 0) {
                crow_set_substate(arg0, 7);
            } else {
                crow_set_substate(arg0, 8);
            }
        }
        if (arg0->vel_x.s >= 0x65) {
            arg0->vel_x.s -= 4;
        }
        arg0->sub.f.wall_hit_cnt.u += 1;
        return;
    }
    arg0->sub.f.wall_hit_cnt.u = 0U;
}

void crow_check_attack_trigger(CrowAttackTriggerActor *arg0) {
    if (((CrowAttackTriggerGameState *)g_game_state)->player_hp_state < 0) {
        return;
    }
    if ((arg0->flock_word.w & 0xA) == 0xA) {
        crow_set_substate((CrowActor *)arg0, 0xD);
        arg0->attack_cooldown = 0;
        arg0->flock_word.h.h2 &= ~0x48;
        return;
    }
    if (arg0->attack_cooldown != 0) {
        arg0->attack_cooldown--;
        return;
    }
    if (arg0->dist_to_player > 0x384U && arg0->dist_to_player < 0x1C20U &&
        !(((CrowAttackTriggerGameState *)g_game_state)->flock_attack_lock & 1) && (arg0->flock_word.h.h2 & 2) &&
        actor_calc_turn_step_xz(arg0, ((CrowAttackTriggerGameState *)g_game_state)->player_pos_x, ((CrowAttackTriggerGameState *)g_game_state)->player_pos_z, 0x100) == 0) {
        ((CrowAttackTriggerGameState *)g_game_state)->flock_attack_lock |= 1;
        arg0->flock_word.h.h2 |= 4;
        if (!(actor_rand_u8() & 0xF)) {
            crow_set_substate((CrowActor *)arg0, 0xB);
        } else {
            crow_set_substate((CrowActor *)arg0, 0xD);
        }
        return;
    }
    if (arg0->col_slot == 0) {
        if (arg0->player_bump_cnt == 0) {
            if (arg0->vel_x >= 0xE7 && !(((CrowAttackTriggerGameState *)g_game_state)->flock_attack_lock & 1) &&
                actor_calc_turn_step_xz(arg0, ((CrowAttackTriggerGameState *)g_game_state)->player_pos_x, ((CrowAttackTriggerGameState *)g_game_state)->player_pos_z, 0x100) == 0) {
                crow_set_substate((CrowActor *)arg0, 0xC);
            }
        }
        if (arg0->player_bump_cnt >= 0xBU) {
            crow_set_substate((CrowActor *)arg0, 8);
            arg0->roam_timer = actor_rand_u8() & 0x7F;
            arg0->roam_zone_id = blk_path_pick_random_zone();
        }
        if (arg0->vel_x >= 0x65) {
            arg0->vel_x -= 4;
        }
        arg0->player_bump_cnt++;
    } else {
        arg0->player_bump_cnt = 0;
    }
}

void crow_check_scatter_flag(CrowActor *arg0) {
    if (arg0->sub.f.crow_flags & 0x10) {
        crow_set_collision_radius(arg0, 0x15E);
        arg0->sub.f.roam_timer.s = (s8) (actor_rand_u8() & 0x9D);
        arg0->sub.f.roam_zone_id = blk_path_pick_random_zone();
        arg0->sub.f.attack_cooldown = 0x1E;
        crow_set_substate(arg0, 4);
        arg0->sub.f.crow_flags = (u16) (arg0->sub.f.crow_flags & 0xFFA7);
    }
}

void crow_check_player_dead_land(CrowActor *arg0) {
    if (arg0->dist_to_player < 0x708U) {
        crow_set_substate(arg0, 7);
    }
}

void crow_release_attack_lock(CrowActor *arg0) {
    if ((arg0->sub.f.crow_flags & 4) && (u32)(arg0->routine.s.r1.u - 0xB) >= 4U) {
        ((CrowReleaseLockGameState *)g_game_state)->flock_attack_lock &= ~1;
        arg0->sub.f.crow_flags &= ~4;
    }
    if (arg0->sub.f.crow_flags & 0x80) {
        arg0->sub.f.crow_flags &= ~0x80;
        arg0->sub.f.alert_timer = 0x78;
    }
}

void crow_alert_flock(s32 arg0) {
    CrowActor **var_a0;
    CrowActor *temp_v1;
    u16 temp_a1;

    for (var_a0 = g_enemy_ptr_list; var_a0 != ((CrowAlertFlockGameState *)g_game_state)->enemy_ptr_end; var_a0++) {
        temp_v1 = *var_a0;
        if (temp_v1->enemy_id == 0x21) {
            temp_a1 = temp_v1->sub.f.crow_flags;
            if (!(temp_a1 & 4)) {
                temp_v1->sub.f.crow_flags = (u16) (temp_a1 | arg0);
                temp_v1->sub.f.roam_timer.s = 0;
                temp_v1->sub.f.roam_zone_id = 0;
            }
        }
    }
}

void crow_spawn_blood_fx(CrowBloodFxActor *arg0) {
    CrowBloodVec3s vec;

    vec.x = arg0->pos_x_lo + (s8)actor_rand_u8();
    vec.y = arg0->pos_y_lo + (s8)actor_rand_u8();
    vec.z = arg0->pos_z_lo + (s8)actor_rand_u8();
    esp_spawn_basic(0x12800, (actor_rand_u8() & 0xFF) * 0x10, &k_gte_identity_mtx, &vec);
}

void crow_spawn_dust_fx(CrowActor *arg0) {
    u16 sp[3];

    sp[0] = arg0->pos_x.half.lo.u;
    sp[1] = arg0->pos_y.half.lo.u;
    sp[2] = arg0->pos_z.half.lo.u;
    esp_spawn_basic(0x50C00, arg0->rot_y.s, &k_gte_identity_mtx, sp);
}

void crow_spawn_feathers_fx(CrowFeatherFxActor *arg0, s32 arg1) {
    CrowFeatherVec3s vec;
    s32 n = arg1 - 1;

    if (arg1 != 0) {
        do {
            n--;
            vec.x = arg0->pos_x_lo + ((s8)actor_rand_u8() << 2);
            vec.y = arg0->pos_y_lo + ((s8)actor_rand_u8() << 2);
            vec.z = arg0->pos_z_lo + ((s8)actor_rand_u8() << 2);
            esp_spawn_basic(0x0C000800, (actor_rand_u8() & 0xFF) * 0x10, &k_gte_identity_mtx, &vec);
        } while (n != -1);
    }
}

void crow_set_collision_radius(CrowActor *arg0, s16 arg1) {
    arg0->col_width_x = arg1;
    arg0->col_width_z = arg1;
    arg0->col_radius_x = arg1;
    arg0->col_radius_z = arg1;
}

void crow_pl_pecked_dispatch(CrowActor *arg0) {
    ((CrowVoidFn) (&k_crow_pl_pecked_state_tbl)[arg0->routine.s.r1.u])();
}

void crow_pl_pecked_update(CrowActor *arg0, s32 arg1, s32 arg2) {
    u8 temp_v1;

    temp_v1 = arg0->routine.s.lo.b.r2;
    switch (temp_v1) {
    case CROW_PL_PECKED_INIT:
        arg0->anim_cmd.word = 0x700;
        arg0->routine.s.lo.b.r2 = 1U;
    case CROW_PL_PECKED_ENTER:
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200) != 0) {
            arg0->anim_cmd.word = 0x01000700;
            arg0->routine.s.lo.b.r2 = 2U;
        }
        break;
    case CROW_PL_PECKED_LOOP:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        break;
    case CROW_PL_PECKED_RELEASE_INIT:
        if (((CrowPlayerPeckedGameState *)g_game_state)->player_hp_state < 0) {
            ((CrowPlayerPeckedGameState *)g_game_state)->player_routine_0 = 3;
            ((CrowPlayerPeckedGameState *)g_game_state)->player_routine_1 = 0;
            ((CrowPlayerPeckedGameState *)g_game_state)->player_routine_2 = 0;
            ((CrowPlayerPeckedGameState *)g_game_state)->player_routine_3 = 0;
            return;
        }
        arg0->anim_cmd.word = 0x02000700;
        arg0->routine.s.lo.b.r2 = 4U;
    case CROW_PL_PECKED_RECOVER:
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200) != 0) {
            arg0->anim_cmd.word = 0x01000700;
            crow_set_state((CrowActor *)g_player_actor, 1, 0);
        }
        break;
    case CROW_PL_PECKED_DONE:
        break;
    }
}

void crow_noop_a(void) {
}

void crow_noop_b(void) {
}

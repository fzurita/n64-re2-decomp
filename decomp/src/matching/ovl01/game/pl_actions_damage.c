/* Merged Pure-C TU: ovl01/game/ovl01_mod_128 (3 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
} SVECTOR;
typedef struct {
    u8 pad0[0x19A5C];
    u32 f19A5C;
    u8 pad19A60[0x1A];
    u16 f19A7A;
} S_c76b0;
typedef struct {
    u8 pad0[0x1060];
    u8 f1060[0x18];
    s32 f1078;
    u8 pad107C[0x44C];
    u8 f14C8[0x18];
    s32 f14E0;
} Sub57c54;
typedef struct {
    u8 pad0[6];
    u8 f6;
    u8 pad7[0x5F];
    s16 f66;
    u8 pad68[0x140];
    s16 f1A8;
    u8 pad1AA[0x36];
    s32 f1E0;
    s16 f1E4;
    u8 pad1E6[2];
    s32 f1E8;
    u8 pad1EC;
    s8 f1ED;
    u8 pad1EE[0x26];
    u32 *f214;
    u8 pad218[4];
    s32 f21C;
    s32 f220;
    u8 pad224[0x10];
    Sub57c54 *f234;
} Obj57c54;
typedef struct {
    u8 pad0[0x1E9];
    u8 f1E9;
} Obj57c54_b;
typedef struct {
    u8 pad0[0x19A5C];
    u32 f19A5C;
    s32 f19A60;
} S_800c76b0;
typedef struct {
    u8 f0;
    u8 pad1[0x43];
    s32 f44;
} S_80131780;
typedef struct {
    u8 pad0[4];
    union {
        s32 w;
        u8 b[4];
    } f4;
    u8 pad8[0x1D8];
    s32 f1E0;
    s32 f1E4;
    s32 f1E8;
} WorkObj;
typedef struct {
    s16 x, y, z, pad;
} SVec4;
typedef struct {
    u8 pad0[0x14];
    void *f14;
} Sub208;
typedef struct {
    u8 pad0[0x4C];
    s32 x, y, z;
} Part234;
typedef struct {
    u32 f0;
    union {
        s32 w;
        struct {
            u8 b4, b5, f6, b7;
        } s;
    } f4;
    u8 pad8[0xC];
    u8 mat14[0x18E];
    u8 f1A2;
    u8 pad1A3[0x45];
    union {
        s32 w;
        u8 b[4];
    } f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    union {
        s16 h;
        struct {
            u8 hi;
            u8 lo;
        } b;
    } f1F6;
    u8 pad1F8[0xE];
    s8 f206;
    u8 pad207;
    Sub208 *f208;
    u8 pad20C[8];
    s32 *f214;
    u8 pad218[4];
    s32 f21C;
    s32 f220;
    u8 pad224[8];
    s32 f22C;
    s32 f230;
    Part234 *f234;
    u8 pad238[0x37];
    u8 f26F;
    u8 pad270[0x3E];
    u16 f2AE;
} Obj57;
typedef struct {
    u8 pad0[0x19A5C];
    u32 f19A5C;
    u8 pad19A60[0x1A];
    u16 f19A7A;
} GlobalC76B0;
typedef struct {
    s32 x, y, z;
} Vec3i;
typedef struct {
    s32 f_0x0;
    u8 pad_04;
    s8 f_0x5;
    u8 f_0x6;
    u8 f_0x7;
    u8 f_0x8;
    u8 f_0x9;
    u8 pad_0A[0x22];
    s32 f_0x2C;
    u8 pad_30[0x36];
    u16 f_0x66;
    u8 pad_68[0x13A];
    u8 f_0x1A2;
    u8 pad_1A3[5];
    s16 f_0x1A8;
    u8 pad_1AA[0x36];
    s16 f_0x1E0;
    u8 pad_1E2[6];
    union {
        struct {
            s8 f_1E8;
            u8 f_1E9;
            s8 f_1EA;
            u8 f_1EB;
        } b;
        u32 w;
    } anim;
    u8 pad_1EC[0x28];
    s32 *f_0x214;
    u8 pad_218[4];
    s32 f_0x21C;
    s32 f_0x220;
    u8 pad_224[8];
    s32 f_0x22C;
    s32 f_0x230;
    u8 pad_234[0x2A];
    s16 f_0x25E;
    u8 pad_260[0xF];
    u8 f_0x26F;
    u8 pad_270[0x10];
    s32 f_0x280;
} Obj584DC;
typedef struct {
    u8 pad_0[0x19A5C];
    s32 f_0x19A5C;
    u8 pad_19A60[0x1A];
    u16 f_0x19A7A;
} SysC76B0;
typedef struct {
    u32 f00;
    u8 pad04[1];
    u8 f05;
    u8 f06;
    u8 f07;
    u8 f08;
    u8 f09;
    u8 pad0A[0x1E];
    union {
        s32 l;
        struct {
            u16 h;
            u16 l;
        } w;
    } f28;
    s32 f2C;
    union {
        s32 l;
        struct {
            u16 h;
            u16 l;
        } w;
    } f30;
    u8 pad34[0xF0];
    s32 f124;
    u8 pad128[0xE];
    u16 f136;
    u8 pad138[2];
    u16 f13A;
    u8 pad13C[0x66];
    u8 f1A2;
    u8 pad1A3[5];
    s16 f1A8;
    u8 pad1AA[0xA];
    u16 f1B4;
    u16 f1B6;
    u8 pad1B8[0x28];
    s16 f1E0;
    u8 pad1E2[2];
    s16 f1E4;
    u8 pad1E6[2];
    union {
        u32 w;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    u8 pad1F6[0x11];
    s8 f207;
    u8 pad208[0x24];
    s32 f22C;
    s32 f230;
    u8 pad234[0x2A];
    s16 f25E;
    u8 pad260[0xF];
    u8 f26F;
    u8 pad270[0x10];
    void *f280;
    u8 pad284[0xE4];
} Obj368;
typedef struct {
    u8 pad0[0x19A5C];
    u32 f19A5C;
    u8 pad19A60[0x1A];
    u16 f19A7A;
    u8 pad19A7C[0x74CC];
    Obj368 *f20F48;
} GlobalC76B0_u8;
typedef struct {
    u8 pad0[0x18210];
    s8 f18210;
    s8 f18211;
    u8 pad18212[0x184A];
    u32 f19A5C;
    u8 pad19A60[0x7A2E];
    u8 f2148E;
} S_800c76b0_u1;
typedef struct {
    u8 pad0[6];
    u8 f6;
    u8 pad7[0x21];
    s32 f28[3];
    u8 pad34[0x1B4];
    u8 f1E8;
    u8 f1E9;
    u8 f1EA;
} WorkObj_u1;
typedef struct {
    u8 pad0[4];
    u32 f04;
    u8 f08;
    u8 pad09[0x1F];
    s32 f28[3];
    u8 pad34[0x32];
    u16 f66;
    u8 pad68[0x178];
    s16 f1E0;
    u8 pad1E2[2];
    s16 f1E4;
    u8 pad1E6[2];
    u32 f1E8;
    u8 pad1EC[1];
    s8 f1ED;
    u8 pad1EE[0x26];
    u32 *f214;
    u8 pad218[4];
    s32 f21C;
    s32 f220;
} Obj58e18;
typedef struct {
    u8 pad0[6];
    u8 f06;
    u8 pad07[0x1E2];
    u8 f1E9;
} Obj58e18_b;
typedef struct {
    u8 pad0[0x19A7A];
    u16 f19A7A;
} GlobalC76B0_u2_2;
typedef struct {
    u8 pad0[4];
    u32 f04;
    u8 pad08[0x66 - 8];
    u16 f66;
    u8 pad68[0x1E8 - 0x68];
    u32 f1E8;
    u8 pad1EC[0x1F4 - 0x1EC];
    s16 f1F4;
    u8 pad1F6[0x214 - 0x1F6];
    u32 *f214;
    u8 pad218[4];
    s32 f21C;
    s32 f220;
    u8 pad224[0x26F - 0x224];
    u8 f26F;
} Obj5909c;
typedef struct {
    u8 pad0[0x19A5C];
    u32 f19A5C;
    u8 pad19A60[0x19A7A - 0x19A60];
    u16 f19A7A;
} GlobalC76B0_u2;
typedef struct {
    u8 pad[0x19A5C];
    s32 f19A5C;
} S_800c76b0_u2;
typedef struct {
    u8 pad0[5];
    u8 f5;
    u8 pad1[0x19E];
    s32 f1A4;
    u8 pad2[0x70];
    s32 f218;
} Arg0;
typedef struct {
    s32 f00;
    s32 f04;
    u8 pad08[0x20];
    s32 f28[3];
    u8 pad34[0x1AC];
    s32 f1E0;
    s16 f1E4;
    u8 pad1E6[2];
    s32 f1E8;
    u8 pad1EC[4];
    u16 f1F0;
    u8 pad1F2[0x6A];
    u8 f25C;
    u8 pad25D[0x12];
    u8 f26F;
} Obj593d0;
typedef struct {
    s32 f00;
    u8 pad04;
    u8 f05;
    u8 f06;
    u8 pad07[0x21];
    s32 f28[3];
    u8 pad34[0x1AC];
    s32 f1E0;
    s16 f1E4;
    u8 pad1E6[2];
    s32 f1E8;
    u8 pad1E9[0];
} _Unused;
typedef struct {
    s32 f00;
    s32 f04;
    u8 pad08[0x20];
    s32 f28;
    u8 pad2C[0x178];
    s32 f1A4;
    u8 pad1A8[4];
    s32 f1AC;
    u8 pad1B0[0x30];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    s16 f1E6;
    s32 f1E8;
    u8 pad1EC[6];
    s16 f1F2;
    s16 f1F4;
    u8 pad1F6[0x22];
    s32 f218;
    u8 pad21C[8];
    s32 f224;
    s32 f228;
    u8 pad22C[0x30];
    u8 f25C;
    u8 pad25D[0x12];
    u8 f26F;
} Obj;
typedef struct {
    u32 f00;
    u32 f04;
    u8 pad08[0x20];
    s32 f28[3];
    u8 pad34[0x170];
    s32 f1A4;
    u8 pad1A8[0x38];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    u8 pad1E6[2];
    u32 f1E8;
    u8 pad1EC[6];
    s16 f1F2;
    s16 f1F4;
    u8 pad1F6[0x22];
    s32 f218;
    u8 pad21C[8];
    s32 f224;
    s32 f228;
    u8 pad22C[0x30];
    u8 f25C;
    u8 pad25D[0x12];
    u8 f26F;
} Obj59868;
typedef struct {
    u8 pad0[6];
    u8 f06;
    u8 pad07[0x1E2];
    u8 f1E9;
    u8 f1EA;
} Obj59868_b;
typedef struct {
    u8 pad0[0x19C6A];
    u8 f19C6A;
} GlobalC76B0_u7;
typedef struct {
    u8 pad[0x19A5C];
    s32 f19a5c;
} S59b04;
typedef struct S59c7cObj S59c7cObj;
typedef void (*Fn59c7c)(S59c7cObj *, s32, s32);
typedef struct {
    u8 pad0[8];
    u8 f08;
} S59c7cSub;
struct S59c7cObj {
    u32 f00;
    u8 pad0[0x224 - 4];
    s32 f224;
    s32 f228;
    u8 pad1[0x250 - 0x22C];
    S59c7cSub *f250;
};
typedef struct {
    u8 pad0[0x18298];
    Fn59c7c f18298[64];
    u8 pad1[0x19A5C - 0x18298 - 64 * 4];
    u32 f19a5c;
} S59c7cGlob;
typedef struct S59cecArg {
    s32 f0;
    u8 pad0[0x220];
    s32 f224;
    s32 f228;
    u8 pad1[0x24];
    u8 *f250;
} S59cecArg;
typedef struct {
    u8 pad0[0x18398];
    void (*f18398[64])(S59cecArg *, s32, s32);
    u8 pad1[0x19A5C - 0x18398 - 64 * 4];
    s32 f19a5c;
} S59cec;
typedef struct {
    u8 pad0[0x19A3C];
    u32 f19a3c;
} S59e00C76b0;
typedef struct {
    u8 pad0[0x1F0];
    u16 f1f0;
    s16 f1f2;
    u8 pad1[0x26F - 0x1F4];
    u8 f26f;
} S59e00E1130;
typedef struct {
    u8 pad0[0x1F0];
    u16 f1f0;
    u16 f1f2;
    u8 pad1[0xA];
    s16 f1fe;
} Unk59ed8;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR_u2;
typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
    s32 pad;
} VECTOR;
typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;
typedef struct {
    u8 pad0[4];
    union {
        s32 l;
        struct {
            u16 h;
            u16 l;
        } w;
    } f04;
    union {
        s32 l;
        struct {
            u16 h;
            u16 l;
        } w;
    } f08;
    union {
        s32 l;
        struct {
            u16 h;
            u16 l;
        } w;
    } f0C;
    s32 f10;
    s32 f14;
    s32 f18;
    u8 pad1C[4];
} CamEntry;
typedef struct {
    u8 pad0[0x24];
    CamEntry *f24;
} StageInfo;
typedef struct {
    u8 pad0[0x1827C];
    StageInfo *f1827C;
    u8 pad18280[0x17F6];
    u8 f19A76;
    u8 pad19A77[0x7B85];
    s16 f215FC;
} GlobalC76B0_u15;
typedef struct {
    u8 pad0[0x1AA];
    u16 f1AA;
} Player59F1C;
typedef struct {
    u8 pad0[0x38];
    MATRIX f38;
} WeaponMat;
typedef struct {
    u8 pad0[2];
    s16 f02;
    s16 f04;
    u8 pad6[2];
} WpnOff;

extern s16 k_pl_turn_anim_ids[];
extern u8 g_stat_work_screen_mode;
extern S_80131780 g_gameloop_ctrl;
extern Vec3i g_pl_stairs_target_pos;
extern Obj368 g_omodel_array[];
extern s8 k_analog_stick_deadzone_pos_y;
extern s32 g_analog_stick_mag;
extern s16 k_pl_walk_anim_ids[];
extern void (*k_pl_damage_state_table[])(void *, s32, s32);
extern void (*k_pl_death_state_table[])(void *, s32, s32);
extern MATRIX k_gte_identity_mtx;
extern u8 k_pl_muzzle_flash_wpn_types[];
extern WpnOff k_pl_muzzle_flash_offsets[];

extern void actor_apply_local_vel_yz(Obj57 *, s32, s32);
extern void actor_turn_toward_yaw(Obj57 *, s32, s32);
extern s32 actor_calc_turn_step_yaw(Obj57 *, s32, s32);
extern void gte_apply_matrix_sv_asm(void *, SVec4 *, SVec4 *);
extern s32 col_point_vs_omodel(void *, Obj368 *, u16, s32);
extern void omodel_update_bounds(Obj368 *);
extern s32 sca_query_floor_ceil_y(void *, u16, s32, s32);
extern f32 fmath_rsqrtf(f32);
extern void pad_rumble_reset_all(void);
extern void re2_memset(void *, s32, s32);
extern s32 actor_check_struggle_input(void);
extern s32 shadow_set_slot_color();
extern void gte_vec_normalize(VECTOR *, VECTOR *);
extern void gte_apply_matrix_asm(MATRIX *, SVECTOR_u2 *, VECTOR *);

void pl_anim_turn(Obj57c54 *arg0) {
    extern void esp_spawn_basic(u32, s32, void *, SVECTOR *);

    extern u8 actor_rand_u8(void);
    extern void sndmgr_play_footstep_sfx(s32, s32, Obj57c54 *);
    extern void skelanim_step_euler_keyframe(Obj57c54 *, s32, s32, s32);
    extern S_c76b0 g_game_state;

    SVECTOR sv;
    Sub57c54 *p;
    u32 bits;

    switch (arg0->f6) {
    case 0:
        {
            s32 v = k_pl_turn_anim_ids[arg0->f1ED];
            arg0->f6 = 1;
            arg0->f1E0 = 0;
            arg0->f1E4 = 0;
            arg0->f1E8 = (v << 24) + 0x700;
            g_game_state.f19A5C &= ~0x80;
            g_game_state.f19A5C &= ~0x40;
        }
    case 1:
        skelanim_step_euler_keyframe(arg0, arg0->f21C, arg0->f220, 0x200);
        bits = *arg0->f214;
        if (bits & 0x4000) {
            sndmgr_play_footstep_sfx(0, (((bits & 0x2000) >> 13) * 3) + 4, arg0);
            g_game_state.f19A7A |= 2;
        }
        if (arg0->f1A8 != 0 && (((Obj57c54_b *)arg0)->f1E9 & 1)) {
            p = arg0->f234;
            sv.vx = 0;
            sv.vy = 300;
            sv.vz = 0;
            if (arg0->f1A8 < p->f1078 + 300) {
                esp_spawn_basic((actor_rand_u8() * 4 + 0x60C) | 0x1A000000, arg0->f66, p->f1060, &sv);
            }
            p = arg0->f234;
            if (arg0->f1A8 < p->f14E0 + 300) {
                esp_spawn_basic((actor_rand_u8() * 4 + 0x60C) | 0x1A000000, arg0->f66, p->f14C8, &sv);
            }
        }
        break;
    }
}

void pl_input_item_pickup_noop(void) {

}

void pl_anim_item_pickup(WorkObj *arg0, s32 arg1, s32 arg2) {
    extern void analog_cam_update_yaw(void);

    extern s32 skelanim_step_euler_keyframe(void *, s32, s32, s32);
    extern S_800c76b0 g_game_state;

    switch (arg0->f4.b[2]) {
    case 0:
        arg0->f1E8 = 0x06000700;
        arg0->f4.b[2] = 1;
        arg0->f1E0 = 0;
        g_game_state.f19A5C |= 0xC0;
    case 1:
        arg0->f4.b[2] += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        break;
    case 2:
        g_stat_work_screen_mode = 2;
        g_game_state.f19A5C |= 0x8000;
        g_gameloop_ctrl.f0 = 1;
        g_gameloop_ctrl.f44 = g_game_state.f19A60;
        arg0->f4.b[2] = 3;
        break;
    case 4:
        arg0->f1E8 = 0x06000700;
        arg0->f4.b[2] = 5;
    case 5:
        arg0->f4.b[2] += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x10200);
        break;
    case 6:
        analog_cam_update_yaw();
        arg0->f4.w = 0x01000000;
        g_game_state.f19A5C &= ~0x80;
        g_game_state.f19A5C &= ~0x40;
        break;
    }
}

void pl_input_stairs_noop(void) {

}

void pl_anim_stairs(Obj57 *arg0) {
    extern void analog_cam_update_yaw(void);
    extern void actor_extract_anim_root_delta(Obj57 *, s32, s32, s32);

    extern void actor_apply_local_vel_xz(Obj57 *, s32);
    extern void sndmgr_play_footstep_sfx(s32, s32, Obj57 *);
    extern s32 skelanim_step_euler_keyframe(Obj57 *, s32, s32, s32);
    extern GlobalC76B0 g_game_state;

    u8 tbl[2] = { 0, 3 };
    SVec4 sp18;
    Part234 *p;
    s32 flags;
    sp18.pad = 0;
    sp18.z = 0;
    sp18.y = 0;
    sp18.x = 0;

    switch (arg0->f4.s.f6) {
        case 0:
            arg0->f1E8.w = 0x700;
            arg0->f4.s.f6 = 1;
            g_game_state.f19A5C |= 0x40;
            arg0->f26F |= 0x80;
            arg0->f0 |= 4;
        case 1:
            actor_turn_toward_yaw(arg0, arg0->f1F4, 0x50);
            if (actor_calc_turn_step_yaw(arg0, arg0->f1F4, 0x28) == 0) {
                arg0->f4.s.f6 = 2;
                actor_turn_toward_yaw(arg0, arg0->f1F4, 0x50);
            }
            skelanim_step_euler_keyframe(arg0, arg0->f21C, arg0->f220, 0x200);
            break;
        case 2:
            arg0->f1E8.w = (tbl[arg0->f206] << 24) + 0x300;
            arg0->f4.s.f6 = 3;
            arg0->f1A2 += arg0->f1F6.b.lo;
            if (arg0->f206 != 0) {
                arg0->f1A2 = arg0->f1A2 - (arg0->f1F6.b.lo << 1);
            }
            arg0->f208->f14 = &g_pl_stairs_target_pos;
            arg0->f1F4 = 0;
        case 3:
            actor_extract_anim_root_delta(arg0, arg0->f22C, arg0->f230, 0);
            if (skelanim_step_euler_keyframe(arg0, arg0->f22C, arg0->f230, 0x400) != 0) {
                arg0->f4.s.f6 = 4;
                arg0->f1E8.w = (tbl[arg0->f206] + 1) << 24;
                if (--arg0->f1F6.h == 0) {
                    arg0->f4.s.f6 = 5;
                    arg0->f1E8.w = (tbl[arg0->f206] + 2) << 24;
                }
            }
            actor_apply_local_vel_yz(arg0, 0, 0);
            if (arg0->f206 == 0) {
                arg0->f1F4 -= 0x14;
                arg0->f2AE += 0x14;
                if (arg0->f1F4 < -0xC8) {
                    arg0->f1F4 = -0xC8;
                    arg0->f2AE = 0xC8;
                }
            } else {
                arg0->f1F4 += 0x14;
                arg0->f2AE += 0x14;
                if (arg0->f1F4 > 0xC8) {
                    arg0->f1F4 = 0xC8;
                    arg0->f2AE = 0xC8;
                }
            }
            sp18.x = arg0->f1F4;
            goto do_xform;
        case 4:
            actor_extract_anim_root_delta(arg0, arg0->f22C, arg0->f230, 0);
            if (skelanim_step_euler_keyframe(arg0, arg0->f22C, arg0->f230, 0x200) != 0) {
                if (--arg0->f1F6.h == 0) {
                    arg0->f4.s.f6 = 5;
                    arg0->f1E8.w = (tbl[arg0->f206] + 2) << 24;
                }
            }
            goto case45_tail;
        case 5:
            actor_extract_anim_root_delta(arg0, arg0->f22C, arg0->f230, 0);
            if (skelanim_step_euler_keyframe(arg0, arg0->f22C, arg0->f230, 0x200) != 0) {
                arg0->f4.s.f6 = 6;
            }
case45_tail:
            actor_apply_local_vel_yz(arg0, 0, 0);
            sp18.x = 0xC8;
            if (arg0->f206 == 0) {
                sp18.x = -0xC8;
            }
do_xform:
            gte_apply_matrix_sv_asm(arg0->mat14, &sp18, &sp18);
            p = arg0->f234;
            g_pl_stairs_target_pos.x = sp18.x + p->x;
            g_pl_stairs_target_pos.y = sp18.y + p->y;
            g_pl_stairs_target_pos.z = sp18.z + p->z;
            break;
        case 6:
            arg0->f1E8.w = 0x700;
            arg0->f4.s.f6 = 7;
            arg0->f1F4 = 0xC8;
            if (arg0->f206 == 0) {
                arg0->f1F4 = -0xC8;
            }
        case 7:
            if (arg0->f206 != 0) {
                arg0->f1F4 -= 0x32;
                arg0->f2AE -= 0x32;
                if (arg0->f1F4 < 0) {
                    arg0->f1F4 = 0;
                    arg0->f2AE = 0;
                }
            } else {
                arg0->f1F4 += 0x32;
                arg0->f2AE -= 0x32;
                if (arg0->f1F4 > 0) {
                    arg0->f1F4 = 0;
                    arg0->f2AE = 0;
                }
            }
            sp18.x = arg0->f1F4;
            gte_apply_matrix_sv_asm(arg0->mat14, &sp18, &sp18);
            p = arg0->f234;
            g_pl_stairs_target_pos.x = sp18.x + p->x;
            g_pl_stairs_target_pos.y = sp18.y + p->y;
            g_pl_stairs_target_pos.z = sp18.z + p->z;
            actor_extract_anim_root_delta(arg0, arg0->f21C, arg0->f220, 0);
            skelanim_step_euler_keyframe(arg0, arg0->f21C, arg0->f220, 0x200);
            actor_apply_local_vel_xz(arg0, 0);
            if (arg0->f1E8.b[1] >= 0xAU) {
                arg0->f0 &= ~8;
                analog_cam_update_yaw();
                arg0->f4.w = 0x01000000;
                g_game_state.f19A5C &= ~0x40;
                arg0->f26F &= ~0x80;
                arg0->f0 &= ~4;
                arg0->f208->f14 = &arg0->f234->x;
            }
            break;
    }

    flags = *arg0->f214;
    if (flags & 0x4000) {
        sndmgr_play_footstep_sfx(0, (((u32)(flags & 0x2000) >> 13) * 3) + 4, arg0);
        g_game_state.f19A7A |= 4;
    }
}

void pl_input_climb_up_noop(void) {

}

void pl_anim_climb_up(Obj584DC *arg0) {
    extern s32 g_player_actor;

    extern void actor_apply_local_vel_xz(Obj584DC *, s32);
    extern u32 actor_rand_u8(void);
    extern void col_pull_inside_omodel(void *, s32, s32, s32);
    extern void wpn_spawn_water_splash_ring(Obj584DC *);
    extern void sndmgr_play_footstep_sfx(s32, s32, Obj584DC *);
    extern s32 skelanim_step_euler_keyframe(Obj584DC *, s32, s32, s32);
    extern SysC76B0 g_game_state;

    switch (arg0->f_0x7) {
    case 0:
        arg0->f_0x7 = 1;
        arg0->anim.b.f_1E8 = 6;
        if (arg0->f_0x6 & 2) {
            arg0->anim.b.f_1E8 = 7;
        }
        arg0->anim.b.f_1EA = 7;
        arg0->anim.b.f_1E9 = 0;
        arg0->anim.w = 0x700;
        arg0->f_0x1E0 = 0x32;
        g_game_state.f_0x19A5C |= 0x40;
        arg0->f_0x0 |= 4;
    case 1:
        skelanim_step_euler_keyframe(arg0, arg0->f_0x21C, arg0->f_0x220, 0x200);
        if (arg0->f_0x66 & 0x200) {
            arg0->f_0x66 += (arg0->f_0x66 >> 2) & 0xFF;
        } else {
            arg0->f_0x66 -= (arg0->f_0x66 >> 2) & 0xFF;
        }
        if (!(arg0->f_0x66 & 0x3E0)) {
            arg0->f_0x66 &= 0xFF00;
            arg0->f_0x7 = 2;
            if (arg0->f_0x6 & 2) {
                arg0->f_0x5 = 9;
                arg0->f_0x7 = 0;
            }
        }
        return;
    case 2:
        arg0->f_0x7 = 3;
        arg0->anim.b.f_1E8 = 6;
        arg0->anim.b.f_1EA = 3;
    case 3:
        if (arg0->f_0x280 != 0) {
            col_pull_inside_omodel(&g_player_actor, arg0->f_0x280, arg0->f_0x9 << 8, 4);
        }
        if (arg0->anim.b.f_1E9 == 0x11) {
            arg0->f_0x26F |= 0x80;
            arg0->f_0x1A2++;
            arg0->f_0x0 |= 8;
        }
        if (arg0->f_0x8 != 0xF) {
            if (arg0->anim.b.f_1E9 == 0x1D) {
                arg0->f_0x1E0 = 0x3E8;
                actor_apply_local_vel_xz(arg0, 0);
                arg0->f_0x2C -= 0x708;
                arg0->f_0x25E -= 0x708;
            }
            if (arg0->anim.b.f_1E9 == 0x31) {
                arg0->f_0x26F &= 0x7F;
                arg0->f_0x0 &= ~4;
                arg0->f_0x0 &= ~8;
            }
        } else {
            if (arg0->anim.b.f_1E9 == 0x39) {
                if (actor_rand_u8() & 3) {
                    arg0->anim.w = 0x06560500;
                }
            }
            if (arg0->anim.b.f_1E9 == 0x63) {
                arg0->f_0x1E0 = 0x224;
                actor_apply_local_vel_xz(arg0, 0);
                arg0->f_0x2C -= 0x708;
                arg0->f_0x25E -= 0x708;
            }
            if (arg0->anim.b.f_1E9 == 0x77) {
                arg0->f_0x26F &= 0x7F;
                arg0->f_0x0 &= ~4;
                arg0->f_0x0 &= ~8;
            }
        }
        arg0->f_0x7 += skelanim_step_euler_keyframe(arg0, arg0->f_0x22C, arg0->f_0x230, 0x400);
        if (arg0->f_0x1A8 < arg0->f_0x25E) {
            if (arg0->anim.b.f_1E9 < 0xF && (arg0->anim.b.f_1E9 & 1)) {
                wpn_spawn_water_splash_ring(arg0);
            }
        }
        break;
    case 4:
        if (arg0->f_0x280 != 0) {
            col_pull_inside_omodel(&g_player_actor, arg0->f_0x280, arg0->f_0x9 << 8, 0x3E8);
        }
        arg0->f_0x5 = 0;
        arg0->f_0x6 = 0;
        arg0->f_0x7 = 0;
        g_game_state.f_0x19A5C &= ~0x40;
        return;
    }
    if (*arg0->f_0x214 & 0x4000) {
        sndmgr_play_footstep_sfx(1, (((u32)(*arg0->f_0x214 & 0x2000) >> 13) * 3) + 4, arg0);
        g_game_state.f_0x19A7A |= 4;
    }
}

void pl_input_climb_down_noop(void) {

}

void pl_anim_climb_down(Obj368 *arg0) {
    extern s32 g_player_actor;
    extern void pad_rumble_add_small(s32, s32);
    extern void pad_rumble_add_large(s32, s32, s32);

    extern void actor_apply_local_vel_xz(Obj368 *, s32);
    extern void col_pull_inside_omodel(void *, void *, s32, s32);
    extern void wpn_spawn_water_splash_ring(Obj368 *);
    extern void sndmgr_play_footstep_sfx(s32, s32, Obj368 *);
    extern s32 skelanim_step_euler_keyframe(Obj368 *, s32, s32, s32);
    extern GlobalC76B0_u8 g_game_state;

    Obj368 *p;

    switch (arg0->f07) {
    case 0:
        arg0->f07 = 1;
        arg0->f1E8.w = 0x07000700;
        arg0->f00 |= 4;
    case 1:
        arg0->f07 += skelanim_step_euler_keyframe(arg0, arg0->f22C, arg0->f230, 0x200);
        if (arg0->f08 != 0xF) {
            if (arg0->f1E8.b.b1 == 0xE) {
                arg0->f07 = 2;
            }
        } else {
            if (arg0->f1E8.b.b1 == 0x1A) {
                arg0->f07 = 2;
            }
        }
        break;
    case 2:
        arg0->f07 = 3;
        arg0->f1E8.w = 0x08000000;
        arg0->f1E0 = 0x3E8;
        arg0->f1F4 = 0;
        arg0->f26F |= 0x80;
        arg0->f1F4 = 5;
        arg0->f2C += 0x226;
        if (arg0->f08 == 0xF) {
            arg0->f1E0 = 0x258;
            arg0->f1F4 = 3;
            arg0->f2C -= 0x190;
        }
        arg0->f1E4 = 0;
        actor_apply_local_vel_xz(arg0, 0);
        arg0->f207 = 0;
        arg0->f1A2--;
        arg0->f1B4 = arg0->f28.w.l;
        arg0->f1B6 = arg0->f30.w.l;
    case 3:
        arg0->f2C += arg0->f1F4++ * 30;
        arg0->f25E = sca_query_floor_ceil_y(&arg0->f28, arg0->f136, 0x8000, 0);
        arg0->f1A2 = arg0->f2C / -1800;
        for (p = g_omodel_array; p < g_game_state.f20F48; p++) {
            if (p->f00 & 1) {
                if (!(p->f00 & 2)) {
                    omodel_update_bounds(p);
                    if (col_point_vs_omodel(&arg0->f28, p, arg0->f136, 0) != 0) {
                        if (arg0->f25E == p->f124 - p->f13A) {
                            arg0->f280 = p;
                            break;
                        }
                    }
                }
            }
        }
        if (arg0->f280 != NULL) {
            col_pull_inside_omodel(&g_player_actor, arg0->f280, arg0->f09 << 8, 0x30);
        }
        skelanim_step_euler_keyframe(arg0, arg0->f22C, arg0->f230, 0x200);
        if (arg0->f1A8 < arg0->f25E) {
            if (arg0->f207 == 0) {
                arg0->f207 = -0x7B;
            }
        }
        if (arg0->f207 & 0x7F) {
            arg0->f207--;
            wpn_spawn_water_splash_ring(arg0);
        }
        if (arg0->f25E - 0x12C < arg0->f2C) {
            arg0->f07 = 4;
            pad_rumble_add_small(1, 0);
            pad_rumble_add_large(6, 0x96, 0);
        }
        break;
    case 4:
        arg0->f07 = 5;
        arg0->f1E8.b.b0 = 9;
        if ((arg0->f06 & 0xC) >= 5) {
            arg0->f1E8.b.b0 = 7;
        }
        arg0->f2C = arg0->f25E;
        arg0->f26F &= 0x7F;
        arg0->f1E8.b.b1 = 4;
        arg0->f1E8.b.b2 = 7;
        arg0->f00 &= ~4;
        sndmgr_play_footstep_sfx(1, 4, arg0);
        g_game_state.f19A7A |= 4;
    case 5:
        if (arg0->f1E8.b.b1 == 6) {
            sndmgr_play_footstep_sfx(1, 7, arg0);
        }
        arg0->f1A2 = arg0->f2C / -1800;
        if (arg0->f280 != NULL) {
            col_pull_inside_omodel(&g_player_actor, arg0->f280, arg0->f09 << 8, 0x30);
        }
        arg0->f07 += skelanim_step_euler_keyframe(arg0, arg0->f22C, arg0->f230, 0x200);
        break;
    case 6:
        g_game_state.f19A5C &= ~0x40;
        if (arg0->f280 != NULL) {
            col_pull_inside_omodel(&g_player_actor, arg0->f280, arg0->f09 << 8, 0x3E8);
        }
        arg0->f05 = 0;
        arg0->f06 = 0;
        arg0->f07 = 0;
        break;
    }
}

void pl_input_push_object(WorkObj_u1 *arg0, s32 arg1) {
    extern void sndmgr_queue_sfx_3d(s32, void *);
    extern S_800c76b0_u1 g_game_state;

    s32 val;

    if (g_game_state.f2148E < 2) {
        val = g_game_state.f18211;
    } else {
        s32 x = g_game_state.f18210;
        s32 xx = x * x;
        f32 f;
        val = g_game_state.f18211;
        f = (f32)(xx + val * val);
        g_analog_stick_mag = (s32)(f * fmath_rsqrtf(f));
        val = g_analog_stick_mag;
    }
    if ((!(arg1 & 0x10) && k_analog_stick_deadzone_pos_y >= val) || !(g_game_state.f19A5C & 0x2000)) {
        if (arg0->f6 == 5) {
            arg0->f6 = 6;
            arg0->f1E8 = 7;
            arg0->f1E9 = 0;
            arg0->f1EA = 7;
            sndmgr_queue_sfx_3d(0x02000001, arg0->f28);
            pad_rumble_reset_all();
        }
    }
}

void pl_anim_push_object(Obj58e18 *arg0, s32 arg1, s32 arg2) {
    extern void actor_apply_local_vel_xz(void *, s32);
    extern void actor_pin_foot_ik_anchor(void *, s32, s32);
    extern void pad_rumble_add_small(s32, s32);
    extern void pad_rumble_add_large(s32, s32, s32);
    extern void pad_rumble_add_ramp(s32, s32, s32, s32);
    extern void analog_cam_update_yaw(void);
    extern void sndmgr_queue_sfx_3d(u32, void *);
    extern void sndmgr_play_footstep_sfx(s32, s32, void *);
    extern u32 skelanim_step_euler_keyframe(void *, s32, s32, s32);
    extern GlobalC76B0_u2_2 g_game_state;

    u32 flags;

    switch (((Obj58e18_b *)arg0)->f06) {
    case 0:
        ((Obj58e18_b *)arg0)->f06 = 1;
        arg0->f1E8 = (k_pl_walk_anim_ids[arg0->f1ED] << 24) + 0x700;
    case 1:
        flags = *arg0->f214;
        if (flags & 0x4000) {
            sndmgr_play_footstep_sfx(1, (((u32)(flags & 0x2000) >> 13) * 3) + 4, arg0);
            g_game_state.f19A7A |= 4;
        }
        skelanim_step_euler_keyframe(arg0, arg0->f21C, arg0->f220, 0x200);
        if (arg0->f66 & 0x200) {
            arg0->f66 += (arg0->f66 >> 2) & 0xFF;
        } else {
            arg0->f66 -= (arg0->f66 >> 2) & 0xFF;
        }
        if (!(arg0->f66 & 0x3E0)) {
            arg0->f66 &= 0xFF00;
            ((Obj58e18_b *)arg0)->f06 = 2;
        }
        break;
    case 2:
        ((Obj58e18_b *)arg0)->f06 = 3;
        arg0->f1E8 = 0x07000700;
    case 3:
        ((Obj58e18_b *)arg0)->f06 += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        break;
    case 4:
        ((Obj58e18_b *)arg0)->f06 = 5;
        arg0->f1E8 = 0x08000700;
    case 5:
        if (((Obj58e18_b *)arg0)->f1E9 == 1) {
            sndmgr_queue_sfx_3d(0x02040001, arg0->f28);
            pad_rumble_add_small(2, 0);
            pad_rumble_add_large(3, 150, 0);
            pad_rumble_add_ramp(20, 150, 0, 3);
        }
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        if (arg0->f08 == 15) {
            arg0->f1E0 = 5;
        }
        if (*arg0->f214 & 0x2000) {
            if (arg0->f08 != 15) {
                actor_pin_foot_ik_anchor(arg0, 1, 0);
            } else {
                actor_pin_foot_ik_anchor(arg0, 1, 1);
            }
        }
        arg0->f1E4 = 0;
        actor_apply_local_vel_xz(arg0, 0);
        break;
    case 6:
        ((Obj58e18_b *)arg0)->f06 += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x10200);
        break;
    case 7:
        analog_cam_update_yaw();
        arg0->f04 = 0x01000000;
        break;
    }
}

void pl_input_auto_walk_noop(void) {

}

void pl_anim_auto_walk(Obj5909c *arg0) {
    extern void actor_extract_anim_root_delta(Obj5909c *, s32, s32, s32);

    extern void actor_apply_local_vel_xz(Obj5909c *, s32);
    extern void analog_cam_update_yaw(void);
    extern void sndmgr_play_footstep_sfx(s32, s32, Obj5909c *);
    extern void skelanim_step_euler_keyframe(Obj5909c *, s32, s32, s32);
    extern GlobalC76B0_u2 g_game_state;

    u8 sp10[2] = { 0, 3 };
    u8 sp18[8];
    u32 flg;

    re2_memset(sp18, 0, 8);

    switch (*((u8 *)arg0 + 6)) {
    case 0:
        arg0->f1E8 = 0x700;
        *((u8 *)arg0 + 6) = 1;
        g_game_state.f19A5C |= 0x40;
        arg0->f26F |= 0x80;
    case 1:
        if (arg0->f66 & 0x200) {
            arg0->f66 += (arg0->f66 >> 2) & 0xFF;
        } else {
            arg0->f66 -= (arg0->f66 >> 2) & 0xFF;
        }
        if (!(arg0->f66 & 0x3E0)) {
            arg0->f66 &= 0xFF00;
            *((u8 *)arg0 + 6) = 2;
            arg0->f1F4 = 45;
        }
        skelanim_step_euler_keyframe(arg0, arg0->f21C, arg0->f220, 0x200);
        break;
    case 2:
        actor_extract_anim_root_delta(arg0, arg0->f21C, arg0->f220, 0);
        skelanim_step_euler_keyframe(arg0, arg0->f21C, arg0->f220, 0x200);
        if (--arg0->f1F4 == -1) {
            analog_cam_update_yaw();
            arg0->f04 = 0x01000000;
        }
        actor_apply_local_vel_xz(arg0, 0);
        break;
    }

    flg = *arg0->f214;
    if (flg & 0x4000) {
        sndmgr_play_footstep_sfx(0, (((flg & 0x2000) >> 13) * 3) + 4, arg0);
        g_game_state.f19A7A |= 2;
    }
}

void pl_state_damage_dispatch(Arg0 *arg0) {
    extern S_800c76b0_u2 g_game_state;

    g_game_state.f19A5C |= 0x40;
    k_pl_damage_state_table[arg0->f5](arg0, arg0->f1A4, arg0->f218);
}

void pl_dmg_flinch_light(void *arg0, s32 arg1, s32 arg2) {
    extern s32 analog_cam_update_yaw(void);
    extern f32 sndmgr_queue_sfx_3d(s32, void *);
    extern s32 skelanim_step_euler_keyframe(void *, s32, s32, s32);

    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {
    case 0:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x05000300;
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s32 *)((s8 *)(arg0) + (0x1E0))) = 0;
        (*(s16 *)((s8 *)(arg0) + (0x1E4))) = 0;
        (*(u8 *)((s8 *)(arg0) + (0x26F))) |= 0x80;
        if ((*(u8 *)((s8 *)(arg0) + (5))) == 0) {
            sndmgr_queue_sfx_3d(0x04000001, (unsigned char *)(arg0) + 0x28);
        } else {
            sndmgr_queue_sfx_3d(0x04010001, (unsigned char *)(arg0) + 0x28);
        }
        (*(u8 *)((s8 *)(arg0) + (0x25C))) |= 0x12;
        (*(s32 *)(arg0)) &= ~4;
    case 1:
        (*(u8 *)((s8 *)(arg0) + (6))) += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400);
        return;
    case 2:
        analog_cam_update_yaw();
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x01000000;
        (*(u8 *)((s8 *)(arg0) + (0x26F))) = 0U;
        (*(u8 *)((s8 *)(arg0) + (0x25C))) &= 0xED;
        (*(u16 *)((s8 *)(arg0) + (0x1F0))) |= 2;
        return;
    }
}

void pl_dmg_flinch_knockback(void *arg0, s32 arg1, s32 arg2) {
    extern void actor_apply_local_vel_xz(void *, s32);
    extern void analog_cam_update_yaw(void);
    extern void sndmgr_queue_sfx_3d(s32, void *);
    extern u32 skelanim_step_euler_keyframe(void *, s32, s32, s32);

    u8 temp_v1 = *(u8 *)((u8 *)arg0 + 6);

    switch (temp_v1) {
    case 0:
        *(u8 *)((u8 *)arg0 + 6) = 1;
        *(s16 *)((u8 *)arg0 + 0x1E4) = 0;
        *(s32 *)((u8 *)arg0 + 0x1E8) = (((*(u8 *)((u8 *)arg0 + 5) & 1) + 3) << 24) + 0x300;
        *(s32 *)((u8 *)arg0 + 0x1E0) = ((*(u8 *)((u8 *)arg0 + 5) & 1) * 400) - 200;
        *(u8 *)((u8 *)arg0 + 0x26F) |= 0x80;
        sndmgr_queue_sfx_3d((((*(u8 *)((u8 *)arg0 + 5) & 1) + 1) << 16) | 0x04000001, (u8 *)arg0 + 0x28);
        *(u8 *)((u8 *)arg0 + 0x25C) |= 0x12;
        *(s32 *)arg0 &= ~4;
    case 1:
        if (*(u8 *)((u8 *)arg0 + 0x1EA) != 0) {
            actor_apply_local_vel_xz(arg0, 0);
        }
        *(u8 *)((u8 *)arg0 + 6) += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400);
        return;
    case 2:
        analog_cam_update_yaw();
        *(s32 *)((u8 *)arg0 + 4) = 0x01000000;
        *(u8 *)((u8 *)arg0 + 0x26F) = 0;
        *(u8 *)((u8 *)arg0 + 0x25C) &= 0xED;
        *(u16 *)((u8 *)arg0 + 0x1F0) |= 2;
        return;
    }
}

#define OBJ_F06(o) (*(u8 *)((u8 *)(o) + 6))
#define OBJ_F1EA(o) (*(u8 *)((u8 *)(o) + 0x1EA))
void pl_dmg_knockdown_back(Obj *arg0) {
    extern void actor_apply_local_vel_xz(Obj *, s32);
    extern void pad_rumble_add_small(s32, s32);
    extern void pad_rumble_add_large(s32, s32, s32);
    extern void analog_cam_update_yaw(void);
    extern void sndmgr_queue_sfx_3d(s32, s32 *);
    extern s32 skelanim_step_euler_keyframe(Obj *, s32, s32, s32);

    switch (OBJ_F06(arg0)) {
    case 0:
        arg0->f1E8 = 0x02000300;
        OBJ_F06(arg0) = 1;
        arg0->f1E0 = -800;
        arg0->f1E2 = 0;
        arg0->f1E4 = 0;
        arg0->f26F |= 0x80;
        arg0->f25C |= 0x12;
        sndmgr_queue_sfx_3d(0x04010001, &arg0->f28);
        arg0->f00 &= ~4;
        /* fallthrough */
    case 1:
        if (OBJ_F1EA(arg0) == 0) {
            OBJ_F06(arg0) = 2;
        }
        actor_apply_local_vel_xz(arg0, 0);
        skelanim_step_euler_keyframe(arg0, arg0->f224, arg0->f228, 0x400);
        arg0->f1E0 += 150;
        if (arg0->f1AC & 1) {
            OBJ_F06(arg0) = 5;
        }
        break;
    case 2:
        arg0->f1E8 = 0x03000300;
        OBJ_F06(arg0) = 3;
        sndmgr_queue_sfx_3d(0x022A0001, &arg0->f28);
        /* fallthrough */
    case 3:
        actor_apply_local_vel_xz(arg0, 0);
        OBJ_F06(arg0) += skelanim_step_euler_keyframe(arg0, arg0->f224, arg0->f228, 0x400);
        arg0->f1E0 += 15;
        if (arg0->f1E0 > 0) {
            arg0->f1E0 = 0;
        }
        break;
    case 4:
        analog_cam_update_yaw();
        arg0->f04 = 0x01000000;
        arg0->f26F = 0;
        arg0->f25C &= 0xED;
        break;
    case 5:
        arg0->f1E8 = 0x300;
        OBJ_F06(arg0) = 6;
        sndmgr_queue_sfx_3d(0x02290001, &arg0->f28);
        sndmgr_queue_sfx_3d(0x04020001, &arg0->f28);
        pad_rumble_add_small(1, 0);
        pad_rumble_add_large(5, 250, 0);
        /* fallthrough */
    case 6:
        OBJ_F06(arg0) += skelanim_step_euler_keyframe(arg0, arg0->f224, arg0->f228, 0x400);
        break;
    case 7:
        arg0->f1E8 = 0x04000300;
        OBJ_F06(arg0) = 8;
        arg0->f1F4 = 30;
        if (arg0->f1F2 < 150) {
            arg0->f1F4 = 60;
        }
        if (arg0->f1F2 < 70) {
            arg0->f1F4 += 50;
        }
        if (arg0->f1F2 < 30) {
            arg0->f1F4 += 50;
        }
        if (arg0->f1F2 == 0) {
            arg0->f1F4 += 100;
        }
        /* fallthrough */
    case 8:
        {
            s32 dmg;
            skelanim_step_euler_keyframe(arg0, arg0->f224, arg0->f228, 0x10400);
            dmg = actor_check_struggle_input() * 5 + 1;
            arg0->f1F4 -= dmg;
            if (arg0->f1F4 < 0) {
                OBJ_F06(arg0) = 9;
            }
        }
        break;
    case 9:
        arg0->f1E8 = 0x01000300;
        OBJ_F06(arg0) = 10;
        arg0->f26F = 0;
        /* fallthrough */
    case 10:
        if (skelanim_step_euler_keyframe(arg0, arg0->f224, arg0->f228, 0x400) != 0) {
            OBJ_F06(arg0) = 11;
            arg0->f1E8 = 0x06000300;
        }
        break;
    case 11:
        if (skelanim_step_euler_keyframe(arg0, arg0->f1A4, arg0->f218, 0x10400) != 0) {
            OBJ_F06(arg0) = 4;
        }
        break;
    }
}

void pl_dmg_knockdown_front(Obj59868 *arg0) {
    extern void actor_apply_local_vel_xz(void *, s32);
    extern void analog_cam_update_yaw(void);
    extern void sndmgr_queue_sfx_3d(u32, void *);
    extern u32 skelanim_step_euler_keyframe(void *, s32, s32, s32);
    extern GlobalC76B0_u7 g_game_state;

    switch (((Obj59868_b *)arg0)->f06) {
    case 0:
        arg0->f1E8 = 0x05000300;
        ((Obj59868_b *)arg0)->f06 = 1;
        arg0->f1E0 = 400;
        arg0->f1E2 = 0;
        arg0->f1E4 = 0;
        arg0->f26F |= 0x80;
        arg0->f25C |= 0x12;
        sndmgr_queue_sfx_3d(0x04020001, arg0->f28);
        arg0->f00 &= ~4;
    case 1:
        if (((Obj59868_b *)arg0)->f1E9 == 5 && g_game_state.f19C6A == 3) {
            sndmgr_queue_sfx_3d(0x04020001, arg0->f28);
        }
        actor_apply_local_vel_xz(arg0, 0);
        ((Obj59868_b *)arg0)->f06 += skelanim_step_euler_keyframe(arg0, arg0->f224, arg0->f228, 0x400);
        if (((Obj59868_b *)arg0)->f1EA != 0) {
            arg0->f1E0 -= 20;
        } else {
            arg0->f1E0 -= 50;
        }
        if (arg0->f1E0 < 0) {
            arg0->f1E0 = 0;
        }
        break;
    case 2:
        arg0->f1E8 = 0x04000300;
        ((Obj59868_b *)arg0)->f06 = 3;
        arg0->f1F4 = 30;
        if (arg0->f1F2 < 150) {
            arg0->f1F4 = 60;
        }
        if (arg0->f1F2 < 70) {
            arg0->f1F4 += 50;
        }
        if (arg0->f1F2 < 30) {
            arg0->f1F4 += 50;
        }
        if (arg0->f1F2 == 0) {
            arg0->f1F4 += 100;
        }
    case 3:
        skelanim_step_euler_keyframe(arg0, arg0->f224, arg0->f228, 0x10400);
        {
            s32 d = actor_check_struggle_input() * 3 + 1;
            arg0->f1F4 -= d;
        }
        if (arg0->f1F4 < 0) {
            ((Obj59868_b *)arg0)->f06 = 4;
        }
        break;
    case 4:
        arg0->f1E8 = 0x01000300;
        ((Obj59868_b *)arg0)->f06 = 5;
        arg0->f26F = 0;
    case 5:
        if (skelanim_step_euler_keyframe(arg0, arg0->f224, arg0->f228, 0x400) != 0) {
            ((Obj59868_b *)arg0)->f06 = 6;
            arg0->f1E8 = 0x06000300;
        }
        break;
    case 6:
        if (skelanim_step_euler_keyframe(arg0, arg0->f1A4, arg0->f218, 0x10400) != 0) {
            analog_cam_update_yaw();
            arg0->f04 = 0x01000000;
            arg0->f26F = 0;
            arg0->f25C &= 0xED;
        }
        break;
    }
}

void pl_state_death_dispatch(void *arg0) {
    extern S59b04 g_game_state;

    g_game_state.f19a5c |= 0x40;
    k_pl_death_state_table[*(u8 *)((s8 *)arg0 + 5)](arg0, *(s32 *)((s8 *)arg0 + 0x1A4), *(s32 *)((s8 *)arg0 + 0x218));
}

void pl_death_collapse(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_pin_foot_ik_anchor();
    extern s32 pad_rumble_add_small();
    extern s32 pad_rumble_add_large();
    extern s32 pad_rumble_add_ramp();
    extern s32 sndmgr_queue_sfx_3d();
    extern s32 skelanim_step_euler_keyframe();

    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {                              
    case 0:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x02000700;
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s32 *)((s8 *)(arg0) + (0x1E0))) = 0;
        (*(s16 *)((s8 *)(arg0) + (0x1E4))) = 0;
        (*(u8 *)((s8 *)(arg0) + (0x26F))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x26F))) | 0x80);
        sndmgr_queue_sfx_3d(0x04030001, (unsigned char *)(arg0) + 0x28);
        (*(s8 *)((s8 *)(arg0) + (0x25C))) = 1;
        pad_rumble_add_small(3, 0);
        pad_rumble_add_large(8, 0xC8, 0);
        pad_rumble_add_ramp(0x5A, 0xC8, 0, 8);
        
    case 1:
        (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200));
        break;
    case 2:
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x07000000;
        break;
    }
    if ((*(u8 *)((s8 *)(arg0) + (0x1EA))) == 0) {
        actor_pin_foot_ik_anchor(arg0, 0, 1);
    }
}

void pl_state_grabbed_dispatch(S59c7cObj *arg0) {
    extern S59c7cGlob g_game_state;

    g_game_state.f19a5c |= 0x40;
    arg0->f00 &= ~4;
    g_game_state.f18298[arg0->f250->f08 - 0x10](arg0, arg0->f224, arg0->f228);
}

void pl_state_special_death_dispatch(S59cecArg *arg0) {
    extern S59cec g_game_state;

    g_game_state.f19a5c |= 0x40;
    arg0->f0 &= ~4;
    g_game_state.f18398[arg0->f250[8] - 0x10](arg0, arg0->f224, arg0->f228);
}

void pl_state_blood_pool(void *arg0) {
    extern s32 g_game_state;

    u16 temp_v0;
    u8 temp_v1;
    void *temp_s0;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (5)));
    temp_s0 = (*(s32 **)((s8 *)(arg0) + (0x208)));
    switch (temp_v1) {                              
    case 0:
        (*(u8 *)((s8 *)(arg0) + (5))) = 1U;
        shadow_set_slot_color(temp_s0, g_game_state);
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = 0x3CU;
        
    case 1:
        (*(u16 *)((s8 *)(temp_s0) + (4))) = (u16) ((*(u16 *)((s8 *)(temp_s0) + (4))) + 8);
        (*(u16 *)((s8 *)(temp_s0) + (6))) = (u16) ((*(u16 *)((s8 *)(temp_s0) + (6))) + 8);
        temp_v0 = (*(u16 *)((s8 *)(arg0) + (0x1F4))) - 1;
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = temp_v0;
        if ((s16) temp_v0 == -1) {
            (*(u8 *)((s8 *)(arg0) + (5))) = 2U;
        }
        return;
    }
}

s32 pl_apply_damage(s32 arg0, s32 arg1) {
    extern S59e00C76b0 g_game_state;
    extern S59e00E1130 g_player_actor;

    S59e00E1130 *p = &g_player_actor;

    if (arg0 < 41) {
        arg0 += arg0 >> 1;
    }
    p->f1f2 -= arg0;
    if (arg1 == 1) {
        if (p->f1f2 < 0) {
            p->f1f2 = 0;
            p->f1f0 |= 0x1000;
            return 1;
        }
        return 0;
    } else if (arg1 == 0) {
        if (p->f1f2 < 0) {
            if (p->f1f2 >= -14 && !(p->f1f0 & 0x1000)) {
                p->f1f2 = 0;
                p->f1f0 |= 0x1000;
                return 1;
            }
            p->f26f |= 0x80;
            g_game_state.f19a3c |= 0x04000000;
            return 2;
        }
        return 0;
    }
}

void pl_heal_hp(s32 arg0) {
    extern Unk59ed8 g_player_actor;

    g_player_actor.f1f2 += arg0;
    g_player_actor.f1f0 &= 0xEFFF;
    if ((s16)g_player_actor.f1f2 > g_player_actor.f1fe) {
        g_player_actor.f1f2 = g_player_actor.f1fe;
    }
}

void pl_check_muzzle_screen_flash(Player59F1C *arg0, WeaponMat *arg1) {
    extern u8 actor_rand_u8(void);
    extern void esp_spawn_basic(s32, s32, MATRIX *, SVECTOR_u2 *);

    extern GlobalC76B0_u15 g_game_state;

    SVECTOR_u2 base;
    MATRIX unused_m;
    SVECTOR_u2 sv;
    VECTOR v40;
    VECTOR v50;
    VECTOR v60;
    VECTOR unused_v;
    u8 type;
    s32 idx;
    CamEntry *cam;
    WpnOff *off;

    if (g_game_state.f19A76 >= 3) {
        return;
    }

    type = k_pl_muzzle_flash_wpn_types[arg0->f1AA & 0xFFF];
    if (type == 0) {
        return;
    }

    cam = &g_game_state.f1827C->f24[g_game_state.f215FC];
    v50.vx = cam->f04.l - arg1->f38.t[0];
    v50.vy = cam->f08.l - arg1->f38.t[1];
    v50.vz = cam->f0C.l - arg1->f38.t[2];
    idx = type - 1;
    off = &k_pl_muzzle_flash_offsets[idx];
    gte_vec_normalize(&v50, &v50);

    sv.vx = off->f02;
    sv.vy = off->f04;
    sv.vz = 0;
    gte_apply_matrix_asm(&arg1->f38, &sv, &v60);
    gte_vec_normalize(&v60, &v60);

    if (v50.vx * v60.vx + v50.vy * v60.vy + v50.vz * v60.vz > 0x00FF069C) {
        {
            s32 dx = cam->f10 - cam->f04.l;
            s32 dz = cam->f18 - cam->f0C.l;
            v40.vx = dx;
            v40.vy = cam->f14 - cam->f08.l;
            v40.vz = dz;
        }
        gte_vec_normalize(&v40, &v40);

        sv.vx = cam->f04.w.l + (v40.vx >> 3) - (actor_rand_u8() - 0x80);
        sv.vy = cam->f08.w.l + (v40.vy >> 3) - (actor_rand_u8() - 0x80);
        sv.vz = cam->f0C.w.l + (v40.vz >> 3) - (actor_rand_u8() - 0x80);
        esp_spawn_basic(0x070002C8, 0, &k_gte_identity_mtx, &sv);

        if (idx != 0) {
            base.vx = cam->f04.w.l + (v40.vx >> 3);
            base.vy = cam->f08.w.l + (v40.vy >> 3);
            base.vz = cam->f0C.w.l + (v40.vz >> 3);

            { s32 r = (actor_rand_u8() << 1) - 0x100; sv.vx = base.vx - r; }
            { s32 r = (actor_rand_u8() << 1) - 0x100; sv.vy = base.vy - r; }
            { s32 r = (actor_rand_u8() << 1) - 0x100; sv.vz = base.vz - r; }
            esp_spawn_basic(0x070002C8, 0, &k_gte_identity_mtx, &sv);

            { s32 r = (actor_rand_u8() << 1) - 0x100; sv.vx = base.vx - r; }
            { s32 r = (actor_rand_u8() << 1) - 0x100; sv.vy = base.vy - r; }
            { s32 r = (actor_rand_u8() << 1) - 0x100; sv.vz = base.vz - r; }
            esp_spawn_basic(0x070002C8, 0, &k_gte_identity_mtx, &sv);

            { s32 r = (actor_rand_u8() << 1) - 0x100; sv.vx = base.vx - r; }
            { s32 r = (actor_rand_u8() << 1) - 0x100; sv.vy = base.vy - r; }
            { s32 r = (actor_rand_u8() << 1) - 0x100; sv.vz = base.vz - r; }
            esp_spawn_basic(0x070002C8, 0, &k_gte_identity_mtx, &sv);

            { s32 r = (actor_rand_u8() << 1) - 0x100; sv.vx = base.vx - r; }
            { s32 r = (actor_rand_u8() << 1) - 0x100; sv.vy = base.vy - r; }
            { s32 r = (actor_rand_u8() << 1) - 0x100; sv.vz = base.vz - r; }
            esp_spawn_basic(0x070002C8, 0, &k_gte_identity_mtx, &sv);

            { s32 r = (actor_rand_u8() << 1) - 0x100; sv.vx = base.vx - r; }
            { s32 r = (actor_rand_u8() << 1) - 0x100; sv.vy = base.vy - r; }
            { s32 r = (actor_rand_u8() << 1) - 0x100; sv.vz = base.vz - r; }
            esp_spawn_basic(0x070002C8, 0, &k_gte_identity_mtx, &sv);
        }
    }
}

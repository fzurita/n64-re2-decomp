/* Merged Pure-C TU: ovl19/ovl19_mod_03 (17 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR;
typedef struct {
    u8 raw[4];
} Table4;
typedef struct {
    u32 f00;
    u8 pad04[0x34];
    u8 f38[0x20];
    u8 pad58[0x120];
} Part;
typedef struct {
    u8 pad00[0x50];
    s32 f50;
    u8 pad54[0xBB8];
    s32 fC0C;
    s32 fC10;
    s32 fC14;
} PlParts;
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
    u8 pad34[0x32];
    s16 f66;
    u8 pad68[0x178];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    u8 pad1E6[2];
    union {
        s32 w;
        struct { u8 b0, b1, b2, b3; } b;
    } f1E8;
    u8 pad1EC[6];
    s16 f1F2;
    s16 f1F4;
    u16 f1F6;
    u8 pad1F8[0xE];
    s8 f206;
    s8 f207;
    u8 pad208[0xA];
    s16 f212;
    u8 pad214[0x10];
    s32 f224;
    s32 f228;
    u8 pad22C[8];
    Part *f234;
    u8 pad238[0x26];
    s16 f25E;
    u8 pad260[0xE];
    s8 f26E;
    u8 f26F;
    u8 pad270[0x54];
    u16 f2C4;
    s16 f2C6;
    u16 f2C8;
} Work;
typedef struct {
    u8 pad00[0x18000];
    struct {
        u8 pad00[0x1A3C];
        u32 f1A3C;
        u8 pad1A40[0x38];
        u16 f1A78;
        u8 pad1A7A[0xA];
        union {
            s32 w;
            struct { u8 b0; s8 b1; s8 b2; u8 b3; } b;
        } f1A84;
        u8 pad1A88[0x20];
        union {
            s32 w;
            struct { s16 hi, lo; } h;
        } f1AA8;
        u8 pad1AAC[4];
        union {
            s32 w;
            struct { s16 hi, lo; } h;
        } f1AB0;
        u8 pad1AB4[0x32];
        s16 f1AE6;
        u8 pad1AE8[0x18A];
        s16 f1C72;
        u8 pad1C74[0x30];
        s32 f1CA4;
        s32 f1CA8;
        u8 pad1CAC[8];
        PlParts *f1CB4;
        u8 pad1CB8[0x18];
        Work *f1CD0;
        u8 pad1CD4[0x1B];
        u8 f1CEF;
    } s18000;
} GameState;
typedef struct {
    u8 pad0[0x18268];
    s32 f18268;
    u8 pad1[0x180E];
    u16 f19A7A;
} S_c76b0;
typedef struct {
    u8 pad0[4];
    union {
        u32 word;
        struct {
            u8 f04;
            s8 f05;
            u8 f06;
            u8 f07;
        } b;
    } f04;
    u8 pad08[0xC];
    u8 f14[0x1CC];
    s16 f1E0;
    u8 pad1E2[6];
    u32 f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    s16 f1F6;
    u8 pad1F8[0xE];
    s8 f206;
    u8 pad207[0x67];
    s8 f26E;
    u8 pad26F[0x1D];
    u32 f28C;
} EnemyWork;
typedef struct {
    u8 pad0[0x19A7A];
    u16 f19A7A;
    u8 pad19A7C[0x2C];
    s32 f19AA8;
    s32 f19AAC;
    s32 f19AB0;
} GState;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR_u5;
typedef struct {
    u32 f00;
    u8 pad04[0x34];
    u8 f38[0x14];
    s32 f4C;
    s32 f50;
    s32 f54;
    u8 pad58[8];
    u32 f60;
    u8 pad64[0x114];
} Part19;
typedef struct Work19 Work19;
struct Work19 {
    u32 f00;
    union {
        u32 word;
        struct {
            u8 main;
            u8 sub;
            u8 phase;
            u8 step;
        } bytes;
    } state;
    u8 pad08[0xC];
    u8 f14[0x14];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x32];
    s16 f66;
    u8 pad68[0x13A];
    s8 f1A2;
    u8 pad1A3[0x3D];
    s16 f1E0;
    u8 pad1E2[2];
    s16 f1E4;
    u8 pad1E6[2];
    u32 f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    s16 f1F6;
    u8 pad1F8[0xE];
    s8 f206;
    u8 pad207[0xB];
    s16 f212;
    u8 pad214[0x20];
    Part19 *f234;
    u8 pad238[0x26];
    s16 f25E;
    u8 pad260[0xE];
    u8 f26E;
    u8 f26F;
    u8 pad270[0x1C];
    u32 f28C;
};
typedef struct {
    u8 pad0[0x19A7A];
    u16 f19A7A;
    u8 pad19A7C[0x2C4];
    Work19 *f19D40;
} GameState_u5;
typedef struct {
    u8 pad00[0x19A7A];
    u16 f19A7A;
    u8 pad19A7C[0x2C];
    s32 f19AA8;
    u8 pad19AAC[4];
    s32 f19AB0;
} GState_u7;
typedef struct {
    u8 pad00[4];
    union {
        s32 word;
        struct {
            u8 main;
            u8 sub;
            u8 phase;
            u8 step;
        } bytes;
    } state;
    u8 pad08[0xC];
    u8 f14[0x1CC];
    s16 f1E0;
    u8 pad1E2[2];
    s16 f1E4;
    u8 pad1E6[2];
    s32 f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    u8 pad1F6[0x10];
    s8 f206;
    u8 pad207[0x67];
    s8 f26E;
    u8 pad26F[0x1D];
    u32 f28C;
} Work_u7;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR_u8;
typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;
typedef struct {
    u8 pad0[0x19AA8];
    s32 unk19AA8;
    s32 unk19AAC;
    s32 unk19AB0;
} S_800c76b0;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR_u11;
typedef struct {
    u32 f00;
    u8 pad04[0x34];
    u8 f38[0x28];
    union {
        u32 w;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } f60;
    u8 pad64[0xC0];
    s16 f124;
    s16 f126;
    s16 f128;
    u8 pad12A[0x4E];
} Part19_u11;
typedef struct {
    u8 pad0[4];
    u16 f04;
    u16 f06;
    u8 pad08[0x10];
    union {
        u32 w;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } f18;
} Sub208;
typedef struct {
    u8 pad0[4];
    union {
        u32 w;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } f04;
    u8 pad08[0xC];
    u8 f14[0x18];
    s32 f2C;
    u8 pad30[0x36];
    s16 f66;
    u8 pad68[0x178];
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
    u8 pad1EC[6];
    s16 f1F2;
    s16 f1F4;
    u8 pad1F6[0x11];
    s8 f207;
    Sub208 *f208;
    u8 pad20C[0x28];
    Part19_u11 *f234;
    u8 pad238[0x26];
    s16 f25E;
} Work19_u11;
typedef struct {
    u8 pad00[4];
    u32 f04;
    u8 pad08[0x58];
    u32 f60;
    u8 pad64[0x114];
} Part_u13;
typedef struct {
    u8 pad00[0xE];
    u8 f0E;
    u8 pad0F[9];
    u32 f18;
} Sub208_u13;
typedef struct {
    u8 pad00[5];
    u8 f05;
    u8 pad06[0x1E2];
    s32 f1E8;
    u8 pad1EC[6];
    s16 f1F2;
    s16 f1F4;
    u8 pad1F6[0x12];
    Sub208_u13 *f208;
    u8 pad20C[0x28];
    Part_u13 *f234;
} Work_u13;
typedef struct {
    u32 f00;
    u8 pad04[0x34];
    u8 f38[0xF8];
    s32 f130;
    s32 f134;
    u8 pad138[0x40];
} Part178;
typedef struct {
    u8 pad00[4];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f04;
    u8 pad08[0x20];
    s32 f28;
    u8 pad2C[0x3A];
    s16 f66;
    u8 pad68[0x180];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f1E8;
    u8 pad1EC[0x48];
    Part178 *f234;
    u8 pad238[0x24];
    s8 f25C;
    u8 pad25D[0x12];
    u8 f26F;
} Work_u15;

extern s32 g_player_state_word;
extern Table4 k_g_embryo_latch_angle_tbl;
extern void (*k_g_embryo_die_weapon_tbl[])(void *);
extern s32 k_g_embryo_pl_latched_tbl;
extern s32 k_g_embryo_pl_death_tbl;

extern void actor_apply_local_vel_yz(Work *, s32, s32);
extern s32 actor_atan2_xz(s16, s16, s16, s16);
extern u32 actor_rand_u8(void);
extern void pad_rumble_add_small(s32, s32);
extern void pad_rumble_add_large(s32, s32, s32);
extern void pad_rumble_add_ramp(s32, s32, s32, s32);
extern s32 pl_apply_damage(s32, s32);
extern s32 actor_calc_turn_step_xz(void *, s32, s32, s32);
extern s32 gte_rot_matrix_yxz();
extern void em_mgr_free_enemy(Work_u13 *);
extern void mirror_post_pass_noop(u32 *, s32);
extern void sndmgr_queue_sfx_3d(s32, s32 *);
s32 g_embryo_read_struggle_input(void);
void g_embryo_set_orbit_pos(void *arg0, s16 arg1, s16 arg2);

void g_embryo_latch_update(Work *arg0, s32 arg1, s32 arg2) {
    extern void actor_turn_toward_xz(Work *, s32, s32, s32);
    extern void esp_spawn_basic(s32, s16, void *, SVECTOR *);
    extern void sndmgr_queue_actor_sfx(s32, Work *);
    extern void skelanim_step_euler_keyframe(Work *, s32, s32, s32);
    extern GameState g_game_state;

    s32 ox, oz;
    SVECTOR sv;
    s32 pad[8];
    Table4 tbl;

    tbl = k_g_embryo_latch_angle_tbl;
    if (arg0->f04.b.b2 < 9) {
        if (g_game_state.s18000.f1A78 & 1) {
            arg0->f04.b.b2 = 9;
        }
        if (arg0->f04.b.b2 < 9 && (g_game_state.s18000.f1CEF & 0x80)) {
            arg0->f04.b.b2 = 9;
        }
    }

    switch (arg0->f04.b.b2) {
    case 0:
        arg0->f1E8.w = 0x07000300;
        arg0->f04.b.b2 = 1;
        arg0->f2C4 = actor_atan2_xz(g_game_state.s18000.f1AA8.h.lo, g_game_state.s18000.f1AB0.h.lo, arg0->f28.h.lo, arg0->f30.h.lo);
        arg0->f2C4 = (arg0->f2C4 - g_game_state.s18000.f1AE6) & 0xFFF;
        arg0->f1F4 = 0x40 - ((actor_rand_u8() & 1) << 7);
        arg0->f2C6 = (actor_rand_u8() & 0x3F) + 0x186;
        arg0->f2C8 &= 0xFFFE;
        arg0->f26F |= 0x80;
        pad_rumble_add_large(8, 0x50, 0);
    case 1:
        {
            s32 diff;
            skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
            g_embryo_set_orbit_pos(arg0, 0x12C, arg0->f2C4 + g_game_state.s18000.f1AE6);
            arg0->f2C4 += arg0->f1F4;
            actor_turn_toward_xz(arg0, g_game_state.s18000.f1AA8.w, g_game_state.s18000.f1AB0.w, 0x400);
            {
                s32 y = arg0->f2C;
                arg0->f2C = y - 0x96;
                y -= 0x1C2;
                diff = g_game_state.s18000.f1CB4->f50 - y;
            }
            if (diff < 0) {
                diff = -diff;
            }
            if ((u16)diff < 0x12CU) {
                arg0->f04.b.b2 = 2;
            }
        }
        break;
    case 2:
        arg0->f04.b.b2 = 3;
        arg0->f1F4 = (actor_rand_u8() & 0x1F) + 0x3C;
        arg0->f1F6 = 4;
        arg0->f206 = 7;
        arg0->f207 = 8;
    case 3:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        g_embryo_set_orbit_pos(arg0, 0x12C, arg0->f2C4 + g_game_state.s18000.f1AE6);
        actor_turn_toward_xz(arg0, g_game_state.s18000.f1AA8.w, g_game_state.s18000.f1AB0.w, 0x400);
        if (--arg0->f1F4 == -1) {
            arg0->f04.b.b2 = 4;
        }
        arg0->f2C -= 3;
        arg0->f2C4 += arg0->f1F6;
        arg0->f1F6 += arg0->f207;
        if (--arg0->f206 == -1) {
            arg0->f206 = 0xF;
            arg0->f207 *= -1;
        }
        arg0->f2C6 -= g_embryo_read_struggle_input() * 0x10;
        if (arg0->f2C6 < 0) {
            arg0->f04.b.b2 = 9;
            arg0->f66 += 0x800;
        }
        break;
    case 4:
        arg0->f1F4 = (actor_rand_u8() & 0xF) + 0xF;
        arg0->f04.b.b2 = 5;
        if (actor_rand_u8() & 1) {
            sndmgr_queue_actor_sfx(1, arg0);
        }
        arg0->f207 = 0;
        pad_rumble_add_large(8, 0x64, 0);
    case 5:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        if (--arg0->f1F4 == -1) {
            if (g_game_state.s18000.f1A84.b.b0 != 5) {
                g_game_state.s18000.f1A84.b.b0 = 5;
                g_game_state.s18000.f1A84.b.b1 = 0;
                g_game_state.s18000.f1A84.b.b2 = 0;
            }
            g_game_state.s18000.f1CD0 = arg0;
            g_game_state.s18000.f1CA4 = arg0->f224;
            g_game_state.s18000.f1CA8 = arg0->f228;
            arg0->f207 = -0x7C;
        }
        if (arg0->f207 & 0x80) {
            arg0->f207--;
            if (!(arg0->f207 & 0x7F)) {
                arg0->f04.b.b2 = 6;
            }
        }
        g_embryo_set_orbit_pos(arg0, 0x12C, arg0->f2C4 + g_game_state.s18000.f1AE6);
        actor_turn_toward_xz(arg0, g_game_state.s18000.f1AA8.w, g_game_state.s18000.f1AB0.w, 0x400);
        arg0->f2C6 -= g_embryo_read_struggle_input() * 0x10;
        if (arg0->f2C6 < 0) {
            arg0->f04.b.b2 = 9;
            arg0->f66 += 0x800;
        }
        break;
    case 6:
        {
            u32 ang;
            s32 diff;
            arg0->f1F6 = 0x140;
            ang = (0x340 - arg0->f2C4) & 0xFFF;
            if (ang < 0x280U) {
                arg0->f1F6 = 0;
                arg0->f2C4 = 0x200;
            }
            arg0->f2C4 -= arg0->f1F6;
            if (ang < 0x801U) {
                arg0->f2C4 += arg0->f1F6 * 2;
            }
            arg0->f2C -= 0xC8;
            diff = g_game_state.s18000.f1CB4->fC10 - arg0->f2C;
            if (diff < 0) {
                diff = -diff;
            }
            if ((u16)diff < 0xC8U) {
                arg0->f04.b.b2 = 7;
            }
            g_embryo_set_orbit_pos(arg0, 0x12C, arg0->f2C4 + g_game_state.s18000.f1AE6);
            actor_turn_toward_xz(arg0, g_game_state.s18000.f1AA8.w, g_game_state.s18000.f1AB0.w, 0x400);
            arg0->f2C6 -= g_embryo_read_struggle_input() * 0x10;
            if (arg0->f2C6 < 0) {
                arg0->f04.b.b2 = 9;
                arg0->f66 += 0x800;
            }
        }
        break;
    case 7:
        arg0->f1E8.w = 0x08000700;
        arg0->f04.b.b2 = 8;
        arg0->f1F4 = (actor_rand_u8() & 0xF) + 0x2D;
        if (--arg0->f1F2 < 0) {
            arg0->f2C8 |= 1;
        }
        if (pl_apply_damage(0xA, 0) == 2) {
            arg0->f04.b.b2 = 0xB;
            g_game_state.s18000.f1A3C |= 0x100;
            g_game_state.s18000.f1CEF |= 0x80;
            break;
        }
    case 8:
        {
            skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
            ox = g_game_state.s18000.f1AA8.w;
            g_game_state.s18000.f1AA8.w = g_game_state.s18000.f1CB4->fC0C;
            oz = g_game_state.s18000.f1AB0.w;
            g_game_state.s18000.f1AB0.w = g_game_state.s18000.f1CB4->fC14;
            g_embryo_set_orbit_pos(arg0, 0x15E, arg0->f2C4 + g_game_state.s18000.f1AE6);
            g_game_state.s18000.f1AA8.w = ox;
            g_game_state.s18000.f1AB0.w = oz;
            actor_turn_toward_xz(arg0, ox, oz, 0x400);
            if (--arg0->f1F4 == -1) {
                arg0->f04.b.b2 = 9;
                arg0->f66 += 0x800;
            }
            if (!(arg0->f1F4 & 3) && arg0->f1F4 >= 0xB) {
                Part *p = arg0->f234;
                sv.vx = 0x64;
                sv.vy = 0xC8;
                sv.vz = 0;
                esp_spawn_basic((((actor_rand_u8() & 0xFF) * 2) + 0x5F4) | 0x10000, arg0->f66 - (((actor_rand_u8() & 0xFF) * 4) - 0xA00), p[3].f38, &sv);
            }
            if (!(arg0->f1F4 & 7)) {
                sndmgr_queue_actor_sfx(tbl.raw[actor_rand_u8() & 3], arg0);
                pad_rumble_add_small((actor_rand_u8() & 1) + 1, actor_rand_u8() & 3);
                pad_rumble_add_large((actor_rand_u8() & 3) + 2, 0x96, actor_rand_u8() & 3);
            }
        }
        break;
    case 9:
        arg0->f1E2 = 0x64;
        arg0->f1E0 = 0x78;
        arg0->f04.b.b2 = 0xA;
        arg0->f1E4 = 0;
        arg0->f1F4 = 0;
        arg0->f1E8.w = 0x03000000;
        arg0->f66 = (arg0->f66 + 0x900) - ((actor_rand_u8() & 0xFF) * 2);
        if (arg0->f2C8 & 1) {
            u32 r = actor_rand_u8();
            u16 vy = g_game_state.s18000.f1AE6;
            arg0->f1E2 = 0x12C;
            arg0->f1E0 = 0xC8;
            arg0->f66 = vy - (((r & 0xFF) * 2) + 0x100);
        }
        if (!(g_game_state.s18000.f1CEF & 0x80)) {
            u8 st = g_game_state.s18000.f1A84.b.b0;
            if ((st | (((u32)arg0 << 1) & 1U)) == 5) {
                g_game_state.s18000.f1A84.b.b2 = 2;
                if (st == 5) {
                    goto c9_done;
                }
            }
            g_game_state.s18000.f1A84.b.b0 = 5;
            g_game_state.s18000.f1A84.b.b1 = 0;
            g_game_state.s18000.f1A84.b.b2 = 2;
            g_game_state.s18000.f1CD0 = arg0;
            g_game_state.s18000.f1CA4 = arg0->f224;
            g_game_state.s18000.f1CA8 = arg0->f228;
        c9_done:;
        }
        g_game_state.s18000.f1A78 |= 1;
        arg0->f26F &= 0x7F;
    case 10:
        if (arg0->f1E8.b.b1 == 1) {
            g_game_state.s18000.f1A78 &= 0xFFFE;
        }
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        actor_apply_local_vel_yz(arg0, 0, 0);
        arg0->f1E2 += arg0->f1F4 * 0xF;
        arg0->f1F4++;
        if (arg0->f25E < arg0->f2C) {
            arg0->f2C = arg0->f25E;
            arg0->f04.w = 0x01010000;
            if (arg0->f2C8 & 1) {
                arg0->f04.w = 0x03010000;
                arg0->f26E = 0;
            }
        }
        break;
    case 11:
        arg0->f1E8.w = 0x0F000F00;
        arg0->f04.b.b2 = 0xC;
        arg0->f1F4 = 0x78;
        arg0->f1F6 = 0xFA;
        g_game_state.s18000.f1C72 = -1;
        g_game_state.s18000.f1A84.b.b2 = 4;
        g_game_state.s18000.f1CEF |= 0x80;
        arg0->f2C -= 0x64;
        arg0->f234[2].f00 |= 0x4000;
        arg0->f234[3].f00 |= 0x4000;
        arg0->f212 = 0x1000;
        arg0->f00 |= 0x800;
        pad_rumble_add_small(2, 0);
        pad_rumble_add_large(3, 0x96, 0);
        pad_rumble_add_small(1, 3);
        pad_rumble_add_large(2, 0x96, 5);
        pad_rumble_add_small(2, 7);
        pad_rumble_add_large(4, 0x96, 9);
        pad_rumble_add_small(3, 0xC);
        pad_rumble_add_large(2, 0x96, 0x10);
        pad_rumble_add_small(2, 0x12);
        pad_rumble_add_large(4, 0x96, 0x14);
        pad_rumble_add_small(1, 0x16);
        pad_rumble_add_large(3, 0x96, 0x1A);
        pad_rumble_add_small(3, 0x16);
        pad_rumble_add_large(3, 0x96, 0x1F);
        pad_rumble_add_small(3, 0x1D);
        pad_rumble_add_ramp(0x14, 0xC8, 0x64, 0x25);
        pad_rumble_add_small(2, 0x25);
        pad_rumble_add_small(3, 0x29);
        pad_rumble_add_small(3, 0x30);
        pad_rumble_add_small(2, 0x37);
        pad_rumble_add_large(0x50, 0x8C, 0x37);
        pad_rumble_add_small(5, 0x46);
        pad_rumble_add_large(0xF, 0xFA, 0x4B);
        pad_rumble_add_small(3, 0x5A);
        pad_rumble_add_large(0xA, 0xFA, 0x5F);
        pad_rumble_add_ramp(0x5A, 0xC8, 0, 0x87);
    case 12:
        {
            arg0->f212 -= 0xF;
            skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
            ox = g_game_state.s18000.f1AA8.w;
            g_game_state.s18000.f1AA8.w = g_game_state.s18000.f1CB4->fC0C;
            oz = g_game_state.s18000.f1AB0.w;
            g_game_state.s18000.f1AB0.w = g_game_state.s18000.f1CB4->fC14;
            g_embryo_set_orbit_pos(arg0, arg0->f1F6, arg0->f2C4 + g_game_state.s18000.f1AE6);
            g_game_state.s18000.f1AA8.w = ox;
            g_game_state.s18000.f1AB0.w = oz;
            actor_turn_toward_xz(arg0, ox, oz, 0x400);
            if (--arg0->f1F4 == -1) {
                arg0->f04.b.b2 = 0xD;
            }
            if (!(arg0->f1F4 & 3)) {
                Part *p = arg0->f234;
                sv.vx = 0x64;
                sv.vy = 0xC8;
                sv.vz = 0;
                esp_spawn_basic((((actor_rand_u8() & 0xFF) * 2) + 0xDC4) | 0x10000, arg0->f66 - (((actor_rand_u8() & 0xFF) * 4) - 0xA00), p[3].f38, &sv);
                esp_spawn_basic((((actor_rand_u8() & 0xFF) * 2) + 0x5F4) | 0x10000, arg0->f66 - (((actor_rand_u8() & 0xFF) * 4) - 0xA00), p[3].f38, &sv);
                esp_spawn_basic((((actor_rand_u8() & 0xFF) * 2) + 0x5F4) | 0x10000, arg0->f66 - (((actor_rand_u8() & 0xFF) * 4) - 0xA00), p[3].f38, &sv);
                if (arg0->f1F4 < 0x1E) {
                    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 2) + 0x9DC) | 0x30000, arg0->f66 - (((actor_rand_u8() & 0xFF) * 4) - 0xA00), p[3].f38, &sv);
                }
            }
            if (!(arg0->f1F4 & 7)) {
                sndmgr_queue_actor_sfx(tbl.raw[actor_rand_u8() & 3], arg0);
            }
            if (arg0->f1F4 == 0x3C) {
                g_game_state.s18000.f1A84.b.b2 = 6;
                arg0->f234[1].f00 |= 0x4000;
                sndmgr_queue_actor_sfx(4, arg0);
            }
            if (arg0->f1F4 < 0x3C) {
                arg0->f1F6 -= 2;
                arg0->f2C += 5;
            }
            if (arg0->f1F4 == 5) {
                s32 i;
                Part *p = arg0->f234;
                Part *p2;
                sv.vx = 0x64;
                sv.vy = 0xC8;
                sv.vz = 0;
                esp_spawn_basic(0x11F40, arg0->f66 + 0x800, p[3].f38, &sv);
                p2 = arg0->f234;
                for (i = 10; i != 0; i--) {
                    p2->f00 |= 0x4000;
                    p2++;
                }
                sndmgr_queue_actor_sfx(4, arg0);
            }
        }
        break;
    case 13:
        arg0->f04.b.b2 = 0xE;
        g_player_state_word = 0x05000800;
        break;
    case 14:
        break;
    }
}

s32 g_embryo_read_struggle_input(void) {
    extern S_c76b0 g_game_state;

    s32 var_v1 = (g_game_state.f18268 & 0x34F) != 0;
    if (g_game_state.f19A7A & 2) {
        var_v1 += 3;
    }
    return var_v1;
}

void g_embryo_writhe_check(void) {

}

void g_embryo_writhe_update(EnemyWork *arg0, s32 arg1, s32 arg2) {
    extern void actor_apply_local_vel_xz(void *, s32);
    extern void actor_turn_toward_xz(void *, s32, s32, s32);
    extern void esp_spawn_basic(s32, s32, void *, s32);
    extern void skelanim_step_euler_keyframe(void *, s32, s32, s32);
    extern GState g_game_state;

    if (arg0->f28C < 0x190U && (g_game_state.f19A7A & 6)) {
        arg0->f04.word = 0x03010100;
        arg0->f26E = 0;
        arg0->f1E0 = 0;
        esp_spawn_basic(0x81FA0, (actor_rand_u8() & 0xFF) << 4, arg0->f14, 0);
        esp_spawn_basic(0x817D0, (actor_rand_u8() & 0xFF) << 4, arg0->f14, 0);
        esp_spawn_basic(0x817D0, (actor_rand_u8() & 0xFF) << 4, arg0->f14, 0);
        arg0->f1E8 = ((actor_rand_u8() & 7) << 16) + 0x09000000;
        arg0->f1F4 = 0;
        pad_rumble_add_small(1, 0);
        pad_rumble_add_large(5, 0x50, 0);
        return;
    }

    switch (arg0->f04.b.f06) {
    case 0:
        arg0->f1E8 = 0x01000F00;
        arg0->f04.b.f06 = 1;
        arg0->f1F4 = 0;
    case 1:
        actor_turn_toward_xz(arg0, g_game_state.f19AA8, g_game_state.f19AB0, 0x100);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        actor_apply_local_vel_xz(arg0, 0);
        arg0->f1E0 -= arg0->f1F4 * 2;
        arg0->f1F4++;
        if (arg0->f1E0 < 0) {
            arg0->f04.b.f06 = 2;
            arg0->f1F4 = (actor_rand_u8() & 0x1F) + 0x1E;
            arg0->f206 = 0;
        }
        break;
    case 2:
        arg0->f206 = 0;
        if (actor_calc_turn_step_xz(arg0, g_game_state.f19AA8, g_game_state.f19AB0, 0x200) != 0) {
            arg0->f206 = 1;
        }
        if (actor_calc_turn_step_xz(arg0, g_game_state.f19AA8, g_game_state.f19AB0, 0x20) == 0) {
            arg0->f206 = 0;
        }
        if (arg0->f206 != 0) {
            actor_turn_toward_xz(arg0, g_game_state.f19AA8, g_game_state.f19AB0, 0x80);
        }
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        if (--arg0->f1F4 == -1) {
            arg0->f04.b.f06 = 3;
            if (actor_rand_u8() & 1) {
                arg0->f04.b.f05 = 1;
                arg0->f04.b.f06 = 0;
            }
        }
        break;
    case 3:
        arg0->f1E8 = 0xF00;
        arg0->f04.b.f06 = 4;
        arg0->f1F6 = (actor_rand_u8() & 0xFF) + 0x1E;
    case 4:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        actor_apply_local_vel_xz(arg0, 0);
        actor_turn_toward_xz(arg0, g_game_state.f19AA8, g_game_state.f19AB0, -8);
        arg0->f1E0 += 0xA;
        if (arg0->f1E0 >= 0x65) {
            arg0->f1E0 = 0x64;
            arg0->f04.word = 0x01010000;
        }
        break;
    }
}

void g_embryo_emerge_check(void) {

}

void g_embryo_emerge_update(Work19 *arg0, s32 arg1, s32 arg2) {
    extern void esp_spawn_basic(s32, s32, void *, SVECTOR_u5 *);
    extern void gte_apply_matrix_sv_asm(void *, SVECTOR_u5 *, SVECTOR_u5 *);
    extern void sndmgr_queue_actor_sfx(s32, Work19 *);
    extern void skelanim_step_euler_keyframe(Work19 *, s32, s32, s32);
    extern GameState_u5 g_game_state;

    SVECTOR_u5 vec;
    Part19 *p;
    Part19 *base;
    s32 i;

    switch (arg0->state.bytes.phase) {
    case 0:
        arg0->f1E8 = 0x0C000000;
        arg0->state.bytes.phase = 1;
        arg0->f1F4 = 30;
        arg0->f206 = 90;
        p = arg0->f234;
        i = 10;
        do {
            p->f60 = 0xC0C0C0;
            p++;
        } while (--i);
        sndmgr_queue_actor_sfx(7, arg0);
    case 1:
        if (arg0->f206 == 60) {
            arg0->f234[1].f00 &= ~0x4000;
        }
        base = g_game_state.f19D40->f234;
        p = &base[4];
        vec.vx = arg0->f1F4;
        vec.vy = arg0->f1F4 / 5 + 60;
        vec.vz = 0x40 - (actor_rand_u8() & 0x7F);
        gte_apply_matrix_sv_asm(&base[4].f38, &vec, &vec);
        arg0->f28 = vec.vx + p->f4C;
        arg0->f2C = vec.vy + p->f50;
        arg0->f30 = vec.vz + p->f54;
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        arg0->f1F4 += 5;
        if (--arg0->f206 == -1) {
            arg0->state.bytes.phase = 2;
        }
        break;
    case 2:
        arg0->f1F4 = 0;
        arg0->state.bytes.phase = 3;
        arg0->f234[4].f00 &= ~0x4000;
        arg0->f234[5].f00 &= ~0x4000;
        arg0->f234[6].f00 &= ~0x4000;
        arg0->f234[7].f00 &= ~0x4000;
        arg0->f234[8].f00 &= ~0x4000;
        arg0->f234[9].f00 &= ~0x4000;
        sndmgr_queue_actor_sfx(7, arg0);
    case 3:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        arg0->f2C += arg0->f1F4;
        arg0->f1F4 += 30;
        if (arg0->f25E < arg0->f2C) {
            arg0->state.bytes.phase = 4;
            arg0->f1A2 = 3;
            arg0->f2C = arg0->f25E;
            arg0->f26F &= 0x7F;
        }
        break;
    case 4:
        arg0->f1E8 = 0x0B000300;
        arg0->f1F4 = (actor_rand_u8() & 0x1F) + 120;
        arg0->state.bytes.phase = 5;
        arg0->f1F6 = 1;
        arg0->f00 |= 0x04000000;
        sndmgr_queue_actor_sfx(5, arg0);
    case 5:
        arg0->f212 += 18 + arg0->f1F6 * 30;
        arg0->f1F6 *= -1;
        if (arg0->f212 > 0x1000) {
            arg0->f212 = 0x1000;
        }
        if (arg0->f1F4 == 60) {
            arg0->f1E8 = 0x09000300;
        }
        if ((arg0->f1F4 & 0x3F) && !(actor_rand_u8() & 0x1F)) {
            sndmgr_queue_actor_sfx(5, arg0);
        }
        arg0->f1E0 = 16 - (actor_rand_u8() & 0x1F);
        arg0->f1E4 = 16 - (actor_rand_u8() & 0x1F);
        arg0->f28 += arg0->f1E0;
        arg0->f30 += arg0->f1E4;
        arg0->f66 -= (actor_rand_u8() & 0xFF) - 0x80;
        if (arg0->f1F4 < 90) {
            i = 10;
            p = arg0->f234;
            do {
                p->f60 += 0xFFFEFEFF;
                p++;
            } while (--i);
        }
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400);
        if (--arg0->f1F4 == -1) {
            arg0->state.word = 0x01010000;
            arg0->f1E0 = 80;
            arg0->f00 &= ~0x800;
        }
        if (arg0->f28C < 400U && (g_game_state.f19A7A & 6)) {
            arg0->state.word = 0x03010100;
            arg0->f26E = 0;
            arg0->f1E0 = 0;
            esp_spawn_basic(0x00081FA0, (actor_rand_u8() & 0xFF) << 4, &arg0->f14, NULL);
            esp_spawn_basic(0x000817D0, (actor_rand_u8() & 0xFF) << 4, &arg0->f14, NULL);
            esp_spawn_basic(0x000817D0, (actor_rand_u8() & 0xFF) << 4, &arg0->f14, NULL);
            arg0->f1E8 = ((actor_rand_u8() & 7) << 16) + 0x09000000;
            arg0->f1F4 = 0;
            pad_rumble_add_small(1, 0);
            pad_rumble_add_large(5, 80, 0);
        }
        break;
    }
}

void g_embryo_stalk_check(void) {

}

void g_embryo_stalk_update(Work_u7 *arg0, s32 arg1, s32 arg2) {
    extern void actor_apply_local_vel_xz(Work_u7 *, s32);
    extern void actor_turn_toward_xz(Work_u7 *, s32, s32, s32);
    extern void actor_extract_anim_root_delta(Work_u7 *, s32, s32, s32);
    extern void esp_spawn_basic(s32, s32, void *, s32);
    extern s32 skelanim_step_euler_keyframe(Work_u7 *, s32, s32, s32);
    extern GState_u7 g_game_state;

    if (arg0->f28C < 0x190U && (g_game_state.f19A7A & 6)) {
        arg0->state.word = 0x03010100;
        arg0->f26E = 0;
        arg0->f1E0 = 0;
        esp_spawn_basic(0x81FA0, (actor_rand_u8() & 0xFF) * 0x10, arg0->f14, 0);
        esp_spawn_basic(0x817D0, (actor_rand_u8() & 0xFF) * 0x10, arg0->f14, 0);
        esp_spawn_basic(0x817D0, (actor_rand_u8() & 0xFF) * 0x10, arg0->f14, 0);
        arg0->f1E8 = ((actor_rand_u8() & 7) << 16) + 0x09000000;
        arg0->f1F4 = 0;
        pad_rumble_add_small(1, 0);
        pad_rumble_add_large(5, 0x50, 0);
        return;
    }
    switch (arg0->state.bytes.phase) {
    case 0:
        arg0->f1E8 = 0xF00;
        arg0->state.bytes.phase = 1;
        arg0->f1F4 = 0;
    case 1:
        actor_turn_toward_xz(arg0, g_game_state.f19AA8, g_game_state.f19AB0, 0x40);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        actor_apply_local_vel_xz(arg0, 0);
        arg0->f1E0 -= arg0->f1F4 * 5;
        arg0->f1F4++;
        if (arg0->f1E0 < 0) {
            arg0->state.bytes.phase = 2;
            arg0->f1F4 = (actor_rand_u8() & 0x1F) + 0x3C;
            arg0->f206 = 0;
        }
        break;
    case 2:
        if (arg0->f28C < 0x9C4U) {
            arg0->state.bytes.phase = 3;
            arg0->f1E8 = 0x0D000700;
            actor_turn_toward_xz(arg0, g_game_state.f19AA8, g_game_state.f19AB0, 0x100);
            break;
        }
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        if (--arg0->f1F4 == -1) {
            arg0->state.word = 0x01010000;
            arg0->f1E0 = 0x50;
        }
        break;
    case 3:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200) != 0) {
            arg0->state.word = 0x01010000;
            arg0->f1E0 = 0x64;
            arg0->f1E4 = 0;
        } else {
            actor_apply_local_vel_xz(arg0, 0);
        }
        break;
    }
}

void g_embryo_set_orbit_pos(void *arg0, s16 arg1, s16 arg2) {
    extern s32 gte_apply_matrix_sv_asm();
    extern S_800c76b0 g_game_state;

    SVECTOR_u8 sv;
    MATRIX mat;

    sv.vx = 0;
    sv.vy = arg2;
    sv.vz = 0;
    gte_rot_matrix_yxz(&sv, &mat);
    sv.vx = arg1;
    sv.vy = 0;
    sv.vz = 0;
    gte_apply_matrix_sv_asm(&mat, &sv, &sv);
    (*(s32 *)((s8 *)(arg0) + (0x28))) = sv.vx + g_game_state.unk19AA8;
    (*(s32 *)((s8 *)(arg0) + (0x30))) = sv.vz + g_game_state.unk19AB0;
}

void g_embryo_damage_noop(void) {

}

void g_embryo_die_dispatch(void *arg0) {
    k_g_embryo_die_weapon_tbl[(s32)(*(u8 *)((s8 *)(arg0) + (5))) - 1](arg0);
}

void g_embryo_die_splat(Work19_u11 *arg0, s32 arg1, s32 arg2) {
    extern void actor_apply_local_vel_xz(Work19_u11 *, s32);
    extern void esp_spawn_basic(s32, s32, void *, SVECTOR_u11 *);
    extern void sndmgr_queue_actor_sfx(s32, Work19_u11 *);
    extern void skelanim_step_euler_keyframe(Work19_u11 *, s32, s32, s32);

    SVECTOR_u11 vec;
    Sub208 *s2 = arg0->f208;
    Part19_u11 *p;
    s32 i;

    switch (arg0->f04.b.b2) {
    case 0:
        arg0->f1E8.w = ((actor_rand_u8() & 7) << 16) + 0x09000F00;
        arg0->f04.b.b2 = 1;
        arg0->f1F4 = 0;
        p = arg0->f234;
        esp_spawn_basic(0x000817D0, 0, &p->f38, NULL);
        arg0->f1F2 = -1;
        arg0->f207 = 0;
        if (arg0->f04.b.b1 == 9 || arg0->f04.b.b1 == 10 || arg0->f04.b.b1 == 16 || arg0->f04.b.b1 == 17) {
            esp_spawn_basic((((actor_rand_u8() & 0xFF) << 2) + 0xC18) | 0x05040000, arg0->f66, &arg0->f14, NULL);
            arg0->f207 = 1;
        }
        if (arg0->f04.b.b1 == 11 || arg0->f04.b.b1 == 14) {
            esp_spawn_basic((((actor_rand_u8() & 0xFF) << 2) + 0xC18) | 0x040F0000, arg0->f66, &arg0->f14, NULL);
            arg0->f207 = 1;
        }
        if (arg0->f04.b.b1 == 12) {
            arg0->f1E0 = 0;
            arg0->f1E4 = 0;
        }
        sndmgr_queue_actor_sfx(3, arg0);
    case 1:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        actor_apply_local_vel_xz(arg0, 0);
        arg0->f1E0 -= arg0->f1F4 * 20;
        arg0->f1F4++;
        if (arg0->f1E0 < 0) {
            arg0->f04.b.b2 = 2;
            arg0->f1F4 = actor_rand_u8() & 7;
            p = arg0->f234;
            i = 10;
            do {
                p->f00 |= 0x2000;
                p->f124 = 0x1000;
                p->f126 = 0x1000;
                p->f128 = 0x1000;
                p++;
            } while (--i);
        }
        break;
    case 2:
        if (arg0->f1F4 == 30 || arg0->f1F4 == 60) {
            arg0->f1E8.b.b2 = 7;
            arg0->f1E8.b.b0++;
        }
        if (!(++arg0->f1F4 & 0x1F) && arg0->f207 == 0) {
            p = arg0->f234;
            vec.vx = ((actor_rand_u8() & 0xFF) >> 1) + 0x40;
            vec.vy = 200;
            vec.vz = 0x40 - ((actor_rand_u8() & 0xFF) >> 1);
            esp_spawn_basic(0x000805F4, (actor_rand_u8() & 0xFF) << 4, &p->f38, &vec);
        }
        p = arg0->f234;
        i = 10;
        do {
            p->f124 += 10;
            p->f126 -= 40;
            p->f128 += 10;
            p++;
        } while (--i);
        p = arg0->f234;
        if (p->f60.b.b3 != 0x20) {
            i = 10;
            do {
                p->f60.w += 0xFFFEFFFF;
                p++;
            } while (--i);
            p--;
        }
        if ((s2->f18.w & 0x00FF0000) != 0x00200000) {
            s2->f18.w -= 0x00040000;
            s2->f18.w += 0x03000300;
            s2->f18.b.b3 = 1;
            s2->f04 += 10;
            s2->f06 += 10;
        }
        if (p->f126 < 0) {
            arg0->f04.b.b2 = 3;
        }
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        break;
    case 3:
        arg0->f04.w = 0x07000000;
        break;
    }

    if (arg0->f2C < arg0->f25E) {
        arg0->f2C += 100;
        if (arg0->f2C >= arg0->f25E) {
            arg0->f2C = arg0->f25E;
        }
    }
}

void g_embryo_state4_noop(void) {

}

void g_embryo_dead_dissolve(Work_u13 *arg0, s32 arg1, s32 arg2) {
    extern void skelanim_step_euler_keyframe(Work_u13 *, s32, s32, s32);

    s32 pad[2];
    Sub208_u13 *sub = arg0->f208;
    Part_u13 *p;
    s32 i;

    switch (arg0->f05) {
    case 0:
        arg0->f1F2 = -1;
        arg0->f05 = 1;
        arg0->f1E8 = 0x09000000;
        arg0->f1F4 = 0;
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
    case 1:
        if (++arg0->f1F4 == 0x1F) {
            i = 10;
            p = arg0->f234;
            do {
                mirror_post_pass_noop(&p->f04, 1);
                p->f04 |= 2;
                p->f60 -= 0x103010;
                p++;
                i--;
            } while (i != 0);
        }
        if (arg0->f1F4 >= 0x1F) {
            p = arg0->f234;
            i = 10;
            if ((u8)p->f60 != 0) {
                do {
                    p->f60 -= 0x10001;
                    p++;
                    i--;
                } while (i != 0);
            }
            p = arg0->f234;
            i = 10;
            if (p->f60 & 0xFF00) {
                do {
                    p->f60 -= 0x100;
                    p++;
                    i--;
                } while (i != 0);
            }
        }
        p = arg0->f234;
        if ((p->f60 & 0xFFFFFF) == 0) {
            arg0->f05 = 2;
        }
        if (sub->f18 & 0xFF0000) {
            sub->f18 -= 0x10000;
        }
        if (sub->f18 & 0xFF000000) {
            sub->f18 -= 0x02000200;
        }
        ((u8 *)&sub->f18)[3] = 1;
        break;
    case 2:
        em_mgr_free_enemy(arg0);
        sub->f0E = 0;
        break;
    }
}

void g_embryo_pl_latched_dispatch(void *arg0) {
    ((s32 (*)()) (&k_g_embryo_pl_latched_tbl)[(*(u8 *)((s8 *)(arg0) + (5)))])();
}

void g_embryo_pl_latched_update(Work_u15 *arg0, s32 arg1, s32 arg2) {
    extern void actor_apply_local_vel_xz(Work_u15 *, s32);
    extern void actor_extract_anim_root_delta(Work_u15 *, s32, s32, s32);
    extern void esp_spawn_basic(s32, s16, void *, s32);
    extern s32 skelanim_step_euler_keyframe(Work_u15 *, s32, s32, s32);

    s32 pad[2];
    Part178 *p;

    switch (arg0->f04.b.b2) {
    case 0:
        arg0->f1E8.w = 0x700;
        arg0->f04.b.b2 = 1;
        sndmgr_queue_sfx_3d(0x04000001, &arg0->f28);
    case 1:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        break;
    case 2:
        arg0->f1E8.w = 0x04000700;
        arg0->f04.b.b2 = 3;
        arg0->f26F &= 0x7F;
    case 3:
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100) != 0) {
            arg0->f04.w = 0x01000000;
        }
        break;
    case 4:
        p = arg0->f234;
        arg0->f1E8.w = 0x01000F00;
        arg0->f04.b.b2 = 5;
        arg0->f25C = 1;
        p->f130 = 0x40;
        p->f134 = 0x101010;
        p->f00 |= 0x80;
        goto lbl_150;
    case 6:
        p = &arg0->f234[8];
        arg0->f1E8.w = 0x02000F00;
        arg0->f04.b.b2 = 7;
        p->f00 |= 0x80;
        p->f130 = 0x40;
        p->f134 = 0x101010;
    case 5:
    case 7:
    lbl_150:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        break;
    case 8:
        arg0->f1E8.w = 0x03000F00;
        arg0->f04.b.b2 = 9;
        p = &arg0->f234[8];
        esp_spawn_basic(0x213E8, arg0->f66, p->f38, 0);
        esp_spawn_basic(0x21000, (s16)(arg0->f66 + 0x800), p->f38, 0);
    case 9:
        {
            Part178 *base = arg0->f234;
            p = &base[8];
            if (arg0->f1E8.b.b1 < 0xF && !(arg0->f1E8.b.b1 & 1)) {
                esp_spawn_basic(((actor_rand_u8() & 0xFF) << 3) + 0x400, arg0->f66, base[8].f38, 0);
            }
            if (arg0->f1E8.b.b1 == 0x2D || arg0->f1E8.b.b1 == 0x30 || arg0->f1E8.b.b1 == 5) {
                esp_spawn_basic(0x21000, arg0->f66, p->f38, 0);
            }
        }
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        arg0->f04.b.b2 += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        actor_apply_local_vel_xz(arg0, 0);
        break;
    case 10:
        arg0->f04.w = 0x07000000;
        break;
    }
}

void g_embryo_pl_death_dispatch(void *arg0) {
    ((s32 (*)()) (&k_g_embryo_pl_death_tbl)[(*(u8 *)((s8 *)(arg0) + (5)))])();
}

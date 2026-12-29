/* Merged Pure-C TU: ovl11/ovl11_mod_06 (9 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;
typedef struct {
    u32 f00;
    u8 pad04[0x1A];
    u16 f1E;
    u8 pad20[2];
    u16 f22;
    u8 pad24[2];
    u16 f26;
    u8 pad28[0x10];
    u8 f38[0x28];
    u32 f60;
    u8 pad64[0xCC];
    s16 f130;
    s16 f132;
    s8 f134;
    s8 f135;
    s16 f136;
    u8 pad138[0x40];
} Part11;
typedef struct {
    u32 f00;
    union {
        u32 word;
        struct {
            u8 main_state;
            u8 death_type;
            u8 sub_state;
            u8 sub_timer;
        } parts;
    } state;
    u8 pad08[0x5E];
    s16 f66;
    u8 pad68[0xC4];
    s16 f12C;
    s16 f12E;
    u8 pad130[4];
    s16 f134;
    s16 f136;
    s16 f138;
    s16 f13A;
    u8 pad13C[0x6C];
    s16 f1A8;
    u16 f1AA;
    u8 pad1AC[0x34];
    s16 f1E0;
    u8 pad1E2[6];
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
    u8 pad1F4[0x12];
    s8 f206;
    s8 f207;
    u8 pad208[0x2C];
    Part11 *f234;
    u8 pad238[0x24];
    u8 f25C;
    u8 pad25D[0x11];
    u8 f26E;
    u8 f26F;
    u8 pad270[0x46];
    u16 f2B6;
} Work11;
typedef struct {
    u8 pad0[0x19A5C];
    u32 f19A5C;
} GameState;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
} SVECTOR_u1;
typedef struct {
    u32 f00;
    union { s32 w; struct { u8 b0, b1, b2, b3; } b; } f04;
    u8 pad08[0x5E];
    s16 f66;
    u8 pad68[0x142];
    u16 f1AA;
    u8 pad1AC[0x3C];
    s32 f1E8;
    u8 pad1EC[0x48];
    u8 *f234;
    u8 pad238[0x24];
    u8 f25C;
    u8 pad25D[0x12];
    u8 f26F;
    u8 pad270[0x46];
    u16 f2B6;
} Work;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x1A80];
        s32 f1A80;
    } s18000;
    u8 pad_gap[0x8000 - 0x1A84];
    struct {
        u8 pad0[0x1962];
        u8 f1962;
    } s20000;
} GameState_u2;
typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR_u3;
typedef union {
    s32 w;
    struct { s16 hi, lo; } h;
} WordHalf;
typedef struct {
    u8 pad0[0x19AA8];
    WordHalf f19AA8;
    s32 f19AAC;
    WordHalf f19AB0;
    u8 pad19AB4[0x7EAE];
    u8 f21962;
} GlobalC76B0;
typedef struct {
    u8 pad0[0x1E];
    u16 f1E;
    u8 pad20[2];
    u16 f22;
    u8 pad24[2];
    u16 f26;
    u8 pad28[0x10];
    u8 f38[0xF9];
    u8 f131;
    u8 pad132[0x46];
} Part11_u4;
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
    u8 pad08[0x22];
    s16 f2A;
    u8 pad2C[6];
    s16 f32;
    u8 pad34[0x1AC];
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
    u8 pad1F6[0x10];
    s8 f206;
    u8 pad207[0x2D];
    Part11_u4 *f234;
    u8 pad238[0x24];
    u8 f25C;
    u8 pad25D[0x12];
    u8 f26F;
    u8 pad270[0x2C];
    Part11_u4 *f29C;
    u8 pad2A0[0x16];
    u16 f2B6;
} Work11_u4;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x1AAA];
        s16 f1AAA;
        u8 pad1AAC[6];
        s16 f1AB2;
    } s18000;
} GameState_u4;
typedef struct {
    u8 a[3][3];
} Tbl9;
typedef struct {
    u32 flags;
    u8 pad04[0x1A];
    u16 f1E;
    u8 pad20[2];
    u16 f22;
    u8 pad24[2];
    u16 f26;
    u8 pad28[0x10];
    u8 f38[0x28];
    u32 f60;
    u8 pad64[0xCC];
    s16 f130;
    s16 f132;
    s8 f134;
    s8 f135;
    s16 f136;
    u8 pad138[0x40];
} Part11_u5;
typedef struct {
    u8 pad0[4];
    s32 f04;
} Work11Hdr;
typedef struct {
    u8 pad0[4];
    u8 f04;
    u8 f05;
    u8 f06;
    u8 f07;
    u8 pad08[0x5E];
    s16 f66;
    u8 pad68[0x142];
    u16 f1AA;
    u8 pad1AC[0x34];
    s16 f1E0;
    u8 pad1E2[6];
    s32 f1E8;
    u8 pad1EC[0x1B];
    s8 f207;
    u8 pad208[0x2C];
    Part11_u5 *f234;
    u8 pad238[0x24];
    u8 f25C;
    u8 pad25D[0x12];
    u8 f26F;
    u8 pad270[0x46];
    u16 f2B6;
    u8 pad2B8[0x18];
    u8 f2D0;
} Work11_u5;
typedef struct {
    u8 pad0[0x1E9];
    u8 f1E9;
    u8 f1EA;
} Work11Alt;

extern s32 g_player_actor;
extern Tbl9 k_zombie_down_die_anim_tbl;
extern s32 k_zombie_event_state_tbl;

extern s32 actor_same_facing_hemi(Work11_u4 *, void *);
void zombie_die_back_fall(Work11_u4 *arg0, s32 arg1, s32 arg2);

void zombie_die_fall(Work11 *arg0, s32 arg1, s32 arg2) {
    extern u32 actor_rand_u8(void);
    extern void actor_pin_foot_ik_anchor(Work11 *, s32, s32);
    extern void actor_set_defeated_flag(Work11 *);
    extern void esp_spawn_basic(s32, s32, void *, SVECTOR *);
    extern void sndmgr_queue_actor_sfx(s32, Work11 *);
    extern u32 skelanim_step_euler_keyframe(Work11 *, s32, s32, s32);
    extern void zombie_apply_burn_fx(Work11 *);
    extern void zombie_apply_acid_fx(Work11 *);
    extern void zombie_apply_char_fx(Work11 *);
    extern void zombie_spawn_spark_fx(Work11 *);
    extern GameState g_game_state;

    u8 tbl[2] = { 1, 2 };
    SVECTOR vec;
    Part11 *p;

    switch (arg0->state.parts.sub_state) {
    case 0:
        arg0->f206 = actor_rand_u8() & 1;
        if (arg0->f2B6 & 0x2000) {
            arg0->f206 = 0;
        }
        arg0->f2B6 &= ~4;
        if (arg0->f206 != 0) {
            arg0->f2B6 |= 4;
        }
        {
            s32 side = arg0->f206;
            u32 t = tbl[side];
            arg0->f25C |= 1;
            arg0->state.parts.sub_state = 1;
            arg0->f26F |= 0x80;
            arg0->f1E8.w = (t << 24) + (side * 0xA0000) + 0xF00;
        }
        if ((u8)(arg0->f26E % 3) != 0) {
            p = &arg0->f234[8];
            vec.vx = p->f1E;
            vec.vy = p->f22 + 300;
            vec.vz = p->f26;
            p = arg0->f234;
            esp_spawn_basic(0x1FA0, arg0->f66, &p->f38, &vec);
        } else {
            p = &arg0->f234[1];
            vec.vx = 0;
            vec.vy = 800;
            vec.vz = 0;
            esp_spawn_basic(0x17D0, arg0->f66, &p->f38, &vec);
        }
        sndmgr_queue_actor_sfx((actor_rand_u8() & 1) ? 0xD : 0xB, arg0);
        actor_set_defeated_flag(arg0);
        if (arg0->state.parts.death_type == 10 && !(arg0->f1AA & 0x80)) {
            zombie_apply_burn_fx(arg0);
        }
        arg0->f207 = 0;
        if (arg0->state.parts.death_type == 11) {
            zombie_apply_acid_fx(arg0);
            if (actor_rand_u8() & 1) {
                Part11 *base = arg0->f234;
                p = &base[8];
                base[8].f00 |= 0x10;
                p->f136 = -0x7FE2;
                p->f130 = 0;
                p->f132 = 0;
                p->f134 = 10;
                p->f135 = 10;
                p->f60 = 0x304040;
                esp_spawn_basic(0x040F0FA0, arg0->f66, &base[8].f38, NULL);
                arg0->f207 = 1;
            }
        }
        if ((arg0->state.parts.death_type == 9 || arg0->state.parts.death_type == 17) && !(arg0->f1AA & 0x80)) {
            zombie_apply_char_fx(arg0);
        }
        if (arg0->state.parts.death_type == 14) {
            zombie_spawn_spark_fx(arg0);
        }
        if (arg0->state.parts.death_type == 16 && !(arg0->f1AA & 0x80)) {
            zombie_apply_burn_fx(arg0);
        }
        arg0->f1E0 = 11;
    case 1:
        if ((u8)(arg0->f26E % 3) != 0) {
            if (arg0->f1E8.b.b1 >= arg0->f206 * 10 + 4 && arg0->f1E8.b.b1 <= arg0->f206 * 10 + 16) {
                if (arg0->f1E8.b.b1 & 1) {
                    p = &arg0->f234[8];
                    vec.vx = p->f1E;
                    vec.vy = p->f22 + 500;
                    vec.vz = p->f26;
                    p = arg0->f234;
                    esp_spawn_basic(((actor_rand_u8() & 0xFF) << 3) + 0xFD0,
                                  (actor_rand_u8() & 0xFF) << 4,
                                  &p->f38, &vec);
                }
            }
        }
        arg0->state.parts.sub_state += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        if (arg0->f1E8.b.b2 == 0) {
            actor_pin_foot_ik_anchor(arg0, 0, 1);
        }
        break;
    case 2:
        arg0->state.word = 0x07000000;
        if (!(actor_rand_u8() & 3) && !(arg0->f2B6 & 4) && arg0->f1A8 == 0 && arg0->f207 == 0 &&
            !(g_game_state.f19A5C & 0x10000000)) {
            arg0->f136 = 200;
            arg0->f138 = 200;
            arg0->f12C = 200;
            arg0->f12E = 200;
            arg0->f134 = -350;
            arg0->f13A = 350;
            arg0->f1F2 = 1;
            arg0->f00 = (arg0->f00 & 0xF3FFFFFF) | 0x04000000;
            arg0->f1AA = 0x2001;
            if (!(actor_rand_u8() & 7)) {
                arg0->state.word = 0x01000000;
            } else {
                arg0->state.word = 0x01020000;
            }
            arg0->f26F &= 0x7F;
        }
        break;
    }
}

void zombie_crawl_die(Work *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_rand_u8(void);
    extern void actor_set_defeated_flag(Work *);
    extern void esp_spawn_basic(s32, s16, void *, SVECTOR_u1 *);
    extern void sndmgr_queue_actor_sfx(s32, Work *);
    extern s32 skelanim_step_euler_keyframe(Work *, s32, s32, s32);
    extern void zombie_apply_burn_fx(Work *);
    extern void zombie_apply_acid_fx(Work *);
    extern void zombie_apply_char_fx(Work *);
    extern void zombie_spawn_spark_fx(Work *);

    u8 tbl[2] = { 1, 2 };
    SVECTOR_u1 sp18;

    switch (arg0->f04.b.b2) {
    case 0:
        {
            u8 *p234;
            arg0->f1E8 = 0x07000F00;
            arg0->f04.b.b2 = 1;
            arg0->f2B6 &= ~4;
            p234 = arg0->f234;
            arg0->f25C |= 1;
            arg0->f26F |= 0x80;
            sp18.vx = 0;
            sp18.vy = 0x12C;
            sp18.vz = 0;
            esp_spawn_basic(0x1FA0, arg0->f66, p234 + 0x38, &sp18);
        }
        sndmgr_queue_actor_sfx((actor_rand_u8() & 1) ? 0xD : 0xB, arg0);
        actor_set_defeated_flag(arg0);
        if (arg0->f04.b.b1 == 0xA && !(arg0->f1AA & 0x80)) {
            zombie_apply_burn_fx(arg0);
        }
        if (arg0->f04.b.b1 == 0xB && !(arg0->f2B6 & 0x1000)) {
            zombie_apply_acid_fx(arg0);
        }
        if ((arg0->f04.b.b1 == 9 || arg0->f04.b.b1 == 0x11) && !(arg0->f1AA & 0x80)) {
            zombie_apply_char_fx(arg0);
        }
        if (arg0->f04.b.b1 == 0xE) {
            zombie_spawn_spark_fx(arg0);
        }
    case 1:
        arg0->f04.b.b2 += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        break;
    case 2:
        arg0->f04.w = 0x07000000;
        break;
    }
}

typedef struct {
    u32 flags;
    u8 pad04[0x1A];
    s16 joint_x;
    u8 pad20[2];
    s16 joint_y;
    u8 pad24[2];
    s16 joint_z;
    u16 fly_yaw;
    s16 fly_pitch;
    s16 fly_speed;
    s16 fly_roll;
    u16 spin_yaw;
    s16 spin_rate;
    u8 pad34[4];
    u8 world_mtx[0x28];
    s32 blood_color;
    u8 pad64[0x44];
    s32 mesh_a;
    s32 mesh_b;
    s32 mesh_c;
    s32 mesh_d;
    u8 padB8[0xC];
    u16 mesh_h0;
    u16 mesh_h1;
    s32 mesh_e;
    s32 mesh_f;
    u8 padD0[0x41];
    u8 detach_timer;
    u8 pad112[0xC];
    s16 detach_vel;
    u8 pad120[0x10];
    union {
        struct {
            s32 fade_rate;
            s32 fade_color;
        } fade;
        struct {
            s16 dir_yaw;
            s16 vel_y;
            s16 vel_xz;
            s16 step_a;
            s16 step_b;
            s16 pad_13a;
            s16 gravity;
        } gib;
    } fx;
    u8 pad140[0x38];
} ZombieDeathPart;

typedef struct {
    u8 pad00[4];
    union {
        s32 word;
        struct {
            u8 main_state;
            u8 death_type;
            u8 sub_state;
            u8 sub_timer;
        } parts;
    } state;
    u8 pad08[0x22];
    s16 pos_x_lo;
    u8 pad2C[6];
    s16 pos_z_lo;
    u8 pad34[0x32];
    union {
        s16 s;
        u16 u;
    } yaw;
    u8 pad68[0x13C];
    s32 anim_bank_a;
    u8 pad1A8[2];
    u16 spawn_flags;
    u8 pad1AC[0x34];
    s16 vel_x;
    s16 vel_y;
    s16 vel_z;
    s16 vel_pad;
    union {
        s32 word;
        struct {
            u8 anim_id;
            u8 frame;
            u8 blend_step;
            u8 flags;
        } parts;
    } anim;
    u8 pad1EC[8];
    s16 wait_timer;
    union {
        s16 s;
        u16 u;
    } blood_timer;
    u8 pad1F8[0xE];
    s8 fall_side;
    s8 blow_side;
    u8 pad208[0x10];
    s32 anim_bank_b;
    u8 pad21C[0x18];
    ZombieDeathPart *parts;
    u8 pad238[0x24];
    u8 status_flags;
    u8 pad25D[3];
    s16 nav_x;
    s16 nav_z;
    u8 pad264[8];
    u16 hit_flags;
    u8 pad26E[1];
    u8 invuln_flags;
    u8 pad270[0x44];
    u8 walk_anim_id;
    u8 pad2B5[1];
    u16 zombie_flags;
    u8 pad2B8[0x15];
    u8 back_fall_flag;
} ZombieDeathActor;

void zombie_die_head_blowoff(ZombieDeathActor *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_apply_local_vel_xz();
    extern s32 actor_turn_toward_xz();
    extern s32 actor_extract_anim_root_delta();
    extern u32 actor_rand_u8(void);
    extern s32 actor_pin_foot_ik_anchor();
    extern s32 actor_set_defeated_flag();
    extern s32 esp_spawn_basic();
    extern s32 esp_kill_by_bank_id();
    extern s32 sndmgr_queue_actor_sfx();
    extern s32 skelanim_step_euler_keyframe();
    extern void zombie_apply_char_fx(void *);
    extern GameState_u2 g_game_state;

    s16 sp10[2] = { -450, 250 };
    SVECTOR sp18;
    u8 sp20[2] = { 2, 1 };

    if (arg0->back_fall_flag == 1) {
        zombie_die_back_fall((Work11_u4 *)arg0, arg1, arg2);
        return;
    }

    switch (arg0->state.parts.sub_state) {
    case 0: {
        ZombieDeathPart *p;
        if ((actor_rand_u8() & 3) != 0 && g_game_state.s18000.f1A80 >= 0 && arg0->state.parts.death_type != 9 && arg0->state.parts.death_type != 0x11) {
            arg0->back_fall_flag = 1;
            zombie_die_back_fall((Work11_u4 *)arg0, arg1, arg2);
            return;
        }
        if ((arg0->state.parts.death_type == 9 || arg0->state.parts.death_type == 0x11) && !(arg0->spawn_flags & 0x80)) {
            zombie_apply_char_fx(arg0);
        }
        if ((((s32)(actor_rand_u8() & 0xFF) >> (actor_rand_u8() & 7)) & 3) != 0 && arg0->state.parts.death_type == 9) {
            arg0->back_fall_flag = 1;
            zombie_die_back_fall((Work11_u4 *)arg0, arg1, arg2);
            return;
        }
        arg0->blow_side = (arg0->hit_flags & 0x20) >> 5;
        arg0->zombie_flags &= ~4;
        if (arg0->blow_side == 0) {
            arg0->zombie_flags |= 4;
        }
        arg0->state.parts.sub_state = 1;
        arg0->blood_timer.s = 10;
        arg0->anim.word = ((4 - arg0->blow_side) << 24) + 0x300;
        arg0->vel_x = sp10[arg0->blow_side];
        arg0->vel_z = 0;
        actor_apply_local_vel_xz(arg0, 0);
        arg0->status_flags = 1;
        {
            ZombieDeathPart *base = arg0->parts;
            arg0->invuln_flags |= 0x80;
            p = &base[8];
            p->flags |= (g_game_state.s20000.f1962 & 8) ? 0x4A : 0;
            p->fx.gib.dir_yaw = arg0->yaw.u + 0x800;
            p->fx.gib.vel_xz = 400;
            p->fx.gib.vel_y = -100;
            p->fx.gib.step_b = 0;
            p->fx.gib.step_a = 10;
            p->fx.gib.gravity = -50;
            p->blood_color = 0x00101030;
            esp_spawn_basic(0xBB8, (actor_rand_u8() & 0xFF) * 0x10, base[8].world_mtx, 0);
            esp_kill_by_bank_id(5, 3, base[8].world_mtx);
        }

        {
            ZombieDeathPart *base = arg0->parts;
            p = &base[9];
            if (!(arg0->zombie_flags & 0x20)) {
                ZombieDeathPart *b2;
                p->flags |= (g_game_state.s20000.f1962 & 8) ? 0x1062 : 0;
                p->fly_yaw = arg0->yaw.u + 0x800;
                p->fly_speed = 100;
                p->detach_vel = 0;
                p->fly_pitch = 0;
                p->detach_timer = 30;
                p->fly_roll = 0;
                p->spin_yaw = arg0->yaw.u;
                p->spin_rate = 0x400;
                b2 = arg0->parts;
                b2[10].flags |= 0x80;
                p = &b2[10];
                p->fx.fade.fade_rate = 0x40;
                p->fx.fade.fade_color = 0x00101010;
            } else {
                p->flags = 0;
                p[1].flags = 0;
                esp_kill_by_bank_id(5, 3, base[10].world_mtx);
                p[2].flags = 0;
                esp_kill_by_bank_id(5, 3, base[11].world_mtx);
            }
        }

        {
            ZombieDeathPart *base = arg0->parts;
            p = &base[12];
            if (!(arg0->zombie_flags & 0x40) && !(actor_rand_u8() & 1)) {
                p->flags |= (g_game_state.s20000.f1962 & 8) ? 0x1062 : 0;
                p->fly_yaw = arg0->yaw.u + 0x800;
                p->fly_speed = 100;
                p->detach_vel = 0;
                p->fly_pitch = 0;
                p->detach_timer = 30;
                p->fly_roll = 0;
                p->spin_yaw = arg0->yaw.u;
                p->spin_rate = 0x400;
                base[13].flags |= 0x80;
                p = &base[13];
                p->fx.fade.fade_rate = 0x40;
                p->fx.fade.fade_color = 0x00101010;
            }
        }
        {
            ZombieDeathPart *b2 = arg0->parts;
            b2[11].flags |= 0x80;
            p = &b2[11];
            p->fx.fade.fade_rate = 0x40;
            p->fx.fade.fade_color = 0x00101010;
        }

        p = arg0->parts;
        p->fx.fade.fade_rate = 0x20;
        p->fx.fade.fade_color = 0x20;
        p->flags |= 0x80;
        if (g_game_state.s20000.f1962 & 8) {
            ZombieDeathPart *b2 = arg0->parts;
            p = &b2[16];
            b2->mesh_a = p->mesh_a;
            b2->mesh_b = p->mesh_b;
            b2->mesh_c = p->mesh_c;
            b2->mesh_d = p->mesh_d;
            b2->mesh_h0 = p->mesh_h0;
            b2->mesh_h1 = p->mesh_h1;
            b2->mesh_f = p->mesh_f;
            b2->mesh_e = p->mesh_e;
        }

        p = arg0->parts;
        sp18.vx = 0;
        sp18.vy = -500;
        sp18.vz = 0;
        esp_spawn_basic(0x1F40, (s16)(arg0->yaw.u + ((actor_rand_u8() & 0xFF) * 0x10) - ((actor_rand_u8() & 0xFF) * 0x10)), p->world_mtx, &sp18);
        esp_spawn_basic((((actor_rand_u8() & 0xFF) + 0xFA0) * 4) | 0x08000000U, (actor_rand_u8() & 0xFF) * 0x10, p->world_mtx, &sp18);
        sndmgr_queue_actor_sfx(2, arg0);
        actor_set_defeated_flag(arg0);
        arg0->vel_x = 0xB;
    }
    case 1:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        arg0->state.parts.sub_state += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400);
        actor_apply_local_vel_xz(arg0, 0);
        if (arg0->blood_timer.s != 0) {
            if (!(arg0->blood_timer.u & 1)) {
                ZombieDeathPart *p = arg0->parts;
                esp_spawn_basic(0x1F40, (s16)(arg0->yaw.u + ((actor_rand_u8() & 0xFF) * 0x10) - ((actor_rand_u8() & 0xFF) * 0x10)), p->world_mtx, &arg0->vel_x);
                esp_spawn_basic(0x1F40, (s16)(arg0->yaw.u + ((actor_rand_u8() & 0xFF) * 0x10) - ((actor_rand_u8() & 0xFF) * 0x10)), p->world_mtx, &arg0->vel_x);
            }
            arg0->blood_timer.s -= 1;
        }
        break;
    case 2:
        if (actor_rand_u8() & 1) {
            arg0->state.parts.sub_state = 5;
            return;
        }
        arg0->anim.word = (sp20[arg0->blow_side] << 24) + ((arg0->blow_side * 15 + 10) << 16) + 0x700;
        arg0->state.parts.sub_state = 3;
    case 3:
        arg0->state.parts.sub_state += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        if (arg0->anim.parts.blend_step == 0) {
            actor_pin_foot_ik_anchor(arg0, 0, 1);
        }
        break;
    case 4:
        arg0->state.word = 0x07000000;
        break;
    case 5:
        arg0->state.parts.sub_state = 6;
        arg0->anim.word = (arg0->walk_anim_id << 24) + 0xF00;
        arg0->wait_timer = (actor_rand_u8() & 0x1F) + 0xF;
    case 6:
        arg0->wait_timer -= 1;
        if (arg0->wait_timer == -1) {
            arg0->state.parts.sub_state = 3;
            arg0->anim.word = 0x01000700;
            arg0->zombie_flags &= ~4;
        }
        actor_turn_toward_xz(arg0, arg0->nav_x, arg0->nav_z, 8);
        actor_extract_anim_root_delta(arg0, arg0->anim_bank_a, arg0->anim_bank_b, 0);
        skelanim_step_euler_keyframe(arg0, arg0->anim_bank_a, arg0->anim_bank_b, 0x100);
        actor_apply_local_vel_xz(arg0, 0);
        break;
    }
}

void zombie_die_blast(ZombieDeathActor *arg0, s32 arg1, s32 arg2) {
    extern void actor_apply_local_vel_xz();
    extern s16 actor_atan2_xz();
    extern void actor_turn_toward_xz();
    extern void actor_extract_anim_root_delta();
    extern u32 actor_rand_u8(void);
    extern void actor_pin_foot_ik_anchor();
    extern void actor_set_defeated_flag();
    extern void esp_spawn_basic();
    extern void esp_kill_by_bank_id();
    extern void sndmgr_queue_actor_sfx();
    extern s32 skelanim_step_euler_keyframe();
    extern GlobalC76B0 g_game_state;

    u8 sp10[2] = { 1, 2 };
    ZombieDeathPart *p;
    SVECTOR_u3 sp18;
    SVECTOR_u3 *sp18p;
    u8 one;

    switch (arg0->state.parts.sub_state) {
    case 0: {
        s16 dir;
        u8 *mtx;

        arg0->fall_side = actor_rand_u8() & 1;
        arg0->zombie_flags &= 0xFFFB;
        if (arg0->fall_side != 0) {
            arg0->zombie_flags |= 4;
        }
        p = &arg0->parts[8];
        arg0->anim.word = (sp10[arg0->fall_side] << 24) + (arg0->fall_side * 0xA0000) + 0x300;
        one = 1;
        arg0->state.parts.sub_state = one;
        arg0->invuln_flags |= 0x80;
        sp18.vx = p->joint_x;
        sp18.vy = p->joint_y + 0x12C;
        sp18.vz = p->joint_z;
        mtx = arg0->parts->world_mtx;
        sp18p = &sp18;
        esp_spawn_basic(0x1F40, arg0->yaw.s, mtx, sp18p);
        dir = actor_atan2_xz(arg0->pos_x_lo, arg0->pos_z_lo, g_game_state.f19AA8.h.lo, g_game_state.f19AB0.h.lo);
        sp18.vy -= 0x190;
        esp_spawn_basic(0x08001B58, dir, mtx, sp18p);
        esp_spawn_basic(0x00021F40, arg0->yaw.s, mtx, sp18p);
        arg0->status_flags = one;
        {
            ZombieDeathPart *base = arg0->parts;
            u32 flags = base[8].flags;
            p = &base[8];
            if (g_game_state.f21962 & 8) {
                flags |= 0x4A;
            }
            p->flags = flags;
            p->fx.gib.dir_yaw = dir + 0x800;
            p->fx.gib.vel_xz = 0x190;
            p->fx.gib.vel_y = -0x64;
            p->fx.gib.step_a = 0xA;
            p->fx.gib.step_b = 0;
            p->fx.gib.gravity = -0x32;
            p->blood_color = 0x00101040;
            esp_kill_by_bank_id(5, 3, base[8].world_mtx);
        }
        p = arg0->parts;
        p->fx.fade.fade_rate = 0x40;
        p->fx.fade.fade_color = 0x00101010;
        p->flags |= 0x80;
        sndmgr_queue_actor_sfx(2, arg0);
        actor_set_defeated_flag(arg0);
        arg0->vel_x = 0xB;
        if (actor_rand_u8() & 1) {
            arg0->state.parts.sub_state = 3;
            if (((u32)arg0 << 1) & 1U) { u8 *rp = (u8 *)p; ((void **)rp)[0] = sp18p; ((void **)rp)[1] = sp18p; ((void **)rp)[2] = sp18p; ((void **)rp)[3] = sp18p; ((void **)rp)[4] = sp18p; ((void **)rp)[5] = sp18p; ((void **)rp)[6] = sp18p; ((void **)rp)[7] = sp18p; ((void **)rp)[8] = sp18p; ((void **)rp)[9] = sp18p; ((void **)rp)[10] = sp18p; ((void **)rp)[11] = sp18p; ((void **)rp)[12] = sp18p; ((void **)rp)[13] = sp18p; ((void **)rp)[14] = sp18p; ((void **)rp)[15] = sp18p; ((void **)rp)[16] = sp18p; ((void **)rp)[17] = sp18p; ((void **)rp)[18] = sp18p; ((void **)rp)[19] = sp18p; ((void **)rp)[20] = sp18p; ((void **)rp)[21] = sp18p; ((void **)rp)[22] = sp18p; ((void **)rp)[23] = sp18p; ((void **)rp)[24] = sp18p; ((void **)rp)[25] = sp18p; ((void **)rp)[26] = sp18p; ((void **)rp)[27] = sp18p; ((void **)rp)[28] = sp18p; ((void **)rp)[29] = sp18p; ((void **)rp)[30] = sp18p; ((void **)rp)[31] = sp18p; ((void **)rp)[32] = sp18p; ((void **)rp)[33] = sp18p; ((void **)rp)[34] = sp18p; rp[256] = one; rp[257] = one; rp[258] = one; rp[259] = one; rp[260] = one; rp[261] = one; rp[262] = one; rp[263] = one; rp[264] = one; rp[265] = one; rp[266] = one; rp[267] = one; rp[268] = one; rp[269] = one; rp[270] = one; rp[271] = one; rp[272] = one; rp[273] = one; rp[274] = one; rp[275] = one; rp[276] = one; rp[277] = one; rp[278] = one; rp[279] = one; rp[280] = one; rp[281] = one; rp[282] = one; rp[283] = one; rp[284] = one; rp[285] = one; rp[286] = one; rp[287] = one; rp[288] = one; rp[289] = one; rp[290] = one; rp[291] = one; rp[292] = one; rp[293] = one; rp[294] = one; rp[295] = one; rp[296] = one; rp[297] = one; rp[298] = one; rp[299] = one; rp[300] = one; rp[301] = one; rp[302] = one; rp[303] = one; rp[304] = one; rp[305] = one; rp[306] = one; rp[307] = one; rp[308] = one; rp[309] = one; rp[310] = one; rp[311] = one; rp[312] = one; rp[313] = one; rp[314] = one; rp[315] = one; rp[316] = one; rp[317] = one; rp[318] = one; rp[319] = one; rp[320] = one; one = 2; }
            break;
        }
    }
    case 1:
        arg0->state.parts.sub_state += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        if (arg0->anim.parts.blend_step == 0) {
            actor_pin_foot_ik_anchor(arg0, 0, 1);
        }
        break;
    case 2:
        arg0->state.word = 0x07000000;
        break;
    case 3:
        arg0->state.parts.sub_state = 4;
        arg0->anim.word = (arg0->walk_anim_id << 24) + 0xF00;
        arg0->wait_timer = (actor_rand_u8() & 0x3F) + 0x1E;
    case 4:
        if (--arg0->wait_timer == -1) {
            arg0->state.parts.sub_state = 1;
            arg0->anim.word = 0x01000F00;
            arg0->zombie_flags &= 0xFFFB;
        }
        actor_turn_toward_xz(arg0, arg0->nav_x, arg0->nav_z, 8);
        actor_extract_anim_root_delta(arg0, arg0->anim_bank_a, arg0->anim_bank_b, 0);
        skelanim_step_euler_keyframe(arg0, arg0->anim_bank_a, arg0->anim_bank_b, 0x100);
        actor_apply_local_vel_xz(arg0, 0);
        break;
    }
}

void zombie_die_back_fall(Work11_u4 *arg0, s32 arg1, s32 arg2) {
    extern void actor_apply_local_vel_xz(Work11_u4 *, s32);
    extern s16 actor_atan2_xz(s16, s16, s16, s16);
    extern u32 actor_rand_u8(void);
    extern void actor_pin_foot_ik_anchor(Work11_u4 *, s32, s32);
    extern void actor_set_defeated_flag(Work11_u4 *);
    extern void esp_spawn_basic(s32, s32, void *, SVECTOR *);
    extern void sndmgr_queue_actor_sfx(s32, Work11_u4 *);
    extern u32 skelanim_step_euler_keyframe(Work11_u4 *, s32, s32, s32);
    extern GameState_u4 g_game_state;

    u8 tbl[2] = { 1, 2 };
    SVECTOR vec;
    s32 i;
    Part11_u4 *p;

    switch (arg0->f04.b.b2) {
    case 0:
        arg0->f25C |= 1;
        arg0->f26F |= 0x80;
        arg0->f1F4 = actor_atan2_xz(arg0->f2A, arg0->f32, g_game_state.s18000.f1AAA, g_game_state.s18000.f1AB2);
        i = (actor_rand_u8() & 3) + 1;
        if (arg0->f04.b.b1 != 0xC) {
            p = arg0->f234;
            vec.vx = 0;
            vec.vy = -300;
            vec.vz = 0;
            esp_spawn_basic(0x1FA0, arg0->f1F4, &p->f38, &vec);
            vec.vx = 0;
            vec.vy = -100;
            vec.vz = 0;
            esp_spawn_basic(0x17D0, arg0->f1F4, &p->f38, &vec);
            do {
                vec.vx = 0x100 - ((actor_rand_u8() & 0xFF) << 1);
                vec.vy = 0x38 - ((actor_rand_u8() & 0xFF) << 1);
                vec.vz = 0x100 - ((actor_rand_u8() & 0xFF) << 1);
                esp_spawn_basic((((actor_rand_u8() & 0xFF) << 2) + 0x600) | 0x09020000,
                              (s16)(arg0->f1F4 - (((actor_rand_u8() & 0xFF) << 2) - 0x200)),
                              &p->f38, &vec);
            } while (--i);
        } else {
            p = arg0->f29C;
            arg0->f206 = p->f131;
            p = &arg0->f234[arg0->f206];
            esp_spawn_basic(0x17D0, arg0->f1F4, &p->f38, NULL);
        }
        arg0->f206 = ~actor_same_facing_hemi(arg0, &g_player_actor) & 1;
        arg0->f2B6 &= ~4;
        if (arg0->f206 != 0) {
            arg0->f2B6 |= 4;
        }
        arg0->f1E8.w = (tbl[arg0->f206] << 24) + 0x000F0F00;
        arg0->f04.b.b2 = 1;
        sndmgr_queue_actor_sfx((actor_rand_u8() & 1) ? 0xD : 0xB, arg0);
        actor_set_defeated_flag(arg0);
        arg0->f1E0 = 0x190;
        arg0->f1E4 = 0;
    case 1:
        if (arg0->f04.b.b1 != 0xC) {
            if (arg0->f1E8.b.b1 >= arg0->f206 * 10 + 4 && arg0->f1E8.b.b1 <= arg0->f206 * 10 + 16) {
                if (arg0->f1E8.b.b1 & 1) {
                    p = &arg0->f234[8];
                    vec.vx = p->f1E;
                    vec.vy = p->f22 + 500;
                    vec.vz = p->f26;
                    p = arg0->f234;
                    esp_spawn_basic(((actor_rand_u8() & 0xFF) << 3) + 0xFD0,
                                  (actor_rand_u8() & 0xFF) << 4,
                                  &p->f38, &vec);
                }
            }
        }
        arg0->f04.b.b2 += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        actor_apply_local_vel_xz(arg0, arg0->f206 << 11);
        arg0->f1E0 -= 0x32;
        if (arg0->f1E0 < 0) {
            arg0->f1E0 = 0;
        }
        if (arg0->f1E0 == 0) {
            actor_pin_foot_ik_anchor(arg0, 0, 1);
        }
        break;
    case 2:
        arg0->f04.w = 0x07000000;
        break;
    }
}

void zombie_down_die(Work11_u5 *arg0, s32 arg1, s32 arg2) {
    extern u32 actor_rand_u8(void);
    extern void actor_set_defeated_flag(void *);
    extern void esp_spawn_basic(s32, s32, void *, SVECTOR *);
    extern void sndmgr_queue_actor_sfx(s32, void *);
    extern s32 skelanim_step_euler_keyframe(void *, s32, s32, s32);
    extern void zombie_apply_burn_fx(void *);
    extern void zombie_apply_acid_fx(void *);
    extern void zombie_apply_char_fx(void *);
    extern void zombie_spawn_spark_fx(void *);

    Tbl9 tbl;
    SVECTOR sv;
    Part11_u5 *p;

    tbl = k_zombie_down_die_anim_tbl;
    switch (arg0->f06) {
    case 0:
        arg0->f2B6 |= 4;
        if (arg0->f2D0 == 1) {
            arg0->f2B6 &= ~4;
        }
        if (((Work11Alt *)arg0)->f1E9 < tbl.a[arg0->f2D0][0]) {
            arg0->f1E8 = (tbl.a[arg0->f2D0][1] << 24) + 0x1F00;
            arg0->f207 = 0;
        } else {
            arg0->f2B6 &= ~4;
            arg0->f1E8 = (tbl.a[arg0->f2D0][2] << 24) + 0x1E1F00;
            arg0->f207 = 1;
        }
        arg0->f06 = 1;
        p = &arg0->f234[8];
        arg0->f25C |= 1;
        arg0->f26F |= 0x80;
        sv.vx = p->f1E;
        sv.vy = p->f22 + 0x12C;
        sv.vz = p->f26;
        p = arg0->f234;
        esp_spawn_basic(0x1FA0, arg0->f66, p->f38, &sv);
        sndmgr_queue_actor_sfx((actor_rand_u8() & 1) ? 0xD : 0xB, arg0);
        actor_set_defeated_flag(arg0);
        if (arg0->f05 == 0xA && !(arg0->f1AA & 0x80)) {
            zombie_apply_burn_fx(arg0);
        }
        if (arg0->f05 == 0xB) {
            zombie_apply_acid_fx(arg0);
            p = &arg0->f234[8];
            p->flags |= 0x10;
            p->f136 = -0x7FE2;
            p->f130 = 0;
            p->f132 = 0;
            p->f134 = 0xA;
            p->f135 = 0xA;
            p->f60 = 0x304040;
            esp_spawn_basic(0x040F0FA0, arg0->f66, p->f38, (SVECTOR *)0);
        }
        if (arg0->f05 == 9 || arg0->f05 == 0x11) {
            if (!(arg0->f1AA & 0x80)) {
                zombie_apply_char_fx(arg0);
            }
        }
        if (arg0->f05 == 0xE) {
            zombie_spawn_spark_fx(arg0);
        }
        arg0->f1E0 = 0xB;
    case 1:
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80) != 0) {
            if (arg0->f207 == 0) {
                arg0->f06 = 2;
            } else {
                arg0->f06 = 3;
            }
        }
        break;
    case 2:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80);
        if (((Work11Alt *)arg0)->f1EA == 0) {
            arg0->f06 = 3;
        }
        break;
    case 3:
        ((Work11Hdr *)arg0)->f04 = 0x07000000;
        break;
    }
}

void zombie_event_dispatch(void *arg0) {
    (*(s32 (**)())((((s32)&k_zombie_event_state_tbl) + ((*(u8 *)((s8 *)(arg0) + (5))) * 4))))();
}

void zombie_event_idle(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_pin_foot_ik_anchor();
    extern s32 skelanim_step_euler_keyframe();

    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {                              
    case 0:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0xF00;
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        
    case 1:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        if ((*(u8 *)((s8 *)(arg0) + (0x1EA))) == 0) {
            actor_pin_foot_ik_anchor(arg0, 0, 1);
        }
        return;
    }
}

void zombie_event_walk(void *arg0) {
    extern s32 actor_apply_local_vel_xz();
    extern s32 actor_turn_toward_xz();
    extern s32 actor_extract_anim_root_delta();
    extern s32 skelanim_step_euler_keyframe();

    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {                              
    case 0:
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = (s32) (((*(u8 *)((s8 *)(arg0) + (0x2B4))) << 0x18) + 0xF00);
        
    case 1:
        actor_turn_toward_xz(arg0, (*(s16 *)((s8 *)(arg0) + (0x260))), (*(s16 *)((s8 *)(arg0) + (0x262))), 0x24);
        actor_extract_anim_root_delta(arg0, (*(s32 *)((s8 *)(arg0) + (0x1A4))), (*(s32 *)((s8 *)(arg0) + (0x218))), 0);
        skelanim_step_euler_keyframe(arg0, (*(s32 *)((s8 *)(arg0) + (0x1A4))), (*(s32 *)((s8 *)(arg0) + (0x218))), 0x100);
        actor_apply_local_vel_xz(arg0, 0);
        return;
    }
}

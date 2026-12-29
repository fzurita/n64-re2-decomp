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
    u8 f04;
    u8 f05;
    u8 f06;
    u8 f07;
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

    switch (arg0->f06) {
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
            arg0->f06 = 1;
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
        if (arg0->f05 == 10 && !(arg0->f1AA & 0x80)) {
            zombie_apply_burn_fx(arg0);
        }
        arg0->f207 = 0;
        if (arg0->f05 == 11) {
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
        if ((arg0->f05 == 9 || arg0->f05 == 17) && !(arg0->f1AA & 0x80)) {
            zombie_apply_char_fx(arg0);
        }
        if (arg0->f05 == 14) {
            zombie_spawn_spark_fx(arg0);
        }
        if (arg0->f05 == 16 && !(arg0->f1AA & 0x80)) {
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
        arg0->f06 += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        if (arg0->f1E8.b.b2 == 0) {
            actor_pin_foot_ik_anchor(arg0, 0, 1);
        }
        break;
    case 2:
        *(u32 *)&arg0->f04 = 0x07000000;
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
                *(u32 *)&arg0->f04 = 0x01000000;
            } else {
                *(u32 *)&arg0->f04 = 0x01020000;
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

void zombie_die_head_blowoff(u8 *arg0, s32 arg1, s32 arg2) {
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

    if (*(u8 *)(arg0 + 0x2CD) == 1) {
        zombie_die_back_fall(arg0, arg1, arg2);
        return;
    }

    switch (*(u8 *)(arg0 + 6)) {
    case 0: {
        u8 *p;
        if ((actor_rand_u8() & 3) != 0 && g_game_state.s18000.f1A80 >= 0 && *(u8 *)(arg0 + 5) != 9 && *(u8 *)(arg0 + 5) != 0x11) {
            *(u8 *)(arg0 + 0x2CD) = 1;
            zombie_die_back_fall(arg0, arg1, arg2);
            return;
        }
        if ((*(u8 *)(arg0 + 5) == 9 || *(u8 *)(arg0 + 5) == 0x11) && !(*(u16 *)(arg0 + 0x1AA) & 0x80)) {
            zombie_apply_char_fx(arg0);
        }
        if ((((s32)(actor_rand_u8() & 0xFF) >> (actor_rand_u8() & 7)) & 3) != 0 && *(u8 *)(arg0 + 5) == 9) {
            *(u8 *)(arg0 + 0x2CD) = 1;
            zombie_die_back_fall(arg0, arg1, arg2);
            return;
        }
        *(u8 *)(arg0 + 0x207) = (*(u16 *)(arg0 + 0x26C) & 0x20) >> 5;
        *(u16 *)(arg0 + 0x2B6) &= ~4;
        if (*(s8 *)(arg0 + 0x207) == 0) {
            *(u16 *)(arg0 + 0x2B6) |= 4;
        }
        *(u8 *)(arg0 + 6) = 1;
        *(s16 *)(arg0 + 0x1F6) = 10;
        *(s32 *)(arg0 + 0x1E8) = ((4 - *(s8 *)(arg0 + 0x207)) << 24) + 0x300;
        *(s16 *)(arg0 + 0x1E0) = sp10[*(s8 *)(arg0 + 0x207)];
        *(s16 *)(arg0 + 0x1E4) = 0;
        actor_apply_local_vel_xz(arg0, 0);
        *(u8 *)(arg0 + 0x25C) = 1;
        {
            u8 *base = *(u8 **)(arg0 + 0x234);
            *(u8 *)(arg0 + 0x26F) |= 0x80;
            p = base + 0xBC0;
            *(u32 *)(base + 0xBC0) |= (g_game_state.s20000.f1962 & 8) ? 0x4A : 0;
            *(u16 *)(p + 0x130) = *(u16 *)(arg0 + 0x66) + 0x800;
            *(s16 *)(p + 0x134) = 400;
            *(s16 *)(p + 0x132) = -100;
            *(s16 *)(p + 0x138) = 0;
            *(s16 *)(p + 0x136) = 10;
            *(s16 *)(p + 0x13C) = -50;
            *(s32 *)(p + 0x60) = 0x00101030;
            esp_spawn_basic(0xBB8, (actor_rand_u8() & 0xFF) * 0x10, base + 0xBF8, 0);
            esp_kill_by_bank_id(5, 3, base + 0xBF8);
        }

        {
            u8 *base = *(u8 **)(arg0 + 0x234);
            p = base + 0xD38;
            if (!(*(u16 *)(arg0 + 0x2B6) & 0x20)) {
                u8 *b2;
                *(u32 *)(base + 0xD38) |= (g_game_state.s20000.f1962 & 8) ? 0x1062 : 0;
                *(u16 *)(p + 0x28) = *(u16 *)(arg0 + 0x66) + 0x800;
                *(s16 *)(p + 0x2C) = 100;
                *(s16 *)(p + 0x11E) = 0;
                *(s16 *)(p + 0x2A) = 0;
                *(u8 *)(p + 0x111) = 30;
                *(s16 *)(p + 0x2E) = 0;
                *(u16 *)(p + 0x30) = *(u16 *)(arg0 + 0x66);
                *(s16 *)(p + 0x32) = 0x400;
                b2 = *(u8 **)(arg0 + 0x234);
                *(u32 *)(b2 + 0xEB0) |= 0x80;
                p = b2 + 0xEB0;
                *(s32 *)(p + 0x130) = 0x40;
                *(s32 *)(p + 0x134) = 0x00101010;
            } else {
                *(u32 *)(base + 0xD38) = 0;
                *(u32 *)(p + 0x178) = 0;
                esp_kill_by_bank_id(5, 3, base + 0xEE8);
                *(u32 *)(p + 0x2F0) = 0;
                esp_kill_by_bank_id(5, 3, base + 0x1060);
            }
        }

        {
            u8 *base = *(u8 **)(arg0 + 0x234);
            p = base + 0x11A0;
            if (!(*(u16 *)(arg0 + 0x2B6) & 0x40) && !(actor_rand_u8() & 1)) {
                *(u32 *)(base + 0x11A0) |= (g_game_state.s20000.f1962 & 8) ? 0x1062 : 0;
                *(u16 *)(p + 0x28) = *(u16 *)(arg0 + 0x66) + 0x800;
                *(s16 *)(p + 0x2C) = 100;
                *(s16 *)(p + 0x11E) = 0;
                *(s16 *)(p + 0x2A) = 0;
                *(u8 *)(p + 0x111) = 30;
                *(s16 *)(p + 0x2E) = 0;
                *(u16 *)(p + 0x30) = *(u16 *)(arg0 + 0x66);
                *(s16 *)(p + 0x32) = 0x400;
                *(u32 *)(base + 0x1318) |= 0x80;
                p = base + 0x1318;
                *(s32 *)(p + 0x130) = 0x40;
                *(s32 *)(p + 0x134) = 0x00101010;
            }
        }
        {
            u8 *b2 = *(u8 **)(arg0 + 0x234);
            *(u32 *)(b2 + 0x1028) |= 0x80;
            p = b2 + 0x1028;
            *(s32 *)(p + 0x130) = 0x40;
            *(s32 *)(p + 0x134) = 0x00101010;
        }

        p = *(u8 **)(arg0 + 0x234);
        *(s32 *)(p + 0x130) = 0x20;
        *(s32 *)(p + 0x134) = 0x20;
        *(u32 *)p |= 0x80;
        if (g_game_state.s20000.f1962 & 8) {
            u8 *b2 = *(u8 **)(arg0 + 0x234);
            p = b2 + 0x1780;
            *(s32 *)(b2 + 0xA8) = *(s32 *)(p + 0xA8);
            *(s32 *)(b2 + 0xAC) = *(s32 *)(p + 0xAC);
            *(s32 *)(b2 + 0xB0) = *(s32 *)(p + 0xB0);
            *(s32 *)(b2 + 0xB4) = *(s32 *)(p + 0xB4);
            *(u16 *)(b2 + 0xC4) = *(u16 *)(p + 0xC4);
            *(u16 *)(b2 + 0xC6) = *(u16 *)(p + 0xC6);
            *(s32 *)(b2 + 0xCC) = *(s32 *)(p + 0xCC);
            *(s32 *)(b2 + 0xC8) = *(s32 *)(p + 0xC8);
        }

        p = *(u8 **)(arg0 + 0x234);
        sp18.vx = 0;
        sp18.vy = -500;
        sp18.vz = 0;
        esp_spawn_basic(0x1F40, (s16)(*(u16 *)(arg0 + 0x66) + ((actor_rand_u8() & 0xFF) * 0x10) - ((actor_rand_u8() & 0xFF) * 0x10)), p + 0x38, &sp18);
        esp_spawn_basic((((actor_rand_u8() & 0xFF) + 0xFA0) * 4) | 0x08000000U, (actor_rand_u8() & 0xFF) * 0x10, p + 0x38, &sp18);
        sndmgr_queue_actor_sfx(2, arg0);
        actor_set_defeated_flag(arg0);
        *(s16 *)(arg0 + 0x1E0) = 0xB;
    }
    case 1:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        *(u8 *)(arg0 + 6) += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400);
        actor_apply_local_vel_xz(arg0, 0);
        if (*(s16 *)(arg0 + 0x1F6) != 0) {
            if (!(*(u16 *)(arg0 + 0x1F6) & 1)) {
                u8 *p = *(u8 **)(arg0 + 0x234);
                esp_spawn_basic(0x1F40, (s16)(*(u16 *)(arg0 + 0x66) + ((actor_rand_u8() & 0xFF) * 0x10) - ((actor_rand_u8() & 0xFF) * 0x10)), p + 0x38, arg0 + 0x1E0);
                esp_spawn_basic(0x1F40, (s16)(*(u16 *)(arg0 + 0x66) + ((actor_rand_u8() & 0xFF) * 0x10) - ((actor_rand_u8() & 0xFF) * 0x10)), p + 0x38, arg0 + 0x1E0);
            }
            *(s16 *)(arg0 + 0x1F6) -= 1;
        }
        break;
    case 2:
        if (actor_rand_u8() & 1) {
            *(u8 *)(arg0 + 6) = 5;
            return;
        }
        *(s32 *)(arg0 + 0x1E8) = (sp20[*(s8 *)(arg0 + 0x207)] << 24) + ((*(s8 *)(arg0 + 0x207) * 15 + 10) << 16) + 0x700;
        *(u8 *)(arg0 + 6) = 3;
    case 3:
        *(u8 *)(arg0 + 6) += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        if (*(u8 *)(arg0 + 0x1EA) == 0) {
            actor_pin_foot_ik_anchor(arg0, 0, 1);
        }
        break;
    case 4:
        *(s32 *)(arg0 + 4) = 0x07000000;
        break;
    case 5:
        *(u8 *)(arg0 + 6) = 6;
        *(s32 *)(arg0 + 0x1E8) = (*(u8 *)(arg0 + 0x2B4) << 24) + 0xF00;
        *(s16 *)(arg0 + 0x1F4) = (actor_rand_u8() & 0x1F) + 0xF;
    case 6:
        *(s16 *)(arg0 + 0x1F4) -= 1;
        if (*(s16 *)(arg0 + 0x1F4) == -1) {
            *(u8 *)(arg0 + 6) = 3;
            *(s32 *)(arg0 + 0x1E8) = 0x01000700;
            *(u16 *)(arg0 + 0x2B6) &= ~4;
        }
        actor_turn_toward_xz(arg0, *(s16 *)(arg0 + 0x260), *(s16 *)(arg0 + 0x262), 8);
        actor_extract_anim_root_delta(arg0, *(s32 *)(arg0 + 0x1A4), *(s32 *)(arg0 + 0x218), 0);
        skelanim_step_euler_keyframe(arg0, *(s32 *)(arg0 + 0x1A4), *(s32 *)(arg0 + 0x218), 0x100);
        actor_apply_local_vel_xz(arg0, 0);
        break;
    }
}

void zombie_die_blast(u8 *arg0, s32 arg1, s32 arg2) {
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
    u8 *p;
    SVECTOR_u3 sp18;
    SVECTOR_u3 *sp18p;
    u8 one;

    switch (*(u8 *)(arg0 + 6)) {
    case 0: {
        s16 dir;

        *(s8 *)(arg0 + 0x206) = actor_rand_u8() & 1;
        *(u16 *)(arg0 + 0x2B6) &= 0xFFFB;
        if (*(s8 *)(arg0 + 0x206) != 0) {
            *(u16 *)(arg0 + 0x2B6) |= 4;
        }
        p = *(u8 **)(arg0 + 0x234) + 0xBC0;
        *(s32 *)(arg0 + 0x1E8) = (sp10[*(s8 *)(arg0 + 0x206)] << 24) + (*(s8 *)(arg0 + 0x206) * 0xA0000) + 0x300;
        one = 1;
        *(u8 *)(arg0 + 6) = one;
        *(u8 *)(arg0 + 0x26F) |= 0x80;
        sp18.vx = *(s16 *)(p + 0x1E);
        sp18.vy = *(s16 *)(p + 0x22) + 0x12C;
        sp18.vz = *(s16 *)(p + 0x26);
        p = *(u8 **)(arg0 + 0x234);
        p += 0x38;
        sp18p = &sp18;
        esp_spawn_basic(0x1F40, *(s16 *)(arg0 + 0x66), p, sp18p);
        dir = actor_atan2_xz(*(s16 *)(arg0 + 0x2A), *(s16 *)(arg0 + 0x32), g_game_state.f19AA8.h.lo, g_game_state.f19AB0.h.lo);
        sp18.vy -= 0x190;
        esp_spawn_basic(0x08001B58, dir, p, sp18p);
        esp_spawn_basic(0x00021F40, *(s16 *)(arg0 + 0x66), p, sp18p);
        *(u8 *)(arg0 + 0x25C) = one;
        {
            u8 *base = *(u8 **)(arg0 + 0x234);
            u32 flags = *(u32 *)(base + 0xBC0);
            p = base + 0xBC0;
            if (g_game_state.f21962 & 8) {
                flags |= 0x4A;
            }
            *(u32 *)(base + 0xBC0) = flags;
            *(s16 *)(p + 0x130) = dir + 0x800;
            *(s16 *)(p + 0x134) = 0x190;
            *(s16 *)(p + 0x132) = -0x64;
            *(s16 *)(p + 0x136) = 0xA;
            *(s16 *)(p + 0x138) = 0;
            *(s16 *)(p + 0x13C) = -0x32;
            *(s32 *)(p + 0x60) = 0x00101040;
            esp_kill_by_bank_id(5, 3, base + 0xBF8);
        }
        p = *(u8 **)(arg0 + 0x234);
        *(s32 *)(p + 0x130) = 0x40;
        *(s32 *)(p + 0x134) = 0x00101010;
        *(u32 *)(p + 0) |= 0x80;
        sndmgr_queue_actor_sfx(2, arg0);
        actor_set_defeated_flag(arg0);
        *(s16 *)(arg0 + 0x1E0) = 0xB;
        if (actor_rand_u8() & 1) {
            *(u8 *)(arg0 + 6) = 3;
            if (((u32)arg0 << 1) & 1U) { ((void **)p)[0] = sp18p; ((void **)p)[1] = sp18p; ((void **)p)[2] = sp18p; ((void **)p)[3] = sp18p; ((void **)p)[4] = sp18p; ((void **)p)[5] = sp18p; ((void **)p)[6] = sp18p; ((void **)p)[7] = sp18p; ((void **)p)[8] = sp18p; ((void **)p)[9] = sp18p; ((void **)p)[10] = sp18p; ((void **)p)[11] = sp18p; ((void **)p)[12] = sp18p; ((void **)p)[13] = sp18p; ((void **)p)[14] = sp18p; ((void **)p)[15] = sp18p; ((void **)p)[16] = sp18p; ((void **)p)[17] = sp18p; ((void **)p)[18] = sp18p; ((void **)p)[19] = sp18p; ((void **)p)[20] = sp18p; ((void **)p)[21] = sp18p; ((void **)p)[22] = sp18p; ((void **)p)[23] = sp18p; ((void **)p)[24] = sp18p; ((void **)p)[25] = sp18p; ((void **)p)[26] = sp18p; ((void **)p)[27] = sp18p; ((void **)p)[28] = sp18p; ((void **)p)[29] = sp18p; ((void **)p)[30] = sp18p; ((void **)p)[31] = sp18p; ((void **)p)[32] = sp18p; ((void **)p)[33] = sp18p; ((void **)p)[34] = sp18p; p[256] = one; p[257] = one; p[258] = one; p[259] = one; p[260] = one; p[261] = one; p[262] = one; p[263] = one; p[264] = one; p[265] = one; p[266] = one; p[267] = one; p[268] = one; p[269] = one; p[270] = one; p[271] = one; p[272] = one; p[273] = one; p[274] = one; p[275] = one; p[276] = one; p[277] = one; p[278] = one; p[279] = one; p[280] = one; p[281] = one; p[282] = one; p[283] = one; p[284] = one; p[285] = one; p[286] = one; p[287] = one; p[288] = one; p[289] = one; p[290] = one; p[291] = one; p[292] = one; p[293] = one; p[294] = one; p[295] = one; p[296] = one; p[297] = one; p[298] = one; p[299] = one; p[300] = one; p[301] = one; p[302] = one; p[303] = one; p[304] = one; p[305] = one; p[306] = one; p[307] = one; p[308] = one; p[309] = one; p[310] = one; p[311] = one; p[312] = one; p[313] = one; p[314] = one; p[315] = one; p[316] = one; p[317] = one; p[318] = one; p[319] = one; p[320] = one; one = 2; }
            break;
        }
    }
    case 1:
        *(u8 *)(arg0 + 6) += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        if (*(u8 *)(arg0 + 0x1EA) == 0) {
            actor_pin_foot_ik_anchor(arg0, 0, 1);
        }
        break;
    case 2:
        *(s32 *)(arg0 + 4) = 0x07000000;
        break;
    case 3:
        *(u8 *)(arg0 + 6) = 4;
        *(s32 *)(arg0 + 0x1E8) = (*(u8 *)(arg0 + 0x2B4) << 24) + 0xF00;
        *(s16 *)(arg0 + 0x1F4) = (actor_rand_u8() & 0x3F) + 0x1E;
    case 4:
        if (--*(s16 *)(arg0 + 0x1F4) == -1) {
            *(u8 *)(arg0 + 6) = 1;
            *(s32 *)(arg0 + 0x1E8) = 0x01000F00;
            *(u16 *)(arg0 + 0x2B6) &= 0xFFFB;
        }
        actor_turn_toward_xz(arg0, *(s16 *)(arg0 + 0x260), *(s16 *)(arg0 + 0x262), 8);
        actor_extract_anim_root_delta(arg0, *(s32 *)(arg0 + 0x1A4), *(s32 *)(arg0 + 0x218), 0);
        skelanim_step_euler_keyframe(arg0, *(s32 *)(arg0 + 0x1A4), *(s32 *)(arg0 + 0x218), 0x100);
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

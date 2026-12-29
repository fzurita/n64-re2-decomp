/* Merged Pure-C TU: ovl11/ovl11_mod_07 (7 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

typedef struct EnemyWork EnemyWork;
struct EnemyWork {
    u32 f00;
    u32 f04;
    u8 pad08[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x1AC];
    s16 f1E0;
    u8 pad1E2[0x6];
    u32 f1E8;
    u8 pad1EC[0x8];
    u16 f1F4;
    u8 pad1F6[0x2E];
    u32 f224;
    u32 f228;
    u8 pad22C[0x24];
    EnemyWork *f250;
    u8 pad254[0x1B];
    u8 f26F;
    u8 pad270[0x6];
    s16 f276;
};
typedef struct {
    u8 pad0[0x19D38];
    EnemyWork *f19D38[1];
} GState;
typedef struct {
    u8 b[8];
} Chunk8;
typedef struct {
    s16 x, y, z;
} SVec;
typedef struct EnemyWork_u1 EnemyWork_u1;
struct EnemyWork_u1 {
    u32 f00;
    u32 f04;
    u8 pad08[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x1B4];
    u32 f1E8;
    u8 pad1EC[0x28];
    u32 *f214;
    u8 pad218[0x1C];
    u8 *f234;
    u8 pad238[0x37];
    u8 f26F;
    u8 pad270[0x6];
    s16 f276;
};
typedef struct {
    u8 pad0[0x19D38];
    EnemyWork_u1 *f19D38[1];
} GState_u1;
typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR;
typedef struct {
    u8 pad0[0x21962];
    u8 f21962;
} GState_u2;
typedef struct {
    u32 f00;
    u8 pad04[0x1A];
    u16 f1E;
    u8 pad20[0x2];
    u16 f22;
    u8 pad24[0x2];
    u16 f26;
    u8 pad28[0x10];
    u8 f38[0x28];
    u32 f60;
    u8 pad64[0xCC];
    union {
        struct { s32 w0, w1; } w;
        struct { s16 s0, s2, s4, s6, s8, sA, sC; } s;
    } f130;
    u8 pad140[0x38];
} Part;
typedef struct {
    u8 pad0[0x4];
    union {
        u32 w;
        struct { u8 b0, b1, b2, b3; } b;
    } state;
    u8 pad8[0x5E];
    s16 f66;
    u8 pad68[0x180];
    union {
        u32 w;
        struct { u8 b0, b1, b2, b3; } b;
    } f1E8;
    u8 pad1EC[0x1A];
    s8 f206;
    u8 pad207[0x2D];
    Part *f234;
    u8 pad238[0x24];
    s8 f25C;
    u8 pad25D[0x12];
    u8 f26F;
    u8 pad270[0x46];
    u16 f2B6;
} Work;
typedef struct {
    u32 f00;
    u8 pad04[0x5C];
    union {
        u32 w;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } f60;
    u8 pad64[0x114];
} Part11;
typedef struct {
    u8 pad0[4];
    u16 f04;
    u16 f06;
} Sub208;
typedef struct {
    u32 f00;
    u8 f04;
    u8 f05;
    u8 f06;
    u8 f07;
    u8 pad08[0x24];
    s32 f2C;
    u8 pad30[0x178];
    s16 f1A8;
    u16 f1AA;
    u8 pad1AC[0x34];
    s16 f1E0;
    u8 pad1E2[6];
    u32 f1E8;
    u8 pad1EC[6];
    s16 f1F2;
    s16 f1F4;
    u16 f1F6;
    u8 pad1F8[0xE];
    s8 f206;
    s8 f207;
    Sub208 *f208;
    u8 pad20C[0x28];
    Part11 *f234;
    u8 pad238[0x24];
    u8 f25C;
    u8 pad25D[0x59];
    u16 f2B6;
    u8 pad2B8[0x1C];
    u8 f2D4;
} Work11;
typedef struct {
    u32 f00;
} GameState;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR_u5;
typedef struct {
    u8 pad0[0x19CEF];
    u8 f19CEF;
    u8 pad19CF0[0x19D38 - 0x19CF0];
    u8 *f19D38[32];
} GameState_u5;

extern Chunk8 k_zombie_feast_anim_tbl;
extern s32 k_zombie_pl_bite_state_tbl;
extern u8 g_zombie_bite_neck_slots[4];
extern u8 g_zombie_bite_neck_timer;

extern void actor_apply_local_vel_xz(EnemyWork *, s32);
extern void actor_sync_grapple_origin(EnemyWork *, s32, s32, s32);
extern void actor_extract_anim_root_delta(EnemyWork *, s32, s32, s32);
extern u32 actor_rand_u8(void);
extern void shadow_set_slot_color(Sub208 *, u32);
extern s32 zombie_spawn_water_splash();
extern s32 actor_is_target_in_front(void *, void *);
extern void sndmgr_queue_sfx_3d(s32, void *);

void zombie_event_grab_npc(EnemyWork *arg0, s32 arg1, s32 arg2) {
    extern void actor_turn_toward_xz(EnemyWork *, s32, s32, s32);
    extern void actor_apply_grapple_offset(EnemyWork *, s32, s32, s32);
    extern void sndmgr_queue_actor_sfx(s32, EnemyWork *);
    extern u32 skelanim_step_euler_keyframe(EnemyWork *, s32, s32, s32);
    extern GState g_game_state;

    EnemyWork *s1 = g_game_state.f19D38[arg0->f276];

    switch (*((u8 *)arg0 + 6)) {
    case 0:
        arg0->f1E8 = 0x0A000F00;
        *((u8 *)arg0 + 6) = 1;
        actor_turn_toward_xz(arg0, s1->f28, s1->f30, 0x400);
        arg0->f1F4 = 0;
        sndmgr_queue_actor_sfx(0xA, arg0);
        arg0->f26F |= 0x80;
    case 1:
        if (++arg0->f1F4 & 1) {
            actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        } else {
            arg0->f1E0 >>= 2;
        }
        *((u8 *)arg0 + 6) += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        actor_apply_local_vel_xz(arg0, 0);
        if (*((u8 *)arg0 + 0x1E9) == 0x11) {
            *((u8 *)arg0 + 6) = 2;
        }
        break;
    case 2:
        arg0->f1E8 = 0x18000F00;
        *((u8 *)arg0 + 6) = 3;
        actor_sync_grapple_origin(s1, arg1, arg2, 0);
        s1->f04 = 0x04200000;
        s1->f250 = arg0;
        s1->f224 = arg0->f224;
        s1->f228 = arg0->f228;
        arg0->f00 |= 0x1000;
        s1->f00 |= 0x1000;
    case 3:
        actor_apply_grapple_offset(arg0, arg1, arg2, 0);
        *((u8 *)arg0 + 6) += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        break;
    case 4:
        arg0->f04 = 0x08030200;
        break;
    }
}

void zombie_event_feast(EnemyWork_u1 *arg0, s32 arg1, s32 arg2) {
    extern void actor_turn_toward_xz(EnemyWork_u1 *, s32, s32, s32);
    extern void actor_pin_foot_ik_anchor(EnemyWork_u1 *, s32, s32);
    extern void esp_spawn_basic(s32, s32, u8 *, SVec *);
    extern u32 skelanim_step_euler_keyframe(EnemyWork_u1 *, s32, s32, s32);
    extern GState_u1 g_game_state;

    Chunk8 tbl = k_zombie_feast_anim_tbl;
    EnemyWork_u1 *s1 = g_game_state.f19D38[arg0->f276];

    switch (*((u8 *)arg0 + 6)) {
    case 0:
        *((u8 *)arg0 + 6) = 1;
        arg0->f1E8 = ((actor_rand_u8() & 7) << 16) + 0x15000F00;
        arg0->f26F |= 0x80;
    case 1:
        actor_turn_toward_xz(arg0, s1->f28, s1->f30, 0x10);
        *((u8 *)arg0 + 6) += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x10100);
        break;
    case 2:
        *((u8 *)arg0 + 6) = 3;
        arg0->f1E8 = (tbl.b[actor_rand_u8() & 7] << 24) + 0x700;
    case 3:
        *((u8 *)arg0 + 6) += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        if (*((u8 *)arg0 + 0x1EA) == 0) {
            actor_pin_foot_ik_anchor(arg0, 0, 1);
        }
        if (*arg0->f214 & 0x10000) {
            u8 *p = arg0->f234;
            SVec sv;
            sv.x = 0xC8;
            sv.y = 0;
            sv.z = 0;
            esp_spawn_basic(0x17B8, (actor_rand_u8() & 0xFF) << 4, p + 0xBF8, &sv);
        }
        break;
    case 4:
        arg0->f1E8 = (tbl.b[actor_rand_u8() & 7] << 24) + 0x30000;
        *((u8 *)arg0 + 6) = 1;
        break;
    }
}

void zombie_event_die(Work *arg0, s32 arg1, s32 arg2) {
    extern void actor_pin_foot_ik_anchor(Work *, s32, s32);
    extern void actor_set_defeated_flag(Work *);
    extern void esp_spawn_basic(u32, s16, void *, SVECTOR *);
    extern void sndmgr_queue_actor_sfx(s32, Work *);
    extern s32 skelanim_step_euler_keyframe(Work *, s32, s32, s32);
    extern GState_u2 g_game_state;

    u8 tbl[2] = { 1, 2 };
    SVECTOR sp18;
    Part *p;
    SVECTOR *sp_ptr;
    Part *base;
    u32 flags;

    switch (arg0->state.b.b2) {
    case 0:
        arg0->f1E8.w = 0x020A0300;
        arg0->f206 = 1;
        arg0->state.b.b2 = 1;
        p = &arg0->f234[8];
        arg0->f2B6 |= 4;
        arg0->f26F |= 0x80;
        sp18.vx = p->f1E;
        sp18.vy = p->f22 + 0x12C;
        sp18.vz = p->f26;
        p = arg0->f234;
        sp_ptr = &sp18;
        esp_spawn_basic(0x1F40, arg0->f66, p->f38, sp_ptr);
        sp18.vy -= 0x190;
        esp_spawn_basic(0x08001B58, arg0->f66, p->f38, sp_ptr);
        esp_spawn_basic(0x21F40, arg0->f66, p->f38, sp_ptr);
        arg0->f25C = 1;
        base = arg0->f234;
        flags = base[8].f00;
        p = &base[8];
        if (g_game_state.f21962 & 8) {
            flags |= 0x4A;
        }
        base[8].f00 = flags;
        p->f130.s.s2 = -0x64;
        p->f130.s.s0 = 0;
        p->f130.s.s8 = 0;
        p->f130.s.s4 = 0;
        p->f130.s.s6 = 0xA;
        p->f130.s.sC = 0;
        p->f60 = 0x101040;
        p = arg0->f234;
        p->f130.w.w0 = 0x40;
        p->f130.w.w1 = 0x101010;
        p->f00 |= 0x80;
        sndmgr_queue_actor_sfx(2, arg0);
        actor_set_defeated_flag(arg0);
    case 1:
        arg0->state.b.b2 += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        if (arg0->f1E8.b.b2 == 0) {
            actor_pin_foot_ik_anchor(arg0, 0, 1);
        }
        break;
    case 2:
        if (((u32)arg0 << 1) & 1U) {
            sp_ptr = (SVECTOR *)arg0;
            sp_ptr->vx = 0;
        }
        arg0->state.w = 0x07000000;
        break;
    }
}

void zombie_dead_corpse(Work11 *arg0, s32 arg1, s32 arg2) {
    extern void actor_set_defeated_flag(Work11 *);
    extern u32 skelanim_step_euler_keyframe(Work11 *, s32, s32, s32);
    extern GameState g_game_state;

    Sub208 *s1 = arg0->f208;

    switch (arg0->f05) {
    case 0:
        arg0->f1E8 = 0x17000700;
        arg0->f25C |= 1;
        if (arg0->f2B6 & 4) {
            arg0->f1E8 = 0x16000700;
        }
        arg0->f1F2 = -1;
        arg0->f05 = 1;
        arg0->f00 |= 2;
        shadow_set_slot_color(s1, g_game_state.f00);
        arg0->f206 = 0x78;
        arg0->f1F4 = 40;
        arg0->f2D4 = 0;
        arg0->f1E0 = 0;
        actor_set_defeated_flag(arg0);
        arg0->f234[3].f00 |= 0x8000;
        arg0->f234[4].f00 |= 0x8000;
        arg0->f234[6].f00 |= 0x8000;
        arg0->f234[7].f00 |= 0x8000;
        arg0->f234[8].f00 |= 0x8000;
        if ((u8)((actor_rand_u8() & 0xFF) % 3) != 0) {
            arg0->f05 = 8;
            return;
        }
        arg0->f1F6 = 0;
    case 1:
        if (arg0->f206 != 0) {
            arg0->f206--;
            s1->f04 += 5;
            s1->f06 += 5;
        }
        arg0->f05 += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        break;
    case 2:
        arg0->f207 = (actor_rand_u8() & 0xF) + 1;
        arg0->f05 = 3;
        if (--arg0->f1F4 == -1) {
            arg0->f05 = 4;
            arg0->f1F4 = 30;
            break;
        }
    case 3:
        if (arg0->f206 != 0) {
            arg0->f206--;
            s1->f04 += 5;
            s1->f06 += 5;
        }
        if (--arg0->f207 == -1) {
            arg0->f05 = 1;
        }
        break;
    case 4:
        if (--arg0->f207 == -1) {
            arg0->f05 = 5;
        }
        break;
    case 5:
        arg0->f05 += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        break;
    case 6:
        arg0->f207 = (actor_rand_u8() & 0x3F) + 60;
        arg0->f05 = 4;
        if (--arg0->f1F4 == -1) {
            arg0->f05 = 7;
            arg0->f234[3].f00 |= 0x8000;
            arg0->f234[4].f00 |= 0x8000;
            arg0->f234[6].f00 |= 0x8000;
            arg0->f234[7].f00 |= 0x8000;
            arg0->f234[8].f00 |= 0x8000;
        }
        break;
    case 7:
        break;
    case 8:
        if (arg0->f206 != 0) {
            arg0->f206--;
            s1->f04 += 5;
            s1->f06 += 5;
        }
        if (arg0->f206 == 0) {
            arg0->f05 = 7;
        }
        break;
    case 9:
        arg0->f1E8 = 0x07000700;
        if (arg0->f2B6 & 4) {
            arg0->f1E8 = 0x16000700;
        }
        arg0->f05 = 10;
    case 10:
        arg0->f05 += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        break;
    case 11:
        arg0->f05 = 0;
        break;
    }

    arg0->f1F6++;
    if (arg0->f1AA & 0x80) {
        Part11 *p = arg0->f234;
        s32 i = 15;
        if (p->f60.b.b3 != 0x10 && !(arg0->f1F6 & 3)) {
            do {
                p->f60.w += 0xFFFEFEFF;
                p++;
            } while (--i);
        }
    }
    if (arg0->f1A8 != 0) {
        if (!(arg0->f2D4 & 0x80)) {
            arg0->f2C -= 5;
            if (arg0->f2C < arg0->f1A8 + 300) {
                arg0->f2C = arg0->f1A8 + 300;
                arg0->f2D4 = 0x80;
            }
        } else {
            if (arg0->f2D4 < 0xA0) {
                arg0->f2C -= 2;
            } else {
                arg0->f2C += 2;
                if (arg0->f2D4 == 0xBF) {
                    arg0->f2D4 = 0x80;
                }
            }
        }
        arg0->f2D4++;
    }
}

void zombie_pl_bite_dispatch(void *arg0) {
    s16 temp_v1;

    (*(s32 (**)())((((s32)&k_zombie_pl_bite_state_tbl) + ((*(u8 *)((s8 *)(arg0) + (5))) * 4))))();
    temp_v1 = (*(s16 *)((s8 *)(arg0) + (0x1A8)));
    if ((temp_v1 != 0) && (((*(s32 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (0x234)))) + (0x50))) - 0x1F4) < temp_v1) && (((*(u8 *)((s8 *)(arg0) + (0x1E9))) & 0xF) == 1)) {
        zombie_spawn_water_splash(arg0);
    }
}

void zombie_pl_bite_neck(u8 *arg0, s32 arg1, s32 arg2) {
    extern void actor_turn_toward_xz(void *, s32, s32, s32);
    extern void actor_apply_grapple_offset(void *, s32, s32, s32);
    extern void esp_spawn_basic(s32, s16, void *, void *);
    extern s32 skelanim_step_euler_keyframe(void *, s32, s32, s32);
    extern GameState_u5 g_game_state;

    SVECTOR_u5 sv;
    u8 anim[2] = { 0, 3 };
    s16 tbl[2][3] = { { 0, 200, 100 }, { -100, 100, -200 } };
    u8 *p250;

    p250 = *(u8 **)(arg0 + 0x250);

    switch (*(u8 *)(arg0 + 6)) {
    case 0:
        *(s32 *)(arg0 + 0x1E8) = (anim[*(u8 *)(arg0 + 5)] << 24) + 0xF00;
        *(u8 *)(arg0 + 6) = 1;
        *(u16 *)(arg0 + 0x1F4) = 0x800;
        *(s8 *)(arg0 + 0x206) = 0;
        actor_turn_toward_xz(arg0, *(s32 *)(p250 + 0x28), *(s32 *)(p250 + 0x30), 0x800);
        if (*(u8 *)(arg0 + 5) & 1) {
            *(u16 *)(arg0 + 0x1F4) = 0;
            *(u16 *)(arg0 + 0x66) += 0x800;
        }
        g_zombie_bite_neck_slots[0] = 0xFF;
        g_zombie_bite_neck_slots[1] = 0xFF;
        g_zombie_bite_neck_slots[2] = 0xFF;
        g_zombie_bite_neck_slots[3] = 0xFF;
        g_zombie_bite_neck_timer = 0;
        sndmgr_queue_sfx_3d(((actor_rand_u8() & 1) << 17) | 0x04000001, arg0 + 0x28);
        *(s16 *)(arg0 + 0x1F6) = 0;
        *(u8 *)(arg0 + 0x25C) |= 0x12;
        /* fallthrough */
    case 1:
        *(u16 *)(arg0 + 0x66) += *(u16 *)(arg0 + 0x1F4);
        actor_apply_grapple_offset(arg0, arg1, arg2, 0);
        *(u16 *)(arg0 + 0x66) -= *(u16 *)(arg0 + 0x1F4);
        *(u8 *)(arg0 + 6) += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        break;
    case 2:
        *(s32 *)(arg0 + 0x1E8) = (anim[*(u8 *)(arg0 + 5)] + 1) << 24;
        *(u8 *)(arg0 + 6) = 3;
        /* fallthrough */
    case 3:
        if (*(u8 *)(arg0 + 0x1E9) == 0xF) {
            u8 *p = *(u8 **)(arg0 + 0x234);
            sv.vx = tbl[*(u8 *)(arg0 + 5) & 1][0];
            sv.vy = tbl[*(u8 *)(arg0 + 5) & 1][1];
            sv.vz = tbl[*(u8 *)(arg0 + 5) & 1][2];
            {
                s32 a = *(u16 *)(arg0 + 0x66) + ((actor_rand_u8() & 0xFF) * 2);
                s32 b = ((*(u8 *)(arg0 + 5) & 1) << 11) - 0x100;
                esp_spawn_basic(0x17D0, a + b, p + 0xBF8, &sv);
            }
            *(s8 *)(arg0 + 0x206) = 0;
        }
        *(u16 *)(arg0 + 0x66) += *(u16 *)(arg0 + 0x1F4);
        actor_apply_grapple_offset(arg0, arg1, arg2, 0);
        *(u16 *)(arg0 + 0x66) -= *(u16 *)(arg0 + 0x1F4);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        break;
    case 4:
        *(s32 *)(arg0 + 0x1E8) = ((anim[*(u8 *)(arg0 + 5)] + 2) << 24) + 0x700;
        *(u8 *)(arg0 + 6) = 5;
        if (*(s8 *)(arg0 + 0x206) != 0) {
            u8 *p = *(u8 **)(arg0 + 0x234);
            sv.vx = tbl[*(u8 *)(arg0 + 5) & 1][0];
            sv.vy = tbl[*(u8 *)(arg0 + 5) & 1][1];
            sv.vz = tbl[*(u8 *)(arg0 + 5) & 1][2];
            {
                s32 a = *(u16 *)(arg0 + 0x66) + ((actor_rand_u8() & 0xFF) * 2);
                s32 b = ((*(u8 *)(arg0 + 5) & 1) << 11) - 0x100;
                esp_spawn_basic(0x17D0, a + b, p + 0xBF8, &sv);
            }
        }
        /* fallthrough */
    case 5:
        *(u16 *)(arg0 + 0x66) += *(u16 *)(arg0 + 0x1F4);
        actor_apply_grapple_offset(arg0, arg1, arg2, 0);
        *(u16 *)(arg0 + 0x66) -= *(u16 *)(arg0 + 0x1F4);
        *(u8 *)(arg0 + 6) += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        if (*(u8 *)(arg0 + 0x1E9) >= 9 && *(u8 *)(arg0 + 0x1E9) < 0xE) {
            s32 i = 2;
            s16 bits = *(u16 *)(arg0 + 0xE);
            bits <<= 2;
            while (bits != 0) {
                if ((bits & 0x8000) && !((*(s16 *)(arg0 + 0x1F6) >> i) & 1)) {
                    u8 *e = g_game_state.f19D38[i];
                    if ((*(u8 *)(e + 8) & 0x10) && *(s16 *)(e + 0x1F2) >= 0) {
                        u16 f = *(u16 *)(e + 0x1AA);
                        if (!(f & 1) && *(u8 *)(e + 0x26F) == 0 && !(*(u16 *)(e + 0x2B6) & 8) && !(f & 0x2000)) {
                            *(u32 *)(e + 4) = 0x01090000;
                            *(s8 *)(e + 0x207) = ~actor_is_target_in_front(arg0, e) & 1;
                        }
                    }
                }
                i++;
                bits <<= 1;
            }
            *(u16 *)(arg0 + 0x1F6) |= *(u16 *)(arg0 + 0xE);
        }
        break;
    case 6:
        *(u32 *)(arg0 + 4) = 0x01000000;
        g_game_state.f19CEF &= 0x7F;
        *(u8 *)(arg0 + 0x25C) &= 0xED;
        *(u32 *)(arg0) &= ~0x1004;
        *(u32 *)(p250) &= ~0x1004;
        break;
    }
}

void zombie_pl_bite_noop(void) {

}

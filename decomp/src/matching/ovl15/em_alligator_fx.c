/* Merged Pure-C TU: ovl15/ovl15_mod_02 (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

typedef struct {
    s16 x, y, z, pad;
} SVECTOR;
typedef struct {
    SVECTOR v[6];
} Vec6;
typedef struct {
    u8 pad00[0x44];
    u8 f44[4];
} Work;
typedef struct {
    u8 pad[0x19CB4];
    s8 *f19CB4;
} S_c76b0;
typedef struct {
    s16 a, b, c;
    s16 rot;
    s32 part;
} Entry12;
typedef struct {
    s32 w[27];
} Tbl108;
typedef struct {
    s16 x, y, z;
} SVECTOR_u2;
typedef struct {
    s32 x, y, z;
} VECTOR;
typedef struct {
    u8 pad00[0x1C];
    union {
        VECTOR v;
        struct {
            s16 x_hi, x_lo;
            s16 y_hi, y_lo;
            s16 z_hi, z_lo;
        } h;
    } f1C;
    u8 pad28[0x10];
    u8 f38[0x14];
    VECTOR f4C;
    u8 f58[4];
    s16 f5C;
    u8 pad5E[6];
    void *f64;
} Part;
typedef struct {
    u8 pad00[0x234];
    u8 *f234;
    u8 pad238[0x91];
    u8 f2C9;
} Work_u2;
typedef struct {
    u8 pad00[0x19AAA];
    s16 f19AAA;
    u8 pad19AAC[6];
    s16 f19AB2;
} GState;
typedef struct {
    u8 pad[0x19A86];
    s8 f19A86;
} S_800c76b0;
typedef struct {
    u8 pad00[0x2CC];
    u8 f2CC;
    u8 f2CD;
} Work_u7;
typedef struct { u8 pad[6]; s16 f6; s32 f8; } Ovl15Tbl;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
} SVECTOR_u9;
typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 f6;
    s32 f8;
} Entry15;
typedef struct {
    s16 x, y, z;
} SVECTOR_u10;
typedef struct Work_u10 Work_u10;
struct Work_u10 {
    u8 pad00[0x2A];
    s16 f2A;
    u8 pad2C[6];
    s16 f32;
    u8 pad34[0x299];
    u8 f2CD;
    u8 pad2CE[2];
    void (*f2D0)(Work_u10 *);
};
typedef struct {
    u8 pad00[0x19AAA];
    u16 f19AAA;
    u16 pad19AAC;
    u16 f19AAE;
    u16 pad19AB0;
    u16 f19AB2;
} GState_u10;
typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR_u11;
typedef struct {
    u8 pad0[0x38];
    u8 f38[0x140];
} Part_u11;
typedef struct Work_u11 {
    u8 pad0[0x234];
    Part_u11 *f234;
    u8 pad238[0x95];
    u8 f2CD;
    u8 pad2CE[0x2];
    void (*f2D0)(struct Work_u11 *);
} Work_u11;
typedef struct {
    s16 x, y, z;
} SVECTOR_u12;
typedef struct {
    u8 pad00[0x234];
    u8 *f234;
} Work_u12;
typedef struct {
    u8 pad[0x21962];
    u8 f21962;
} GlobalC76B0;
typedef struct {
    u8 pad0[0x66];
    u16 f66;
} Obj_ovl15_80165c54;
typedef struct {
    s32 f0;
    u8 pad4[0x5C];
    s32 f60;
    u8 pad64[0xCC];
    s16 f130;
    s16 f132;
    s16 f134;
    s16 f136;
    u16 f138;
    s16 pad13A;
    s16 f13C;
} Elem178;
typedef struct {
    u8 pad[8];
    u16 unk8;
    u16 unkA;
} Ovl15Item;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
} SVECTOR_u1;
typedef struct {
    u8 pad0[0x38];
    u8 mat[0x16];
    u16 f4E;
    u8 pad50[2];
    u16 f52;
    u8 pad54[2];
    u16 f56;
    u8 pad58[0x120];
} Part_u1;
typedef struct {
    u8 pad0[0x234];
    Part_u1 *f234;
} Work_u1;

extern Work g_omodel_slot1;
extern Vec6 k_alligator_canister_exp_vecs;
extern Tbl108 k_alligator_chomp_blood_tbl;
extern s32 k_gte_identity_mtx;
extern s16 g_alligator_jaw_vel_x;
extern s16 g_alligator_jaw_vel_y;
extern s16 g_alligator_jaw_gravity;
extern s16 g_alligator_jaw_spin_vel;
extern s16 g_alligator_jaw_spin_accel;
extern s16 g_mirror_normal_disp_table[];
extern s32 g_player_state_word;
extern s32 g_alligator_shotgun_blood_idx;
extern Work_u10 g_player_actor;
extern s32 g_alligator_bleed_part_idx;
extern Ovl15Item k_alligator_spark_fx_tbl[];
extern Ovl15Item *g_alligator_spark_fx_cursor;

extern void camutil_rotate_vec_y(s16, SVECTOR_u2 *, SVECTOR_u2 *);
extern void camutil_extract_euler_angles(void *, void *, void *, SVECTOR_u2 *);
extern s32 pad_rumble_add_small();
extern s32 pad_rumble_add_ramp();
extern s32 pl_apply_damage();
extern void gte_apply_matrix_sv_asm(void *, void *, SVECTOR_u1 *);
void alligator_spawn_blood_spray(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
void alligator_spawn_shotgun_blood(void *arg0);
void alligator_spawn_elemental_fx(Work_u12 *arg0, s32 arg1, s32 arg2);
void alligator_update_heavy_bleed(void *arg0, s32 arg1);
void alligator_update_spark_fx(void *arg0);
void alligator_tint_body_parts(void *arg0, u32 arg1, s32 arg2, s32 arg3, s32 arg4);
void alligator_spawn_esp_part(Work_u1 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, void *arg6);

void alligator_spawn_canister_explosion(void *arg0, s32 arg1) {
    extern void esp_spawn_basic(s32, s32, void *, SVECTOR *);

    Work *w = &g_omodel_slot1;
    Vec6 vecs = k_alligator_canister_exp_vecs;

    esp_spawn_basic(0x030F2000, 0, w->f44, &vecs.v[0]);
    esp_spawn_basic(0x030F3000, 0, w->f44, &vecs.v[1]);
    esp_spawn_basic(0x030F3000, 0, w->f44, &vecs.v[2]);
    esp_spawn_basic(0x030F2000, 0, w->f44, &vecs.v[3]);
    esp_spawn_basic(0x030F2000, 0, w->f44, &vecs.v[4]);
    esp_spawn_basic(0x030F3000, 0, w->f44, &vecs.v[5]);
}

void alligator_spawn_chomp_blood(s32 arg0) {
    extern s32 esp_spawn_basic();
    extern S_c76b0 g_game_state;

    Tbl108 tbl = k_alligator_chomp_blood_tbl;
    s32 off = arg0 * 0x24;
    s8 *p_tbl = (s8 *)&tbl;
    Entry12 *e0 = (Entry12 *)(p_tbl + off);
    Entry12 *e1;
    Entry12 *e2;
    s8 *base;
    s8 *p0;
    s8 *p1;
    s8 *p2;

    base = g_game_state.f19CB4 + (e0->part * 0x178);
    p0 = base + 0x38;
    esp_spawn_basic(0x11800, e0->rot, p0, e0);
    p1 = base + 0x1B0;
    e1 = (Entry12 *)(p_tbl + (off + 0xC));
    esp_spawn_basic(0x21000, e0->rot, p1, e1);
    p2 = base + 0x328;
    e2 = (Entry12 *)(p_tbl + (off + 0x18));
    esp_spawn_basic(0x11800, e0->rot, p2, e2);
    esp_spawn_basic(0x22000, (s16)(e0->rot + 0x400), p0, e0);
    esp_spawn_basic(0x1800, (s16)(e0->rot + 0x400), p1, e1);
    esp_spawn_basic(0x1000, (s16)(e0->rot + 0x400), p2, e2);
}

void alligator_update_detached_jaw(Work_u2 *arg0) {
    extern s16 actor_atan2_xz(s16, s16, s16, s16);
    extern GState g_game_state;

    SVECTOR_u2 vec;
    Part *p;

    p = (Part *)(arg0->f234 + 0xA48);
    switch (arg0->f2C9) {
    case 0:
        break;
    case 1:
        p->f64 = &k_gte_identity_mtx;
        p->f1C.v.x = p->f4C.x;
        p->f1C.v.y = p->f4C.y;
        p->f1C.v.z = p->f4C.z;
        vec.z = 0;
        vec.y = 0;
        vec.x = 0;
        camutil_extract_euler_angles(&p->f1C, p->f58, p->f38, &vec);
        g_alligator_jaw_vel_x = -0x2BC;
        g_alligator_jaw_vel_y = -0x1F4;
        g_alligator_jaw_gravity = 0x46;
        g_alligator_jaw_spin_vel = -0xD2;
        g_alligator_jaw_spin_accel = 0xA;
        arg0->f2C9++;
    case 2:
        {
            s16 ang = actor_atan2_xz(p->f1C.h.x_lo, p->f1C.h.z_lo, g_game_state.f19AAA, g_game_state.f19AB2);
            vec.z = 0;
            vec.x = g_alligator_jaw_vel_x;
            camutil_rotate_vec_y(ang, &vec, &vec);
            p->f1C.v.x += vec.x;
            p->f1C.v.z += vec.z;
            p->f1C.v.y += g_alligator_jaw_vel_y;
            p->f5C += g_alligator_jaw_spin_vel;
            g_alligator_jaw_vel_y += g_alligator_jaw_gravity;
            if (p->f1C.v.y >= 0) {
                p->f1C.v.y = 0;
                arg0->f2C9 = 0;
            }
            g_alligator_jaw_spin_vel += g_alligator_jaw_spin_accel;
            if (g_alligator_jaw_spin_vel >= 0) {
                g_alligator_jaw_spin_vel = 0;
                g_alligator_jaw_spin_accel = 0;
            }
        }
        break;
    }
}

void alligator_scale_table_up(void) {
    u32 i;

    for (i = 0; i < 30; i++) {
        g_mirror_normal_disp_table[i] *= 6;
    }
}

void alligator_scale_table_down(void) {
    u32 i;

    for (i = 0; i < 30; i++) {
        g_mirror_normal_disp_table[i] /= 6;
    }
}

void alligator_damage_player(s32 arg0) {
    extern S_800c76b0 g_game_state;

    s32 res;

    pad_rumble_add_small(3, 0);
    pad_rumble_add_ramp(0xE, 0xD2, 0x28, 2);
    res = pl_apply_damage(arg0, 0);
    if (res & 1) {
        g_game_state.f19A86 = 4;
    }
    if (res & 2) {
        g_player_state_word = 0x03000000;
    }
}

u32 alligator_roll_bit_timer(s32 arg0, u32 *arg1, u32 *arg2) {
    extern s32 actor_rand_u8();

    u32 temp_s0;
    u32 temp_v0;
    u32 temp_v1;
    u32 temp_v1_2;

    temp_v1_2 = *arg1;
    if ((temp_v1_2 >= 0x21U) || (temp_v0 = temp_v1_2 - 1, *arg1 = temp_v0, (temp_v0 == 0))) {
        temp_s0 = arg0 & 0xFF;
        *arg1 = temp_s0;
        *arg2 = 0x80000000U >> ((u32) (actor_rand_u8() & 0xFF) % temp_s0);
    }
    temp_v1 = *arg2;
    *arg2 = temp_v1 * 2;
    return temp_v1 >> 0x1F;
}

void alligator_spawn_weapon_hit_fx(Work_u7 *arg0) {
    arg0->f2CD = 0;
    switch (arg0->f2CC) {
    case 1:
        break;
    case 2:
    case 3:
        alligator_spawn_blood_spray(arg0, 1, 0, 6, 0x2800, 0);
        break;
    case 4:
        alligator_spawn_shotgun_blood(arg0);
        break;
    case 5:
    case 6:
        alligator_spawn_blood_spray(arg0, 1, 0, 6, 0x2800, 0);
        break;
    case 7:
        alligator_update_heavy_bleed(arg0, 4);
        break;
    case 8:
        alligator_update_heavy_bleed(arg0, 6);
        break;
    case 11:
        alligator_tint_body_parts(arg0, 0x17, 0x60, 0x60, 0x60);
        alligator_spawn_elemental_fx(arg0, 4, 9);
        break;
    case 12:
        break;
    case 13:
        alligator_spawn_blood_spray(arg0, 1, 0, 6, 0x2800, 0);
        break;
    case 14:
        alligator_tint_body_parts(arg0, 0x17, 0x60, 0x60, 0x60);
        alligator_update_spark_fx(arg0);
        break;
    case 15:
        alligator_spawn_blood_spray(arg0, 1, 0, 6, 0x2800, 0);
        break;
    case 18:
        alligator_spawn_blood_spray(arg0, 4, 0, 6, 0x2800, 0);
        break;
    case 9:
    case 10:
    case 16:
    case 17:
    case 19:
        alligator_spawn_elemental_fx(arg0, 5, 4);
        alligator_tint_body_parts(arg0, 0x17, 0x60, 0x60, 0x60);
        break;
    }
}

void alligator_spawn_blood_spray(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    extern s32 actor_rand_u8();
    extern Ovl15Tbl k_alligator_blood_spray_tbl[];

    s32 i;
    Ovl15Tbl *tbl;
    u32 off;
    for (i = arg1 - 1; i != -1; i--) {
        u32 idx;
        if (arg5 != 0) idx = (u8)((u32)(actor_rand_u8() & 0xFF) % 24U);
        else idx = actor_rand_u8() & 7;
        do {
            off = idx * 2; off += idx; off <<= 2;
            tbl = (Ovl15Tbl *)((u8 *)k_alligator_blood_spray_tbl + off);
        } while (0);
        alligator_spawn_esp_part(arg0, arg2, arg3, arg4, tbl->f6 + ((s8)actor_rand_u8() << 4), tbl->f8, tbl);
    }
    if (((u32)i << 1) & 1U) {
        s32 t;
        off = i;
        t = k_alligator_blood_spray_tbl[0].f8;
        tbl = (Ovl15Tbl *)((u8 *)k_alligator_blood_spray_tbl + off);
        tbl->f8 = t;
    }
}

void alligator_spawn_shotgun_blood(void *arg0) {
    extern s32 actor_rand_u8();
    extern Entry15 k_alligator_blood_spray_tbl[];

    SVECTOR_u9 sv;
    Entry15 *p;

    if ((*(u8 *)((s8 *)(arg0) + (0x2CF))) == 0) {
        g_alligator_shotgun_blood_idx = actor_rand_u8() & 7;
    }
    (*(u8 *)((s8 *)(arg0) + (0x2CF))) = 4U;
    p = &k_alligator_blood_spray_tbl[g_alligator_shotgun_blood_idx];
    sv.vx = p->x + ((actor_rand_u8() & 0xFF) * 2 - 0x7F);
    sv.vy = p->y + ((actor_rand_u8() & 0xFF) * 2 - 0x7F);
    sv.vz = p->z + ((actor_rand_u8() & 0xFF) * 2 - 0x7F);
    alligator_spawn_esp_part(arg0, 0, 6, 0x2800, p->f6, p->f8, &sv);
}

void alligator_update_player_bite_blood(Work_u10 *arg0) {
    extern s32 actor_atan2_xz(s32, s32, s32, s32);
    extern s8 actor_rand_u8(void);
    extern void esp_spawn_basic(s32, s32, void *, SVECTOR_u10 *);
    extern GState_u10 g_game_state;

    Work_u10 *pl;
    SVECTOR_u10 vec;
    s32 ang;

    pl = &g_player_actor;
    switch (arg0->f2CD) {
    case 0:
        arg0->f2D0 = alligator_update_player_bite_blood;
        arg0->f2CD++;
        break;
    case 1:
    case 2:
    case 3:
        ang = actor_atan2_xz(pl->f2A, pl->f32, arg0->f2A, arg0->f32);
        vec.x = g_game_state.f19AAA + actor_rand_u8();
        {
            s32 r = actor_rand_u8() - 0x320;
            vec.y = g_game_state.f19AAE + r;
        }
        vec.z = g_game_state.f19AB2 + actor_rand_u8();
        esp_spawn_basic(0x12000, (s16)(ang + (actor_rand_u8() << 4)), &k_gte_identity_mtx, &vec);
        if (arg0->f2CD == 3) {
            arg0->f2D0 = NULL;
        }
        arg0->f2CD++;
        break;
    }
}

void alligator_update_head_blast_gore(Work_u11 *arg0) {
    extern s32 actor_rand_u8(void);
    extern void esp_spawn_basic(s32, s32, void *, SVECTOR_u11 *);

    SVECTOR_u11 sp10;
    Part_u11 *parts = arg0->f234;

    switch (arg0->f2CD) {
    case 0:
        arg0->f2D0 = alligator_update_head_blast_gore;
        arg0->f2CD++;
        return;
    case 1:
        sp10.vx = ((s8)actor_rand_u8()) * 2 + 0x12C;
        sp10.vy = ((s8)actor_rand_u8()) * 2;
        sp10.vz = ((s8)actor_rand_u8()) * 4 + 0xC8;
        esp_spawn_basic(0x26032000, 0, &parts[6].f38, &sp10);
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
        sp10.vx = ((s8)actor_rand_u8()) * 4 + 0x12C;
        sp10.vy = ((s8)actor_rand_u8()) * 2;
        sp10.vz = ((s8)actor_rand_u8()) * 2 + 0xC8;
        esp_spawn_basic(0x64000, ((s8)actor_rand_u8()) * 16, &parts[7].f38, &sp10);
        sp10.vx = ((s8)actor_rand_u8()) * 4 + 0x12C;
        sp10.vy = ((s8)actor_rand_u8()) * 2;
        sp10.vz = ((s8)actor_rand_u8()) * 2 + 0xC8;
        esp_spawn_basic(0x34000, ((s8)actor_rand_u8()) * 16, &parts[7].f38, &sp10);
        sp10.vx = ((s8)actor_rand_u8()) * 2 + 0x12C;
        sp10.vy = ((s8)actor_rand_u8()) * 2;
        sp10.vz = ((s8)actor_rand_u8()) * 4 + 0xC8;
        esp_spawn_basic(0x08024000, ((s8)actor_rand_u8()) * 16, &parts[6].f38, &sp10);
        esp_spawn_basic(0x08024000, ((s8)actor_rand_u8()) * 16, &parts[6].f38, &sp10);
        break;
    }
    if (arg0->f2CD == 0x40) {
        arg0->f2D0 = NULL;
    }
    arg0->f2CD++;
}

void alligator_spawn_elemental_fx(Work_u12 *arg0, s32 arg1, s32 arg2) {
    extern s8 actor_rand_u8(void);
    extern void esp_spawn_basic(s32, s32, void *, SVECTOR_u12 *);

    SVECTOR_u12 vec;
    u8 *p;
    s32 base;
    s32 id;

    p = arg0->f234;
    vec.x = actor_rand_u8() << 1;
    vec.y = -0x190;
    vec.z = 0;
    p += 0xA80;
    {
        s32 r = actor_rand_u8() << 4;
        base = (arg1 << 24) | (arg2 << 16);
        id = base | 0x2000;
        esp_spawn_basic(id, r, p, &vec);
    }

    vec.x = (actor_rand_u8() << 1) + 0x12C;
    vec.y = -0x12C;
    vec.z = 0x384;
    esp_spawn_basic(id, actor_rand_u8() << 4, p, &vec);

    vec.x = (actor_rand_u8() << 1) - 0x258;
    vec.y = -0xC8;
    vec.z = -0x3E8;
    esp_spawn_basic(id, actor_rand_u8() << 4, p, &vec);

    vec.x = (actor_rand_u8() << 1) - 0x190;
    vec.y = -0x190;
    vec.z = 0xC8;
    esp_spawn_basic(base | 0x2800, actor_rand_u8() << 4, p, &vec);
}

void alligator_update_heavy_bleed(void *arg0, s32 arg1) {
    if ((*(u8 *)((s8 *)(arg0) + (0x2CD))) == 0) {
        (*(void (**)(void *, s32))((s8 *)(arg0) + (0x2D0))) = alligator_update_heavy_bleed;
        (*(u8 *)((s8 *)(arg0) + (0x2CD))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x2CD))) + 1);
        g_alligator_bleed_part_idx = arg1;
        return;
    }
    alligator_spawn_blood_spray(arg0, 1, 0, 6, 0x3000, 1);
    alligator_spawn_blood_spray(arg0, 1, 0, 6, 0x3000, 1);
    if ((*(u8 *)((s8 *)(arg0) + (0x2CD))) == g_alligator_bleed_part_idx) {
        (*(void (**)(void *, s32))((s8 *)(arg0) + (0x2D0))) = NULL;
    }
    (*(u8 *)((s8 *)(arg0) + (0x2CD))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x2CD))) + 1);
}

void alligator_detach_head_part(Obj_ovl15_80165c54 *arg0, Elem178 *arg1) {
    extern GlobalC76B0 g_game_state;

    s32 flags = arg1->f0;
    u16 rot;

    if (g_game_state.f21962 & 8) {
        flags |= 0x4A;
    }
    arg1->f0 = flags;
    rot = arg0->f66;
    arg1->f138 = 0x8000;
    arg1->f134 = 0;
    arg1->f132 = -10;
    arg1->f136 = 0;
    arg1->f13C = 0;
    arg1->f60 = 0x202038;
    arg1->f130 = rot + 0x800;
}

void alligator_update_spark_fx(void *arg0) {
    extern s32 actor_rand_u8();
    extern s32 esp_spawn_basic();

    s32 temp_s0;
    s32 temp_s3;

    temp_s3 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    if ((*(u8 *)((s8 *)(arg0) + (0x2CD))) == 0) {
        g_alligator_spark_fx_cursor = k_alligator_spark_fx_tbl;
        (*(void (**)(void *))((s8 *)(arg0) + (0x2D0))) = alligator_update_spark_fx;
        (*(u8 *)((s8 *)(arg0) + (0x2CD))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x2CD))) + 1);
        return;
    }
    do {
        if (!(g_alligator_spark_fx_cursor->unkA & 2)) {
            temp_s0 = temp_s3 + (g_alligator_spark_fx_cursor->unk8 * 0x178) + 0x38;
            esp_spawn_basic((((actor_rand_u8() & 0xFF) * 2) + 0x1800) | 0x06000000, 0, temp_s0, g_alligator_spark_fx_cursor);
        }
    } while ((g_alligator_spark_fx_cursor++)->unkA & 1);
    if ((*(u8 *)((s8 *)(arg0) + (0x2CD))) == 0x18) {
        (*(void (**)(void *))((s8 *)(arg0) + (0x2D0))) = NULL;
    }
    (*(u8 *)((s8 *)(arg0) + (0x2CD))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x2CD))) + 1);
}

typedef struct {
    u8 pad_00[0x60];
    u32 tint_color;
    u8 pad_64[0x114];
} AlligatorTintPart;

typedef struct {
    u8 pad_00[0x234];
    AlligatorTintPart *parts;
} AlligatorTintActor;

void alligator_tint_body_parts(void *arg0, u32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    AlligatorTintPart *base = ((AlligatorTintActor *)arg0)->parts;
    u32 i;

    for (i = 0; i < arg1; i++) {
        AlligatorTintPart *p = &base[i];
        p->tint_color = (p->tint_color & 0xFF000000) | ((arg4 << 0x10) | (arg3 << 8) | arg2);
    }
}

void alligator_spawn_esp_part(Work_u1 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, void *arg6) {
    extern void esp_spawn_basic(s32, s16, void *, SVECTOR_u1 *);

    SVECTOR_u1 sp10;
    Part_u1 *p;

    p = &arg0->f234[arg5];
    gte_apply_matrix_sv_asm(&p->mat, arg6, &sp10);
    sp10.vx += p->f4E;
    sp10.vy += p->f52;
    sp10.vz += p->f56;
    esp_spawn_basic((arg1 << 24) | (arg2 << 16) | arg3, (s16)arg4, &k_gte_identity_mtx, &sp10);
}

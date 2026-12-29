/* Merged Pure-C TU: ovl23/ovl23_mod_01 (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

typedef struct {
    u8 pad00[0x18270];
    s32 f18270;
} GState;
typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR;
typedef struct {
    s32 f00;
    u8 pad04[0x18];
    u8 f1C[0x1C];
    u8 f38[0x20];
    u8 f58[4];
    u16 f5C;
    u8 pad5E[0x11A];
} Part;
typedef struct {
    u8 pad00[0x234];
    Part *f234;
} Work;
typedef struct {
    u16 f00;
    s16 f02;
    u16 f04;
    u16 f06;
    u16 f08;
    s16 f0A;
    s16 f0C;
    s16 f0E;
    s16 f10;
    s16 f12;
} Entry20;
typedef struct {
    u8 pad0[0x66];
    s16 f66;
    u8 pad68[0x1CC];
    u8 *f234;
} Enemy23;
typedef struct {
    u8 pad0[0x38];
    u8 f38[0x14];
    s32 f4C;
    s32 f50;
    s32 f54;
    s16 f58;
    s16 f5A;
    s16 f5C;
    u8 pad5E[0x11A];
} Part23;
typedef struct {
    u16 f00;
    s16 f02;
    s16 f04;
    s16 f06;
    s16 f08;
    s16 f0A;
    s16 f0C;
    s16 f0E;
    s16 f10;
    s16 pad;
} Debris23;
typedef struct {
    u16 f0;
    u8 pad[0x10];
    s16 f12;
} Entry;
typedef struct {
    s32 vx, vy, vz, pad;
} VECTOR;
typedef struct {
    u32 flags;
    u8 pad04[0x48];
    s32 f4C;
    s32 f50;
    s32 f54;
    u8 pad58[0x120];
} Part_u3;
typedef struct {
    u8 pad00[0x1A2];
    u8 f1A2;
    u8 pad1A3[0x91];
    Part_u3 *parts;
} Work_u3;
typedef struct {
    u16 id;
    u8 pad[18];
} Entry20_u3;
typedef struct {
    u8 pad[0x19AAA];
    u16 f19AAA;
    u8 pad19AAC[6];
    u16 f19AB2;
} S_800c76b0;
typedef union {
    s32 l;
    struct {
        s16 hi;
        s16 lo;
    } h;
} PosWord;
typedef struct {
    u8 pad0[0x4C];
    PosWord f4C;
    PosWord f50;
    PosWord f54;
    u8 pad58[0x120];
} Part_u4;
typedef struct {
    u8 pad0[0x28];
    PosWord f28;
    PosWord f2C;
    PosWord f30;
    u8 pad34[0x32];
    s16 f66;
    u8 pad68[0x181];
    u8 f1E9;
    u8 pad1EA[0xA];
    s16 f1F4;
    u8 pad1F6[0x3E];
    u8 *f234;
    u8 pad238[0x54];
    u32 f28C;
    u8 pad290[0x38];
    s16 f2C8;
    s16 f2CA;
} Work_u4;
typedef struct {
    s16 x;
    s16 y;
    s16 z;
} SVec;
typedef struct { u8 p0[0x2A]; s16 x; u8 p2[6]; s16 z; u8 p3[0x32]; u16 rot_y; } Work_u5;
typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;
typedef struct {
    u8 pad0[0xC];
    s16 fC;
} Sub120;
typedef struct {
    u8 pad0[0x120];
    Sub120 *f120;
    u8 pad124[0x54];
} Part_u9;
typedef struct {
    u8 pad0[0x234];
    Part_u9 *f234;
    u8 pad238[0x82];
    s8 f2BA;
} Work_u9;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR_u11;
typedef struct {
    u8 pad00[0x38];
    u8 f38[0x16];
    u16 f4E;
    u16 pad50;
    u16 f52;
    u16 pad54;
    u16 f56;
    u8 pad58[0x120];
} Part_u11;
typedef struct {
    u8 pad00[0x234];
    Part_u11 *parts;
} Work_u11;
typedef struct {
    u8 pad00[0x66];
    s16 rot_y;
    u8 pad68[0x206];
    u8 f26E;
} Work_u1;
typedef struct {
    u8 pad00[6];
    s16 f06;
    s32 f08;
} Entry12;
typedef struct {
    u8 pad[0x18264];
    u32 f18264;
} S_800c76b0_u1;
typedef struct {
    u8 pad[4];
    s32 unk4;
    u8 pad2[0x248];
    s32 unk250;
} Global1130;
typedef struct { u8 pad[8]; u16 f8; u16 fA; } Unk12;
typedef struct {
    u8 pad[6];
    s16 f6;
    s32 f8;
} Entry_u1;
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
    u8 pad13E[0x3A];
} Elem178;
typedef struct {
    u8 pad0[0x66];
    u16 f66;
    u8 pad68[0x1CC];
    Elem178 *f234;
} Obj_ovl23_80162f84;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
} SVECTOR_u1;
typedef struct {
    s16 x, y, z, pad;
} SVECTOR_u11_u1;
typedef struct {
    u8 pad0[0x28];
    s32 f28;
    u8 pad2C[4];
    s32 f30;
    u8 pad34[0x1AC];
    u8 f1E0;
} Obj_ovl23_80163154;
typedef struct {
    u8 pad0[0x1827C];
    u8 *f1827C;
    u8 pad1[0x18538 - 0x18280];
    u8 f18538;
    u8 pad2[0x215FC - 0x18539];
    s16 f215FC;
} S_800c76b0_u12;
typedef struct {
    u8 pad0[0x18264];
    u32 f18264;
    u8 pad18268[0x17F4];
    u32 f19A5C;
    u32 f19A60;
    u8 pad19A64[0x46];
    s16 f19AAA;
    u8 pad19AAC[0x6];
    s16 f19AB2;
    u8 pad19AB4[0x32];
    u16 f19AE6;
    u8 pad19AE8[0x142];
    u16 f19C2A;
} GState_u1;
typedef struct Work_u13 {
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
    u8 pad1A8[0x2];
    u16 f1AA;
    u8 pad1AC[0x46];
    s16 f1F2;
    u8 pad1F4[0x24];
    s32 f218;
    u8 pad21C[0x53];
    u8 f26F;
    u8 pad270[0x4];
    s16 f274;
    s16 f276;
    u8 pad278[0x40];
    u16 f2B8;
    u8 pad2BA[0x2];
    void (*f2BC)(struct Work_u13 *);
    void (*f2C0)(struct Work_u13 *);
    u8 pad2C4[0x2];
    s8 f2C6;
    u8 pad2C7[0x9];
    u16 f2D0;
    u8 f2D2;
} Work_u13;
typedef struct {
    u8 pad0[0x18304];
    void *f18304;
    u8 pad18308[0x1734];
    u32 f19A3C;
} S_800c76b0_u14;
typedef struct {
    u32 f0;
    s32 f4;
    u8 pad8[0x20];
    u8 f28[0x104];
    s16 f12C;
    s16 f12E;
    s16 f130;
    s16 f132;
    s16 f134;
    s16 f136;
    s16 f138;
    s16 f13A;
    u8 pad13C[0xAC];
    s32 f1E8;
    u8 pad1EC[6];
    s16 f1F2;
    u8 pad1F4[0x14];
    u8 f208[0x55];
    s8 f25D;
    u8 pad25E[6];
    s16 f264;
    u8 pad266[2];
    s16 f268;
    u8 pad26A[2];
    s16 f26C;
    u8 pad26E[2];
    s16 f270;
    s16 f272;
    s16 f274;
    s16 f276;
    u8 pad278[0xC];
    s32 f284;
    u8 pad288[2];
    s16 f28A;
    u8 pad28C[0x2C];
    s16 f2B8;
    s8 f2BA;
    u8 pad2BB[1];
    s32 f2BC;
    s32 f2C0;
    s8 f2C4;
    s8 f2C5;
    s8 f2C6;
    u8 pad2C7[9];
    s16 f2D0;
    s8 f2D2;
} Work_u14;
typedef struct {
    u32 f00;
    union {
        s32 w;
        struct { u8 b0, b1, b2, b3; } b;
    } f04;
    u8 pad08[0x258];
    s16 f260;
    s16 f262;
    u8 pad264[0x12];
    s16 f276;
    u8 pad278[0x14];
    u32 f28C;
    u8 pad290[0x36];
    s8 f2C6;
    s8 f2C7;
    u8 pad2C8[8];
    u16 f2D0;
} Work_u19;
typedef struct {
    u8 pad0[0x19C72];
    s16 f19C72;
} GState_u19;
typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR_u21;
typedef struct {
    s32 vx, vy, vz;
} VECTOR_u1;
typedef struct {
    u8 pad0[0x19A60];
    u32 f19A60;
    u8 pad19A64[0x44];
    s32 f19AA8;
    s32 f19AAC;
    s32 f19AB0;
    u8 pad19AB4[0x102];
    u16 f19BB6;
    u8 pad19BB8[0xBA];
    s16 f19C72;
} GState_u21;
typedef struct {
    u8 pad0[0x4];
    union {
        u32 w;
        struct { u8 b0, b1, b2, b3; } b;
    } state;
    u8 pad8[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x32];
    s16 f66;
    u8 pad68[0x181];
    u8 f1E9;
    u8 pad1EA[0xA];
    s16 f1F4;
    u8 pad1F6[0x96];
    u32 f28C;
    u8 pad290[0x28];
    u16 f2B8;
    u8 pad2BA[0xC];
    s8 f2C6;
    u8 pad2C7[0x9];
    s16 f2D0;
} Work_u21;

extern s32 k_gte_identity_mtx;
extern s32 g_player_state_word;
extern u32 g_super_tyrant_heart_pulse_step;
extern Entry12 k_super_tyrant_hit_blood_tbl[];
extern s32 g_super_tyrant_bleed_hit_zone_word;
extern u8 g_super_tyrant_bleed_hit_zone;
extern s32 g_super_tyrant_bleed_saved_zone;
extern Unk12 k_super_tyrant_spark_fx_tbl[];
extern Unk12 *g_super_tyrant_spark_fx_cursor;
extern Entry_u1 k_super_tyrant_body_flame_tbl[];
extern s32 g_player_pos;
extern void (*k_super_tyrant_main_state_tbl[])(Work_u13 *, s32, s32);
extern u16 k_super_tyrant_easy_hp_bonus;
extern u16 k_super_tyrant_normal_hp_bonus;
extern s32 k_super_tyrant_move_think_tbl;
extern s32 k_super_tyrant_move_exec_tbl;
extern SVECTOR_u21 k_super_tyrant_claw_swipe_ofs;

extern void camutil_extract_euler_angles(void *, void *, void *, SVECTOR *);
extern s32 sca_check_actor_collision(VECTOR *, s32, s32, s32);
extern s32 gte_sqrt_u32(s32);
extern void gte_comp_matrix_asm();
extern s32 pl_apply_damage();
extern void morph_anim_eval_part_and_bones(void *, void *);
extern void actor_turn_toward_yaw();
extern s32 esp_spawn_ext();
extern void actor_trigger_anim_sfx(Work_u13 *);
extern void col_resolve_actor_all(Work_u13 *);
extern void col_check_actor_bg(Work_u13 *, s32);
extern void blk_path_update_enemy_route(Work_u13 *, void *, s32, s32);
extern s32 statmenu_has_weapon_ammo(s32);
extern void shadow_alloc_slot(void *, s32, s32, s32, void *);
extern void super_tyrant_player_grab_update(void);
extern s32 em_util_reset_anim_on_state();
extern void em_util_move_toward_xz(void *, VECTOR_u1 *, s32);
extern void pad_rumble_add_small(s32, s32);
extern void pad_rumble_add_ramp(s32, s32, s32, s32);
extern void sndmgr_queue_actor_sfx(s32, Work_u21 *);
void super_tyrant_set_part_tint(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);

void super_tyrant_init_gibs(Work *arg0) {
    extern u32 actor_rand_u8(void);
    extern GState g_game_state;
    extern Entry20 g_super_tyrant_gib_states[];

    u32 i;
    Entry20 *p;
    Part *part;
    SVECTOR sv;

    g_game_state.f18270 = 0x2DE4;
    for (i = 0; i < 15; i++) {
        p = &g_super_tyrant_gib_states[i];
        part = &arg0->f234[p->f00];
        part->f00 |= 0x40;
        p->f02 = (actor_rand_u8() & 0xFF) * 0x10;
        p->f04 += (u32)((s8)actor_rand_u8() / 2);
        p->f08 += (s8)actor_rand_u8();
        p->f0C = ((s8)actor_rand_u8()) * 2;
        p->f0E = 0;
        sv.vz = 0;
        sv.vy = 0;
        sv.vx = 0;
        camutil_extract_euler_angles(part->f1C, part->f58, part->f38, &sv);
        part->f5C &= 0xFFF;
        p->f10 = (part->f5C >= 0x400 && part->f5C < 0xC00);
        p->f0A = 0;
    }
}

void super_tyrant_update_gibs(Enemy23 *arg0) {
    extern void camutil_rotate_vec_y();

    extern s32 gte_rot_matrix_yxz();
    extern Debris23 g_super_tyrant_gib_states[];

    SVECTOR sp10;
    u32 i;
    Part23 *p;

    for (i = 0; i < 15; i++) {
        u8 *base = arg0->f234;
        Debris23 *d = &g_super_tyrant_gib_states[i];
        s16 t = ++d->f0A;
        s32 cur = ((t * 98) * t) / 20;
        s32 prev = (((t - 1) * 98) * (t - 1)) / 20;
        d->f08 += cur - prev;
        p = (Part23 *)(base + d->f00 * 0x178);
        if (p->f50 >= 0) {
            s32 ang;
            d->f04 = d->f04 / 20;
            d->f08 = d->f08 / -28;
            p->f50 = 0;
            d->f0A = 0;
            ang = p->f5C & 0xFFF;
            p->f5C = ang;
            if (ang < 0x400 || ang >= 0xC00) {
                d->f0E = (ang < 0x400) ? 10 : -10;
            } else {
                d->f0E = (ang > 0x800) ? 10 : -10;
            }
        }
        p->f5C += d->f0C;
        d->f0C += d->f0E;
        p->f5C &= 0xFFF;
        {
            s16 side = (p->f5C >= 0x400 && p->f5C < 0xC00);
            if (d->f0E != 0) {
                if (side != d->f10) {
                    d->f0C = d->f0C / -20;
                }
            } else {
                d->f10 = side;
            }
        }
        if (d->f0C < 10 && p->f5C >= 0x3F7 && p->f5C < 0x40A) {
            d->f0C = 0;
            d->f0E = 0;
        }
        if (d->f0C < 10 && p->f5C >= 0xBF7 && p->f5C < 0xC0A) {
            d->f0C = 0;
            d->f0E = 0;
        }
        sp10.vx = d->f04;
        sp10.vz = 0;
        camutil_rotate_vec_y((s16)(arg0->f66 + d->f02), &sp10, &sp10);
        p->f4C += sp10.vx;
        p->f50 += d->f08;
        p->f54 += sp10.vz;
        gte_rot_matrix_yxz(&p->f58, p->f38);
        d->f04 += d->f06;
    }
}

void super_tyrant_spawn_gib_blood(void *arg0) {
    extern s32 actor_rand_u8(void);
    extern void esp_spawn_basic();
    extern Entry g_super_tyrant_gib_states[];

    s16 sp10[3];
    Entry *p;
    u8 *temp_s1;
    u32 i;

    i = 0;
    p = g_super_tyrant_gib_states;
    for (; i < 15; i++, p++) {
        temp_s1 = (*(u8 **)((s8 *)(arg0) + (0x234))) + p->f0 * 0x178;
        if (p->f12 != 0) {
            sp10[2] = 0;
            sp10[1] = 0;
            sp10[0] = 0;
            esp_spawn_basic(0x040E2000, (actor_rand_u8() & 0xFF) * 0x10, temp_s1 + 0x38, sp10);
        }
    }
}

void super_tyrant_place_gibs(Work_u3 *arg0, s16 arg1, s16 arg2) {
    extern Entry20_u3 g_super_tyrant_gib_states[];

    s32 pad[2];
    VECTOR v;
    u32 i;
    Part_u3 *p;

    for (i = 0; i < 15; i++) {
        s32 x = arg1 + 14547;
        s32 z = arg2 + 14636;
        p = &arg0->parts[g_super_tyrant_gib_states[i].id];
        p->f4C = x + p->f4C;
        p->f54 = z + p->f54;
        v.vx = p->f4C;
        v.vy = 0;
        v.vz = p->f54;
        if (sca_check_actor_collision(&v, 0, 1 << arg0->f1A2, 0x400) != 0) {
            p->flags = 0;
        }
        super_tyrant_set_part_tint(arg0, g_super_tyrant_gib_states[i].id, 0x40, 0x40, 0x40);
    }
}

s32 super_tyrant_check_claw_hit(Work_u4 *arg0, s32 arg1, u16 arg2, u16 arg3, s32 arg4, s32 arg5) {
    extern s16 actor_atan2_xz(s32, s32, s32, s32);
    extern void esp_spawn_basic(u32, s32, void *, SVec *);
    extern S_800c76b0 g_game_state;
    extern Work_u4 g_player_actor;

    SVec vec;
    Work_u4 *pl = &g_player_actor;
    Part_u4 *part;
    s16 old_x, old_z;
    s32 dx, dz;
    u32 dist;
    s32 a0, a1, tmp;
    s32 pa;
    u32 half, d1;

    old_x = arg0->f2C8;
    old_z = arg0->f2CA;
    part = (Part_u4 *)((u32)(arg1 * 0x178) + (u32)arg0->f234);
    arg0->f2C8 = part->f4C.h.lo;
    arg0->f2CA = part->f54.h.lo;
    if (arg0->f1E9 < arg2 || arg0->f1E9 > arg3) {
        return 0;
    }
    dist = gte_sqrt_u32((arg0->f28.l - part->f4C.l) * (arg0->f28.l - part->f4C.l) + (arg0->f30.l - part->f54.l) * (arg0->f30.l - part->f54.l));
    dist += gte_sqrt_u32((arg0->f28.l - old_x) * (arg0->f28.l - old_x) + (arg0->f30.l - old_z) * (arg0->f30.l - old_z));
    d1 = dist + 500;
    dist = d1 + arg5;
    half = dist >> 1;
    if (arg0->f1F4 == 0 && arg0->f28C < half) {
        a0 = actor_atan2_xz(arg0->f28.h.lo, arg0->f30.h.lo, old_x, old_z);
        a1 = actor_atan2_xz(arg0->f28.h.lo, arg0->f30.h.lo, part->f4C.h.lo, part->f54.h.lo);
        if (a1 < a0) {
            tmp = a0;
            a0 = a1;
            a1 = tmp;
        }
        a1 = (a1 - a0) & 0xFFF;
        if (a1 >= 0x800) {
            a0 = a1 + a0 - 0x1000;
            a1 = 0x1000 - a1;
        }
        a0 -= arg4;
        a1 += arg4 * 2;
        pa = (actor_atan2_xz(arg0->f28.h.lo, arg0->f30.h.lo, pl->f28.h.lo, pl->f30.h.lo) - a0) & 0xFFF;
        if (pa > 0 && pa < a1) {
            vec.x = g_game_state.f19AAA;
            vec.y = part->f50.h.lo;
            vec.z = g_game_state.f19AB2;
            esp_spawn_basic(0x62800, arg0->f66, &k_gte_identity_mtx, &vec);
            arg0->f1F4 = 1;
            return 1;
        }
    }
    return 0;
}

s32 super_tyrant_angle_to_player(Work_u5 *arg0) {
    extern s32 actor_atan2_xz(s32, s32, s32, s32);
    extern Work_u5 g_player_actor;
 s16 d; s16 r; d = (actor_atan2_xz(arg0->x, arg0->z, g_player_actor.x, g_player_actor.z) - arg0->rot_y) & 0xFFF; r = d; if (d > 0x800) r = d | 0xF000; { s32 t; do { t = (s16)r; } while (0); return (s16)t; } }

void super_tyrant_unused_stub(void) {

}

typedef struct {
    u8 pad00[0x08];
    u8 local_mtx[0x44];
    s32 world_x;
    s32 world_y;
    s32 world_z;
    u8 pad58[0x120];
} SuperTyrantFootPart;

typedef struct {
    u8 pad00[0x14];
    u8 root_mtx[0x14];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x30];
    s16 rot[3];
    u8 pad6A[0x1CA];
    SuperTyrantFootPart *parts;
} SuperTyrantFootActor;

void super_tyrant_anchor_foot_pos(SuperTyrantFootActor *arg0, s32 arg1) {
    extern void gte_rot_matrix_yxz();

    MATRIX mtx;
    SuperTyrantFootPart *p;
    void *m;

    m = arg0->root_mtx;
    p = arg0->parts;
    gte_rot_matrix_yxz(arg0->rot, m);
    gte_comp_matrix_asm(m, p->local_mtx, &mtx);
    p = &p[arg1 * 17 + 3];
    gte_comp_matrix_asm(&mtx, p[-2].local_mtx, &mtx);
    gte_comp_matrix_asm(&mtx, p[-1].local_mtx, &mtx);
    gte_comp_matrix_asm(&mtx, p[0].local_mtx, &mtx);
    arg0->pos_x -= mtx.t[0] - p->world_x;
    arg0->pos_z -= mtx.t[2] - p->world_z;
}

void super_tyrant_damage_player(void *arg0) {
    if (pl_apply_damage(arg0, 0) & 2) {
        g_player_state_word = 0x03000000;
    }
}

void super_tyrant_update_heart_pulse(Work_u9 *arg0) {
    Part_u9 *part = &arg0->f234[5];

    switch (arg0->f2BA) {
    case 0:
        g_super_tyrant_heart_pulse_step = 0;
        arg0->f2BA++;
    case 1:
        part->f120->fC = (g_super_tyrant_heart_pulse_step * (g_super_tyrant_heart_pulse_step << 11)) / 100U;
        morph_anim_eval_part_and_bones(arg0, part);
        if (++g_super_tyrant_heart_pulse_step == 10) {
            arg0->f2BA++;
        }
        break;
    case 2:
        if (--g_super_tyrant_heart_pulse_step == 0) {
            arg0->f2BA++;
        }
        part->f120->fC = 0x1000 - (g_super_tyrant_heart_pulse_step * (g_super_tyrant_heart_pulse_step << 11)) / 100U;
        morph_anim_eval_part_and_bones(arg0, part);
        break;
    case 3:
        part->f120->fC = 0x1000 - (g_super_tyrant_heart_pulse_step * (g_super_tyrant_heart_pulse_step << 11)) / 100U;
        morph_anim_eval_part_and_bones(arg0, part);
        if (++g_super_tyrant_heart_pulse_step == 10) {
            arg0->f2BA++;
        }
        break;
    case 4:
        if (--g_super_tyrant_heart_pulse_step == 0) {
            arg0->f2BA = 1;
        }
        part->f120->fC = (g_super_tyrant_heart_pulse_step * (g_super_tyrant_heart_pulse_step << 11)) / 100U;
        morph_anim_eval_part_and_bones(arg0, part);
        break;
    }
}

u32 super_tyrant_roll_flinch_bag(s32 arg0, u32 *arg1, u32 *arg2) {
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

void super_tyrant_spawn_world_esp(Work_u11 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    extern void gte_apply_matrix_sv_asm(void *, s32, SVECTOR_u11 *);

    extern void esp_spawn_basic(s32, s32, void *, SVECTOR_u11 *);

    SVECTOR_u11 sv;
    Part_u11 *p;

    p = &arg0->parts[arg5];
    gte_apply_matrix_sv_asm(p->f38, arg6, &sv);
    sv.vx += p->f4E;
    sv.vy += p->f52;
    sv.vz += p->f56;
    esp_spawn_basic((arg1 << 24) | (arg2 << 16) | arg3, (s16)arg4, &k_gte_identity_mtx, &sv);
}

void super_tyrant_spawn_part_esp(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    extern s32 esp_spawn_basic();

    esp_spawn_basic((arg1 << 0x18) | (arg2 << 0x10) | arg3, (s16)arg4, (*(s32 *)((s8 *)(arg0) + (0x234))) + (arg5 * 0x178) + 0x38, arg6);
}

void super_tyrant_spawn_hit_blood(Work_u1 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    extern s32 actor_rand_u8(void);

    extern u8 actor_same_facing_hemi(Work_u1 *, void *);
    extern s32 g_player_actor;

    s32 base;
    u32 n;
    Entry12 *e;

    base = 0;
    n = 36;
    if (arg5 & 2) {
        if (actor_same_facing_hemi(arg0, &g_player_actor)) {
            base = 18;
        }
        n = 18;
    }
    if (arg5 & 1) {
        n = 6;
        base += (u8)(arg0->f26E % 3) * 6;
    }
    while (arg1--) {
        e = &k_super_tyrant_hit_blood_tbl[base + (u32)(actor_rand_u8() & 0xFF) % n];
        if (arg5 & 4) {
            super_tyrant_spawn_part_esp(arg0, arg2, arg3, arg4, arg0->rot_y + e->f06, e->f08, e);
        } else {
            super_tyrant_spawn_world_esp(arg0, arg2, arg3, arg4, arg0->rot_y + e->f06, e->f08, e);
        }
    }
}

void super_tyrant_tick_bleed_fx(void *arg0) {
    extern S_800c76b0_u1 g_game_state;

    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (0x2C4)));
    switch (temp_v1) {
    case 0:
        g_super_tyrant_bleed_hit_zone_word = (s32) (*(u8 *)((s8 *)(arg0) + (0x26E)));
        super_tyrant_spawn_hit_blood(arg0, 1, 0, 6, 0x2000, 3);
        (*(void (**)(void *))((s8 *)(arg0) + (0x2BC))) = super_tyrant_tick_bleed_fx;
        (*(u8 *)((s8 *)(arg0) + (0x2C4)))++;
        return;
    case 4:
    case 7:
    case 10:
        g_super_tyrant_bleed_saved_zone = (s32) (*(u8 *)((s8 *)(arg0) + (0x26E)));
        (*(u8 *)((s8 *)(arg0) + (0x26E))) = g_super_tyrant_bleed_hit_zone;
        if (g_game_state.f18264 & 0x40) {
            super_tyrant_spawn_hit_blood(arg0, 1, 0, 6, 0x1800, 3);
        }
        (*(u8 *)((s8 *)(arg0) + (0x26E))) = (*(u8 *)((s8 *)(&g_super_tyrant_bleed_saved_zone) + (3)));
        if ((*(u8 *)((s8 *)(arg0) + (0x2C4))) == 0xA) {
            (*(void (**)(void *))((s8 *)(arg0) + (0x2BC))) = NULL;
        }
    default:
        (*(u8 *)((s8 *)(arg0) + (0x2C4)))++;
        return;
    }
}

void super_tyrant_stagger_player(s32 arg0) {
    extern s32 actor_same_facing_hemi();
    extern Global1130 g_player_actor;

    Global1130 *p = &g_player_actor;
    p->unk250 = arg0;
    p->unk4 = 0x02000000;
    ((u8 *)p)[5] += actor_same_facing_hemi(arg0, p);
}

typedef struct {
    u8 pad00[4];
    union {
        s32 state_word;
        struct {
            u8 main_state;
            u8 sub_state;
            u8 step;
            u8 substep;
        } bytes;
    } state;
    u8 pad08[0x20];
    union {
        s32 full;
        struct {
            s16 hi;
            s16 lo;
        } half;
    } pos_x;
    union {
        s32 full;
        struct {
            s16 hi;
            s16 lo;
        } half;
    } pos_y;
    union {
        s32 full;
        struct {
            s16 hi;
            s16 lo;
        } half;
    } pos_z;
    u8 pad34[0x32];
    s16 rot_y;
    u8 pad68[0x1BC];
    s32 hit_param_a;
    s32 hit_param_b;
    u8 pad22C[0x24];
    void *attacker;
} SuperTyrantPlayerRef;

void super_tyrant_knockback_player(SuperTyrantPlayerRef *arg0, s32 arg1, s32 arg2, s32 arg3) {
    extern s32 actor_same_facing_hemi();
    extern SuperTyrantPlayerRef g_player_actor;

    SuperTyrantPlayerRef *pl;

    pl = &g_player_actor;
    pl->state.state_word = 0x05010000;
    if (actor_same_facing_hemi(arg0, pl) & 0xFF) {
        actor_turn_toward_yaw(pl, arg0->rot_y, 0x200);
        pl->state.bytes.sub_state++;
    } else {
        actor_turn_toward_yaw(pl, (s16) ((u16) arg0->rot_y - 0x800), 0x200);
    }
    pl->attacker = arg0;
    pl->hit_param_a = arg0->hit_param_a;
    pl->hit_param_b = arg0->hit_param_b;
}

void super_tyrant_tick_spark_fx(void *arg0) {
    extern s32 actor_rand_u8(void);
    extern s32 esp_spawn_basic();

    s32 temp_s0;
    s32 temp_s3;

    temp_s3 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    if ((*(u8 *)((s8 *)(arg0) + (0x2C4))) == 0) {
        g_super_tyrant_spark_fx_cursor = k_super_tyrant_spark_fx_tbl;
        (*(void (**)(void *))((s8 *)(arg0) + (0x2BC))) = super_tyrant_tick_spark_fx;
        (*(u8 *)((s8 *)(arg0) + (0x2C4))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x2C4))) + 1);
        return;
    }
    do {
        if (!(g_super_tyrant_spark_fx_cursor->fA & 2)) {
            temp_s0 = temp_s3 + (g_super_tyrant_spark_fx_cursor->f8 * 0x178) + 0x38;
            esp_spawn_basic((((actor_rand_u8() & 0xFF) * 2) + 0x1400) | 0x06000000, 0, temp_s0, g_super_tyrant_spark_fx_cursor);
        }
    } while ((g_super_tyrant_spark_fx_cursor++)->fA & 1);
    if ((*(u8 *)((s8 *)(arg0) + (0x2C4))) == 0x15) {
        (*(void (**)(void *))((s8 *)(arg0) + (0x2BC))) = NULL;
    }
    (*(u8 *)((s8 *)(arg0) + (0x2C4))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x2C4))) + 1);
}

void super_tyrant_spawn_body_flames(void *arg0) {
    u32 i;
    s32 base = (*(s32 *)((s8 *)(arg0) + (0x234)));

    for (i = 0; i < 14; i++) {
        esp_spawn_ext(
            k_super_tyrant_body_flame_tbl[i].f6 | 0x05030000,
            ((*(s16 *)((s8 *)(arg0) + (0x66))) << 0x10) | (i + 0x90),
            base + (k_super_tyrant_body_flame_tbl[i].f8 * 0x178) + 0x38,
            &k_super_tyrant_body_flame_tbl[i]
        );
    }
}

void super_tyrant_char_part(Obj_ovl23_80162f84 *arg0, s32 arg1) {
    Elem178 *p = &arg0->f234[arg1];
    u16 rot;

    p->f0 |= 0x4A;
    rot = arg0->f66;
    p->f138 = 0x8000;
    p->f134 = 0;
    p->f132 = -10;
    p->f136 = 0;
    p->f13C = 0;
    p->f60 = 0x202038;
    p->f130 = rot + 0x800;
}

void super_tyrant_scale_sound_up(void) {
    extern s16 g_mirror_normal_disp_table[];

    u32 i;
    for (i = 0; i < 30; i++) {
        g_mirror_normal_disp_table[i] *= 6;
    }
}

void super_tyrant_scale_sound_down(void) {
    extern u16 g_mirror_normal_disp_table[];

    u32 i;
    for (i = 0; i < 30; i++) {
        g_mirror_normal_disp_table[i] = (s16)g_mirror_normal_disp_table[i] / 6;
    }
}

void super_tyrant_set_part_tint(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    void *temp_v1;

    temp_v1 = (arg1 * 0x178) + (*(s32 *)((s8 *)(arg0) + (0x234)));
    (*(s32 *)((s8 *)(temp_v1) + (0x60))) = (s32) (((*(s32 *)((s8 *)(temp_v1) + (0x60))) & 0xFF000000) | ((arg4 << 0x10) | (arg3 << 8) | arg2));
}

void super_tyrant_position_player_front(SuperTyrantPlayerRef *arg0, s32 arg1) {
    extern s32 actor_atan2_xz();
    extern void camutil_rotate_vec_y();
    extern SuperTyrantPlayerRef g_player_actor;

    SVECTOR_u1 sv;
    SuperTyrantPlayerRef *pl;
    s16 z;
    s16 az;

    pl = &g_player_actor;
    sv.vx = arg1;
    sv.vy = 0;
    sv.vz = 0;
    camutil_rotate_vec_y(arg0->rot_y, &sv, &sv);
    sv.vx += arg0->pos_x.half.lo;
    az = arg0->pos_z.half.lo;
    pl->pos_x.full = sv.vx;
    z = sv.vz + az;
    pl->pos_z.full = z;
    sv.vz = z;
    pl->rot_y = actor_atan2_xz(pl->pos_x.half.lo, pl->pos_z.half.lo, arg0->pos_x.half.lo, arg0->pos_z.half.lo) - 0x32;
}

void super_tyrant_apply_knockback_vel(Obj_ovl23_80163154 *arg0, s16 arg1) {
    extern void gte_rot_matrix_yxz(SVECTOR_u11_u1 *, MATRIX *);
    extern void gte_apply_matrix_sv_asm(MATRIX *, void *, SVECTOR_u11_u1 *);

    SVECTOR_u11_u1 vec;
    MATRIX mat;

    vec.y = arg1;
    vec.x = 0;
    vec.z = 0;
    gte_rot_matrix_yxz(&vec, &mat);
    gte_apply_matrix_sv_asm(&mat, &arg0->f1E0, &vec);
    arg0->f28 += vec.x;
    arg0->f30 += vec.z;
}

typedef struct {
    u8 pad00[3];
    u8 flags;
    u8 pad04[6];
    u8 color_r;
    u8 color_g;
    u8 color_b;
    u8 pad0D[0x0F];
    u16 pos_x;
    s16 pos_y;
    u16 pos_z;
    u8 pad22[4];
    s16 range;
} SuperTyrantAuraLight;

typedef struct {
    u8 pad00[0x2C];
    SuperTyrantAuraLight *lights;
} SuperTyrantRoomLights;

void super_tyrant_update_aura_light(SuperTyrantPlayerRef *arg0) {
    extern S_800c76b0_u12 g_game_state;

    SuperTyrantAuraLight *light;

    light = ((SuperTyrantRoomLights *)g_game_state.f1827C)->lights + g_game_state.f215FC;
    if (g_game_state.f18538 != 0) {
        light->color_r = 0xC8;
        light->color_g = 0x5F;
        light->color_b = 0;
        light->range = 0x2710;
    } else {
        light->color_r = 0xAA;
        light->color_g = 0x46;
        light->color_b = 0;
        light->range = 0x1B58;
    }
    light->flags = 0;
    light->pos_x = (u16)arg0->pos_x.half.lo;
    light->pos_y = (u16)arg0->pos_y.half.lo - 0x1194;
    light->pos_z = (u16)arg0->pos_z.half.lo;
}

void super_tyrant_update(Work_u13 *arg0) {
    extern s16 actor_atan2_xz(s16, s16, s16, s16);
    extern GState_u1 g_game_state;

    blk_path_update_enemy_route(arg0, &g_player_pos, 0, 0);
    if (g_game_state.f19A60 & 0x20000000) {
        return;
    }
    if (arg0->f26F & 0x7F) {
        arg0->f26F--;
    }
    if (g_game_state.f19C2A == 0x11) {
        arg0->f26F |= 0x80;
    } else {
        arg0->f26F &= ~0x80;
    }
    if ((arg0->f2B8 & 2) && (g_game_state.f19A5C & 0x40000) && statmenu_has_weapon_ammo(g_game_state.f19C2A & 0xFFF) != 0) {
        g_game_state.f19A5C &= ~0x40000;
        if (!(arg0->f1AA & 0x4000)) {
            s16 ang = (actor_atan2_xz(g_game_state.f19AAA, g_game_state.f19AB2, arg0->x.s.lo, arg0->z.s.lo) - g_game_state.f19AE6) & 0xFFF;
            if (ang > 0x800) {
                ang |= 0xF000;
            }
            if (g_game_state.f18264 & 0x40) {
                s32 d = ang;
                if (d < 0) {
                    d = -d;
                }
                if (d < 0x12C) {
                    arg0->state.w = 0x03000000;
                    g_game_state.f18264 &= ~0x40;
                }
            }
        }
    }
    arg0->f276 = 0;
    k_super_tyrant_main_state_tbl[arg0->state.b.b0](arg0, arg0->f1A4, arg0->f218);
    if (!(arg0->f2B8 & 4)) {
        super_tyrant_update_heart_pulse(arg0);
    }
    if (arg0->f2D2 != 0) {
        super_tyrant_update_aura_light(arg0);
    }
    actor_trigger_anim_sfx(arg0);
    if (arg0->f2BC != NULL) {
        arg0->f2BC(arg0);
    }
    if (arg0->f2C0 != NULL) {
        arg0->f2C0(arg0);
    }
    col_resolve_actor_all(arg0);
    col_check_actor_bg(arg0, 0x400);
    if (arg0->f1F2 < 0x4E20) {
        arg0->f274 = 1;
    }
    if (arg0->f1F2 < 0x2710) {
        arg0->f1F2 = 0x2710;
    }
    if (arg0->f2C6 > 0) {
        arg0->f2C6--;
    }
    arg0->f2D0++;
}

void super_tyrant_init(Work_u14 *arg0, s32 arg1, s32 arg2) {
    extern void skelanim_step_euler_keyframe(void *, s32, s32, s32);
    extern S_800c76b0_u14 g_game_state;

    g_game_state.f18304 = (void *)super_tyrant_player_grab_update;
    arg0->f4 = 0x01080000;
    arg0->f1E8 = 0;
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x1000);
    arg0->f25D = 5;
    arg0->f26C = 0;
    arg0->f268 = 0;
    arg0->f264 = 0;
    arg0->f0 |= 0x1C000000;
    if (g_game_state.f19A3C & 0x20) {
        arg0->f1F2 = k_super_tyrant_easy_hp_bonus + 20000;
    } else {
        arg0->f1F2 = k_super_tyrant_normal_hp_bonus + 20000;
    }
    arg0->f2B8 = 2;
    arg0->f284 = 1;
    arg0->f2BA = 0;
    arg0->f134 = -1800;
    arg0->f2C4 = 0;
    arg0->f2C5 = 0;
    arg0->f2BC = 0;
    arg0->f2C0 = 0;
    arg0->f2C6 = 0;
    arg0->f2D0 = 0;
    arg0->f2D2 = 0;
    arg0->f270 = 0;
    arg0->f272 = 0;
    arg0->f274 = 0;
    arg0->f276 = 0;
    arg0->f130 = 0;
    arg0->f132 = 0;
    arg0->f12C = 1000;
    arg0->f13A = 1800;
    arg0->f136 = 1000;
    arg0->f12E = 1000;
    arg0->f138 = 1000;
    arg0->f28A = 800;
    super_tyrant_spawn_body_flames(arg0);
    shadow_alloc_slot(arg0->f208, 0, 0x02EE0226, 0, arg0->f28);
}

void super_tyrant_move(void *arg0, s32 arg1, s32 arg2) {
    ((s32 (*)(void *, s32, s32)) (&k_super_tyrant_move_think_tbl)[(*(u8 *)((s8 *)(arg0) + (5)))])(arg0, arg1, arg2);
    ((s32 (*)(void *, s32, s32)) (&k_super_tyrant_move_exec_tbl)[(*(u8 *)((s8 *)(arg0) + (5)))])(arg0, arg1, arg2);
    em_util_reset_anim_on_state(arg0, (*(s32 *)((s8 *)(arg0) + (0x2B4))));
    (*(s32 *)((s8 *)(arg0) + (0x2B4))) = (s32) (*(s32 *)((s8 *)(arg0) + (4)));
}

void super_tyrant_idle_think(void) {

}

void super_tyrant_idle_exec(void *arg0, s32 arg1, s32 arg2) {
    extern s32 skelanim_step_euler_keyframe();

    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x050A0000;
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x1000);
    }
}

void super_tyrant_chase_think(void) {

}

static inline s32 iabs(s32 x) {
    return x < 0 ? -x : x;
}

void super_tyrant_chase_exec(Work_u19 *arg0) {
    extern s32 actor_rand_u8(void);

    extern void actor_turn_toward_xz(Work_u19 *, s32, s32, s32);
    extern void em_util_step_anim_move_xz(Work_u19 *, s32, s32, s32);
    extern GState_u19 g_game_state;

    s16 ang = super_tyrant_angle_to_player(arg0);

    if (arg0->f28C >= 0xAF1U) {
        arg0->f276 = 1;
    }
    if (g_game_state.f19C72 < 0) {
        arg0->f04.w = 0x01060000;
        return;
    }
    if (arg0->f2D0 >= 0xDDU && iabs(ang) < 0x12C && arg0->f28C >= 0xDADU) {
        arg0->f04.w = 0x01040000;
        arg0->f2D0 = 0;
    } else if (g_game_state.f19C72 >= 0 && arg0->f2C6 == 0) {
        u32 dist = 0x8FC;
        if ((actor_rand_u8() & 0x3F) == 1) {
            dist = 0xA28;
        }
        if (g_game_state.f19C72 < 0x51) {
            dist = 0x76C;
        }
        if (arg0->f28C < dist) {
            if (g_game_state.f19C72 >= 0x29) {
                if (iabs(ang) < 0x190) {
                    if (arg0->f2C7 < ang && (u32)(actor_rand_u8() & 3) < 3U) {
                        arg0->f04.w = 0x01030000;
                    } else if (ang < 0x8C && (u32)(actor_rand_u8() & 3) < 3U) {
                        arg0->f04.w = 0x01020000;
                    } else {
                        arg0->f04.w = 0x01030000;
                    }
                } else {
                    goto far_check;
                }
            } else {
                arg0->f04.w = 0x01030000;
            }
        } else {
        far_check:
            dist = 0x1964;
            if ((actor_rand_u8() & 0x3F) == 0x17) {
                dist = 0x157C;
            }
            if (arg0->f28C > dist && arg0->f28C < 0x1D4CU && iabs(ang) < 0x12C && arg0->f2C6 == 0) {
                arg0->f04.w = 0x01040000;
            } else {
                actor_turn_toward_xz(arg0, arg0->f260, arg0->f262, 0x20);
            }
        }
    }
    if (arg0->f04.b.b2 == 0) {
        em_util_step_anim_move_xz(arg0, 1, 0xF, 0);
        actor_turn_toward_xz(arg0, arg0->f260, arg0->f262, 0x20);
    }
    arg0->f2C7 = ang;
}

void super_tyrant_claw_swipe_think(void) {

}

void super_tyrant_claw_swipe_exec(Work_u21 *arg0) {
    extern void actor_turn_toward_xz(void *, s32, s32, s32);
    extern s32 em_util_step_anim_move_xz(Work_u21 *, s32, s32, s32);
    extern void camutil_rotate_vec_y(s16, SVECTOR_u21 *, SVECTOR_u21 *);
    extern GState_u21 g_game_state;
    extern s32 g_player_actor;

    SVECTOR_u21 sv = k_super_tyrant_claw_swipe_ofs;
    VECTOR_u1 pos;
    s32 ang;

    ang = super_tyrant_angle_to_player(arg0);
    switch (arg0->state.b.b2) {
    case 0:
        arg0->f1F4 = 0;
        arg0->f1E9 = 0;
        arg0->state.b.b2++;
    case 1:
        if (super_tyrant_check_claw_hit(arg0, 0xA, 0xE, 0x13, 0xC8, g_game_state.f19BB6) != 0) {
            pad_rumble_add_small(8, 0);
            pad_rumble_add_ramp(0xD, 0xC8, 0x28, 2);
            super_tyrant_stagger_player(arg0);
            sndmgr_queue_actor_sfx(5, arg0);
            arg0->f2C6 = 0x1E;
            if (!(arg0->f2B8 & 8)) {
                arg0->f2D0 = 0;
                super_tyrant_damage_player(0xF);
            }
        }
        arg0->state.b.b2 += em_util_step_anim_move_xz(arg0, 2, 0xF, 0);
        actor_turn_toward_xz(arg0, g_game_state.f19AA8, g_game_state.f19AB0, 0x10);
        if (arg0->f2B8 & 8) {
            g_game_state.f19A60 |= 0x01000000;
            if (arg0->f1F4 != 0 && (u16)(ang + 0x95) < 0x1C1U && arg0->f28C < 0x708) {
                actor_turn_toward_xz(&g_player_actor, arg0->f28, arg0->f30, 0x80);
                camutil_rotate_vec_y(arg0->f66, &sv, &sv);
                pos.vx = arg0->f28 + sv.vx;
                pos.vz = arg0->f30 + sv.vz;
                em_util_move_toward_xz(&g_player_pos, &pos, 0x96);
            }
        }
        if (arg0->f1E9 == 0x14) {
            if (arg0->f1F4 != 0 && g_game_state.f19C72 >= 0 && (u16)(ang + 0x95) < 0x1C1U && arg0->f28C < 0x708) {
                arg0->state.w = 0x01050000;
            }
            if (arg0->f1E9 == 0x14 && (arg0->f2B8 & 8)) {
                arg0->state.w = 0x01050000;
            }
        }
        break;
    case 2:
        arg0->state.w = 0x01010000;
        break;
    }
}

void super_tyrant_double_slash_think(void) {

}

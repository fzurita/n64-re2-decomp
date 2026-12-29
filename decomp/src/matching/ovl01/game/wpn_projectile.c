/* Merged Pure-C TU: ovl01/game/ovl01_mod_174 (9 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    u8 pad0[0x215F8];
    s32 f215F8;
} Sys5FCE0;
typedef struct {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;
typedef struct {
    u16 x;
    u16 y;
    s16 z;
} Vec3us;
typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 tx;
    s32 ty;
    s32 tz;
} Mat5FCE0;
typedef struct Actor5FCE0 Actor5FCE0;
typedef struct Part5FCE0 Part5FCE0;
struct Part5FCE0 {
    s32 f00;
    s32 f04;
    s32 f08;
    u8 pad0C[0x10];
    s32 f1C;
    s32 f20;
    s32 f24;
    u8 pad28[0x10];
    Mat5FCE0 mat;
    u8 pad58[0xC];
    void *f64;
    u8 pad68[0xA9];
    s8 f111;
    s8 f112;
    u8 pad113[3];
    s16 f116;
    u8 pad118[4];
    s16 f11C;
    u16 f11E;
    u8 pad120[4];
    s16 f124;
    s16 f126;
    s16 f128;
    u8 pad12A[2];
    void *f12C;
    u8 state;
    u8 f131;
    u16 f132;
    Actor5FCE0 *f134;
    u8 pad138[0x40];
};
struct Actor5FCE0 {
    u32 flags;
    u8 pad04[4];
    u8 f08;
    u8 pad09[0x1D7];
    u16 f1E0;
    u16 f1E2;
    u16 f1E4;
    u8 pad1E6[0x4E];
    Part5FCE0 *f234;
    u8 pad238[0x64];
    Part5FCE0 *f29C;
};
typedef struct {
    s16 a[4];
} Arr4s;
typedef union {
    s32 l;
    struct {
        s16 h;
        s16 l;
    } s;
} S32Split;
typedef struct {
    S32Split x;
    s32 y;
    S32Split z;
} PosVec;
typedef struct {
    s16 f00;
    s16 f02;
    s16 f04;
    s16 f06;
} HitBox;
typedef struct {
    u32 f00;
    u32 f04;
    u8 pad08[0x0C];
} DmgEntry;
typedef struct Obj {
    u32 f00;
    union {
        u32 l;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } f04;
    u8 f08;
    u8 pad09[0x1F];
    S32Split f28;
    s32 f2C;
    S32Split f30;
    u8 pad34[0x32];
    s16 f66;
    u8 pad68[0xB8];
    u8 f120[0x14];
    s16 f134;
    u8 pad136[4];
    u16 f13A;
    u8 pad13C[0x66];
    u8 f1A2;
    u8 pad1A3[7];
    u16 f1AA;
    u8 pad1AC[0x46];
    s16 f1F2;
    u8 pad1F4[0x78];
    u16 f26C;
    u8 f26E;
    u8 f26F;
    u8 pad270[0x1A];
    s16 f28A;
    u8 pad28C[0x0C];
    u32 f298;
} Obj;
typedef struct {
    u8 pad00[0x18288];
    Obj *f18288;
    Obj **f1828C;
    u8 pad18290[0x17E6];
    u8 f19A76;
} GlobalC76B0;
typedef struct {
    s32 x;
    s32 y;
    s32 z;
} VECTOR;
typedef struct {
    u32 f0;
    s32 f4;
    u8 pad8[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x100];
    s16 f134;
    u8 pad136[4];
    u16 f13A;
    u8 pad13C[0x6E];
    u16 f1AA;
    u8 pad1AC[0x46];
    s16 f1F2;
    u8 pad1F4[0x78];
    u16 f26C;
    u8 pad26E;
    u8 f26F;
} S_pl;
typedef struct {
    u8 pad0[0x19A5C];
    u32 f19A5C;
    u8 pad19A60[0x2D8];
    S_pl *arr[2];
    u8 pad19D40[0x7C20];
    u16 f21960;
} S_800c76b0;
typedef struct {
    u8 pad0[0x18210];
    s8 f18210;
    s8 f18211;
    u8 pad18212[0x4C];
    u16 f1825E;
    u8 pad18260[0x8];
    u32 f18268;
    u8 pad1826C[0x180E];
    u16 f19A7A;
    u8 pad19A7C[0x7A2C];
    u32 f214A8;
} GlobalC76B0_u8;
typedef struct {
    u8 pad0[6];
    union {
        s16 h;
        struct {
            u8 f06;
            u8 f07;
        } b;
    } state_sub;
    u8 pad08[0x20];
    s16 f28;
    u8 pad2A[0x3C];
    u16 f66;
    u8 pad68[0x142];
    u16 f1AA;
    u8 pad1AC[0x3C];
    s32 f1E8;
    u8 pad1EC[4];
    union {
        u16 raw;
        struct {
            u16 top : 3;
            u16 rest : 13;
        } bf;
    } f1F0;
} Obj612a8;

extern Arr4s k_wpn_bowgun_bolt_hitbox;
extern Mat5FCE0 k_gte_identity_mtx;
extern s32 k_wpn_bowgun_bone_mask;
extern s32 k_wpn_bowgun_room409_bounds;
extern s32 g_sca_query_floor_y;
extern s32 g_sca_query_hit_flags;
extern Obj *g_enemy_ptr_list[];
extern DmgEntry *g_wpn_em_dmg_table_ptrs[];
extern s32 k_wpn_auto_state_table;
extern s8 k_analog_stick_deadzone_pos_x;
extern s8 k_analog_stick_deadzone_neg_x;
extern s8 k_analog_stick_deadzone_pos_y;
extern s8 k_analog_stick_deadzone_neg_y;

extern s32 actor_point_in_xz_rect(s32 *, void *);
extern u32 actor_rand_u8(void);
extern void esp_spawn_basic(u32, s16, void *, Vec3s *);
extern void gte_rot_matrix_yxz(void *, Mat5FCE0 *);
extern void gte_mul_matrix_asm(Mat5FCE0 *, Mat5FCE0 *);
extern void gte_mul_matrix0_asm(Mat5FCE0 *, Mat5FCE0 *, Mat5FCE0 *);
extern void gte_apply_matrix_sv_asm(Mat5FCE0 *, Vec3s *, Vec3s *);
extern void mirror_calc_rel_matrix(void *, Mat5FCE0 *, void *);
extern Actor5FCE0 *wpn_find_homing_enemy(s32 *, s16, s32, s32);
extern void sca_query_floor_ceil_y(s32 *, s32, s32, s32);
extern s16 aot_get_water_height_at(s32, s32);
extern s32 gte_ratan(s32);
s32 wpn_test_obb_hit_pos(PosVec *, s16, void *, HitBox *);
s16 actor_atan2_xz(s16, s16, s16, s16);
extern s32 pl_apply_damage(s32, s32);
extern void skelanim_step_euler_keyframe(Obj612a8 *, s32, s32, s32);
extern s32 statmenu_has_weapon_ammo(s32);
extern u8 statmenu_can_reload_equipped(void);
s32 wpn_step_angle_toward(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void wpn_vec_to_yaw_pitch(Vec3s *arg0, Vec3s *arg1);
s32 wpn_atan2_12bit(s32 arg0, s32 arg1);
Obj *wpn_check_box_hit_enemies(PosVec *arg0, s32 arg1_in, HitBox *arg2, u32 arg3);
s32 wpn_find_nearest_enemy_bone(s32 arg0, s32 arg1, u8 *arg2);

void wpn_bowgun_update_bolts(Actor5FCE0 *arg0) {
    extern u32 gte_sqrt_u32(s32);
    extern void sndmgr_queue_sfx_3d(s32, s32 *);
    extern Sys5FCE0 g_game_state;

    Vec3s v1;
    Vec3s v2;
    Mat5FCE0 mat;
    Vec3s v3;
    Vec3s pad_v3;
    Vec3s v4;
    Vec3us v5;
    Arr4s sp60 = k_wpn_bowgun_bolt_hitbox;
    u16 sp68;
    s32 i = 6;
    u8 flag = 1;
    s16 scale = 0x1000;
    Part5FCE0 *p = &arg0->f234[20];
    Part5FCE0 *tp;
    Part5FCE0 *tp2;
    u32 part_idx;

    do {
        if (p->state != 0xFF) {
            switch (p->state) {
            case 0:
                p->f00 |= 0x8040;
                p->state = 1;
                p[1].f00 |= 0x8000;
                p->f00 |= 0x400;
                p->f124 = scale;
                p->f126 = 0x2000;
                p[1].f126 = 0x2000;
                p->f128 = scale;
                p[1].f124 = scale;
                p[1].f128 = scale;
                p->f11C = 0xA;
                p->f111 = 0;
                p->f112 = 0;
                p[1].f00 |= 0x400;
                v1.x = 0;
                v1.z = 0x14 - ((actor_rand_u8() & 1) * 0x28);
                if (p->f24 == -0x64) {
                    v1.x = 0x64;
                    v1.z = 0x1E - ((actor_rand_u8() & 1) * 0x3C);
                }
                if (p->f24 == 0x64) {
                    v1.x = -0x64;
                    v1.z = 0x1E - ((actor_rand_u8() & 1) * 0x3C);
                }
                v1.y = 0;
                gte_rot_matrix_yxz(&v1, &mat);
                gte_mul_matrix_asm(&p->mat, &mat);
                sca_query_floor_ceil_y(&p->mat.tx, 0xC8, 0x2000, 0);
                if (g_sca_query_hit_flags != 0) {
                    p->state = 2;
                    return;
                }
                flag = 0;
                /* fallthrough */
            case 1:
                {
                    Actor5FCE0 *tgt;
                    s16 water;
                    v1.x = 0;
                    v1.y = 0x320;
                    v1.z = 0;
                    gte_apply_matrix_sv_asm(&p->mat, &v1, &v2);
                    p->mat.tx += v2.x;
                    p->mat.ty += v2.y;
                    p->mat.tz += v2.z;
                    if (flag == 0) {
                        p->mat.tx -= v2.x;
                        p->mat.ty -= v2.y;
                        p->mat.tz -= v2.z;
                    }
                    wpn_vec_to_yaw_pitch(&v2, &v5);
                    p->f132 = v5.y;
                    if (p->f24 == 0) {
                        tgt = wpn_find_homing_enemy(&p->mat.tx, (s16)v5.y, 0x2710, 0x320);
                    } else {
                        tgt = wpn_find_homing_enemy(&p->mat.tx, (s16)v5.y, 0xBB8, 0x320);
                    }
                    part_idx = (u16)wpn_find_nearest_enemy_bone(tgt, &p->mat, &k_wpn_bowgun_bone_mask);
                    tp2 = &tgt->f234[part_idx];
                    v3.x = (tp2->mat.tx - p->mat.tx) >> 3;
                    v3.y = (tp2->mat.ty - p->mat.ty) >> 3;
                    v3.z = (tp2->mat.tz - p->mat.tz) >> 3;
                    wpn_vec_to_yaw_pitch(&v3, &v4);
                    if (tgt != arg0 && p->f11C != 0) {
                        u16 *p68 = &sp68;
                        wpn_step_angle_toward(v4.y, (s16)v5.y, 0x18, p68);
                        v5.y = sp68;
                        wpn_step_angle_toward(v4.z, v5.z, 0x40, p68);
                        v5.z = sp68;
                        gte_rot_matrix_yxz(&v5, &p->mat);
                        p->f11C--;
                    }
                    sca_query_floor_ceil_y(&p->mat.tx, 0x64, 0x2000, 0);
                    if (g_sca_query_hit_flags != 0) {
                        p->state = 2;
                    }
                    if (p->mat.ty < g_sca_query_floor_y) {
                        p->state = 2;
                    }
                    if ((u32)(p->mat.tx + 0x7530) > 0xEA60U) {
                        p->state = 2;
                        p->f111 = 1;
                    }
                    if ((u32)(p->mat.ty + 0x7530) > 0xEA60U) {
                        p->state = 2;
                        p->f111 = 1;
                    }
                    if ((u32)(p->mat.tz + 0x7530) > 0xEA60U) {
                        p->state = 2;
                        p->f111 = 1;
                    }
                    p->f134 = wpn_check_box_hit_enemies(&p->mat.tx, p->f116, &sp60, 0xC);
                    if (p->f134 != NULL) {
                        part_idx = (u16)wpn_find_nearest_enemy_bone(p->f134, &p->mat, &k_wpn_bowgun_bone_mask);
                    }
                    water = aot_get_water_height_at(p->mat.tx, p->mat.tz);
                    if (water != 0) {
                        if (water < p->mat.ty) {
                            esp_spawn_basic((((actor_rand_u8() & 0xFF) * 2) + 0x418) | 0x1A000000, (s16)(v5.y + 0x800), &p->mat, NULL);
                            v1.y = 0xC8;
                            esp_spawn_basic((((actor_rand_u8() & 0xFF) * 2) + 0x418) | 0x1A000000, (s16)(v5.y + 0x800), &p->mat, &v1);
                            v1.y = 0x190;
                            esp_spawn_basic((((actor_rand_u8() & 0xFF) * 2) + 0x418) | 0x1A000000, (s16)(v5.y + 0x800), &p->mat, &v1);
                            v1.y = 0x258;
                            esp_spawn_basic((((actor_rand_u8() & 0xFF) * 2) + 0x418) | 0x1A000000, (s16)(v5.y + 0x800), &p->mat, &v1);
                        }
                        if (p->f112 == 0 && water < p->mat.ty) {
                            p->f112 = 1;
                            v1.x = p->mat.tx;
                            v1.y = water;
                            v1.z = p->mat.tz;
                            esp_spawn_basic((((actor_rand_u8() & 0xFF) * 2) + 0x418) | 0x1A050000, 0, &k_gte_identity_mtx, &v1);
                        }
                    }
                    if (p->f134 != NULL) {
                        p->state = 5;
                        p->f131 = part_idx;
                        p->f134->f29C = p;
                        if (p->f134->f08 == 0x21) {
                            p->f134->f1E0 = v2.x;
                            p->f134->f1E2 = v2.y;
                            p->f134->f1E4 = v2.z;
                        }
                    }
                }
                break;
            case 2:
                p->f00 &= ~0x400;
                p[1].f00 &= ~0x400;
                if (p->f111 == 0) {
                    sndmgr_queue_sfx_3d(0x010A0001, &p->mat.tx);
                }
                p->f11C = 0x14;
                p->state = 3;
                p->f111 = -1;
                p[1].f00 = 0;
                p->f11E = p->mat.ty;
                v1.x = 0;
                v1.y = 0x190;
                v1.z = 0;
                gte_apply_matrix_sv_asm(&p->mat, &v1, &v2);
                v1.x = p->mat.tx += v2.x;
                v1.y = p->mat.ty += v2.y;
                v1.z = p->mat.tz += v2.z;
                /* fallthrough */
            case 3:
                v1.x = 0;
                v1.y = p->f11C * (p->f111 << 3);
                v1.z = p->f11C * (p->f111 << 3);
                gte_rot_matrix_yxz(&v1, &mat);
                gte_mul_matrix0_asm(&p->mat, &mat, &p->mat);
                p->f111 *= -1;
                if (--p->f11C == -1) {
                    p->state = 4;
                }
                if (g_game_state.f215F8 == 0x40009 && actor_point_in_xz_rect(&p->mat.tx, &k_wpn_bowgun_room409_bounds) == 0) {
                    p->mat.ty -= 0xB4;
                }
                break;
            case 4:
                p->f00 = 0;
                p[1].f00 = 0;
                p->state = 0xFF;
                tp = &arg0->f234[11];
                p->f64 = &tp->mat;
                p->f12C = tp;
                p->f00 |= 0x40;
                p->f1C = 0xC8;
                p->f20 = 0x390;
                p->f24 = 0;
                break;
            case 5:
                {
                    u32 dist;
                    u32 dist2;
                    p->f00 &= ~0x400;
                    p->f11C = 0x4B;
                    p[1].f00 &= ~0x400;
                    if (p->f134->f08 == 0x36 || p->f134->f08 == 0x23) {
                        p->f11C = 0xA;
                    }
                    p->state = 6;
                    p->f111 = -1;
                    p->f11E = p->mat.ty;
                    {
                        tp2 = &p->f134->f234[p->f131];
                        v3.x = tp2->mat.tx - p->mat.tx;
                        v3.y = tp2->mat.ty - p->mat.ty;
                        v3.z = tp2->mat.tz - p->mat.tz;
                    }
                    wpn_vec_to_yaw_pitch(&v3, &v4);
                    gte_rot_matrix_yxz(&v4, &p->mat);
                    dist = gte_sqrt_u32(v3.x * v3.x + v3.z * v3.z);
                    dist2 = gte_sqrt_u32(dist * dist + v3.y * v3.y);
                    v1.x = 0;
                    v1.y = (dist2 >> 2) * 3;
                    v1.z = 0;
                    gte_apply_matrix_sv_asm(&p->mat, &v1, &v2);
                    p->mat.tx += v2.x;
                    p->mat.ty += v2.y;
                    p->mat.tz += v2.z;
                    sndmgr_queue_sfx_3d(0x010F0001, &p->mat.tx);
                    tp = &p->f134->f234[p->f131];
                    mirror_calc_rel_matrix(&tp->mat, &p->mat, &p->f08);
                    p->f64 = &tp->mat;
                    p->f12C = tp;
                    p->f00 &= ~0x40;
                    if (!(p->f134->flags & 0x10000)) {
                        tp = &p->f134->f234[p->f131];
                        v1.x = p->f1C;
                        v1.y = p->f20;
                        v1.z = p->f24;
                        esp_spawn_basic((((p->f134->flags >> 19) & 0x18) << 16) | 0x1BB8, (s16)(p->f132 - 0x800), &tp->mat, &v1);
                    }
                }
                /* fallthrough */
            case 6:
                if (--p->f11C == -1) {
                    p->state = 4;
                }
                if (!(p->f11C & 3)) {
                    if (!(p->f134->flags & 0x10000)) {
                        tp = &p->f134->f234[p->f131];
                        v1.x = p->f1C;
                        v1.y = p->f20;
                        v1.z = p->f24;
                        esp_spawn_basic((((p->f134->flags >> 19) & 0x18) << 16) | (((actor_rand_u8() & 0xFF) + 0x200) * 2), (s16)(p->f132 - 0x800), &tp->mat, &v1);
                    }
                }
                break;
            }
        }
        do { p += 2; } while (0);
    } while (--i != 0);
}

s32 wpn_step_angle_toward(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s16 temp_a1;
    s16 var_v1;
    s32 temp_t0;

    temp_t0 = (arg2 + (arg0 - arg1)) & 0xFFF;
    temp_a1 = arg1 - arg2;
    if (temp_t0 < ((s32) (arg2 << 0x10) >> 0xF)) {
        (*(s16 *)(arg3)) = (s16) arg0;
        return 0;
    }
    var_v1 = temp_a1;
    if ((u32) temp_t0 < 0x801U) {
        var_v1 = temp_a1 + (arg2 * 2);
    }
    (*(s16 *)(arg3)) = var_v1;
    return 1;
}

void wpn_vec_to_yaw_pitch(Vec3s *arg0, Vec3s *arg1) {
    extern s32 gte_sqrt_u32(s32);

    s16 r1;
    s16 r2;

    r1 = wpn_atan2_12bit(arg0->x, arg0->z);
    r2 = (wpn_atan2_12bit(gte_sqrt_u32(arg0->x * arg0->x + arg0->z * arg0->z), -arg0->y) - 0x400) & 0xFFF;
    arg1->x = 0;
    arg1->y = r1;
    arg1->z = r2;
}

s32 wpn_atan2_12bit(s32 arg0, s32 arg1) {
    s32 ret;
    s32 ang;

    ret = 0x400;
    if (arg1 > 0) {
        ret = 0xC00;
    }
    if (arg0 != 0) {
        ang = gte_ratan((arg1 << 0xC) / arg0);
        if (arg0 < 0) {
            return (0x800 - ang) & 0xFFF;
        }
        return (0x1000 - ang) & 0xFFF;
    }
    if ((((u32)arg1) << 1) & 1U) {
        s32 d0 = arg1 ^ 3;
        ret += d0;
    }
    return ret;
}

Obj *wpn_check_box_hit_enemies(PosVec *arg0, s32 arg1_in, HitBox *arg2, u32 arg3) {
    extern GlobalC76B0 g_game_state;

    GlobalC76B0 *g = &g_game_state;
    Obj *ret = 0;
    Obj **pp;
    u32 sh;
    u8 one = 1;
    u8 active;
    s16 arg1;

    active = g->f19A76;
    arg1 = arg1_in;
    if (active == 0) {
        return 0;
    }

    pp = g_enemy_ptr_list;
    sh = arg3 >> 28;
    do {
        Obj *o = *pp;
        if ((o->f00 & 1) && o->f26F == 0 && o->f1F2 >= 0 && !(o->f1AA & 0xC000)) {
            s32 y0;
            o->f26C &= 0xFF00;
            y0 = o->f2C + o->f134 + 100;
            if ((u32)(y0 + o->f13A - arg0->y) < (u32)((o->f13A + 100) * 2)) {
                arg2->f06 += o->f28A >> 2;
                arg2->f04 += o->f28A >> 2;
                if (wpn_test_obb_hit_pos(arg0, arg1, o->f120, arg2) != 0) {
                    u16 flg = o->f26C | 1;
                    ret = o;
                    ret->f26C = flg;
                    if (arg3 & 0x10000) {
                        DmgEntry *dmg;
                        dmg = g_wpn_em_dmg_table_ptrs[ret->f08 - 0x10];
                        dmg += (arg3 & 0xFFFF) - 1;
                        ret->f1F2 -= (dmg->f00 >> (sh * 10)) & 0x3FF;
                        if (ret->f04.l != 0x020C0000) {
                            ret->f298 = ret->f04.l;
                        }
                        ret->f04.l = 0x02000000;
                        if (ret->f1F2 < 0) {
                            ret->f04.l = 0x03000000;
                        }
                        ret->f26E = one;
                        if (arg3 & 0x20000) {
                            s32 half = ret->f134 >> 1;
                            if (ret->f2C + half < arg0->y) {
                                ret->f26E = 0;
                            }
                            if (ret->f00 & 0x10000000) {
                                if (arg0->y < ret->f2C + half * 2 + half) {
                                    ret->f26E = 2;
                                }
                            }
                        }
                        ret->f04.b.b1 = arg3;
                        ret->f26E += sh * 3;
                        ret->f26F &= 0x80;
                        ret->f26F |= (dmg->f04 >> 9) & 0x7F;
                        {
                            s32 ang = actor_atan2_xz(arg0->x.s.l, arg0->z.s.l, ret->f28.s.l, ret->f30.s.l);
                            ang -= ret->f66;
                            if (((ang + 0x400) & 0xFFF) < 0x800) {
                                ret->f26C |= 0x20;
                            }
                            if (((ang + 0x600) & 0xFFF) < 0x400) {
                                ret->f26C |= 0x40;
                            }
                            if (((ang - 0x200) & 0xFFF) < 0x400) {
                                ret->f26C |= 0x80;
                            }
                        }
                    } else {
                        break;
                    }
                } else {
                    arg2->f06 -= o->f28A >> 2;
                    arg2->f04 -= o->f28A >> 2;
                }
            }
        }
        pp++;
        if (((u32)ret << 1) & 1U) {
            pp++;
        }
    } while (pp != g->f1828C);

    if (arg3 & 0x10000) {
        return ret;
    }
    if (ret != 0) {
        DmgEntry *dmg;
        dmg = g_wpn_em_dmg_table_ptrs[ret->f08 - 0x10];
        dmg += (arg3 & 0xFFFF) - 1;
        ret->f1F2 -= (dmg->f00 >> (sh * 10)) & 0x3FF;
        if (ret->f04.l != 0x020C0000 && ret->f04.l != 0x30C00000) {
            ret->f298 = ret->f04.l;
        }
        ret->f04.l = 0x02000000;
        if (ret->f1F2 < 0) {
            ret->f04.l = 0x03000000;
        }
        ret->f26E = 1;
        if (arg3 & 0x20000) {
            s32 half = ret->f134 >> 1;
            if (ret->f2C + half < arg0->y) {
                ret->f26E = 0;
            }
            if (ret->f00 & 0x10000000) {
                if (arg0->y < ret->f2C + half * 2 + half) {
                    ret->f26E = 2;
                }
            }
        }
        if (arg3 & 0x40000) {
            if (ret->f1A2 == g_game_state.f18288->f1A2) {
                ret->f26E = 0;
            }
        }
        ret->f04.b.b1 = arg3;
        ret->f26E += sh * 3;
        ret->f26F &= 0x80;
        ret->f26F |= (dmg->f04 >> 9) & 0x7F;
        {
            s32 ang = actor_atan2_xz(arg0->x.s.l, arg0->z.s.l, ret->f28.s.l, ret->f30.s.l);
            ang -= ret->f66;
            if (((ang + 0x400) & 0xFFF) < 0x800) {
                ret->f26C |= 0x20;
            }
            if (((ang + 0x600) & 0xFFF) < 0x400) {
                ret->f26C |= 0x40;
            }
            if (((ang - 0x200) & 0xFFF) < 0x400) {
                ret->f26C |= 0x80;
            }
        }
        return ret;
    }
    return 0;
}

S_pl *wpn_check_radius_hit_players(VECTOR *arg0, u32 arg1, s32 arg2) {
    extern u32 gte_sqrt_u32(s32);
    extern S_800c76b0 g_game_state;

    S_pl *pl;
    S_pl **pp;
    s32 i;
    S_pl *ret;
    s32 cnt;
    s32 dx, dz;

    ret = NULL;
    i = 0;
    cnt = 1;
    if (g_game_state.f19A5C & 0x10000000) {
        cnt = 2;
    }
    pp = g_game_state.arr;
    do {
        pl = *pp;
        if (!(pl->f0 & 1) || pl->f26F != 0 || pl->f1F2 < 0 || (pl->f1AA & 0xC000)) {
            pp++;
            i++;
        } else {
            pl->f26C &= 0xFF00;
            if ((u32)((pl->f2C + pl->f134 + pl->f13A) - arg0->y) < (u32)(pl->f13A * 2)) {
                dx = arg0->x - pl->f28;
                dz = arg0->z - pl->f30;
                if (gte_sqrt_u32(dx * dx + dz * dz) < arg1) {
                    ret = pl;
                    ret->f4 = 0x02000000;
                    if (i != 0) {
                        ret->f1F2 -= arg2;
                        g_game_state.f21960 -= arg2;
                        if (ret->f1F2 < 0) {
                            ret->f4 = 0x03000000;
                        }
                    } else if (pl_apply_damage(arg2, 0) == 2) {
                        ret->f4 = 0x03000000;
                    }
                }
            }
            i++;
            pp++;
        }
    } while (--cnt != 0);
    if (((u32)arg0 << 1) & 1U) {
        pp = (S_pl **)((u32)pp + (u32)arg0);
        pp = (S_pl **)((u32)pp + (u32)arg0);
        pp = (S_pl **)((u32)pp + (u32)arg0);
        i += (s32)arg0;
        i += (s32)arg0;
        i += (s32)arg0;
        if (pp && i) ret = NULL;
    }
    return ret;
}

s32 wpn_find_nearest_enemy_bone(s32 arg0, s32 arg1, u8 *arg2) {
    extern s32 gte_sqrt_u32();

    s32 temp_v0;
    s32 temp_v0_2;
    s32 var_s0;
    s32 var_s2;
    s32 var_s3;
    s32 var_s7;
    u32 temp_v1;
    u32 var_s4;
    u8 *var_s1;
    void *temp_a0;

    var_s4 = 0x7FFFFFFF;
    if ((u8) (*(u8 *)((s8 *)(arg0) + (8))) < 0x10U) {
        return 0;
    }
    var_s3 = 4;
    var_s1 = &arg2[((*(u8 *)((s8 *)(arg0) + (8))) * 8) - 0x80];
    var_s2 = 0;
    do {
        temp_a0 = (void *)(*(s32 *)((s8 *)(arg0) + (0x234)) + (*var_s1 * 0x178));
        var_s0 = (*(s32 *)((s8 *)(temp_a0) + (0x50))) - (*(s32 *)((s8 *)(arg1) + (0x18)));
        if (var_s0 < 0) {
            var_s0 = -var_s0;
        }
        temp_v0 = (*(s32 *)((s8 *)(temp_a0) + (0x4C))) - (*(s32 *)((s8 *)(arg1) + (0x14)));
        temp_v0_2 = (*(s32 *)((s8 *)(temp_a0) + (0x54))) - (*(s32 *)((s8 *)(arg1) + (0x1C)));
        temp_v1 = var_s0 + gte_sqrt_u32((temp_v0 * temp_v0) + (temp_v0_2 * temp_v0_2));
        if (temp_v1 < var_s4) {
            var_s4 = temp_v1;
            var_s7 = *var_s1 | (var_s2 << 0x10);
        }
        var_s1 += 2;
        var_s3 -= 1;
        var_s2 += 1;
    } while (var_s3 != 0);
    return var_s7;
}

void wpn_dispatch_auto_weapon_state(void *arg0) {
    ((s32 (*)()) (&k_wpn_auto_state_table)[(*(u8 *)((s8 *)(arg0) + (6)))])();
}

void wpn_action_hold_aim_heavy(Obj612a8 *arg0, s32 arg1, s32 arg2, u32 arg3) {
    extern void sndmgr_queue_sfx_3d(u32, void *);
    extern GlobalC76B0_u8 g_game_state;

    s16 tbl[5] = { 0, 18, 12, 0, 15 };
    u16 idx = arg0->f1F0.raw >> 13;

    if (arg0->state_sub.b.f07 == 0) {
        if (((u32)arg0 << 1) & 1U) {
            idx = arg3;
        }
        arg0->state_sub.b.f07 = 1;
        arg0->f1E8 = (tbl[idx] << 24) + 0x700;
        g_game_state.f19A7A |= 0x18;
    }

    if (!(arg3 & 0x100)) {
        arg0->state_sub.h = 0x300;
        return;
    }

    if ((arg0->f1AA & 0xFFF) != 0xE && (arg0->f1AA & 0xFFF) != 0x12) {
        s32 sy = g_game_state.f18211;
        if ((arg3 & 0x10) || k_analog_stick_deadzone_pos_y < sy) {
            if (!(arg0->f1F0.raw & 0x8000)) {
                arg0->state_sub.b.f07 = 0;
                idx = (arg0->f1F0.raw & 0x1FFF) | 0x8000;
                arg0->f1F0.raw = idx;
                return;
            }
        }
        if ((arg3 & 0x20) || sy < k_analog_stick_deadzone_neg_y) {
            if (!(arg0->f1F0.raw & 0x2000)) {
                arg0->state_sub.b.f07 = 0;
                arg0->f1F0.raw = (arg0->f1F0.raw & 0x1FFF) | 0x2000;
                return;
            }
        }
        if (!(arg3 & 0x30) && k_analog_stick_deadzone_pos_y >= sy && sy >= k_analog_stick_deadzone_neg_y && !(arg0->f1F0.raw & 0x4000)) {
            arg0->state_sub.b.f07 = 0;
            arg0->f1F0.raw = (arg0->f1F0.raw & 0x1FFF) | 0x4000;
            return;
        }
    }

    if (!(g_game_state.f214A8 & 1)) {
        if (g_game_state.f1825E & 4) {
            arg0->state_sub.h = 0x500;
        }
    }

    if (arg3 & 0x40) {
        if (statmenu_has_weapon_ammo(arg0->f1AA & 0xFFF) != 0) {
            arg0->state_sub.h = 0x200;
            return;
        }
        if (g_game_state.f18268 & 0x40) {
            if (statmenu_can_reload_equipped()) {
                arg0->state_sub.h = 0x400;
            } else {
                sndmgr_queue_sfx_3d(0x01010001, &arg0->f28);
            }
        }
    }

    {
        s32 sx = g_game_state.f18210;
        if ((arg3 & 8) || sx < k_analog_stick_deadzone_neg_x) {
            arg0->f66 -= 0x40;
        }
        if ((arg3 & 2) || k_analog_stick_deadzone_pos_x < sx) {
            arg0->f66 += 0x40;
        }
    }

    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
}

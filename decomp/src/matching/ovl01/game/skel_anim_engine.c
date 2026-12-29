/* Merged Pure-C TU: ovl01/game/ovl01_mod_102 (3 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;
typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
} VECTOR;
typedef struct {
    u8 pad0[0x14];
    MATRIX f14;
    u8 pad34[0x30];
    u8 f64[0xC];
    void *f70;
    u8 pad74[4];
    u8 f78[0x12B];
    u8 f1A3;
    u8 pad1A4[0x6E];
    s16 f212;
} Obj88990;
typedef struct {
    u32 f0;
    u8 pad4[0x34];
    u8 f38[0x14];
    u8 f4C[0x12C];
} Part88990;
typedef struct {
    u8 pad0[0x18290];
    s32 f18290;
} S_c76b0;
typedef union {
    MATRIX m;
    s32 w[8];
} MatUnion;
typedef struct {
    s32 vx, vy, vz;
} VECTOR_u1;
typedef struct {
    s32 a, b, c, d;
} Vec4;
typedef union {
    MATRIX m;
    s32 w[8];
    struct {
        u8 pad[0x14];
        Vec4 trans;
    } t4;
} SkelBoneMtx;
typedef struct Obj88B5C {
    s32 f_0x0;
    u8 pad_04[4];
    MatUnion mat;
    u8 pad_28[0x24];
    u8 f_0x4C[0x18];
    s32 f_0x64;
    u8 pad_68[0x68];
    u8 f_0xD0[0x54];
    s16 sx;
    s16 sy;
    s16 sz;
    u8 pad_12A[2];
    struct Obj88B5C *parent;
} Obj88B5C;
typedef struct {
    u8 pad_0[0x18290];
    s32 f_0x18290;
} SysC76B0;
typedef struct {
    s32 f0;
    u8 pad4[4];
    u8 f8[0x5C];
    s32 f64;
    u8 pad68[0xC4];
    s32 *f12C;
} Arg88e34;
typedef struct { u8 pad[7]; u8 f7; } Sub;
typedef struct { u8 pad0[0xC4]; Sub *fc4; u8 pad1[0x1A3 - 0xC8]; u8 f1a3; u8 pad2[0x234 - 0x1A4]; s32 f234; } Obj;
typedef struct {
    s32 f_0x0;
    s32 f_0x4;
    s16 mat3[3][3];
    u8 pad_0x1A[2];
    s32 f_0x1C;
    s32 f_0x20;
    s32 f_0x24;
    s16 f_0x28;
    s16 f_0x2A;
    s16 f_0x2C;
    u8 pad_0x2E[0xA];
    union {
        MATRIX m;
        struct {
            u8 pad[0x14];
            s16 f_0x14;
        } u;
    } m38;
    s32 f_0x58;
    s16 f_0x5C;
    u8 pad_0x5E[2];
    s32 f_0x60;
    void *f_0x64;
    u8 pad_0x68[0x40];
    s32 f_0xA8;
    s32 f_0xAC;
    s32 f_0xB0;
    void *f_0xB4;
    u8 pad_0xB8[4];
    s32 f_0xBC;
    u8 pad_0xC0[4];
    u16 f_0xC4;
    u16 f_0xC6;
    s32 f_0xC8;
    s32 f_0xCC;
    u8 pad_0xD0[0x40];
    s8 f_0x110;
    u8 pad_0x111[0x1B];
    void *f_0x12C;
    s16 f_0x130;
    s16 f_0x132;
    s16 f_0x134;
    s16 f_0x136;
    s16 f_0x138;
    s16 f_0x13A;
    u8 pad_0x13C[0x3C];
} Part88F1C;
typedef struct {
    u8 pad_0[0x14];
    MATRIX f_0x14;
    u8 pad_0x34[0x3C];
    MATRIX *f_0x70;
    u8 pad_0x74[0x44];
    s32 f_0xB8;
    s32 f_0xBC;
    s32 f_0xC0;
    s32 *f_0xC4;
    u8 pad_0xC8[0xC];
    u16 f_0xD4;
    u16 f_0xD6;
    u8 pad_0xD8[4];
    s32 f_0xDC;
    u8 pad_0xE0[0xC3];
    u8 f_0x1A3;
    u8 pad_0x1A4[0x14];
    MATRIX f_0x1B8;
    s32 f_0x1D8;
    s16 f_0x1DC;
    u8 pad_0x1DE[0x56];
    Part88F1C *f_0x234;
} Obj88F1C;
typedef struct {
    u16 f_0x0;
    u16 f_0x2;
    u16 f_0x4;
    u16 f_0x6;
} Hdr88F1C;
typedef struct {
    s32 w[8];
} Mat32;
typedef struct {
    s16 m[3][3];
} Mat3x3;
typedef struct {
    s32 f00;
    s32 f04;
    s16 m[3][3];
    s16 f1A;
    s32 f1C;
    s32 f20;
    s32 f24;
    s16 f28;
    s16 f2A;
    s16 f2C;
    u8 pad2E[0xA];
    Mat32 f38;
    s32 f58;
    s16 f5C;
    s16 f5E;
    s32 f60;
    s32 f64;
    u8 pad68[0xC4];
    s32 f12C;
    s16 f130;
    s16 f132;
    s16 f134;
    s16 f136;
    s16 f138;
    s16 f13A;
    u8 pad13C[0x3C];
} Part;
typedef struct {
    u8 pad00[0x14];
    s32 f14;
    u8 pad18[0x58];
    Mat32 *f70;
    u8 pad74[0x12F];
    u8 f1A3;
    u8 *f1A4;
    u8 pad1A8[0x10];
    Mat32 f1B8;
    s32 f1D8;
    s16 f1DC;
    u8 pad1DE[0x56];
    Part *f234;
} Obj_u5;
typedef struct {
    s32 f00;
    s32 f04;
    u16 m[3][3];
    s16 pad1A;
    s32 f1C;
    s32 f20;
    s32 f24;
    s16 f28;
    s16 f2A;
    s16 f2C;
    u8 pad2E[0xA];
    union {
        MATRIX m;
        struct {
            u8 pad[0x14];
            s16 tx_hi;
        } raw;
    } mat;
    s32 f58;
    s16 f5C;
    s16 pad5E;
    s32 f60;
    void *f64;
    u8 pad68[0xA8];
    s8 f110;
    u8 pad111[0x1B];
    void *f12C;
    s16 f130;
    s16 f132;
    s16 f134;
    s16 f136;
    s16 f138;
    s16 f13A;
    u8 pad13C[0x3C];
} Part8940c;
typedef struct {
    u8 pad0[0x14];
    u8 f14[0x5C];
    void *f70;
    u8 pad74[0x12F];
    u8 f1A3;
    u8 pad1A4[0x14];
    MATRIX mat;
    s32 f1D8;
    s16 f1DC;
    u8 pad1DE[0x56];
    Part8940c *f234;
} Obj8940c;
typedef struct {
    u16 f00;
    u16 f02;
    u16 f04;
    u16 f06;
    s16 f08[1];
} Arg1_8940c;
typedef struct {
    u8 pad[0x14];
    s32 f14;
} Sub896c0;
typedef struct {
    u8 pad0[0xB4];
    Sub896c0 *fB4;
    u8 padB8[4];
    Sub896c0 *fBC;
    u8 padC0[0xB8];
} Elem896c0;
typedef struct {
    u8 pad0[0x1A3];
    u8 f1A3;
    u8 pad1[0x90];
    Elem896c0 *f234;
} Arg896c0;
typedef struct M2cAutoStruct_func_80089730_arg0 { s32 f_0x0; u8 pad_0[0x19F]; u8 f_0x1A3; u8 pad_1[0x6E]; s16 f_0x212; u8 pad_2[0x20]; s32 *f_0x234; } M2cAutoStruct_func_80089730_arg0;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;
typedef struct {
    u8 pad0[0x18288];
    u32 *f18288;
} GlobalC76B0;
typedef struct {
    u32 flags;          /* 0x000 */
    u8 pad04[0x24];
    s16 vx;             /* 0x028 */
    s16 vy;             /* 0x02A */
    s16 vz;             /* 0x02C */
    s16 rx;             /* 0x02E */
    s16 ry;             /* 0x030 */
    s16 rz;             /* 0x032 */
    u8 pad34[4];
    MATRIX mat;         /* 0x038 */
    u8 pad58[0xB9];
    s8 f111;            /* 0x111 */
    s8 f112;            /* 0x112 */
    u8 pad113[0xB];
    s16 state;          /* 0x11E */
    u8 pad120[4];
    s16 f124;           /* 0x124 */
    s16 f126;           /* 0x126 */
    s16 f128;           /* 0x128 */
} Obj897d4;
typedef struct {
    u32 f0;
    u8 pad4[0x48];
    s32 f4C;
    s32 f50;
    s32 f54;
    u8 pad58[0xD8];
    s16 f130;
    s16 f132;
    s16 f134;
    s16 f136;
    u16 f138;
    u16 pad13A;
    s16 f13C;
} Arg_89a98;
typedef struct {
    u8 pad[0x66];
    u16 f66;
} Sub89b7c;
typedef struct {
    u8 pad0[0x18288];
    Sub89b7c *f18288;
    u8 pad1[0x96D6];
    u8 f21962;
} G800c76b0;
typedef struct {
    s32 f00;
    u8 pad0[0x24];
    s16 f28;
    s16 f2a;
    s16 f2c;
    s16 f2e;
    u16 f30;
    s16 f32;
    u8 pad1[0xDD];
    s8 f111;
    u8 pad2[0xC];
    s16 f11e;
    u8 pad3[0x10];
    u16 f130;
    u16 f132;
    s8 f134;
    s8 f135;
    u16 f136;
} Arg89b7c;
typedef struct {
    u8 pad0[0x1E8];
    u8 f1e8;
    u8 f1e9;
    u8 pad1[0x214 - 0x1EA];
    void *f214;
} S89d54;
typedef struct {
    u8 pad0[0x1E8];
    u8 unk1E8;
    u8 unk1E9;
    u8 unk1EA;
    u8 pad1EB[0x49];
    void *unk234;
    u8 pad238[0x42];
    s16 unk27A;
} Actor89;
typedef struct {
    u8 pad0[0x18288];
    Actor89 *unk18288;
} S_800c76b0;
typedef struct {
    u16 unk0;
    u16 unk2;
    u32 unk4;
} AnimHdr;
typedef struct {
    u32 unk0;
    s32 unk4;
    s32 unk8[5];
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    s16 unk28;
    s16 unk2A;
    s16 unk2C;
    u8 pad2E[0x2A];
    union {
        u32 w;
        struct { s16 x; s16 y; } s;
    } unk58;
    s16 unk5C;
    u8 pad5E[0xB6];
    union {
        u32 w;
        struct { s16 x; s16 y; } s;
    } unk114;
    s16 unk118;
    u8 pad11A[0x5E];
} Part89;
typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    u32 f4;
    u8 f8[0x18];
    s32 f20;
    u8 pad24[4];
    u32 f28;
    s16 f2C;
} AnimArg0;
typedef struct {
    u8 pad0[0x50];
    union {
        u32 xy_packed;
        struct {
            s16 rx;
            s16 ry;
        } pair;
    } rot_xy;
    u16 rz;
    u8 pad56[0xB6];
    union {
        u32 xy_packed;
        struct {
            s16 tx;
            s16 ty;
        } pair;
    } target_xy;
    s16 tz;
    u8 pad112[0x5E];
} BoneSub;
typedef struct {
    u8 pad0[8];
    BoneSub sub;
} Bone178;
typedef struct {
    u8 pad0[0x234];
    Bone178 *f234;
    u8 pad238[0x42];
    s16 f27A;
} Obj8A348;
typedef struct {
    u8 pad0[0x18288];
    Obj8A348 *f18288;
} GlobalC76B0_u1;
typedef struct {
    u8 pad0[0x1E8];
    u8 f1e8;
    u8 f1e9;
    u8 pad1[0x214 - 0x1EA];
    void *f214;
} S8a994;
typedef struct {
    s32 m[5];
} Mat5;
typedef struct {
    u32 unk0;
    s32 unk4;
    Mat5 unk8;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    s16 unk28;
    s16 unk2A;
    s16 unk2C;
    u8 pad2E[0xE6];
    union {
        u32 w;
        struct { s16 x; s16 y; } s;
    } unk114;
    s16 unk118;
    u8 pad11A[0x5E];
} Part8A;
typedef struct {
    u8 pad0[0x1E8];
    u8 f1e8;
    u8 f1e9;
    u8 pad1[0x214 - 0x1EA];
    void *f214;
} S8aeec;

extern s32 g_skelanim_blend_rot_tmp[3];

extern void camutil_calc_actor_lights(void *, void *);
extern void gte_mtx_to_n64_mtx(MATRIX *, void *);
extern void mirror_displace_mesh_normals(s32, Obj88B5C *);
extern void t64rq_enqueue_skinned_part(Obj88B5C *, s32, s32);
extern u8 actor_rand_u8(void);
extern void esp_spawn_basic(u32, s32, MATRIX *, s32);
extern void gte_apply_matrix_sv_asm(MATRIX *, SVECTOR *, SVECTOR *);
extern s32 sca_check_actor_collision(s32 *, s32, s32, s32);
extern s32 sca_query_floor_ceil_y(s32 *, s32, s32, s32);
extern void gte_mtx_orthonormalize_y_alt();
extern void gte_mtx_normalize_xz(void *, void *);
void skelanim_update_draw_bone(s32 arg0, Obj88B5C *arg1, s32 arg2, SkelBoneMtx *arg3);
void skelanim_update_culled_bone(s32 arg0, Arg88e34 *arg1, s32 arg2, s32 arg3);
void skelanim_step_detached_limb(Obj897d4 *arg0, MATRIX *arg1);
void skelanim_step_flying_part(Arg_89a98 *arg0);
void skelanim_countdown_detach_part(Arg89b7c *arg0);
void skelanim_lerp_rot_matrix(void *arg0, void *arg1, void *arg2, s32 arg3);
s32 skelanim_unpack_blend_euler(AnimHdr *arg0, u8 *arg1, u32 *arg2, u32 arg3);
s32 skelanim_unpack_blend_mtx(AnimHdr *arg0, u8 *arg1, u32 *arg2, u32 arg3);

void skelanim_render_actor(Obj88990 *arg0, Part88990 *arg1, u32 arg2, s32 arg3) {
    extern void gte_mtx_scale(MATRIX *, VECTOR *);
    extern void gte_rot_matrix_yxz(void *, MATRIX *);
    extern void gte_mul_matrix0_asm(void *, MATRIX *, MATRIX *);
    extern void gte_comp_matrix_asm(void *, MATRIX *, MATRIX *);
    extern s32 geom2d_point_in_quad(s32, s32);
    extern S_c76b0 g_game_state;

    VECTOR vec;
    MATRIX mat;
    u8 cnt;

    if (arg2 & 0x02000000) {
        gte_rot_matrix_yxz(arg0->f64, &mat);
        if (arg2 & 0x01000000) {
            mat.t[0] = arg0->f14.t[0];
            mat.t[1] = arg0->f14.t[1];
            mat.t[2] = arg0->f14.t[2];
            gte_comp_matrix_asm(arg0->f70, &mat, &arg0->f14);
        } else {
            gte_mul_matrix0_asm(arg0->f70, &mat, &arg0->f14);
        }
    } else {
        gte_rot_matrix_yxz(arg0->f64, &arg0->f14);
    }
    if (arg2 & 0x800) {
        vec.vx = arg0->f212;
        vec.vy = arg0->f212;
        vec.vz = arg0->f212;
        gte_mtx_scale(&arg0->f14, &vec);
    }
    camutil_calc_actor_lights(arg0->f78, arg1->f4C);
    cnt = arg0->f1A3;
    if (geom2d_point_in_quad(arg3, g_game_state.f18290) != 0 && !(arg2 & 0x80000)) {
        do {
            if (arg1->f0 & 1) {
                skelanim_update_draw_bone(arg0, arg1, arg1->f0, arg1->f38);
            }
            arg1++;
        } while (--cnt != 0);
    } else {
        do {
            if (arg1->f0 & 0x9000) {
                if (arg1->f0 & 1) {
                    skelanim_update_draw_bone(arg0, arg1, arg1->f0, arg1->f38);
                }
            } else {
                if (arg1->f0 & 1) {
                    skelanim_update_culled_bone(arg0, arg1, arg1->f0, arg1->f38);
                }
            }
            arg1++;
        } while (--cnt != 0);
    }
    if (((u32)arg0 << 1) & 1U) {
        arg0->f1A3 = (u8)(arg0->f78[0] + arg0->f78[1] + arg0->f78[2] + arg0->f78[3] + arg0->f78[4] + arg0->f78[5] + arg0->f78[6]);
    }
}

void skelanim_update_draw_bone(s32 arg0, Obj88B5C *arg1, s32 arg2, SkelBoneMtx *arg3) {
    extern void gte_mtx_scale(MATRIX *, VECTOR_u1 *);
    extern void gte_mul_matrix0_asm(MATRIX *, MATRIX *, MATRIX *);
    extern void gte_mul_matrix2_asm(MATRIX *, MATRIX *);
    extern void gte_comp_matrix_asm(s32, MATRIX *, MATRIX *);
    extern s32 geom2d_point_in_quad(void *, s32);
    extern SysC76B0 g_game_state;
    extern MATRIX k_gte_identity_rot3x3;

    union {
        struct {
            MatUnion mat;
            VECTOR_u1 vec;
        } s;
        struct {
            u8 pad[0x14];
            Vec4 trans;
        } t4;
    } loc;
    s32 f64;
    MATRIX *am;

    f64 = arg1->f_0x64;
    am = &arg1->mat.m;
    if (arg1->parent != 0) {
        if (!(arg1->parent->f_0x0 & 1)) {
            if (arg1->parent->f_0x0 & 0x20) {
                arg1->f_0x0 = 0x20;
                return;
            }
        }
    }
    if (!(arg2 & 0x40)) {
        gte_comp_matrix_asm(f64, am, &arg3->m);
    }
    if (arg2 & 0x800) {
        s32 w4, t0;
        loc.s.mat.w[0] = arg1->mat.w[0];
        loc.s.mat.w[1] = arg1->mat.w[1];
        {
            s32 sx = arg1->parent->sx;
            s32 w2 = arg1->mat.w[2];
            s32 tx = arg1->mat.m.t[0];
            loc.s.mat.w[2] = w2;
            t0 = (tx * sx) >> 12;
        }
        loc.s.mat.w[3] = arg1->mat.w[3];
        w4 = arg1->mat.w[4];
        loc.s.mat.m.t[0] = t0;
        loc.s.mat.m.t[1] = (arg1->mat.m.t[1] * arg1->parent->sy) >> 12;
        loc.s.mat.m.t[2] = (arg1->mat.m.t[2] * arg1->parent->sz) >> 12;
        loc.s.mat.w[4] = w4;
        gte_comp_matrix_asm(f64, &loc.s.mat.m, &arg3->m);
    }
    if (arg2 & 0x20) {
        skelanim_step_detached_limb(arg1, &arg3->m);
    }
    gte_mul_matrix2_asm(&arg3->m, &loc.s.mat.m);
    if (arg2 & 0x400) {
        loc.s.vec.vx = arg1->sx;
        loc.s.vec.vy = arg1->sy;
        loc.s.vec.vz = arg1->sz;
        gte_mtx_scale(&loc.s.mat.m, &loc.s.vec);
    }
    if (arg2 & 0x2000) {
        s16 *drow;
        s32 i, j;
        s16 *srow;
        drow = loc.s.mat.m.m[0];
        loc.s.vec.vx = arg1->sx;
        i = 2;
        srow = k_gte_identity_rot3x3.m[0];
        loc.s.vec.vy = arg1->sy;
        loc.s.vec.vz = arg1->sz;
        do {
            s16 *dp = drow;
            j = 2;
            {
                s16 *sp = srow;
                do {
                    *dp++ = *sp++;
                } while (--j != -1);
            }
            drow += 3;
            srow += 3;
        } while (--i != -1);
        gte_mtx_scale(&loc.s.mat.m, &loc.s.vec);
        gte_mul_matrix0_asm(&loc.s.mat.m, &arg3->m, &loc.s.mat.m);
        loc.t4.trans = arg3->t4.trans;
    }
    if (geom2d_point_in_quad(arg1->f_0x4C, g_game_state.f_0x18290) == 0) {
        arg2 |= 0x4000;
    }
    if (!(arg2 & 0x4000)) {
        if (!(arg2 & 0x18)) {
            gte_mtx_to_n64_mtx(&loc.s.mat.m, arg1->f_0xD0);
            t64rq_enqueue_skinned_part(arg1, arg0 + 0x78, arg0);
            return;
        }
        if (arg2 & 8) {
            mirror_displace_mesh_normals(arg0 + 0x78, arg1);
        }
        gte_mtx_to_n64_mtx(&loc.s.mat.m, arg1->f_0xD0);
        t64rq_enqueue_skinned_part(arg1, arg0 + 0x78, arg0);
    }
    if (arg2 & 8) {
        skelanim_step_flying_part(arg1);
    } else if (arg2 & 0x10) {
        skelanim_countdown_detach_part(arg1);
    }
}

void skelanim_update_culled_bone(s32 arg0, Arg88e34 *arg1, s32 arg2, s32 arg3) {
    extern void gte_mul_matrix2_asm(s32, void *);
    extern void gte_comp_matrix_asm(s32, void *, s32);

    s32 sp10[12];
    s32 *p = arg1->f12C;
    s32 f64 = arg1->f64;
    void *f8 = arg1->f8;
    if (p != NULL) {
        if (!(*p & 1)) {
            if (*p & 0x20) {
                arg1->f0 = 0x20;
                return;
            }
        }
    }
    if (!(arg2 & 0x40)) {
        gte_comp_matrix_asm(f64, f8, arg3);
    }
    gte_mul_matrix2_asm(arg3, sp10);
    if (arg2 & 8) {
        skelanim_step_flying_part(arg1);
        return;
    }
    if (arg2 & 0x10) {
        skelanim_countdown_detach_part(arg1);
    }
}

s32 skelanim_assign_part_buffer(Obj *arg0, s32 arg1) {
    arg0->f1a3 = arg0->fc4->f7;
    arg0->f234 = arg1;
    return arg1 + arg0->f1a3 * 0x178;
}

s32 skelanim_init_skeleton_full(Obj88F1C *arg0, s32 arg1, Hdr88F1C *arg2) {
    extern MATRIX k_gte_identity_mtx;
    extern s16 k_gte_identity_rot3x3[3][3];

    u8 unused[0x110];
    Part88F1C *p;
    Part88F1C *base;
    s16 *pos_tbl;
    u32 *hier_tbl;
    u32 *hier_base;
    s32 i, j, k;
    s32 count;
    s32 pos_idx;
    s32 model_off;
    s32 hier_cnt;
    s32 part_no;

    pos_idx = part_no = 0;
    count = arg0->f_0x1A3;
    base = p = arg0->f_0x234;
    hier_base = hier_tbl = (u32 *)((u8 *)arg2 + (arg2->f_0x2 & 0xFFFC));
    hier_cnt = arg2->f_0x6;
    pos_tbl = (s16 *)((u8 *)arg2 + 8);
    model_off = arg0->f_0xC4[2];

    p->f_0x64 = &arg0->f_0x14;
    p->f_0x12C = arg0;
    arg0->f_0x1D8 = 0;
    arg0->f_0x1DC = 0;
    arg0->f_0x1B8 = k_gte_identity_mtx;
    arg0->f_0x70 = &arg0->f_0x1B8;

    for (count--; count != -1; count--) {
        s16 *dst_row;
        s16 *src_row;
        s32 v;

        p->m38.m = k_gte_identity_mtx;
        dst_row = &p->mat3[0][0];
        i = 2;
        src_row = &k_gte_identity_rot3x3[0][0];
        do {
            s16 *dst = dst_row;
            s16 *src;
            j = 2;
            src = src_row;
            do {
                *dst++ = *src++;
            } while (--j != -1);
            dst_row += 3;
            src_row += 3;
        } while (--i != -1);
        p->f_0x60 = 0x808080;
        p->f_0x4 = 0;
        p->f_0x58 = 0;
        p->f_0x5C = 0;
        p->f_0x130 = 0;
        p->f_0x132 = 0;
        p->f_0x134 = 0;
        p->f_0x136 = 0;
        p->f_0x138 = 0;
        p->f_0x13A = 0;
        p->f_0x0 = 1;
        p->m38.u.f_0x14 = 0;
        p->f_0x110 = part_no;
        p->f_0xA8 = arg0->f_0xB8;
        p->f_0xAC = arg0->f_0xBC;
        p->f_0xB0 = arg0->f_0xC0;
        p->f_0xB4 = arg0->f_0xC4;
        p->f_0xC4 = arg0->f_0xD4;
        p->f_0xC6 = arg0->f_0xD6;
        p->f_0xCC = arg0->f_0xDC;
        p->f_0xC8 = model_off;
        p->f_0xB4 = NULL;
        p->f_0xBC = 0;

        p->f_0x28 = p->f_0x1C = pos_tbl[pos_idx ^ 1];
        p->f_0x2A = p->f_0x20 = pos_tbl[(pos_idx + 1) ^ 1];
        p->f_0x2C = p->f_0x24 = pos_tbl[(pos_idx + 2) ^ 1];
        model_off += 0x10;
        pos_idx += 3;

        if (hier_cnt != 0) {
            u32 entry = *hier_tbl;
            u8 *child_ptr = (u8 *)hier_base + (entry >> 16);
            k = entry & 0xFFFF;
            for (k--; k != -1; k--) {
                u8 *cp = (u8 *)((u32)child_ptr ^ 3);
                child_ptr++;
                base[*cp].f_0x64 = &p->m38;
                base[*cp].f_0x12C = p;
            }
            hier_tbl++;
            hier_cnt--;
        } else {
            p->f_0x64 = &k_gte_identity_mtx;
            p->f_0x12C = NULL;
        }
        p++;
        part_no++;
    }
    return arg1;
}

void skelanim_reset_bone_poses(Obj_u5 *arg0) {
    extern Mat32 k_gte_identity_mtx;
    extern Mat3x3 k_gte_identity_rot3x3;

    u8 stack_pad[272];
    s32 cnt;
    Part *p;
    s16 *tbl;
    s32 k;
    s32 i, j;

    (void)&stack_pad;
    k = 0;
    cnt = arg0->f1A3;
    p = arg0->f234;
    tbl = (s16 *)(arg0->f1A4 + 8);
    p->f64 = (s32)&arg0->f14;
    p->f12C = (s32)arg0;
    arg0->f1D8 = 0;
    arg0->f1DC = 0;
    arg0->f1B8 = k_gte_identity_mtx;
    arg0->f70 = &arg0->f1B8;

    while (--cnt != -1) {
        s16 *dst;
        s16 *src;
        p->f38 = k_gte_identity_mtx;
        dst = &p->m[0][0];
        i = 2;
        src = &k_gte_identity_rot3x3.m[0][0];
        do {
            s16 *d = dst;
            s16 *s;
            j = 2;
            s = src;
            do {
                *d++ = *s++;
            } while (--j != -1);
            dst += 3;
            src += 3;
        } while (--i != -1);
        p->f60 = 0x00808080;
        p->f04 = 0;
        p->f58 = 0;
        p->f5C = 0;
        p->f00 = 1;
        *(s16 *)((u8 *)p + 0x4C) = 0;
        p->f130 = 0;
        p->f132 = 0;
        p->f134 = 0;
        p->f136 = 0;
        p->f138 = 0;
        p->f13A = 0;
        p->f28 = p->f1C = tbl[k ^ 1];
        p->f2A = p->f20 = tbl[(k + 1) ^ 1];
        p->f2C = p->f24 = tbl[(k + 2) ^ 1];
        k += 3;
        p++;
    }
}

void skelanim_rebuild_hierarchy(Obj8940c *arg0, Arg1_8940c *arg1) {
    extern MATRIX k_gte_identity_mtx;
    extern u16 k_gte_identity_rot3x3[3][3];

    u8 pad_stack[0x110];
    s32 i, j, k;
    s32 idx;
    Part8940c *part;
    Part8940c *base_part;
    u32 *tree;
    u32 *tree_base;
    s32 n_parts;
    u32 n_tree;
    s16 *pos;
    s32 part_id;

    idx = part_id = 0;
    n_parts = arg0->f1A3;
    part = arg0->f234;
    n_tree = arg1->f06;
    tree = (u32 *)((u8 *)arg1 + (arg1->f02 & 0xFFFC));
    part->f64 = arg0->f14;
    base_part = part;
    pos = arg1->f08;
    part->f12C = arg0;
    arg0->f1D8 = 0;
    arg0->f1DC = 0;
    arg0->mat = k_gte_identity_mtx;
    arg0->f70 = &arg0->mat;
    tree_base = tree;
    while (--n_parts != -1) {
        u16 *dst_row;
        u16 *src_row;
        part->mat.m = k_gte_identity_mtx;
        dst_row = &part->m[0][0];
        i = 2;
        src_row = &k_gte_identity_rot3x3[0][0];
        do {
            u16 *dst_p = dst_row;
            u16 *src_p;
            j = 2;
            src_p = src_row;
            do {
                *dst_p++ = *src_p++;
            } while (--j != -1);
            dst_row += 3;
            src_row += 3;
        } while (--i != -1);
        part->f60 = 0x808080;
        part->f04 = 0;
        part->f58 = 0;
        part->f5C = 0;
        part->f130 = 0;
        part->f132 = 0;
        part->f134 = 0;
        part->f136 = 0;
        part->f138 = 0;
        part->f13A = 0;
        part->f00 = 1;
        part->mat.raw.tx_hi = 0;
        part->f110 = part_id;
        part->f28 = part->f1C = pos[idx ^ 1];
        part->f2A = part->f20 = pos[(idx + 1) ^ 1];
        part->f2C = part->f24 = pos[(idx + 2) ^ 1];
        idx += 3;
        if (n_tree != 0) {
            u32 entry = *tree;
            u8 *ch = (u8 *)tree_base + (entry >> 16);
            k = entry & 0xFFFF;
            for (k--; k != -1; k--) {
                u8 *p = (u8 *)((u32)ch ^ 3);
                ch++;
                base_part[*p].f64 = &part->mat.m;
                base_part[*p].f12C = part;
            }
            tree++;
            n_tree--;
        } else {
            part->f64 = &k_gte_identity_mtx;
            part->f12C = 0;
        }
        part++;
        part_id++;
    }
}

s32 skelanim_calc_mesh_buf_size(Arg896c0 *arg0) {
    s32 count = arg0->f1A3;
    Elem896c0 *p = arg0->f234;
    s32 total = 0;

    while (--count != -1) {
        total += 0xC;
        total += p->fB4->f14 * 0x14;
        total += p->fBC->f14 * 0x1A;
        p++;
    }
    return total;
}

void skelanim_update_bones_nodraw(M2cAutoStruct_func_80089730_arg0 *arg0) {
    extern s32 gte_mtx_scale();
    extern s32 gte_rot_matrix_yxz();

    s32 sp10[3];
    s32 *temp_a1;
    s32 *var_s0;
    s32 temp_a2;
    s32 temp_s1;
    u8 temp_v0;
    u8 var_s1;
    void *temp_a3;
    temp_s1 = (unsigned char *)(arg0) + 0x14;
    var_s0 = arg0->f_0x234;
    gte_rot_matrix_yxz((unsigned char *)(arg0) + 0x64, temp_s1);
    if (arg0->f_0x0 & 0x800) {
        sp10[0] = (s32) arg0->f_0x212;
        sp10[1] = (s32) arg0->f_0x212;
        sp10[2] = (s32) arg0->f_0x212;
        gte_mtx_scale(temp_s1, sp10);
    }
    var_s1 = arg0->f_0x1A3;
    do {
        skelanim_update_culled_bone(arg0, var_s0, *var_s0, var_s0 + 0xE);
        var_s0 += 0x5E;
        temp_v0 = var_s1 - 1;
        var_s1 = temp_v0;
    } while (temp_v0);
}

void skelanim_step_detached_limb(Obj897d4 *arg0, MATRIX *arg1) {
    extern void gte_rot_matrix_yxz(SVECTOR *, MATRIX *);
    extern GlobalC76B0 g_game_state;

    MATRIX m1;
    SVECTOR sv;
    MATRIX m2;
    MATRIX m3;
    MATRIX m4;
    u32 *gptr = g_game_state.f18288;
    s32 floor_y;

    if (arg0->state == 0) {
        sv.vy = arg0->vx;
        sv.vz = 0;
        sv.vx = 0;
        gte_rot_matrix_yxz(&sv, &m1);
        sv.vx = arg0->vz;
        sv.vy = arg0->vy;
        gte_apply_matrix_sv_asm(&m1, &sv, (SVECTOR *)&arg0->vx);
        arg0->state = 3;
        arg0->f112 = 15;
    }

    if (arg0->state >= 2) {
        floor_y = sca_query_floor_ceil_y(&arg0->mat.t[0], 100, 0x2000, 1);
        arg1->t[0] += arg0->vx;
        arg0->vy += arg0->f111;
        arg1->t[1] += arg0->vy;
        arg1->t[2] += arg0->vz;

        if (floor_y < arg1->t[1]) {
            arg0->state--;
            arg1->t[1] = floor_y;
            arg0->vy = (s16)(arg0->vy * -1) >> 2;
            arg0->vx >>= 2;
            arg0->vz >>= 2;
            esp_spawn_basic((((*gptr >> 19) & 0x18) << 16) | 0x7D0, actor_rand_u8() * 16, &arg0->mat, 0);
            if (arg0->flags & 0x10) {
                arg0->flags |= 0x2000;
                arg0->f124 = 7000;
                arg0->f128 = 7000;
                arg0->f126 = 0;
                arg0->state = 1;
            }
            if (arg0->state == 1) {
                arg1->t[1] = floor_y;
                arg0->flags &= ~1;
            }
        }

        if (sca_check_actor_collision(&arg0->mat.t[0], 100, 1 << (arg0->mat.t[1] / -1800), 0x2000) != 0) {
            arg0->vx >>= 2;
            arg0->vz >>= 2;
            arg0->vx *= -1;
            arg0->vz *= -1;
        }
    }

    if (arg0->f112 >= 0) {
        sv.vx = arg0->rx;
        sv.vy = arg0->ry;
        sv.vz = arg0->rz;
        gte_rot_matrix_yxz(&sv, &m2);
        skelanim_lerp_rot_matrix(&arg0->mat, &m2, &arg0->mat, 0x1000 - (arg0->f112 << 8));
        arg0->f112--;
    }
    (void)m3;
    (void)m4;
}

void skelanim_step_flying_part(Arg_89a98 *arg0) {
    extern void gte_rot_matrix_yxz(SVECTOR *, MATRIX *);

    MATRIX mat;
    SVECTOR sv;
    SVECTOR out;

    if ((arg0->f138 & 0x7FFF) >= 29) {
        arg0->f0 = 0;
    } else {
        arg0->f138++;
    }
    arg0->f132 += arg0->f136;
    arg0->f50 += arg0->f132;
    sv.vy = arg0->f130;
    sv.vz = 0;
    sv.vx = 0;
    gte_rot_matrix_yxz(&sv, &mat);
    arg0->f134 += arg0->f13C;
    if (arg0->f134 < 0) {
        arg0->f134 = 0;
    }
    sv.vx = arg0->f134;
    sv.vy = 0;
    gte_apply_matrix_sv_asm(&mat, &sv, &out);
    arg0->f4C += out.vx;
    arg0->f54 += out.vz;
}

void skelanim_countdown_detach_part(Arg89b7c *arg0) {
    extern G800c76b0 g_game_state;

    if (arg0->f136 & 0x7FFF) {
        arg0->f136--;
        arg0->f130 += arg0->f134;
        arg0->f132 += arg0->f135;
        if (arg0->f136 == 0x8000) {
            s32 flags = arg0->f00;
            if (g_game_state.f21962 & 8) {
                flags |= 0x1062;
            }
            arg0->f00 = flags;
            arg0->f28 = 0;
            arg0->f11e = 0;
            arg0->f2c = 0;
            arg0->f2a = 0;
            arg0->f111 = 0x1E;
            arg0->f2e = 0;
            arg0->f30 = g_game_state.f18288->f66;
            arg0->f32 = 0x400;
        }
    }
}

void skelanim_lerp_rot_matrix(void *arg0, void *arg1, void *arg2, s32 arg3) {
    s32 temp_v1;

    temp_v1 = 0x1000 - arg3;
    (*(s16 *)(arg2)) = (s16) ((u32) (((*(s16 *)(arg0)) * temp_v1) + ((*(s16 *)(arg1)) * arg3)) >> 0xC);
    (*(s16 *)((s8 *)(arg2) + (2))) = (s16) ((u32) (((*(s16 *)((s8 *)(arg0) + (2))) * temp_v1) + ((*(s16 *)((s8 *)(arg1) + (2))) * arg3)) >> 0xC);
    (*(s16 *)((s8 *)(arg2) + (4))) = (s16) ((u32) (((*(s16 *)((s8 *)(arg0) + (4))) * temp_v1) + ((*(s16 *)((s8 *)(arg1) + (4))) * arg3)) >> 0xC);
    (*(s16 *)((s8 *)(arg2) + (6))) = (s16) ((u32) (((*(s16 *)((s8 *)(arg0) + (6))) * temp_v1) + ((*(s16 *)((s8 *)(arg1) + (6))) * arg3)) >> 0xC);
    (*(s16 *)((s8 *)(arg2) + (8))) = (s16) ((u32) (((*(s16 *)((s8 *)(arg0) + (8))) * temp_v1) + ((*(s16 *)((s8 *)(arg1) + (8))) * arg3)) >> 0xC);
    (*(s16 *)((s8 *)(arg2) + (0xA))) = (s16) ((u32) (((*(s16 *)((s8 *)(arg0) + (0xA))) * temp_v1) + ((*(s16 *)((s8 *)(arg1) + (0xA))) * arg3)) >> 0xC);
    gte_mtx_orthonormalize_y_alt(arg2, arg2);
}

void skelanim_step_euler_keyframe(S89d54 *arg0, s32 arg1, u8 *arg2, u32 arg3) {
    u8 *ptr = arg2 + (arg0->f1e8 << 2);
    u32 v = *(u32 *)ptr;
    u32 cnt = v & 0xFFFF;
    s32 idx;
    if (arg3 & 0xFFFF0000) {
        v = (u32)(arg2 + (v >> 16));
        idx = cnt - arg0->f1e9 - 1;
        if (((u32)arg3 << 1) & 1U) {
            ptr = arg2 + arg3; cnt = arg3 ^ 1; { u32 p0 = arg2[0]; u32 p1 = arg2[1]; arg2[9] = p0 + p1 + *ptr + cnt; arg2[8] = *ptr ^ cnt; }
            return;
        }
    } else {
        u8 *b;
        v >>= 16;
        idx = arg0->f1e9;
        b = arg2 + v;
        v = (u32)b;
    }
    idx <<= 2;
    arg0->f214 = (void *)(v + idx);
    skelanim_unpack_blend_euler(arg1, arg2, arg0->f214, arg3);
}

s32 skelanim_unpack_blend_euler(AnimHdr *arg0, u8 *arg1, u32 *arg2, u32 arg3) {
    extern void gte_rot_matrix_yxz(void *, void *);

    extern S_800c76b0 g_game_state;

    u8 pad_stack[0x40];
    Actor89 *actor;
    Part89 *part;
    Part89 *part0;
    u32 *p;
    u32 count;
    u32 count2;
    u32 lerp_cnt;
    s32 weight;
    s32 inv_w;
    u32 max_frame;
    u32 cur_frame;

    actor = g_game_state.unk18288;
    {
        u32 off = (arg0->unk4 >> 18) * (*arg2 & 0xFFF);
        p = (u32 *)((u8 *)arg0 + arg0->unk0);
        max_frame = *(u16 *)(arg1 + actor->unk1E8 * 4 + 2);
        part = (Part89 *)actor->unk234;
        p += off;
    }
    part->unk1C = ((s16 *)p)[1];
    weight = ((s16 *)p)[0];
    weight *= actor->unk27A;
    part->unk20 = weight >> 12;
    part0 = part;
    part->unk24 = ((s16 *)p)[3];
    count = *(u16 *)((u8 *)arg0 + 6);
    lerp_cnt = actor->unk1EA;
    count2 = count;
    if (lerp_cnt != 0) {
        s32 x0;
        weight = (arg3 & 0xFFFF) * lerp_cnt;
        x0 = part->unk28;
        g_skelanim_blend_rot_tmp[0] = x0;
        g_skelanim_blend_rot_tmp[1] = part->unk2A;
        g_skelanim_blend_rot_tmp[2] = part->unk2C;
        inv_w = 0x1000 - weight;
        part->unk1C = (part->unk1C * inv_w + x0 * weight) >> 12;
        part->unk20 = (part->unk20 * inv_w + g_skelanim_blend_rot_tmp[1] * weight) >> 12;
        part->unk24 = (part->unk24 * inv_w + g_skelanim_blend_rot_tmp[2] * weight) >> 12;
    }
    p += 3;
    part->unk28 = (s16)part->unk1C;
    part->unk2A = (s16)part->unk20;
    part->unk2C = (s16)part->unk24;
L_unpack:
    part->unk114.w = ((*p & 0xFFF) << 16) | ((*p & 0x00FFF000) >> 12);
    {
        u32 b = *p >> 24;
        p++;
        part->unk118 = (s16)(b | ((*p & 0xF) << 8));
    }
    part++;
    if (--count == 0) goto L_unpack_done;

    part->unk114.w = ((*p & 0xFFF0) << 12) | ((*p & 0x0FFF0000) >> 16);
    {
        u32 b = *p >> 28;
        p++;
        part->unk118 = (s16)(b | ((*p & 0xFF) << 4));
    }
    part++;
    if (--count == 0) goto L_unpack_done;

    part->unk114.w = ((*p & 0x000FFF00) << 8) | (*p >> 20);
    p++;
    part->unk118 = (s16)(*p & 0xFFF);
    part++;
    if (--count == 0) goto L_unpack_done;
    {
        u32 v = *p++;
        part->unk114.w = ((v & 0x00FFF000) << 4) | ((v >> 24) | ((*p & 0xF) << 8));
        part->unk118 = (s16)((*p & 0xFFF0) >> 4);
        part++;
        if (--count == 0) goto L_unpack_done;
    }
    {
        u32 v = *p++;
        part->unk114.w = (v & 0x0FFF0000) | ((v >> 28) | ((*p & 0xFF) << 4));
        part->unk118 = (s16)((*p & 0x000FFF00) >> 8);
        part++;
        if (--count == 0) goto L_unpack_done;
    }
    {
        u32 v = *p++;
        part->unk114.w = ((v >> 4) & 0x0FFF0000) | (*p & 0xFFF);
        part->unk118 = (s16)((*p & 0x00FFF000) >> 12);
        part++;
        if (--count == 0) goto L_unpack_done;
    }
    {
        u32 v = *p++;
        part->unk114.w = ((v >> 8) & 0x0FFF0000) | ((*p & 0xF) << 24) | ((*p & 0xFFF0) >> 4);
        part->unk118 = (s16)((*p & 0x0FFF0000) >> 16);
        part++;
        if (--count == 0) goto L_unpack_done;
    }
    {
        u32 v = *p++;
        part->unk114.w = ((v >> 12) & 0x0FFF0000) | ((*p & 0xFF) << 20) | ((*p & 0x000FFF00) >> 8);
        part->unk118 = (s16)(*p++ >> 20);
        part++;
        if (--count != 0) goto L_unpack;
    }
L_unpack_done:

    count = count2;
    part = part0;
    if (lerp_cnt == 0) {
    L_copy:
        part0->unk58.w = part0->unk114.w;
        part0->unk5C = part0->unk118;
        part0++;
        if (--count2 != 0) goto L_copy;
    } else {
        actor->unk1EA--;
    L_lerp:
        {
            u32 dx, dy, dz;
            s32 x1;
            part0->unk58.w &= 0x0FFF0FFF;
            part0->unk5C &= 0xFFF;
            x1 = part0->unk114.s.x;
            dx = (x1 - part0->unk58.s.x) + 0x800;
            dy = (part0->unk114.s.y - part0->unk58.s.y) + 0x800;
            dz = (part0->unk118 - part0->unk5C) + 0x800;
            if (dx > 0x1000) {
                part0->unk114.s.x = (dx & 0x8000) ? (x1 + 0x1000) : (x1 - 0x1000);
            }
            if (dy > 0x1000) {
                s32 y1 = part0->unk114.s.y;
                part0->unk114.s.y = (dy & 0x8000) ? (y1 + 0x1000) : (y1 - 0x1000);
            }
            if (dz > 0x1000) {
                s32 z1 = part0->unk118;
                part0->unk118 = (dz & 0x8000) ? (z1 + 0x1000) : (z1 - 0x1000);
            }
            part0->unk58.s.x = (part0->unk58.s.x * weight + part0->unk114.s.x * (0x1000 - weight)) >> 12;
            part0->unk58.s.y = (part0->unk58.s.y * weight + part0->unk114.s.y * (0x1000 - weight)) >> 12;
            part0->unk5C = (part0->unk5C * weight + part0->unk118 * (0x1000 - weight)) >> 12;
            part0++;
            if (--count2 != 0) goto L_lerp;
        }
    }

L_rot:
    if (!(part->unk0 & 0x200)) {
        gte_rot_matrix_yxz(&part->unk58, &part->unk8);
    }
    part++;
    if (--count != 0) goto L_rot;

    cur_frame = ++actor->unk1E9;
    if (cur_frame >= max_frame) {
        actor->unk1E9 = 0;
        return 1;
    }
    return 0;
}

s32 skelanim_unpack_masked_bones(AnimArg0 *arg0, u8 *arg1, u8 *arg2, u32 arg3) {
    extern void gte_rot_matrix_yxz(void *, void *);

    extern GlobalC76B0_u1 g_game_state;

    u32 hdr;
    s32 blend_flag;
    u32 cnt_frames;
    s32 frame_idx;
    u8 *tbl;
    s32 root_idx;
    u32 mask;
    Obj8A348 *obj;
    Bone178 *bones;
    u8 *s1;
    u8 *p;
    s32 bone_cnt;
    s32 i;
    s32 w1, w2;
    s32 ret;

    u32 *entry;

    entry = (u32 *)(arg2 + arg0->f0 * 4);
    hdr = *entry;
    cnt_frames = hdr & 0xFFFF;
    if (arg3 & 0xFFFF0000) {
        hdr >>= 16;
        tbl = arg2 + hdr;
        frame_idx = (cnt_frames - arg0->f1) - 1;
    } else {
        hdr >>= 16;
        frame_idx = arg0->f1;
        tbl = arg2 + hdr;
    }
    entry = (u32 *)(tbl + frame_idx * 4);
    obj = g_game_state.f18288;
    blend_flag = arg0->f2;
    root_idx = arg0->f3;
    mask = arg0->f4;
    {
        s32 off = ((*(u32 *)(arg1 + 4) >> 18) * (*entry & 0xFFF));
        s16 scale;
        p = arg1 + *(u16 *)arg1;
        bones = obj->f234;
        scale = obj->f27A;
        s1 = (u8 *)bones + 0x118;
        p += off * 4;
        w1 = *(s16 *)p;
        cnt_frames = *(u16 *)(arg2 + arg0->f0 * 4 + 2);
        p += 12;
        w1 = w1 * scale;
        arg0->f20 = w1 >> 12;
    }
    bone_cnt = *(u16 *)(arg1 + 6);
    w1 = arg3 & 0xFFFF;
    i = bone_cnt;

    do {
        if (mask & 1) {
            u32 v = *(u32 *)p;
            *(u32 *)(s1 - 4) = ((v & 0xFFF) << 16) | ((v & 0x00FFF000) >> 12);
            *(s16 *)s1 = *(u8 *)p | ((*(u16 *)(p + 6) & 0xF) << 8);
        }
        if (root_idx == 0) {
            u32 v = *(u32 *)p;
            arg0->f28 = ((v & 0xFFF) << 16) | ((v & 0x00FFF000) >> 12);
            arg0->f2C = *(u8 *)p | ((*(u16 *)(p + 6) & 0xF) << 8);
            root_idx = -1;
            gte_rot_matrix_yxz(&arg0->f28, arg0->f8);
        }
        mask >>= 1;
        s1 += 0x178;
        p += 4;
        if (--i == 0) {
            break;
        }

        {
            u32 b = mask & 1;
            mask >>= 1;
            if (b) {
                u32 v = *(u32 *)p;
                *(u32 *)(s1 - 4) = ((v & 0xFFF0) << 12) | ((v & 0x0FFF0000) >> 16);
                *(s16 *)s1 = (*(u32 *)p >> 28) | (*(u8 *)(p + 7) << 4);
            }
        }
        p += 4;
        s1 += 0x178;
        if (--i == 0) {
            break;
        }

        {
            u32 b = mask & 1;
            mask >>= 1;
            if (b) {
                u32 v = *(u32 *)p;
                *(u32 *)(s1 - 4) = ((v & 0x000FFF00) << 8) | (v >> 20);
                *(s16 *)s1 = *(u16 *)(p + 6) & 0xFFF;
            }
        }
        p += 4;
        s1 += 0x178;
        if (--i == 0) {
            break;
        }

        {
            u32 b = mask & 1;
            mask >>= 1;
            if (b) {
                u32 v = *(u32 *)p;
                *(u32 *)(s1 - 4) = ((v & 0x00FFF000) << 4) | ((v >> 24) | ((*(u32 *)(p + 4) & 0xF) << 8));
                *(s16 *)s1 = (*(u32 *)(p + 4) & 0xFFF0) >> 4;
            }
        }
        p += 4;
        s1 += 0x178;
        if (--i == 0) {
            break;
        }

        {
            u32 b = mask & 1;
            mask >>= 1;
            if (b) {
                u32 v = *(u32 *)p;
                *(u32 *)(s1 - 4) = (v & 0x0FFF0000) | ((v >> 28) | (*(u8 *)(p + 7) << 4));
                *(s16 *)s1 = (*(u32 *)(p + 4) & 0x000FFF00) >> 8;
            }
        }
        p += 4;
        s1 += 0x178;
        if (--i == 0) {
            break;
        }

        {
            u32 b = mask & 1;
            mask >>= 1;
            if (b) {
                *(u32 *)(s1 - 4) = ((*(u32 *)p >> 4) & 0x0FFF0000) | (*(u32 *)(p + 4) & 0xFFF);
                *(s16 *)s1 = (*(u32 *)(p + 4) & 0x00FFF000) >> 12;
            }
        }
        p += 4;
        s1 += 0x178;
        if (--i == 0) {
            break;
        }

        p += 4;
        if (mask & 1) {
            u32 v = *(u32 *)p;
            *(u32 *)(s1 - 4) = ((*(u32 *)(p - 4) >> 8) & 0x0FFF0000) | ((v & 0xF) << 24) | ((v & 0xFFF0) >> 4);
            *(s16 *)s1 = (*(u32 *)p & 0x0FFF0000) >> 16;
        }
        mask >>= 1;
        s1 += 0x178;
        if (--i == 0) {
            break;
        }

        p += 4;
        if (mask & 1) {
            u32 v = *(u32 *)p;
            *(u32 *)(s1 - 4) = ((*(u32 *)(p - 4) >> 12) & 0xF0000) | ((v & 0xFF) << 20) | ((v & 0x000FFF00) >> 8);
            *(s16 *)s1 = *(u32 *)p >> 20;
        }
        mask >>= 1;
        p += 4;
        i -= 1;
        s1 += 0x178;
    } while (i != 0);

    if (((u32)bone_cnt << 1) & 1U) { bones->sub.rz = bone_cnt; }
    mask = arg0->f4;
    if (blend_flag == 0) {
        do {
            if (mask & 1) {
                bones->sub.rot_xy.xy_packed = bones->sub.target_xy.xy_packed;
                bones->sub.rz = bones->sub.tz;
                gte_rot_matrix_yxz(&bones->sub.target_xy.pair.tx, &bones->sub);
            }
            mask >>= 1;
            bones++;
            bone_cnt -= 1;
        } while (bone_cnt != 0);
    } else {
        w2 = 0x1000 - w1;
        do {
            if (mask & 1) {
                s32 tx;
                u16 rz;
                u32 dx, dy, dz;
                bones->sub.rot_xy.xy_packed &= 0x0FFF0FFF;
                rz = bones->sub.rz & 0xFFF;
                bones->sub.rz = rz;
                tx = bones->sub.target_xy.pair.tx;
                dx = (tx - bones->sub.rot_xy.pair.rx) + 0x800;
                dy = (bones->sub.target_xy.pair.ty - bones->sub.rot_xy.pair.ry) + 0x800;
                dz = (bones->sub.tz - rz) + 0x800;
                if (dx >= 0x1001U) {
                    if (dx & 0x8000) {
                        bones->sub.target_xy.pair.tx = tx + 0x1000;
                    } else {
                        bones->sub.target_xy.pair.tx = tx - 0x1000;
                    }
                }
                if (dy >= 0x1001U) {
                    s32 ty = bones->sub.target_xy.pair.ty;
                    if (dy & 0x8000) {
                        bones->sub.target_xy.pair.ty = ty + 0x1000;
                    } else {
                        bones->sub.target_xy.pair.ty = ty - 0x1000;
                    }
                }
                if (dz >= 0x1001U) {
                    s32 tz = bones->sub.tz;
                    if (dz & 0x8000) {
                        bones->sub.tz = tz + 0x1000;
                    } else {
                        bones->sub.tz = tz - 0x1000;
                    }
                }
                bones->sub.rot_xy.pair.rx = (bones->sub.rot_xy.pair.rx * w1 + bones->sub.target_xy.pair.tx * w2) >> 12;
                bones->sub.rot_xy.pair.ry = (bones->sub.rot_xy.pair.ry * w1 + bones->sub.target_xy.pair.ty * w2) >> 12;
                bones->sub.rz = ((s16)bones->sub.rz * w1 + bones->sub.tz * w2) >> 12;
                gte_rot_matrix_yxz(&bones->sub.rot_xy.pair.rx, &bones->sub);
            }
            mask >>= 1;
            bones++;
            bone_cnt -= 1;
            arg0->f2--;
        } while (bone_cnt != 0);
    }

    arg0->f1++;
    if (arg0->f1 >= cnt_frames) {
        arg0->f1 = 0;
        return 1;
    }
    return 0;
}

void skelanim_step_mtx_keyframe(S8a994 *arg0, s32 arg1, u8 *arg2, u32 arg3) {
    u32 val;
    u32 cnt;
    u8 *base;
    s32 idx;
    u8 *ptr;

    ptr = arg2 + arg0->f1e8 * 4;
    val = *(u32 *)ptr;
    cnt = val & 0xFFFF;
    if ((arg3 & 0xFFFF0000U) != 0) {
        base = arg2 + (val >> 16);
        idx = cnt - arg0->f1e9 - 1;
    } else {
        val >>= 16;
        idx = arg0->f1e9;
        base = arg2 + val;
    }
    idx <<= 2;
    ptr = base + idx;
    arg0->f214 = ptr;
    skelanim_unpack_blend_mtx(arg1, arg2, ptr, arg3);
}

s32 skelanim_unpack_blend_mtx(AnimHdr *arg0, u8 *arg1, u32 *arg2, u32 arg3) {
    extern S_800c76b0 g_game_state;
    extern void gte_rot_matrix_yxz(void *, void *);

    s32 mat1[8];
    s32 mat2[8];
    u8 pad_hi[0x80];
    Actor89 *actor;
    Part8A *part;
    Part8A *part0;
    u32 *p;
    u32 count;
    u32 count2;
    u32 lerp_cnt;
    s32 weight;
    s32 inv_w;
    u32 max_frame;
    u32 cur_frame;
    u32 b;

    actor = g_game_state.unk18288;
    {
        u32 off = (arg0->unk4 >> 18) * (*arg2 & 0xFFF);
        p = (u32 *)((u8 *)arg0 + arg0->unk0);
        part0 = (Part8A *)actor->unk234;
        p += off;
    }
    weight = ((s16 *)p)[0];
    max_frame = *(u16 *)(arg1 + actor->unk1E8 * 4 + 2);
    weight *= actor->unk27A;
    part0->unk1C = ((s16 *)p)[1];
    part0->unk20 = weight >> 12;
    part0->unk24 = ((s16 *)p)[3];
    lerp_cnt = actor->unk1EA;
    count2 = *(u16 *)((u8 *)arg0 + 6);
    if (lerp_cnt != 0) {
        s32 x0;
        weight = (arg3 & 0xFFFF) * lerp_cnt;
        x0 = part0->unk28;
        g_skelanim_blend_rot_tmp[0] = x0;
        g_skelanim_blend_rot_tmp[1] = part0->unk2A;
        g_skelanim_blend_rot_tmp[2] = part0->unk2C;
        inv_w = 0x1000 - weight;
        part0->unk1C = (part0->unk1C * inv_w + x0 * weight) >> 12;
        part0->unk20 = (part0->unk20 * inv_w + g_skelanim_blend_rot_tmp[1] * weight) >> 12;
        part0->unk24 = (part0->unk24 * inv_w + g_skelanim_blend_rot_tmp[2] * weight) >> 12;
    }
    p += 3;
    part0->unk28 = (s16)part0->unk1C;
    part0->unk2A = (s16)part0->unk20;
    part0->unk2C = (s16)part0->unk24;

    part = part0;
    count = count2;
    while (
        part->unk114.w = ((*p & 0xFFF) << 16) | ((*p & 0x00FFF000) >> 12),
        b = *p >> 24,
        p++,
        part->unk118 = (s16)(b | ((*p & 0xF) << 8)),
        part++,
        --count != 0
    ) {
        part->unk114.w = ((*p & 0xFFF0) << 12) | ((*p & 0x0FFF0000) >> 16);
        {
            u32 b = *p >> 28;
            p++;
            part->unk118 = (s16)(b | ((*p & 0xFF) << 4));
        }
        part++;
        if (--count == 0) break;

        part->unk114.w = ((*p & 0x000FFF00) << 8) | (*p >> 20);
        p++;
        part->unk118 = (s16)(*p & 0xFFF);
        part++;
        if (--count == 0) break;

        {
            u32 v = *p++;
            part->unk114.w = ((v & 0x00FFF000) << 4) | ((v >> 24) | ((*p & 0xF) << 8));
            part->unk118 = (s16)((*p & 0xFFF0) >> 4);
            part++;
            if (--count == 0) break;
        }
        {
            u32 v = *p++;
            part->unk114.w = (v & 0x0FFF0000) | ((v >> 28) | ((*p & 0xFF) << 4));
            part->unk118 = (s16)((*p & 0x000FFF00) >> 8);
            part++;
            if (--count == 0) break;
        }
        {
            u32 v = *p++;
            part->unk114.w = ((v >> 4) & 0x0FFF0000) | (*p & 0xFFF);
            part->unk118 = (s16)((*p & 0x00FFF000) >> 12);
            part++;
            if (--count == 0) break;
        }
        {
            u32 v = *p++;
            part->unk114.w = ((v >> 8) & 0x0FFF0000) | ((*p & 0xF) << 24) | ((*p & 0xFFF0) >> 4);
            part->unk118 = (s16)((*p & 0x0FFF0000) >> 16);
            part++;
            if (--count == 0) break;
        }
        {
            u32 v = *p++;
            part->unk114.w = ((v >> 12) & 0x0FFF0000) | ((*p & 0xFF) << 20) | ((*p & 0x000FFF00) >> 8);
            part->unk118 = (s16)(*p++ >> 20);
            part++;
            if (--count == 0) break;
        }
    }

    if (lerp_cnt == 0) {
        do {
            gte_rot_matrix_yxz(&part0->unk114, &part0->unk8);
            gte_mtx_normalize_xz(&part0->unk8, &part0->unk8);
            part0++;
        } while (--count2 != 0);
    } else {
        actor->unk1EA--;
        do {
            mat1[0] = part0->unk8.m[0];
            mat1[1] = part0->unk8.m[1];
            mat1[2] = part0->unk8.m[2];
            mat1[3] = part0->unk8.m[3];
            mat1[4] = part0->unk8.m[4];
            gte_rot_matrix_yxz(&part0->unk114, mat2);
            skelanim_lerp_rot_matrix(mat1, mat2, &part0->unk8, 0xFFF - weight);
            part0++;
        } while (--count2 != 0);
    }

    cur_frame = ++actor->unk1E9;
    if (cur_frame >= max_frame) {
        actor->unk1E9 = 0;
        return 1;
    }
    return 0;
}

s32 skelanim_advance_frame_only(S8aeec *arg0, u8 *arg1) {
    u8 *ent = arg1;
    u32 v;
    u32 cnt;
    u8 *base;
    u8 old;

    ent += arg0->f1e8 * 4;
    v = *(u32 *)ent;
    cnt = v & 0xFFFF;
    base = arg1 + (v >> 16);
    old = arg0->f1e9;
    ent = base + old * 4;
    arg0->f214 = ent;
    if (++arg0->f1e9 >= cnt) {
        arg0->f1e9 = 0;
        return 1;
    }
    return 0;
}

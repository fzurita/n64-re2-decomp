/* Merged Pure-C TU: ovl01/game/ovl01_mod_043 (3 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    u8 pad0[0x28];
    s32 x;
    s32 y;
    s32 z;
    u8 pad1[0x32];
    u16 f66;
    u8 pad2[0x178];
    s32 f1e0[3];
} Arg32b5c;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;
typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;
typedef struct {
    u8 pad0[0x28];
    s32 x;
    s32 y;
    s32 z;
    u8 pad34[0x32];
    u16 ry;
    u16 rz;
    u8 pad6A[0x176];
    SVECTOR f1E0;
} S_arg0;
typedef struct {
    s16 x, y, z;
} SVec;
typedef struct {
    s32 m[8];
} Mat32;
typedef struct {
    u8 pad0[0x28];
    s32 x;
    s32 y;
    s32 z;
    u8 pad34[0x32];
    u16 f66;
    u16 f68;
    u8 pad6A[6];
    s32 f70;
    u8 pad74[0x16C];
    u8 f1E0[0x10];
} Obj_32c6c;
typedef struct {
    u8 pad0[0x2A];
    s16 f2A;
    u8 pad2C[6];
    s16 f32;
    u8 pad34[0x32];
    u16 f66;
} Obj32;
typedef struct {
    u8 pad[0x66];
    u16 f66;
} Arg;
typedef struct {
    u8 pad[0x14];
    s32 x;
    s32 y;
    s32 z;
} S3307cObj;
typedef struct {
    s32 x;
    s32 y;
    s32 z;
} S3307cVec;
typedef struct {
    s32 f00;
    s16 f04;
} S3307cOff;
typedef struct {
    u8 pad[0x18268];
    s32 unk18268;
} S_800c76b0;
typedef struct {
    u16 vx;
    u16 vy;
    u16 vz;
} SVECTOR_u1;
typedef struct {
    u8 pad0[0x2A];
    u16 f2A;
    u8 pad2C[2];
    u16 f2E;
    u8 pad30[2];
    u16 f32;
    u8 pad34[0x32];
    s16 f66;
    u8 pad68[0x198];
    u16 f200;
    u16 f202;
    u16 f204;
} Obj331fc;
typedef struct {
    u8 pad0[0x18288];
    Obj331fc *f18288;
} GlobalC76B0;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR_u7;
typedef struct {
    u8 pad0[0x28];
    s32 x;
    s32 y;
    s32 z;
    u8 pad34[0x32];
    s16 ry;
    u8 pad68[0x198];
    s16 ox;
    s16 oy;
    s16 oz;
} S_arg0_u1;
typedef struct { u16 f0; u16 f2; u16 f4; } Out_33404;
typedef struct { u16 f0; u16 f2; u16 f4; } In_33404;
typedef struct { u8 pad0[4]; u16 f4; u8 pad6[2]; u16 f8; u16 fA; } Frame_33404;
typedef struct { u8 pad0[0x1E8]; u8 f1E8; u8 f1E9; } Sub_18288;
typedef struct { u8 pad0[0x18288]; Sub_18288 *f18288; } S_800c76b0_u8;
typedef struct {
    u8 pad0[0x1E0];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    u8 pad1E6[2];
    u8 f1E8;
    u8 f1E9;
    u8 pad1EA[0xBE];
    union {
        s32 xy_word;
        struct {
            s16 x;
            s16 y;
        } xy;
    } root_prev;
    s16 root_prev_z;
} Obj334c8;
typedef struct {
    u32 off : 16;
    u32 cnt : 16;
} Hdr334c8;
typedef struct {
    u16 f0;
    u16 f2;
    u16 f4;
    u16 f6;
    u16 f8;
    u16 fA;
} Frame334c8;
typedef struct {
    u8 pad[0x18270];
    union {
        s32 w;
        struct {
            u16 hi;
            u16 lo;
        } h;
    } f18270;
} S_800c76b0_u10;
typedef struct {
    u8 pad0[8];
    MATRIX mat;
    u8 pad28[0x24];
    s32 f4C;
    s32 f50;
    s32 f54;
    u8 pad58[0x120];
} Part376;
typedef struct {
    u8 pad0[0x14];
    MATRIX f14;
    u8 pad34[0x30];
    s16 f64[3];
    u8 pad6A[0x176];
    s16 f1E0;
    u8 pad1E2[0x52];
    Part376 *f234;
} WorkObj;
typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fC;
    u32 f10;
    u8 *f14;
    u8 *f18;
} Hdr337c4;
typedef struct {
    u8 pad0[0xE];
    u8 fE;
    u8 padF[9];
    u32 f18;
    u8 pad1C[0x24];
    u8 f40[0x28];
} Entry337c4;
typedef struct {
    s16 ob[3];
    s16 flag;
    s16 tc[2];
    u8 cn[4];
} Vtx337c4;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR_u15;
typedef struct {
    s32 f0;
    s16 f4;
    s16 f6;
} S_sp30;
typedef struct {
    u16 f0;
    u16 f2;
    u16 f4;
    u16 f6;
    u16 f8;
    u16 fA;
} S_f14;
typedef struct {
    s16 f0;
    u16 f2;
    u8 pad4[4];
    s16 f8;
    s16 fA;
    s16 fC;
    u8 fE;
    u8 padF;
    s16 f10;
    u16 pad12;
    S_f14 *f14;
} S_arg0_u15;
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
typedef struct {
    u8 pad0[0x18204];
    Gfx *gdl;
    u8 pad18208[0x88];
    s32 f18290;
    u8 pad18294[0x17A8];
    s32 f19A3C;
    u8 pad19A40[0x40];
    s32 f19A80;
} Sys33B7C;
typedef struct {
    u32 f00;
    u32 w;
    s32 h;
    u32 f0C;
    u32 f10;
    u32 img;
} Tex33B7C;
typedef struct {
    s32 x;
    s32 y;
    s32 z;
    s32 w;
} Vec4i;
typedef struct {
    s32 m[5];
    Vec4i t;
} Mat33B7C;
typedef struct {
    s16 x;
    s16 y;
    s16 z;
    u16 flag;
    s16 tc0;
    s16 tc1;
    u32 col;
} Vtx33B7C;
typedef struct {
    s32 f00;
    u16 w;
    u16 h;
    s16 x;
    s16 y;
    s16 z;
    u8 flags;
    u8 pad0F;
    s16 ry;
    u8 pad12[6];
    u8 r;
    u8 g;
    u8 b;
    u8 mode;
    u8 pad1C[0x4C];
} Eff33B7C;
typedef struct {
    u8 pad0[8];
    u16 f8;
    u16 fA;
    u8 padC[4];
} Vtx341f4;
typedef struct {
    u8 pad0[8];
    s32 f8;
} Mat341f4;
typedef struct {
    Vtx341f4 *f0;
    s32 f4;
    Mat341f4 *f8;
    s16 fC;
    s16 fE;
} Ent341f4;
typedef struct {
    s32 f0;
    Ent341f4 *f4;
} Sub341f4;
typedef struct {
    u8 pad0[0xC8];
    Sub341f4 *fC8;
} Arg341f4;
typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR_u20;
typedef struct {
    s32 vx, vy, vz, pad;
} VECTOR;
typedef struct {
    u8 pad00[0x08];
    u8 f08[0x44];
    union {
        VECTOR v;
        struct {
            s32 vx, vy, vz;
            SVECTOR_u20 rot;
        } s;
    } u4C;
    u8 pad60[0xD0];
    s16 f130;
    s16 f132;
    s16 f134;
    s16 f136;
    s16 f138;
    s16 f13A;
    u8 f13C;
    u8 f13D;
    u8 pad13E[0x3A];
} Part;
typedef struct Obj {
    u8 pad00[0x20C];
    s16 f20C;
    s16 f20E;
    s16 f210;
    u8 pad212[0x22];
    Part *f234;
    u8 pad238[0x1C];
    struct Obj *f254;
    u8 pad258[4];
    u8 f25C;
    u8 f25D;
} Obj;
typedef struct {
    u8 pad00[0x19D38];
    Obj *f19D38[32];
} GlobalC76B0_u20;
typedef struct {
    s16 x, y, z, pad;
} SVEC;
typedef struct {
    s32 w[4];
} S16B;
typedef struct {
    u8 pad00[0x08];
    u8 f08[0x44];
    s32 f4C[4];
    u8 pad5C[0xD4];
    u16 f130;
    u8 pad132[2];
    u16 f134;
    u8 pad136[2];
    u16 f138;
    u8 pad13A[2];
    u8 f13C;
    u8 pad13D[0x3B];
} Part_u21;
typedef struct Obj_u21 Obj_u21;
struct Obj_u21 {
    u8 pad00[0x234];
    Part_u21 *f234;
    u8 pad238[0x18];
    Obj_u21 *f250;
    u8 pad254[8];
    u8 f25C;
    u8 f25D;
};
typedef struct {
    u8 pad00[0x4C];
    s32 f4C[4];
    u8 pad5C[0xD4];
    u16 f130;
    u8 pad132[2];
    u16 f134;
    u8 pad136[2];
    u16 f138;
    u8 pad13A[2];
    u8 f13C;
    u8 pad13D[0x3B];
} Part_u22;
typedef struct Obj_u22_2 Obj_u22_2;
struct Obj_u22_2 {
    u8 pad00[0x234];
    Part_u22 *f234;
    u8 pad238[0x18];
    Obj_u22_2 *f250;
    u8 pad254[8];
    u8 f25C;
    u8 f25D;
};
typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
} VECTOR_u2_2;
typedef struct {
    u8 pad0[8];
    s32 f08[8];
    u8 pad1[0x32];
    u16 f5a;
    u16 f5c;
    u8 pad2[0x11A];
} Part34d3c;
typedef struct {
    u8 pad0[0x14];
    s32 f14[8];
    u8 pad1[0x30];
    s16 f64;
    u16 f66;
    u8 pad2[0x1CC];
    Part34d3c *f234;
} Arg34d3c;
typedef struct {
    s32 pad0[8];
    s32 mat[8];
    s32 pad1[16];
} Stack34d3c;
typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
    s32 pad;
} VECTOR_u1;
typedef struct {
    u8 pad0[0x1C];
    s32 f1C;
    s32 f20;
    s32 f24;
    u8 pad28[0x10];
    MATRIX mat;
    SVECTOR rot;
    u8 pad60[0x118];
} Part34e0c;
typedef struct {
    u8 pad0[0x234];
    Part34e0c *parts;
} Obj34e0c;
typedef struct {
    u16 f00;
    u16 f02;
    s16 f04;
    s16 f06;
    s16 f08;
    s16 f0A;
    s16 f0C;
} Table34e0c;
typedef struct {
    u8 pad0[8];
    s32 f08[8];
    u8 pad1[0x10];
    s32 f38[8];
    u16 pad2;
    u16 f5a;
    u16 f5c;
    u8 pad3[0xD2];
    u16 f130;
    u8 pad4[0x46];
} Part350e8;
typedef struct {
    s32 f00;
    u8 pad0[0x10];
    s32 f14[8];
    u8 pad1[0x30];
    s16 f64;
    u16 f66;
    u8 pad2[0x1CC];
    Part350e8 *f234;
    u8 pad3[0x24];
    u8 f25c;
} Arg350e8;
typedef struct {
    s32 pad0[8];
    s32 mat[8];
    s32 pad1[16];
} Stack350e8;
typedef struct {
    u8 pad0[0x8];
    u8 f8[0x30];
    u8 f38[0x22];
    u16 f5A;
    u16 f5C;
    u8 pad5E[0x15AA];
    u8 f1608[4];
} Sub_351e8;
typedef struct {
    u32 flags;
    u8 pad4[0x10];
    u8 f14[0x50];
    u16 f64;
    u16 f66;
    u8 pad68[0x1CC];
    Sub_351e8 *f234;
} Arg_351e8;
typedef struct {
    union {
        s32 xy;
        struct {
            s16 x;
            s16 y;
        } s;
    } u;
    s16 z;
    s16 pad;
} SVECTOR_u2;
typedef struct {
    s32 x;
    s32 y;
    s32 z;
    s32 pad;
} VECTOR_u2;
typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 tx;
    s32 ty;
    s32 tz;
} MATRIX_u2;
typedef struct {
    u8 pad0[0x1E];
    u16 f1E;
    u8 pad20[2];
    u16 f22;
    u8 pad24[2];
    u16 f26;
    u8 pad28[0x10];
    MATRIX_u2 mat;
    SVECTOR_u2 rot;
    u8 pad60[0xD0];
    u16 f130;
    u16 f132;
} Actor352C4;
typedef struct {
    u8 pad0[0x19CB4];
    u8 *f19CB4;
} Sys352C4;
typedef struct {
    u8 pad0[0x60];
    s32 f60;
} Sub359ac;
typedef struct {
    u8 pad0[0x1827C];
    Sub359ac *f1827C;
    u8 pad1[4];
    s32 f18284;
    u8 pad2[0x17D4];
    s32 f19A5C;
    u8 pad3[0x7B98];
    s16 f215F8;
    s16 f215FA;
} S_800c76b0_u2;
typedef struct {
    u32 flags;
    u8 pad4[0x228];
    void *f22C;
    void *f230;
} EntObj;
typedef struct {
    u8 pad0[0x60];
    u8 *f60;
} RoomObj;
typedef struct {
    u8 pad0[0x1827C];
    RoomObj *f1827C;
    u8 pad18280[0x17DC];
    u32 f19A5C;
    u8 pad19A60[0x24C];
    void *f19CAC;
    void *f19CB0;
    u8 pad19CB4[0x84];
    EntObj *f19D38[32];
} S_800c76b0_u6;
typedef struct {
    s32 a;
    s32 b;
} Pair8;
typedef struct {
    u8 pad0[0x26A];
    u8 f26a;
} S35b84Arg;
typedef struct {
    u8 pad0[0x19A5C];
    u32 f19a5c;
    u8 pad1[0x215F8 - 0x19A60];
    s16 f215f8;
} S35b84Glob;
typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX_u13;
typedef struct {
    u8 pad0[0x24];
    u8 *f24;
} Sub27c;
typedef struct {
    u8 pad0[0x1827C];
    Sub27c *f1827C;
    u8 pad18280[0x17C1];
    u8 f19A41;
    u8 pad19A42[0x1A];
    u32 f19A5C;
    u8 pad19A60[0x7B9C];
    s16 f215FC;
} S_c76b0;
typedef struct {
    u8 pad0[0x28];
    u8 f28[0x20C];
    void *f234;
    u8 pad238[8];
    void *f240;
} Obj35e3c;
typedef struct {
    s16 x, y, z, pad;
} Vec16_36008;
typedef struct {
    s16 f00;
    s16 f02;
    s16 f04;
    u8 pad06[6];
    s8 f0C;
    s8 f0D;
    s8 f0E;
    s8 f0F;
} VtxSrc36008;
typedef struct {
    VtxSrc36008 *verts;
    s32 f04;
    s32 f08;
    s32 f0C;
} Part36008;
typedef struct {
    u32 count;
    Part36008 *parts;
    s32 f08;
    s32 *morph;
} Model36008;
typedef struct {
    u8 pad0[0xC8];
    Model36008 *model;
} Obj36008;
typedef struct {
    u16 f00;
    u16 count;
    Vec16_36008 *f04;
    Vec16_36008 *f08;
    Vec16_36008 *f0C;
    Vec16_36008 *f10;
    Vec16_36008 f14;
    Vec16_36008 *f1C;
    Vec16_36008 *f20;
    Vec16_36008 *f24;
    s32 f28;
    Vec16_36008 f2C;
    u16 *f34;
} Dst36008;
typedef struct {
    s16 f00;
    s16 f02;
} Pair16_36008;
typedef struct {
    u8 f0;
    u8 f1;
    u16 f2;
    u8 pad4[8];
    u8 *fC;
    u8 *f10;
    u8 pad14[0x10];
    u8 *f24;
    u8 pad28[0xC];
    void *f34;
} Arg36_2;
typedef struct {
    u32 count;
    u32 *ptrs;
    u32 unk8;
    u32 *hdr;
} ModelInfo;
typedef struct {
    u8 pad0[0xC8];
    ModelInfo *info;
} Arg36_1;
typedef struct {
    u8 pad0[0x234];
    u8 *parts;
} Arg36_0;
typedef struct {
    u8 pad0[0x16];
    s16 tx;
    u8 pad18[2];
    s16 ty;
    u8 pad1C[2];
    s16 tz;
} Mat36;
typedef struct {
    u16 count;
    s16 off;
} VtxGrp;
typedef struct {
    u16 grp_idx;
    u16 weight;
} BlendEntry;
typedef struct {
    s16 x, y, z, pad;
} SVec3;
typedef struct {
    s16 x, y, z;
    u8 pad6[6];
    s8 nx, ny, nz, padF;
} VtxOut;
typedef struct {
    u32 f00;
    u8 pad0[0x28 - 4];
    u8 f28;
    u8 pad1[0x78 - 0x29];
    u8 f78;
    u8 pad2[0x234 - 0x79];
    u8 *f234;
} S36694Arg;
typedef struct {
    u8 pad0[0x18290];
    s32 f18290;
} S36694Glob;
typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX_u17;
typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
    s32 pad;
} VECTOR_u17;
typedef struct {
    u8 pad0[0x18290];
    s32 f18290;
} GlobalC76B0_u2;
typedef struct {
    u8 pad0[0x4C];
    s32 f4C;
} Sub234;
typedef struct {
    u32 flags;          /* 0x000 */
    u8 pad04[0x24];
    s32 f28;            /* 0x028 */
    u8 pad2C[0x4C];
    s32 f78;            /* 0x078 */
    u8 pad7C[0x1B8];
    Sub234 *f234;       /* 0x234 */
} Arg0_36734;
typedef struct {
    u32 flags;          /* 0x000 */
    u8 pad04[0x34];
    MATRIX_u17 mat;         /* 0x038 */
    u8 pad58[0x78];
    s32 fD0;            /* 0x0D0 */
    u8 padD4[0x50];
    s16 f124;           /* 0x124 */
    s16 f126;           /* 0x126 */
    s16 f128;           /* 0x128 */
} Arg1_36734;

extern s32 g_pad_stick_dir_pressed;
extern s32 k_tag_e64;
extern Entry337c4 g_shadow_slot_pool[50];
extern Hdr337c4 g_shadow_tex_buf;
extern s32 g_shadow_rot_x;
extern s32 g_shadow_rot_y;
extern s32 g_shadow_rot_z;
extern u8 g_shadow_mtx_pool[50][0x40];
extern Table34e0c *k_ik_hair_chain_tables[];
extern MATRIX_u2 g_player_world_mtx;
extern u16 **k_actor_room_event_anim_scen_a;
extern u16 **k_actor_room_event_anim_scen_b;
extern s32 g_enemy_defeated_flags_a;
extern s32 g_enemy_defeated_flags_b;
extern s32 k_skin_joint_pelvis_torso;
extern s32 k_skin_joint_torso_r_arm;
extern s32 k_skin_joint_torso_l_arm;
extern s32 k_skin_joint_pelvis_r_leg;
extern s32 k_skin_joint_pelvis_l_leg;
extern s32 k_skin_joint_r_elbow;
extern MATRIX_u13 g_cam_view_mtx;
extern MATRIX_u13 g_cam_mirror_view_mtx;
extern s32 k_skin_joint_mirror_torso;

extern s32 gte_ratan(s32);
extern s32 sndmgr_queue_actor_sfx();
extern void rom_archive_load_entry(s32, void *, s32, void *);
extern void camutil_byte_copy(void *, void *, s32);
extern void gte_rot_matrix_x(s32, Mat33B7C *);
extern Gfx *gfx_cam_emit_setup_dl(Gfx *);
extern f32 fmath_atan2f(f32, f32);
extern s32 gte_rsin(s32);
extern void mirror_calc_rel_matrix(void *, MATRIX_u2 *, MATRIX_u2 *);
extern s32 rom_load_paired_bundle(u16, s32);
extern void bitflag_set(void *, u32);
extern void mirror_clone_actor_parts(Obj35e3c *);
extern u8 mirror_is_point_visible(void *, u32, void *);
extern void camutil_noop_d(void *);
extern void gte_mtx_scale(MATRIX_u17 *, VECTOR_u17 *);
extern void gte_mtx_transpose(MATRIX_u17 *, MATRIX_u17 *);
void actor_sample_player_root_pos(Out_33404 *arg0, s32 arg1, In_33404 *arg2, u32 *arg3);
void ik_calc_aim_yaw_pitch(void *a0, void *a1, void *a2, s16 arg3);
void ik_step_pendulum_spring(Actor352C4 *arg0, MATRIX_u2 *arg1, s16 arg2, s16 arg3, s16 arg4, s16 arg5, s16 arg6, s16 arg7, s16 arg8, s16 arg9, s16 arg10, s16 arg11, s16 arg12);
s16 ik_atan2_pitch(s16 arg0, s16 arg1);
s16 ik_atan2_roll(s16 arg0, s16 arg1);
Vec16_36008 *skin_alloc_joint_blend_bufs(s32 arg0, Obj36008 *arg1, Dst36008 *arg2, Vec16_36008 *arg3);
void skin_blend_joint_vertices(Arg36_0 *arg0, Arg36_1 *arg1, Arg36_2 *arg2);
void skin_submit_root_part_dl(S36694Arg *arg0);
void skin_submit_scaled_part_dl(Arg0_36734 *arg0, Arg1_36734 *arg1);

s32 actor_point_in_xz_rect(void *arg0, void *arg1) {
    if (((u32) (*(s16 *)((s8 *)(arg1) + (4))) < (u32) ((*(s32 *)(arg0)) - (*(s16 *)(arg1)))) || ((u32) (*(s16 *)((s8 *)(arg1) + (6))) < (u32) ((*(s32 *)((s8 *)(arg0) + (8))) - (*(s16 *)((s8 *)(arg1) + (2)))))) {
        return 0;
    }
    return 1;
}

void actor_apply_local_vel_xz(Arg32b5c *arg0, s32 arg1) {
    extern void gte_rot_matrix_yxz(s16 *, s32 *);
    extern void gte_apply_matrix_sv_asm(s32 *, s32 *, s16 *);

    s16 sp10[4];
    s32 sp18[8];

    sp10[0] = 0;
    sp10[1] = arg0->f66 + arg1;
    sp10[2] = 0;
    gte_rot_matrix_yxz(sp10, sp18);
    gte_apply_matrix_sv_asm(sp18, arg0->f1e0, sp10);
    arg0->x += sp10[0];
    arg0->z += sp10[2];
}

void actor_apply_local_vel_yz(S_arg0 *arg0, s32 arg1, s32 arg2) {
    extern void gte_rot_matrix_yxz(SVECTOR *, MATRIX *);
    extern void gte_apply_matrix_sv_asm(MATRIX *, SVECTOR *, SVECTOR *);

    SVECTOR rot;
    MATRIX mat;

    rot.vx = 0;
    rot.vy = arg0->ry + arg1;
    rot.vz = arg0->rz + arg2;
    gte_rot_matrix_yxz(&rot, &mat);
    gte_apply_matrix_sv_asm(&mat, &arg0->f1E0, &rot);
    arg0->x += rot.vx;
    arg0->y += rot.vy;
    arg0->z += rot.vz;
}

void actor_apply_surface_vel(Obj_32c6c *arg0, s32 arg1, s32 arg2) {
    extern void gte_comp_matrix_asm(s32, Mat32 *, Mat32 *);

    extern void gte_rot_matrix_yxz(SVec *, Mat32 *);
    extern void gte_apply_matrix_sv_asm(Mat32 *, void *, SVec *);

    SVec v;
    Mat32 m1;
    Mat32 m2;
    v.x = 0;
    v.y = arg0->f66 + arg1;
    v.z = arg0->f68 + arg2;
    gte_rot_matrix_yxz(&v, &m1);
    gte_comp_matrix_asm(arg0->f70, &m1, &m2);
    gte_apply_matrix_sv_asm(&m2, arg0->f1E0, &v);
    arg0->x += v.x;
    arg0->y += v.y;
    arg0->z += v.z;
}

s32 actor_atan2_xz(s16 arg0, s16 arg1, s16 arg2, s16 arg3) {
    s32 temp_v1;
    s32 temp_a0;
    s32 temp_s0;
    s32 var_v0;

    var_v0 = 0x400;
    temp_s0 = arg2 - arg0;
    temp_a0 = arg3 - arg1;
    if (temp_a0 > 0) {
        var_v0 = 0xC00;
    }
    if (temp_s0 != 0) {
        temp_v1 = (s16)gte_ratan((s32)(temp_a0 << 0xC) / temp_s0);
        var_v0 = ((temp_s0 < 0 ? 0x800 : 0x1000) - temp_v1) & 0xFFF;
    }
    return var_v0;
}

void actor_turn_toward_xz(Obj32 *arg0, s16 arg1, s16 arg2, s32 arg3) {
    u16 step;
    s32 tgt;
    u16 cur;
    s32 diff;

    step = arg3;
    tgt = actor_atan2_xz(arg0->f2A, arg0->f32, arg1, arg2);
    arg3 <<= 16;
    arg3 >>= 16;
    if (arg3 & 0x8000) {
        step = -arg3;
        tgt = (tgt + 0x800) & 0xFFF;
    }
    cur = arg0->f66;
    diff = (u16)(step + (u16)(tgt - cur)) & 0xFFF;
    if (diff < ((s32)((s16)step) * 2)) {
        arg0->f66 = tgt;
    } else {
        u16 nv = cur - step;
        arg0->f66 = nv;
        if ((u32)diff < 0x801U) {
            arg0->f66 = (u16)(nv + (u16)(step << 1));
        }
    }
}

s32 actor_calc_turn_step_xz(void *arg0, s16 arg1, s16 arg2, s32 arg3) {
    s32 temp_v1;
    s32 a3;

    temp_v1 = (arg3 + (actor_atan2_xz((s32) (*(s16 *)((s8 *)(arg0) + (0x2A))), (s32) (*(s16 *)((s8 *)(arg0) + (0x32))), (s32) arg1, (s32) arg2) - (*(u16 *)((s8 *)(arg0) + (0x66))))) & 0xFFF;
    a3 = (s16) arg3;
    if (temp_v1 < (a3 * 2)) {
        return 0;
    }
    if ((u32) temp_v1 < 0x801U) {
        return a3;
    }
    return -a3;
}

void actor_turn_toward_yaw(Arg *arg0, s32 arg1, s32 arg2) {
    s32 spd = (s32)((u32)arg2 | (((u32)arg2 << 1) & 1U));
    s32 target = (s32)((u32)arg1 | (((u32)arg1 << 1) & 1U));
    u16 cur;
    s32 diff;

    arg2 <<= 16;
    arg2 >>= 16;
    if (arg2 & 0x8000) {
        spd = -arg2;
        target = (arg1 + 0x800) & 0xFFF;
    }
    cur = arg0->f66;
    diff = (spd + (target - cur)) & 0xFFF;
    if (diff < ((s16)spd * 2)) {
        arg0->f66 = target;
        return;
    }
    arg0->f66 = cur - spd;
    if ((u32)diff < 0x801U) {
        arg0->f66 = (cur - spd) + (spd * 2);
    }
}

s32 actor_calc_turn_step_yaw(s32 arg0, s32 arg1, s32 arg2) {
    s32 temp_a1;

    temp_a1 = (arg2 + (arg1 - (*(u16 *)((s8 *)(arg0) + (0x66))))) & 0xFFF;
    if (temp_a1 < ((s16) arg2 * 2)) {
        return 0;
    }
    if ((u32) temp_a1 < 0x801U) {
        return (s16) arg2;
    }
    return (s32) -(s16) arg2;
}

s32 actor_is_outside_yaw_cone(void *arg0, void *arg1, s16 arg2, s16 arg3) {
    return (u32) ((((s16)actor_atan2_xz((*(s16 *)((s8 *)(arg0) + (2))), (*(s16 *)((s8 *)(arg0) + (0xA))), (*(s16 *)((s8 *)(arg1) + (2))), (*(s16 *)((s8 *)(arg1) + (0xA)))) - arg2) + arg3) & 0xFFF) >= (u32) (arg3 * 2);
}

s32 actor_within_xz_dist(s32 arg0, s32 arg1, s32 arg2) {
    extern s32 gte_sqrt_u32();

    s32 temp_v0;
    s32 temp_v0_2;

    temp_v0 = (*(s32 *)(arg0)) - (*(s32 *)(arg1));
    temp_v0_2 = (*(s32 *)((s8 *)(arg0) + (8))) - (*(s32 *)((s8 *)(arg1) + (8)));
    return gte_sqrt_u32((temp_v0 * temp_v0) + (temp_v0_2 * temp_v0_2)) < (u32) arg2;
}

s32 actor_offset_within_xz_dist(S3307cObj *arg0, S3307cVec *arg1, u32 arg2, S3307cOff *arg3) {
    extern void gte_apply_matrix_asm(S3307cObj *, S3307cOff *, S3307cVec *);

    extern u32 gte_sqrt_u32(s32);

    S3307cOff off;
    S3307cVec pos;
    s32 dx;
    s32 dz;

    if (arg3 == NULL) {
        off.f00 = 0;
        off.f04 = 0;
    } else {
        s32 t0 = arg3->f00;
        u16 t1 = arg3->f04;
        off.f00 = t0;
        off.f04 = t1;
    }
    gte_apply_matrix_asm(arg0, &off, &pos);
    pos.x += arg0->x;
    pos.y += arg0->y;
    pos.z += arg0->z;
    dx = pos.x - arg1->x;
    dz = pos.z - arg1->z;
    return gte_sqrt_u32(dx * dx + dz * dz) < arg2;
}

s32 actor_same_facing_hemi(void *arg0, void *arg1) {
    return ((((*(s16 *)((s8 *)(arg1) + (0x66))) - (*(s16 *)((s8 *)(arg0) + (0x66)))) + 0x400) & 0xFFF) < 0x800;
}

s32 actor_is_target_in_front(void *arg0, void *arg1) {
    return ((((*(s16 *)((s8 *)(arg1) + (0x66))) - (s16)actor_atan2_xz((*(s16 *)((s8 *)(arg0) + (0x2A))), (*(s16 *)((s8 *)(arg0) + (0x32))), (*(s16 *)((s8 *)(arg1) + (0x2A))), (*(s16 *)((s8 *)(arg1) + (0x32))))) + 0x400) & 0xFFF) < 0x800;
}

s32 actor_check_struggle_input(void) {
    extern S_800c76b0 g_game_state;

    if ((g_game_state.unk18268 & 0x34F) || (g_pad_stick_dir_pressed & 0xF000)) {
        return 1;
    }
    return 0;
}

void actor_sync_grapple_origin(Obj331fc *arg0, s32 arg1, s32 arg2, s32 arg3) {
    extern void gte_rot_matrix_y(s32, MATRIX *);
    extern void gte_apply_matrix_sv_asm(MATRIX *, SVECTOR_u1 *, SVECTOR_u1 *);
    extern GlobalC76B0 g_game_state;
    extern MATRIX k_gte_identity_mtx;

    MATRIX mat;
    SVECTOR_u1 sv;
    Obj331fc *p = g_game_state.f18288;

    actor_sample_player_root_pos(&sv, arg3, arg1, arg2);
    mat = k_gte_identity_mtx;
    gte_rot_matrix_y(p->f66, &mat);
    gte_apply_matrix_sv_asm(&mat, &sv, &sv);
    p->f200 = p->f2A - sv.vx;
    p->f202 = p->f2E - sv.vy;
    p->f204 = p->f32 - sv.vz;
    arg0->f200 = p->f200;
    arg0->f202 = p->f202;
    arg0->f204 = p->f204;
}

void actor_apply_grapple_offset(S_arg0_u1 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    extern void gte_rot_matrix_y(s32, MATRIX *);
    extern void gte_apply_matrix_sv_asm(MATRIX *, SVECTOR_u7 *, SVECTOR_u7 *);
    extern MATRIX k_gte_identity_mtx;

    MATRIX mat;
    SVECTOR_u7 vec;

    actor_sample_player_root_pos(&vec, arg3, arg1, arg2);
    mat = k_gte_identity_mtx;
    gte_rot_matrix_y(arg0->ry, &mat);
    gte_apply_matrix_sv_asm(&mat, &vec, &vec);
    arg0->x = arg0->ox + vec.vx;
    arg0->y = arg0->oy + vec.vy;
    arg0->z = arg0->oz + vec.vz;
}

void actor_sample_player_root_pos(Out_33404 *arg0, s32 arg1, In_33404 *arg2, u32 *arg3) {
    extern S_800c76b0_u8 g_game_state;

    u32 *p;
    u32 entry;
    u32 cnt;
    u8 *base;
    s32 idx;
    u8 *fr_base;
    u16 f4;
    u32 off;
    p = &arg3[g_game_state.f18288->f1E8];
    entry = *p;
    cnt = entry & 0xFFFF;
    if (arg1 != 0) {
        off = entry >> 16;
        idx = cnt - g_game_state.f18288->f1E9 - 1;
        base = (u8 *)arg3 + off;
    } else {
        off = entry >> 16;
        idx = g_game_state.f18288->f1E9;
        base = (u8 *)arg3 + off;
    }
    p = (u32 *)(base + idx * 4);
    fr_base = (u8 *)arg2 + arg2->f0;
    f4 = arg2->f4;
    if (*p & 0x8000) {
        do {
            p++;
        } while (*p & 0x8000);
    }
    fr_base += (f4 >> 2) * (*p & 0xFFF) * 4;
    arg0->f0 = ((Frame_33404 *)fr_base)->f4;
    arg0->f2 = ((Frame_33404 *)fr_base)->fA;
    arg0->f4 = ((Frame_33404 *)fr_base)->f8;
    if (((u32)arg0 << 1) & 1U) {
        do { do { do { arg0->f0 = *(u16 *)((u8 *)arg3 + (u32)arg0); } while (0); } while (0); } while (0);
    }
}

void actor_extract_anim_root_delta(Obj334c8 *arg0, u8 *arg1, u8 *arg2, s32 arg3) {
    u32 off0 = arg0->f1E8 * 4;
    Hdr334c8 hdr = *(Hdr334c8 *)(arg2 + off0);
    u8 *base;
    u32 cnt;
    u32 off;
    u32 idx;
    u32 stride;
    u32 mul;
    Frame334c8 *frame;
    u32 x, z;
    u16 y;
    s16 vx, vz;
    s16 old0, old1, old2;

    cnt = hdr.cnt;
    if (arg3 != 0) {
        off = hdr.off;
        idx = cnt - arg0->f1E9 - 1;
        base = arg2 + off;
    } else {
        off = hdr.off;
        idx = arg0->f1E9;
        base = arg2 + off;
    }
    stride = *(u32 *)(arg1 + 4) >> 18;
    {
        u32 off1 = idx * 4;
        mul = stride * (*(u32 *)(base + off1) & 0xFFF);
        frame = (Frame334c8 *)(arg1 + *(u16 *)arg1);
        frame = (Frame334c8 *)((u8 *)frame + mul * 4);
    }
    x = frame->f4;
    z = frame->f8;
    y = frame->fA;
    vx = x;
    vz = z;
    if (arg0->f1E9 == 0) {
        arg0->root_prev.xy_word = 0;
        arg0->root_prev_z = 0;
        if (arg3 != 0) {
            u32 off2;
            arg0->root_prev.xy.x = x;
            arg0->root_prev.xy.y = y;
            arg0->root_prev_z = z;
            off2 = arg0->f1E8 * 4;
            mul = stride * (*(u32 *)(arg2 + ((Hdr334c8 *)(arg2 + off2))->off) & 0xFFF);
            frame = (Frame334c8 *)(arg1 + *(u16 *)arg1);
            frame = (Frame334c8 *)((u8 *)frame + mul * 4);
            arg0->root_prev.xy.x += frame->f4;
            arg0->root_prev.xy.y += frame->fA;
            arg0->root_prev_z += frame->f8;
        }
    }
    old0 = arg0->root_prev.xy.x;
    old1 = arg0->root_prev.xy.y;
    old2 = arg0->root_prev_z;
    arg0->root_prev.xy.x = vx;
    arg0->root_prev.xy.y = y;
    arg0->root_prev_z = vz;
    arg0->f1E0 = vx - old0;
    arg0->f1E2 = y - old1;
    arg0->f1E4 = vz - old2;
}

s32 actor_rand_u8(void) {
    extern S_800c76b0_u10 g_game_state;

    u8 pad[4];
    u32 v0 = g_game_state.f18270.h.lo;
    u32 v1 = (v0 >> 7) & 0xFF;

    (void)pad;
    do {
        v0 = ((v0 + v1) & 0xFF) | (v1 << 8);
    } while (0);
    g_game_state.f18270.w = v0;
    return v0 & 0xFF;
}

void actor_trigger_anim_sfx(void *arg0) {
    u32 temp_a0;

    temp_a0 = *(*(u32 **)((s8 *)(arg0) + (0x214)));
    if (temp_a0 & 0x08000000) {
        sndmgr_queue_actor_sfx(temp_a0 >> 0x1C, arg0);
    }
}

void actor_pin_foot_ik_anchor(WorkObj *arg0, s32 arg1, s32 arg2) {
    extern void gte_comp_matrix_asm(MATRIX *, MATRIX *, MATRIX *);

    extern s32 gte_sqrt_u32(s32);
    extern void gte_rot_matrix_yxz(s16 *, MATRIX *);

    MATRIX mat;
    Part376 *parts = arg0->f234;

    gte_rot_matrix_yxz(arg0->f64, &arg0->f14);
    gte_comp_matrix_asm(&arg0->f14, &parts[0].mat, &mat);
    gte_comp_matrix_asm(&mat, &parts[1].mat, &mat);
    parts = &parts[arg2 * 3 + 4];
    gte_comp_matrix_asm(&mat, &parts[-2].mat, &mat);
    gte_comp_matrix_asm(&mat, &parts[-1].mat, &mat);
    gte_comp_matrix_asm(&mat, &parts[0].mat, &mat);
    if (arg1 == 0) {
        arg0->f14.t[0] -= mat.t[0] - parts->f4C;
        arg0->f14.t[2] -= mat.t[2] - parts->f54;
    } else {
        s32 dx = mat.t[0] - parts->f4C;
        s32 dz = mat.t[2] - parts->f54;
        arg0->f1E0 = gte_sqrt_u32(dx * dx + dz * dz);
    }
}

void shadow_system_init(void) {
    extern Hdr337c4 g_shadow_tex_hdr;
    extern Vtx337c4 g_shadow_vtx_pool[50][4];

    u32 sz1, sz2;
    u8 *src1, *dst1;
    u8 *src2;
    s32 i;

    rom_archive_load_entry(0x1EC2, &g_shadow_tex_buf, 1, &k_tag_e64);
    g_shadow_tex_hdr = g_shadow_tex_buf;
    {
        u32 p1 = g_shadow_tex_hdr.f4 * g_shadow_tex_hdr.f8;
        u32 p2 = g_shadow_tex_hdr.fC * g_shadow_tex_hdr.f10;
        dst1 = (u8 *)(((u32)&g_shadow_tex_buf + 27) & ~7);
        src1 = (u8 *)&g_shadow_tex_buf + 20;
        g_shadow_tex_hdr.f14 = dst1;
        sz1 = p1 >> 1;
        sz2 = p2 << 1;
    }
    if (dst1 != src1) {
        u32 n = sz1 + sz2;
        while (n-- != 0) {
            *(u8 *)((u32)dst1 + n - 1) = *(u8 *)((u32)src1 + n - 1);
        }
    }
    src2 = g_shadow_tex_hdr.f14 + sz1;
    dst1 = (u8 *)(((u32)src2 + 7) & ~7);
    g_shadow_tex_hdr.f18 = dst1;
    if (src2 != dst1) {
        u32 n = sz2;
        while (n-- != 0) {
            *(u8 *)((u32)dst1 + n - 1) = *(u8 *)((u32)src2 + n - 1);
        }
    }
    {
        Entry337c4 *ep = g_shadow_slot_pool;
        Vtx337c4 *vp = g_shadow_vtx_pool[0];
        i = 50;
        do {
            ep->fE = 0;
            ep->f18 = 0x80808000;
            vp[0].tc[0] = (g_shadow_tex_hdr.f4 - 1) << 6;
            vp[0].tc[1] = (g_shadow_tex_hdr.f8 - 1) << 6;
            vp[1].tc[0] = 0;
            vp[1].tc[1] = (g_shadow_tex_hdr.f8 - 1) << 6;
            vp[2].tc[0] = 0;
            vp[2].tc[1] = 0;
            vp[3].tc[0] = (g_shadow_tex_hdr.f4 - 1) << 6;
            vp[3].tc[1] = 0;
            vp[0].ob[1] = 0;
            vp[1].ob[1] = 0;
            vp[2].ob[1] = 0;
            vp[3].ob[1] = 0;
            camutil_byte_copy(ep->f40, &ep->f18, 40);
            vp += 4;
            ep++;
        } while (--i != 0);
    }
}

void shadow_alloc_slot(s32 **arg0, u32 arg1, u32 arg2, s32 arg3, s32 arg4) {
    extern s32 g_shadow_slots;

    s32 *var_v1;
    s32 var_t0;
    s32 var_v0;

    var_v1 = &g_shadow_slots;
    var_t0 = 0x32;
    if ((*(u8 *)((s8 *)(&g_shadow_slots) + (0xE))) != 0) {
        do {
            var_t0 -= 1;
            var_v1 += 0x1A;
            if (var_t0 == 0) {
                
                *arg0 = NULL;
                return;
            }
        } while ((*(u8 *)((s8 *)(var_v1) + (0xE))) != 0);
    }
    if (var_t0 == 0) {
        *arg0 = NULL;
        return;
    }
    *arg0 = var_v1;
    (*(s8 *)((s8 *)(var_v1) + (0xE))) = 5;
    (*(s32 *)((s8 *)(var_v1) + (0x14))) = arg4;
    if (arg3 != 0) {
        var_v0 = (*(u8 *)((s8 *)(var_v1) + (0x1B))) | arg3;
    } else {
        var_v0 = 0x80808000;
    }
    (*(s32 *)((s8 *)(var_v1) + (0x18))) = var_v0;
    (*(s16 *)((s8 *)(var_v1) + (2))) = (s16) (arg1 >> 0x10);
    (*(u16 *)(var_v1)) = arg1;
    (*(u16 *)((s8 *)(var_v1) + (4))) = arg2;
    (*(s16 *)((s8 *)(var_v1) + (6))) = (s16) (arg2 >> 0x10);
}

void shadow_update_slot_pos(S_arg0_u15 *arg0, s16 arg1, s16 arg2, s32 arg3) {
    extern void gte_rot_matrix_y(s32, MATRIX *);
    extern void gte_apply_matrix_sv_asm(MATRIX *, S_sp30 *, SVECTOR_u15 *);
    extern MATRIX k_gte_identity_mtx;

    MATRIX mtx;
    S_sp30 v1;
    SVECTOR_u15 v2;

    if (arg0 != NULL && arg0->fE != 0) {
        mtx = k_gte_identity_mtx;
        gte_rot_matrix_y(arg2, &mtx);
        {
            s32 x = arg0->f0;
            u16 y = arg0->f2;
            v1.f0 = x;
            v1.f4 = y;
        }
        gte_apply_matrix_sv_asm(&mtx, &v1, &v2);
        arg0->f10 = arg2;
        arg0->f8 = v2.vx + arg0->f14->f2;
        arg0->fA = arg1;
        arg0->fC = v2.vz + arg0->f14->fA;
        arg0->fE |= 4;
        if (arg3 != 0) {
            arg0->fE &= ~4;
        }
    }
}

#define GBI(pkt, a, b) { Gfx *_g = (pkt); _g->w0 = (a); _g->w1 = (b); }
void shadow_render_all(void) {
    extern void gte_mtx_to_n64_mtx(Mat33B7C *, void *);
    extern void gte_rot_matrix_z(s32, Mat33B7C *);
    extern s32 geom2d_point_in_quad(Vec4i *, s32);

    extern void gte_rot_matrix_y(s32, Mat33B7C *);
    extern Sys33B7C g_game_state;
    extern Eff33B7C g_shadow_slots[50];
    extern Mat32 k_gte_identity_mtx;
    extern Tex33B7C g_shadow_tex_hdr;
    extern Vtx33B7C g_shadow_vtx_pool[50][4];

    Mat33B7C mat;
    s32 pad_stack[5];
    Vec4i pos;
    s32 sp60;
    s32 i;
    Eff33B7C *e;
    u8 (*mtx)[0x40];
    Vtx33B7C (*vtx)[4];

    if (!(g_game_state.f19A80 & 0x80000) || (g_game_state.f19A3C & 0x100)) {
        mtx = g_shadow_mtx_pool;
        vtx = g_shadow_vtx_pool;
        sp60 = g_game_state.f18290;
        GBI(g_game_state.gdl++, 0xE7000000, 0);
        e = g_shadow_slots;
        g_game_state.gdl = gfx_cam_emit_setup_dl(g_game_state.gdl);
        GBI(g_game_state.gdl++, 0xD9FDFFFF, 0);
        GBI(g_game_state.gdl++, 0xE2001D00, 0);
        GBI(g_game_state.gdl++, 0xD7000002, 0x80008000);
        GBI(g_game_state.gdl++, 0xE200001C, 0x504A50);
        GBI(g_game_state.gdl++, 0xFC119623, 0xFF2FFFFF);
        GBI(g_game_state.gdl++, 0xE3001001, 0);
        GBI(g_game_state.gdl++, 0xFD900000, g_shadow_tex_hdr.img);
        GBI(g_game_state.gdl++, 0xF5900000, 0x07080200);
        GBI(g_game_state.gdl++, 0xE6000000, 0);
        {
            Gfx *_g = g_game_state.gdl++;
            u32 _l;
            u32 _n;
            u32 _t;
            i = 50;
            _g->w0 = 0xF3000000;
            _l = g_shadow_tex_hdr.w >> 3;
            _n = _l ? (_l + 0x7FF) : 0x800;
            _t = ((g_shadow_tex_hdr.w * g_shadow_tex_hdr.h + 1) >> 1) - 1;
            if (_t >= 0x800) {
                _t = 0x7FF;
            }
            {
                u32 _w1 = 0x07000000 | ((_t & 0xFFF) << 12);
                u32 _w2 = _l ? (_w1 | ((_n / _l) & 0xFFF)) : (_w1 | (_n & 0xFFF));
                _g->w1 = _w2;
            }
        }
        GBI(g_game_state.gdl++, 0xE7000000, 0);
        GBI(g_game_state.gdl++, 0xF5880000 | ((((g_shadow_tex_hdr.w + 7) >> 3) & 0x1FF) << 9), 0x80200);
        GBI(g_game_state.gdl++, 0xF2000000, ((((g_shadow_tex_hdr.w - 1) * 4) & 0xFFF) << 12) | (((g_shadow_tex_hdr.h - 1) * 4) & 0xFFF));

        do {
            u8 fl = e->flags;
            if (!(fl & 4)) {
                goto skip;
            }
            if (fl & 8) {
            skip:
                do { mtx++; } while (0);
                do { vtx++; } while (0);
                e++;
            } else {
                s32 r, b, gv;
                u32 col, col2;
                u16 hw;
                *(Mat32 *)&mat = k_gte_identity_mtx;
                gte_rot_matrix_x(g_shadow_rot_x, &mat);
                gte_rot_matrix_y(g_shadow_rot_y, &mat);
                gte_rot_matrix_z(g_shadow_rot_z, &mat);
                gte_rot_matrix_y(e->ry, &mat);
                mat.t.x = e->x;
                mat.t.y = e->y - 6;
                mat.t.z = e->z;
                hw = e->w;
                do { (*vtx)[0].x = -hw; } while (0);
                (*vtx)[1].x = hw;
                (*vtx)[2].x = hw;
                (*vtx)[3].x = -hw;
                (*vtx)[0].z = -e->h;
                (*vtx)[1].z = -e->h;
                (*vtx)[2].z = e->h;
                (*vtx)[3].z = e->h;
                if (e->mode == 0) {
                    s32 c;
                    c = e->r;
                    if ((u8)c > 0xC0) {
                        r = 0xFF - c;
                    } else if ((u8)c > 0x80) {
                        r = 0xC0 - c;
                    } else {
                        r = 0x80 - c;
                    }
                    c = e->g;
                    if ((u8)c > 0xC0) {
                        gv = 0xFF - c;
                    } else if ((u8)c > 0x80) {
                        gv = 0xC0 - c;
                    } else {
                        gv = 0x80 - c;
                    }
                    c = e->b;
                    if ((u8)c > 0xC0) {
                        b = 0xFF - c;
                    } else if ((u8)c > 0x80) {
                        b = 0xC0 - c;
                    } else {
                        b = 0x80 - c;
                    }
                } else {
                    r = 0xC8 - e->r;
                    gv = 0xC8 - e->g;
                    b = 0xC8 - e->b;
                }
                col = (r << 24) | ((gv & 0xFF) << 16) | ((b & 0xFF) << 8);
                col2 = col | 0xFF;
                if (e->mode == 0) {
                    GBI(g_game_state.gdl++, 0xFA000000, col | 0x80);
                } else {
                    GBI(g_game_state.gdl++, 0xFA000000, col | e->r);
                }
                (*vtx)[0].col = col2;
                (*vtx)[1].col = col2;
                (*vtx)[2].col = col2;
                (*vtx)[3].col = col2;
                pos = mat.t;
                if (geom2d_point_in_quad(&pos, sp60) != 0) {
                    gte_mtx_to_n64_mtx(&mat, mtx);
                    GBI(g_game_state.gdl++, 0xDA380003, (u32)mtx);
                    GBI(g_game_state.gdl++, 0x01004008, (u32)vtx);
                    GBI(g_game_state.gdl++, 0x07000204, 0x406);
                }
                e++;
                mtx++;
                vtx++;
            }
            i--;
        } while (i != 0);
    }
}

void shadow_set_slot_color(void *arg0, s32 arg1) {
    (*(s32 *)((s8 *)(arg0) + (0x18))) = (s32) ((*(u8 *)((s8 *)(arg0) + (0x1B))) | arg1);
}

void shadow_post_render_noop(void) {

}

void actor_scroll_part_tex_uv(Arg341f4 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    if (arg3 >= 0) {
        Sub341f4 *s = arg0->fC8;
        Ent341f4 *e = s->f4;
        s32 cnt = s->f0;
        for (;;) {
            cnt--;
            if (cnt == -1) {
                return;
            }
            if (e->f8->f8 == arg3) {
                s32 n = e->fE;
                Vtx341f4 *v = e->f0;
                while (--n != -1) {
                    v->f8 += arg1 << 8;
                    v->fA += arg2 << 8;
                    v++;
                }
            }
            e++;
        }
    }
}

void ik_update_head_look_at(Obj *arg0, s16 arg1) {
    extern GlobalC76B0_u20 g_game_state;
    extern void gte_rot_matrix_yxz(SVECTOR_u20 *, void *);

    SVECTOR_u20 sp10;
    VECTOR sp18;
    Obj *target;
    Part *p;
    s16 s2;
    s16 lim;
    s16 step;
    s16 *cur;

    if (arg0->f25C & 1) {
        return;
    }

    target = arg0->f254;
    {
        Part *tp;
        p = &arg0->f234[arg0->f25D];
        s2 = arg0->f234[0].u4C.s.rot.vy;
        tp = &target->f234[target->f25D];
        sp18 = tp->u4C.v;
    }

    if (arg0->f25C & 4) {
        s32 vx, vy;
        vy = arg0->f20E;
        sp18.vy = vy;
        vx = arg0->f20C;
        sp18.vx = vx;
        sp18.vz = arg0->f210;
        if ((u16)vy == 0x8000) {
            Obj *o = g_game_state.f19D38[vx];
            Part *tp = &o->f234[o->f25D];
            if (vx == 0x15) {
                tp = &arg0->f234[arg0->f25D];
            }
            sp18 = tp->u4C.v;
        }
    }

    ik_calc_aim_yaw_pitch(&p->u4C.v, &sp18, &sp10, arg1 + s2);

    if (arg0->f25C & 8) {
        sp10.vx = 0;
        sp10.vy = s2 + (arg0->f20E + arg1);
        sp10.vz = arg0->f210;
    }

    if (arg0->f25C & 0x40) {
        if (arg0->f210 == 0) {
            s16 tmp = arg1 - 0x80;
            arg0->f210 = 1;
            arg0->f20E = s2 + (p->f138 + tmp);
        }
        sp10.vy = arg0->f20E;
    }

    if (arg0->f25C & 2) {
        sp10.vy = s2 + (arg1 + p->u4C.s.rot.vy);
    }

    if (arg0->f25C & 0x10) {
        sp10.vz = p->u4C.s.rot.vz;
    }

    if (arg0 == target && !(arg0->f25C & 0x80)) {
        sp10.vy = s2 + (arg1 + p->u4C.s.rot.vy);
        sp10.vz = p->u4C.s.rot.vz;
    }

    step = p->f134;
    lim = p->f138;
    if (arg0->f25C & 0x80) {
        step = p->f13C;
    }

    {
        s32 diff = sp10.vy - arg1 - s2;
        if (((diff + lim) & 0xFFF) > (lim * 2)) {
            if (diff & 0x800) {
                sp10.vy = (arg1 + s2) - lim;
            } else {
                sp10.vy = lim + (arg1 + s2);
            }
        }
    }

    cur = &p->f130;
    {
        s16 d = ((sp10.vy - (p->f130 + (s2 + (arg1 + p->u4C.s.rot.vy)))) + step) & 0xFFF;
        p->f130 -= step;
        if (!(d & 0x800)) {
            p->f130 += (u16)(step << 1);
        }
        if (d < (step * 2)) {
            p->f130 = sp10.vy - (s2 + (arg1 + p->u4C.s.rot.vy));
            if (arg0->f25C & 0x40) {
                s32 t, u, r;
                arg0->f20C--;
                if (arg0->f20C == 0) {
                    arg0->f25C = 0x12;
                }
                t = arg1 + 0x80;
                u = arg0->f20E - t;
                r = s2 - u;
                arg0->f20E = s2 + (arg1 + r);
            }
        }
    }
    p->u4C.s.rot.vy += *cur;

    if (arg0->f25C & 0x20) {
        if (arg0->f210 == 0) {
            arg0->f210 = 1;
            arg0->f20E = p->f13A;
        }
        sp10.vz = arg0->f20E;
    }

    step = p->f136;
    lim = p->f13A;
    if (arg0->f25C & 0x80) {
        step = p->f13D;
    }

    if (((sp10.vz + lim) & 0xFFF) > (lim * 2)) {
        if (sp10.vz & 0x800) {
            sp10.vz = -lim;
        } else {
            sp10.vz = lim;
        }
    }

    cur = &p->f132;
    {
        s16 d = ((sp10.vz - (p->u4C.s.rot.vz + p->f132)) + step) & 0xFFF;
        p->f132 -= step;
        if (!(d & 0x800)) {
            p->f132 += (u16)(step << 1);
        }
        if (d < (step * 2)) {
            p->f132 = sp10.vz - p->u4C.s.rot.vz;
            if (arg0->f25C & 0x20) {
                if (sp10.vz != 0) {
                    arg0->f20C--;
                    if (arg0->f20C == 0) {
                        arg0->f25C = 0x12;
                    }
                    arg0->f20E = 0;
                }
                if ((arg0->f25C & 0x20) && sp10.vz == 0) {
                    arg0->f20E = p->f13A;
                }
            }
        }
    }

    p->u4C.s.rot.vz += *cur;
    gte_rot_matrix_yxz(&p->u4C.s.rot, p->f08);
    p->u4C.s.rot.vy -= p->f130;
    p->u4C.s.rot.vz -= *cur;
}

#define PART_F5A(p) (*(u16 *)((u8 *)(p) + 0x5A))
#define PART_F58(p) ((void *)((u8 *)(p) + 0x58))
#define PART_S16B(p) (*(S16B *)((u8 *)(p) + 0x4C))
void ik_update_head_yaw_only(Obj_u21 *arg0, s16 arg1) {
    extern void gte_rot_matrix_yxz(void *, void *);

    SVEC sp10;
    S16B sp18;
    Obj_u21 *other;
    Part_u21 *base;
    Part_u21 *p;
    Part_u21 *op;
    s16 base_y;
    s16 sum_y;
    u16 spd;
    s16 lim;
    s32 diff;
    u16 cur;
    s16 next_cur;
    s16 delta;
    s32 delta_mod;

    if (arg0->f25C & 1) {
        return;
    }
    base = arg0->f234;
    p = &base[arg0->f25D];
    other = arg0->f250;
    base_y = PART_F5A(base);
    sum_y = arg1 + base_y;
    op = &other->f234[other->f25D];
    sp18 = PART_S16B(op);
    ik_calc_aim_yaw_pitch(&p->f4C, &sp18, &sp10, sum_y);
    if (arg0->f25C & 2) {
        sp10.y = base_y + (arg1 + PART_F5A(p));
    }
    if (arg0 == other) {
        s16 y = base_y + (arg1 + PART_F5A(p));
        sp10.z = 0;
        sp10.y = y;
    }
    spd = p->f134;
    lim = p->f138;
    if (arg0->f25C & 0x80) {
        spd = p->f13C;
    }
    diff = (sp10.y - arg1) - base_y;
    if (((diff + lim) & 0xFFF) > lim * 2) {
        if (diff & 0x800) {
            sp10.y = sum_y - lim;
        } else {
            sp10.y = lim + sum_y;
        }
    }
    {
        u16 py = PART_F5A(p);
        cur = p->f130;
        next_cur = cur - spd;
        delta = spd + (sp10.y - (cur + (base_y + (arg1 + py))));
        delta_mod = delta & 0xFFF;
        p->f130 = next_cur;
        if (!(delta & 0x800)) {
            p->f130 = next_cur + spd * 2;
        }
        if (delta_mod < ((s16)spd * 2)) {
            p->f130 = sp10.y - (base_y + (arg1 + PART_F5A(p)));
        }
    }
    PART_F5A(p) += p->f130;
    gte_rot_matrix_yxz(PART_F58(p), p->f08);
    PART_F5A(p) -= p->f130;
}

void ik_calc_head_yaw_offset(Obj_u22_2 *arg0, s16 arg1, u16 *arg2) {

    SVEC sp10;
    S16B sp18;
    Obj_u22_2 *other;
    Part_u22 *base;
    Part_u22 *p;
    Part_u22 *op;
    s16 base_y;
    u16 spd;
    s16 lim;
    s32 diff;
    u16 cur;
    s16 next_cur;
    s16 delta;
    s32 delta_mod;
    u32 idx;

    if (arg0->f25C & 1) {
        return;
    }
    other = arg0->f250;
    idx = arg0->f25D;
    base = arg0->f234;
    base_y = PART_F5A(base);
    op = &other->f234[other->f25D];
    p = &base[idx];
    sp18 = PART_S16B(op);
    ik_calc_aim_yaw_pitch(&p->f4C, &sp18, &sp10, (s16)(arg1 + base_y));
    if (arg0->f25C & 2) {
        sp10.y = base_y + (arg1 + PART_F5A(p));
    }
    if (arg0 == other) {
        s16 y = base_y + (arg1 + PART_F5A(p));
        sp10.z = 0;
        sp10.y = y;
    }
    spd = p->f134;
    lim = p->f138;
    if (arg0->f25C & 0x80) {
        spd = p->f13C;
    }
    diff = (sp10.y - arg1) - base_y;
    if (((diff + lim) & 0xFFF) > lim * 2) {
        if (diff & 0x800) {
            sp10.y = (arg1 + base_y) - lim;
        } else {
            sp10.y = lim + (arg1 + base_y);
        }
    }
    {
        u16 py = PART_F5A(p);
        cur = p->f130;
        next_cur = cur - spd;
        delta = spd + (sp10.y - (cur + (base_y + (arg1 + py))));
        delta_mod = delta & 0xFFF;
        p->f130 = next_cur;
        if (!(delta & 0x800)) {
            p->f130 = next_cur + spd * 2;
        }
        if (delta_mod < ((s16)spd * 2)) {
            p->f130 = sp10.y - (base_y + (arg1 + PART_F5A(p)));
        }
    }
    *arg2 = p->f130;
}

void ik_calc_aim_yaw_pitch(void *a0, void *a1, void *a2, s16 arg3) {
    extern s32 gte_sqrt_u32(s32);

    VECTOR_u2_2 *arg0 = a0;
    VECTOR_u2_2 *arg1 = a1;
    SVECTOR *arg2 = a2;
    s32 dx = arg1->vx - arg0->vx;
    s32 dz = arg1->vz - arg0->vz;
    s32 dy = arg0->vy - arg1->vy;
    s32 dist = gte_sqrt_u32(dx * dx + dz * dz);

    if (dz != 0) {
        u32 m = dz & 0x80000000;
        s32 b = (m == 0);
        arg2->vy = (b << 11) + 0x400;
    }
    if (dx != 0) {
        s32 a = 0x1000 - gte_ratan((dz << 12) / dx);
        arg2->vy = (a - (((u32)dx >> 20) & 0x800)) & 0xFFF;
    }
    if (dy != 0) {
        u32 m = dy & 0x80000000;
        s32 b = (m == 0);
        arg2->vz = (b << 11) + 0xC00;
    }
    if (dist != 0) {
        arg2->vz = (0x1000 - gte_ratan((dy << 12) / dist)) & 0xFFF;
    }
}

void ik_update_ponytail_part9(Arg34d3c *arg0) {
    extern void gte_rot_matrix_yxz(s16 *, s32 *);
    extern void gte_comp_matrix_asm(s32 *, s32 *, s32 *);

    Stack34d3c st;
    Part34d3c *p;
    Part34d3c *p1;
    s16 ang;

    p = arg0->f234;
    gte_rot_matrix_yxz(&arg0->f64, arg0->f14);
    p1 = p;
    p += 9;
    gte_comp_matrix_asm(arg0->f14, p1->f08, st.mat);
    ang = arg0->f66 + p1->f5a;
    p1->f5c &= 0xFFF;
    ik_step_pendulum_spring(p, st.mat, 0x190, 0, 0x28, 4, 0, 0x190, 0, 0x18, 4, 0, ang);
}

void ik_step_hair_chain_segment(Obj34e0c *arg0, s32 arg1, s16 arg2) {
    extern void gte_rot_matrix_zyx(SVECTOR *, MATRIX *);
    extern void gte_rot_matrix_y(s32, MATRIX *);
    extern void gte_apply_matrix_asm(MATRIX *, SVECTOR *, VECTOR_u1 *);
    extern MATRIX k_gte_identity_mtx;

    VECTOR_u1 pad_v;
    VECTOR_u1 v0;
    SVECTOR sv0;
    SVECTOR pad_sv;
    MATRIX mat;
    SVECTOR sv1;
    VECTOR_u1 v1;
    SVECTOR sv2;
    VECTOR_u1 v2;
    Table34e0c *tbl;
    Part34e0c *parts;
    Part34e0c *cur;
    Part34e0c *prev;
    MATRIX *m_cur;
    MATRIX *m_prev;
    s32 *t_cur;
    u16 base_rot;
    s32 ang;

    tbl = k_ik_hair_chain_tables[arg1];
    parts = arg0->parts;
    cur = &parts[arg1 + 15];
    if (tbl->f0C == 0) {
        prev = &parts[8];
        base_rot = parts[0].rot.vz + prev->rot.vz;
    } else {
        prev = &parts[arg1 + 14];
        base_rot = prev->rot.vz;
    }

    m_cur = &cur->mat;
    m_prev = &prev->mat;
    sv1.vx = tbl->f00 * 16;
    sv1.vy = tbl->f02 * 16;
    sv1.vz = 0;
    gte_apply_matrix_asm(m_cur, &sv1, &v1);
    t_cur = cur->mat.t;
    v1.vx = (v1.vx >> 4) + t_cur[0];
    v1.vy = (v1.vy >> 4) + t_cur[1];
    v1.vz = (v1.vz >> 4) + t_cur[2];

    sv0.vx = (u16)cur->f1C * 16;
    sv0.vy = (u16)cur->f20 * 16;
    sv0.vz = (u16)cur->f24 * 16;
    gte_apply_matrix_asm(m_prev, &sv0, &v0);
    t_cur[0] = v0.vx = (v0.vx >> 4) + m_prev->t[0];
    t_cur[1] = v0.vy = (v0.vy >> 4) + m_prev->t[1];
    t_cur[2] = v0.vz = (v0.vz >> 4) + m_prev->t[2];

    sv2.vx = ((u16)v1.vx - (u16)v0.vx) * 16;
    sv2.vy = ((u16)v1.vy - (u16)v0.vy) * 16;
    sv2.vz = ((u16)v1.vz - (u16)v0.vz) * 16;
    mat = k_gte_identity_mtx;
    gte_rot_matrix_y(-arg2, &mat);
    gte_apply_matrix_asm(&mat, &sv2, &v2);

    {
        s32 tmp = (s32)(fmath_atan2f((f32)v2.vy, (f32)v2.vx) * 651.89862060546875f);
        ang = ((tbl->f04 + (s16)base_rot) - tmp) & 0xFFF;
    }
    if (ang > 0x800) {
        ang -= 0x1000;
    }
    if (ang > tbl->f06) {
        ang = tbl->f06;
    }
    if (ang < tbl->f08) {
        ang = tbl->f08;
    }
    cur->rot.vz = (base_rot - ang) + (ang >> 4);
    cur->rot.vx = 0;
    cur->rot.vy = arg2;
    gte_rot_matrix_zyx(&cur->rot, m_cur);
}

void ik_update_hair_chain_all(Arg350e8 *arg0) {
    extern void gte_rot_matrix_yxz(s16 *, s32 *);
    extern void gte_comp_matrix_asm(s32 *, s32 *, s32 *);

    Stack350e8 st;
    Part350e8 *p1;
    Part350e8 *p2;
    s16 ang;

    p1 = arg0->f234;
    p2 = (Part350e8 *)((u8 *)p1 + (0xBC0 | (((u32)p1 << 1) & 1U)));
    if (!(arg0->f00 & 0x40000)) {
        gte_rot_matrix_yxz(&arg0->f64, arg0->f14);
    }
    gte_comp_matrix_asm(arg0->f14, p1->f08, st.mat);
    do {
        gte_comp_matrix_asm(st.mat, p2->f08, p2->f38);
    } while (0);
    ang = p2->f5a + (arg0->f66 + p1->f5a);
    p1->f5c &= 0xFFF;
    if (!(arg0->f25c & 1)) {
        ang += p2->f130;
    }
    ik_step_hair_chain_segment(arg0, 0, ang);
    ik_step_hair_chain_segment(arg0, 1, ang);
    ik_step_hair_chain_segment(arg0, 2, ang);
    ik_step_hair_chain_segment(arg0, 3, ang);
}

void ik_update_coat_tail_part(Arg_351e8 *arg0) {
    extern void gte_rot_matrix_yxz(void *, void *);
    extern void gte_comp_matrix_asm(void *, void *, void *);

    u8 pad[128];
    u8 *s1;
    Sub_351e8 *s2;
    u8 *s0;
    s16 ang;

    s2 = arg0->f234;
    s1 = (u8 *)s2;
    s1 += 0x1608;
    if (!(arg0->flags & 0x40000)) {
        gte_rot_matrix_yxz(&arg0->f64, arg0->f14);
    }
    s0 = s2->f38;
    gte_comp_matrix_asm(arg0->f14, s2->f8, s0);
    ang = arg0->f66 + s2->f5A;
    s2->f5C &= 0xFFF;
    ik_step_pendulum_spring(s1, s0, 400, 100, 48, 4, 0, 50, 0, 48, 6, 0, ang);
}

void ik_step_pendulum_spring(Actor352C4 *arg0, MATRIX_u2 *arg1, s16 arg2, s16 arg3, s16 arg4, s16 arg5, s16 arg6, s16 arg7, s16 arg8, s16 arg9, s16 arg10, s16 arg11, s16 arg12) {
    extern void gte_rot_matrix_z(s32, MATRIX_u2 *);

    extern void gte_rot_matrix_zyx(SVECTOR_u2 *, MATRIX_u2 *);
    extern void gte_rot_matrix_y(s32, MATRIX_u2 *);
    extern void gte_apply_matrix_asm(MATRIX_u2 *, SVECTOR_u2 *, VECTOR_u2 *);

    extern void gte_comp_matrix_asm(void *, void *, void *);
    extern Sys352C4 g_game_state;
    extern MATRIX_u2 k_gte_identity_mtx;

    MATRIX_u2 m1;
    SVECTOR_u2 sv;
    VECTOR_u2 v1;
    VECTOR_u2 v2;
    VECTOR_u2 v3;
    MATRIX_u2 m2;
    MATRIX_u2 m3;
    MATRIX_u2 *mat;
    s16 d;
    u8 *base;
    s16 ang1;
    s16 ang2;
    s32 tmp;

    sv.u.xy = (s32)((u16)arg0->rot.u.s.x + arg0->f132) << 16;
    sv.z = (u16)arg0->rot.z + arg0->f130;
    gte_rot_matrix_zyx(&sv, &m1);
    gte_rot_matrix_y(arg0->rot.u.s.y, &m1);
    mat = &arg0->mat;
    sv.u.xy = (u16)arg2;
    sv.z = 0;
    gte_apply_matrix_asm(&m1, &sv, &v1);
    d = arg7 - arg2;
    v1.x += mat->tx;
    v2.x = v1.x + ((d * m1.m[0][1]) >> 12);
    v1.y += mat->ty;
    v2.y = v1.y + arg8 + ((d * m1.m[1][1]) >> 12);
    v1.y += arg3;
    v1.z += mat->tz;
    v2.z = v1.z + ((d * m1.m[2][1]) >> 12);
    sv.u.s.y = arg7;
    base = g_game_state.f19CB4;
    gte_comp_matrix_asm(&g_player_world_mtx, base + 8, &m2);
    gte_comp_matrix_asm(&m2, base + 0xBC8, base + 0xBF8);
    m2 = k_gte_identity_mtx;
    m2.tx = v1.x;
    m2.ty = v1.y;
    m2.tz = v1.z;
    mirror_calc_rel_matrix(base + 0xBF8, &m2, &m3);
    sv.u.s.x = arg0->f1E * 16;
    sv.u.s.y = arg0->f22 * 16;
    sv.z = arg0->f26 * 16;
    gte_apply_matrix_asm(arg1, &sv, &v3);
    mat->tx = (v3.x >> 4) + arg1->tx;
    mat->ty = (v3.y >> 4) + arg1->ty;
    mat->tz = (v3.z >> 4) + arg1->tz;
    m1 = k_gte_identity_mtx;
    gte_rot_matrix_y(-arg0->rot.u.s.y, &m1);
    sv.u.s.x = ((u16)mat->tx - (u16)v1.x) * 4;
    sv.u.s.y = ((u16)mat->ty - (u16)v1.y) * 4;
    sv.z = ((u16)mat->tz - (u16)v1.z) * 4;
    gte_apply_matrix_asm(&m1, &sv, &v3);
    ang1 = ik_atan2_pitch(v3.x, v3.y);
    sv.u.s.x = ((u16)mat->tx - (u16)v2.x) * 4;
    sv.u.s.x = ((u16)mat->ty - (u16)v2.y) * 4;
    sv.z = ((u16)mat->tz - (u16)v2.z) * 4;
    gte_rot_matrix_z(-(arg0->rot.z + (s16)arg0->f130), &m1);
    gte_apply_matrix_asm(&m1, &sv, &v3);
    ang2 = ik_atan2_roll(v3.z * -1, v3.y);
    {
        s32 s = gte_rsin(ang1 - arg6);
        s32 q = (s16)arg0->f130 / arg5;
        s32 d1 = (arg4 * s) >> 12;
        tmp = arg0->f130 - q - d1;
    }
    arg0->f130 = tmp & 0xFFF;
    if (tmp & 0x800) {
        arg0->f130 -= 0x1000;
    }
    tmp = (arg0->f132 - ((s16)arg0->f132 / arg10)) - ((arg9 * gte_rsin(ang2 - arg11)) >> 12);
    arg0->f132 = tmp & 0xFFF;
    if (tmp & 0x800) {
        arg0->f132 -= 0x1000;
    }
    arg0->rot.z = ang1;
    arg0->rot.u.xy = (s32)ang2 << 16;
    m1 = k_gte_identity_mtx;
    gte_rot_matrix_zyx(&arg0->rot, mat);
    arg0->rot.u.s.y = arg12;
    gte_rot_matrix_y(arg12, mat);
}

s16 ik_atan2_pitch(s16 arg0, s16 arg1) {
    s32 x = arg0;
    s32 bit = x & 0x80000000;
    s32 is_pos = (bit == 0);
    s32 ret = (is_pos << 11) + 0xC00;
    s32 y = -arg1;

    if (y != 0) {
        s32 v = gte_ratan((x << 12) / y);
        if (y < 0) {
            if (((u32)y << 1) & 1U) {
                v = 1;
            }
            ret = v + 0x800;
        } else {
            if (((u32)y << 2) & 1U) {
                v = 2;
            }
            ret = v;
        }
        if (((u32)y << 3) & 1U) {
            ret += v;
        }
    }
    return ret;
}

static inline s32 sext16(s32 a) { return (s16)a; }

s16 ik_atan2_roll(s16 arg0, s16 arg1) {
    s32 x = arg0;
    s32 t = (((u32)x & (0x80000000U | (((u32)x << 1) & 1U))) == 0);
    s16 r = (t << 11) | 0x400;
    s32 s0 = -arg1;
    if (s0 != 0) {
        s32 v = gte_ratan((x << 12) / s0);
        r = v;
        if (s0 < 0) {
            r = -sext16(v);
        }
    }
    return r;
}

void actor_load_room_event_anim(void) {
    extern S_800c76b0_u2 g_game_state;

    u16 **tbl;

    if (g_game_state.f19A5C < 0) {
        tbl = k_actor_room_event_anim_scen_b;
    } else {
        tbl = k_actor_room_event_anim_scen_a;
    }
    if (tbl[g_game_state.f215F8][g_game_state.f215FA] != 0xFFFF) {
        g_game_state.f1827C->f60 = g_game_state.f18284;
        g_game_state.f18284 = rom_load_paired_bundle(tbl[g_game_state.f215F8][g_game_state.f215FA], g_game_state.f18284);
    }
}

void actor_bind_room_event_anim(void) {
    extern S_800c76b0_u6 g_game_state;

    u8 *base = g_game_state.f1827C->f60;

    if (base != NULL) {
        Pair8 *tbl = (Pair8 *)(base + *(s32 *)base);
        u8 cnt = base[7];
        u8 idx = 0;
        do {
            u32 *entry = (u32 *)(base + tbl->a);
            u32 mask = *entry;

            if (g_game_state.f19A5C & 0x02000000) {
                if (mask & 0x80000000U) {
                    g_game_state.f19CAC = entry + 1;
                    g_game_state.f19CB0 = base + tbl->b;
                }
            } else {
                if (mask & 1) {
                    g_game_state.f19CAC = entry + 1;
                    g_game_state.f19CB0 = base + tbl->b;
                }
            }
            mask >>= 1;
            while (mask != 0) {
                if (mask & 1) {
                    if (g_game_state.f19D38[idx + 1]->flags & 1) {
                        g_game_state.f19D38[idx + 1]->f22C = entry + 1;
                        g_game_state.f19D38[idx + 1]->f230 = base + tbl->b;
                    }
                }
                mask >>= 1;
                idx++;
            }
            tbl++;
            idx = 0;
        } while (--cnt != 0);
    }
}

void actor_set_defeated_flag(S35b84Arg *arg0) {
    extern S35b84Glob g_game_state;

    if (g_game_state.f215f8 >= 3) {
        bitflag_set(&g_enemy_defeated_flags_b, arg0->f26a);
    } else if (g_game_state.f19a5c & 0x02000000) {
        bitflag_set(&g_enemy_defeated_flags_b, arg0->f26a);
    } else {
        bitflag_set(&g_enemy_defeated_flags_a, arg0->f26a);
    }
}

s32 skin_init_torso_limb_joints(s32 arg0, s32 arg1) {
    return skin_alloc_joint_blend_bufs(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))), (s32) &k_skin_joint_pelvis_l_leg, skin_alloc_joint_blend_bufs(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))), (s32) &k_skin_joint_pelvis_r_leg, skin_alloc_joint_blend_bufs(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))), (s32) &k_skin_joint_torso_l_arm, skin_alloc_joint_blend_bufs(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))), (s32) &k_skin_joint_torso_r_arm, skin_alloc_joint_blend_bufs(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))), (s32) &k_skin_joint_pelvis_torso, arg1)))));
}

void skin_update_and_draw_torso(void *arg0) {
    extern s32 gte_rot_matrix_yxz();
    extern s32 gte_comp_matrix_asm();

    u8 pad[32];
    s32 temp_s0;
    s32 temp_s1;
    s32 temp_s1_2;
    s32 temp_s3;

    temp_s1 = (unsigned char *)(arg0) + 0x14;
    temp_s0 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    gte_rot_matrix_yxz((unsigned char *)(arg0) + 0x64, temp_s1);
    temp_s3 = temp_s0 + 0x38;
    gte_comp_matrix_asm(temp_s1, temp_s0 + 8, temp_s3);
    temp_s1_2 = temp_s0 + 0x1B0;
    gte_comp_matrix_asm(temp_s3, temp_s0 + 0x180, temp_s1_2);
    gte_comp_matrix_asm(temp_s1_2, temp_s0 + 0x2F8, temp_s0 + 0x328);
    gte_comp_matrix_asm(temp_s1_2, temp_s0 + 0x760, temp_s0 + 0x790);
    gte_comp_matrix_asm(temp_s3, temp_s0 + 0xD40, temp_s0 + 0xD70);
    gte_comp_matrix_asm(temp_s3, temp_s0 + 0x11A8, temp_s0 + 0x11D8);
    skin_blend_joint_vertices(arg0, temp_s0, &k_skin_joint_pelvis_torso);
    skin_blend_joint_vertices(arg0, temp_s0, &k_skin_joint_torso_r_arm);
    skin_blend_joint_vertices(arg0, temp_s0, &k_skin_joint_torso_l_arm);
    skin_blend_joint_vertices(arg0, temp_s0, &k_skin_joint_pelvis_r_leg);
    skin_blend_joint_vertices(arg0, temp_s0, &k_skin_joint_pelvis_l_leg);
    skin_submit_root_part_dl(arg0);
}

void skin_init_single_joint_part(s32 arg0, s32 arg1) {
    skin_alloc_joint_blend_bufs(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))) + 0x2F0, (s32) &k_skin_joint_r_elbow, arg1);
}

void skin_update_and_draw_part(s32 arg0) {
    s32 temp_s0;

    temp_s0 = (*(s32 *)((s8 *)(arg0) + (0x234))) + 0x2F0;
    skin_blend_joint_vertices(arg0, temp_s0, (s32) &k_skin_joint_r_elbow);
    skin_submit_scaled_part_dl(arg0, temp_s0);
}

s32 skin_init_passthrough(s32 arg0, s32 arg1) {
    return arg1;
}

void skin_draw_with_mirror_check(Obj35e3c *arg0) {
    extern S_c76b0 g_game_state;

    void *p = arg0->f234;

    skin_blend_joint_vertices(arg0, p, &k_skin_joint_mirror_torso);
    skin_submit_scaled_part_dl(arg0, p);
    if ((g_game_state.f19A5C & 0x10000) &&
        (g_game_state.f19A41 == 2 || mirror_is_point_visible(g_game_state.f1827C->f24 + (g_game_state.f215FC << 5), g_game_state.f19A41, arg0->f28))) {
        MATRIX_u13 saved;
        void *old_p;

        mirror_clone_actor_parts(arg0);
        old_p = arg0->f234;
        arg0->f234 = arg0->f240;
        skin_blend_joint_vertices(arg0, p, &k_skin_joint_mirror_torso);
        saved = g_cam_view_mtx;
        g_cam_view_mtx = g_cam_mirror_view_mtx;
        skin_submit_scaled_part_dl(arg0, arg0->f234);
        g_cam_view_mtx = saved;
        arg0->f234 = old_p;
    }
}

Vec16_36008 *skin_alloc_joint_blend_bufs(s32 arg0, Obj36008 *arg1, Dst36008 *arg2, Vec16_36008 *arg3) {
    VtxSrc36008 *sp[8];
    u32 cnt;
    Model36008 *mdl;
    Part36008 *p;
    u32 i;
    s32 *p1;
    s32 *p2;
    Vec16_36008 *dst;
    Vec16_36008 *off;
    u16 *idxp;

    cnt = arg2->count;
    arg2->f04 = arg3;
    arg3 += cnt;
    arg2->f08 = arg3;
    arg3 += cnt;
    arg2->f1C = arg3;
    arg3 += cnt;
    arg2->f20 = arg3;
    arg3 += cnt;
    mdl = arg1->model;
    if (mdl->morph != NULL) {
        p1 = mdl->morph;
        p2 = p1;
        p = mdl->parts;
        for (i = 0; i < mdl->count; i++) {
            sp[i] = p->verts;
            p++;
        }
        for (; i < 8; i++) {
            sp[i] = NULL;
        }
        i = *p2++;
        dst = arg3;
        off = &arg2->f14;
        idxp = arg2->f34;
        arg2->f0C = arg3;
        p1 = (s32 *)((u8 *)p1 + ((i * 4) + 4));
        i = cnt;
        arg3 += i;
        do {
            Pair16_36008 *e2 = (Pair16_36008 *)((u32)(((Pair16_36008 *)p2)[*idxp].f02 * 4) + (u32)p1);
            VtxSrc36008 *v = &sp[e2->f00][e2->f02];
            idxp += 2;
            dst->x = v->f00 + off->x;
            dst->y = v->f02 + off->y;
            dst->z = v->f04 + off->z;
            dst++;
        } while (--i != 0);

        i = cnt;
        dst = arg3;
        off = &arg2->f2C;
        arg2->f24 = arg3;
        arg3 += i;
        idxp = arg2->f34;
        do {
            Pair16_36008 *e2 = (Pair16_36008 *)((u32)(((Pair16_36008 *)p2)[*idxp].f02 * 4) + (u32)p1);
            VtxSrc36008 *v = &sp[e2->f00][e2->f02];
            idxp += 2;
            dst->x = v->f00 + off->x;
            dst->y = v->f02 + off->y;
            dst->z = v->f04 + off->z;
            dst++;
        } while (--i != 0);

        i = cnt;
        dst = arg3;
        arg2->f10 = arg3;
        arg3 += i;
        idxp = arg2->f34;
        do {
            Pair16_36008 *e2 = (Pair16_36008 *)((u32)(((Pair16_36008 *)p2)[*idxp].f02 * 4) + (u32)p1);
            VtxSrc36008 *v = &sp[e2->f00][e2->f02];
            idxp += 2;
            dst->x = off->x + (v->f0C * 256);
            dst->y = off->y + (v->f0D * 256);
            dst->z = off->z + (v->f0E * 256);
            dst++;
        } while (--i != 0);
    }
    return arg3;
}

void skin_blend_joint_vertices(Arg36_0 *arg0, Arg36_1 *arg1, Arg36_2 *arg2) {
    extern void gte_apply_matrix_sv_asm(void *, void *, void *);

    u8 *bufs[8];
    SVec3 pos0;
    SVec3 norm0;
    SVec3 pos1;
    SVec3 norm1;
    u32 *base;
    u8 *src0;
    ModelInfo *info;
    u32 *hdr;
    u32 i;

    info = arg1->info;
    if (info->hdr != NULL) {
        u32 *src_ptrs = info->ptrs;
        base = info->hdr;
        hdr = info->hdr;
        i = 0;
        if (info->count != 0) {
            do {
                bufs[i] = (u8 *)*src_ptrs;
                src_ptrs += 4;
                i++;
            } while (i < info->count);
        }
        if (((u32)i << 1) & 1U) { *base = (i ^ 5) + (i ^ 7) + (i ^ 9) + (i ^ 11) + (i ^ 13) + (i ^ 15) + (i ^ 17) + (i ^ 19) + (i ^ 21) + (i ^ 23) + (i ^ 25) + (i ^ 27) + (i ^ 29) + (i ^ 31) + (i ^ 33) + (i ^ 35); }
        while (i < 8) {
            bufs[i] = NULL;
            i++;
        }
        {
            BlendEntry *ent;
            u8 *src2;
            u8 *src1;
            Mat36 *m0;
            Mat36 *m1;
            u8 *parts;
            s16 p1x;
            s16 m1tx;

            i = *hdr++;
            ent = (BlendEntry *)arg2->f34;
            src0 = arg2->fC;
            src2 = arg2->f24;
            src1 = arg2->f10;
            base = (u32 *)((u8 *)base + (i * 4 + 4));
            parts = arg0->parts;
            m0 = (Mat36 *)(parts + arg2->f0 * 0x178 + 0x38);
            m1 = (Mat36 *)(parts + arg2->f1 * 0x178 + 0x38);
            i = arg2->f2;
            do {
                u16 w = ent->weight;
                u32 w32 = w;
                if (w32 != 0) {
                    gte_apply_matrix_sv_asm(m0, src0, &pos0);
                    gte_apply_matrix_sv_asm(m0, src1, &norm0);
                    pos0.x += m0->tx;
                    pos0.y += m0->ty;
                    pos0.z += m0->tz;
                }
                if (w32 == 0) {
                    gte_apply_matrix_sv_asm(m1, src2, &pos0);
                    gte_apply_matrix_sv_asm(m1, src1, &norm0);
                    pos0.x += m1->tx;
                    pos0.y += m1->ty;
                    pos0.z += m1->tz;
                } else if (w32 < 0x1000) {
                    s32 iw;
                    gte_apply_matrix_sv_asm(m1, src2, &pos1);
                    gte_apply_matrix_sv_asm(m1, src1, &norm1);
                    iw = (u16)(0x1000 - w);
                    p1x = pos1.x;
                    m1tx = m1->tx;
                    pos1.x = p1x + m1tx;
                    pos1.y += m1->ty;
                    pos1.z += m1->tz;
                    pos0.x = (pos0.x * (s32)w32 + pos1.x * iw) >> 12;
                    pos0.y = (pos0.y * (s32)w32 + pos1.y * iw) >> 12;
                    pos0.z = (pos0.z * (s32)w32 + pos1.z * iw) >> 12;
                    norm0.x = (norm0.x * (s32)w32 + norm1.x * iw) >> 12;
                    norm0.y = (norm0.y * (s32)w32 + norm1.y * iw) >> 12;
                    norm0.z = (norm0.z * (s32)w32 + norm1.z * iw) >> 12;
                }
            L_apply:
                {
                    u8 **bp = bufs;
                    VtxGrp *g = (VtxGrp *)((u32)(ent->grp_idx * 4) + (u32)hdr);
                    u16 n = g->count;
                    u16 *idxp = (u16 *)(base + g->off);
                L_inner:
                    if (n != 0) {
                        u16 bi;
                        u16 vi;
                        VtxOut *vo;
                        bi = *idxp++;
                        vi = *idxp;
                        vo = (VtxOut *)(*(u8 **)((u32)bp + ((u32)bi << 2)) + vi * 0x10);
                        vo->x = pos0.x;
                        vo->y = pos0.y;
                        vo->z = pos0.z;
                        idxp++;
                        vo->nx = (s8)((u16)norm0.x >> 8);
                        vo->ny = (s8)((u16)norm0.y >> 8);
                        vo->nz = (s8)((u16)norm0.z >> 8);
                        n--;
                        goto L_inner;
                    }
                }
                src1 += 8;
                src2 += 8;
                i--;
                ent++;
                src0 += 8;
            } while (i != 0);
            if (((u32)hdr << 1) & 1U) { u32 a = hdr[1]; p1x = ((s16 *)hdr)[6]; m1tx = ((s16 *)hdr)[4]; base[1] = a; base[2] = p1x; *base = (u32)hdr + m1tx; }
        }
    }
}

void skin_submit_root_part_dl(S36694Arg *arg0) {
    extern void gte_mtx_to_n64_mtx(void *, void *);
    extern s32 geom2d_point_in_quad(void *, s32);

    extern void gte_mul_matrix2_asm(void *, void *);
    extern void t64rq_enqueue_skinned_part(void *, void *, s32);
    extern S36694Glob g_game_state;
    extern s32 k_gte_identity_mtx;

    s32 sp10[16];
    u8 *sub = arg0->f234;

    camutil_noop_d(sub + 0x4C);
    gte_mul_matrix2_asm(&k_gte_identity_mtx, sp10);
    if (geom2d_point_in_quad(&arg0->f28, g_game_state.f18290) != 0) {
        if (!(arg0->f00 & 0x80000)) {
            gte_mtx_to_n64_mtx(&k_gte_identity_mtx, sub + 0xD0);
            t64rq_enqueue_skinned_part(sub, &arg0->f78, 0);
        }
    }
}

void skin_submit_scaled_part_dl(Arg0_36734 *arg0, Arg1_36734 *arg1) {
    extern void gte_mtx_to_n64_mtx(void *, void *);
    extern s32 geom2d_point_in_quad(void *, s32);

    extern void gte_mul_matrix2_asm(MATRIX_u17 *, void *);
    extern void gte_comp_matrix_asm(MATRIX_u17 *, MATRIX_u17 *, MATRIX_u17 *);
    extern void t64rq_enqueue_skinned_part(Arg1_36734 *, void *, s32);
    extern GlobalC76B0_u2 g_game_state;
    extern MATRIX_u17 k_gte_identity_mtx;

    u8 m0[0x40];
    MATRIX_u17 m1;
    MATRIX_u17 m2;
    MATRIX_u17 m3;
    u8 pad_b0[0x40];
    VECTOR_u17 v;

    if (arg1->flags & 1) {
        camutil_noop_d(&arg0->f234->f4C);
        gte_mul_matrix2_asm(&k_gte_identity_mtx, m0);

        if (arg1->flags & 0x400) {
            m1 = arg1->mat;
            v.vx = arg1->f124;
            v.vy = arg1->f126;
            v.vz = arg1->f128;
            gte_mtx_scale(&m1, &v);
            gte_mtx_transpose(&arg1->mat, &m2);
            m2.t[0] = 0;
            m2.t[1] = 0;
            m2.t[2] = 0;
            m3 = k_gte_identity_mtx;
            m3.t[0] = -m1.t[0];
            m3.t[1] = -m1.t[1];
            m3.t[2] = -m1.t[2];
            gte_comp_matrix_asm(&m2, &m3, &m2);
            gte_comp_matrix_asm(&m1, &m2, &m1);
            gte_mul_matrix2_asm(&m1, m0);
        }

        if (arg1->flags & 0x2000) {
            m1 = k_gte_identity_mtx;
            m1.t[0] = arg1->mat.t[0];
            m1.t[1] = arg1->mat.t[1];
            m1.t[2] = arg1->mat.t[2];
            v.vx = arg1->f124;
            v.vy = arg1->f126;
            v.vz = arg1->f128;
            gte_mtx_scale(&m1, &v);
            m2 = k_gte_identity_mtx;
            m2.t[0] = -m1.t[0];
            m2.t[1] = -m1.t[1];
            m2.t[2] = -m1.t[2];
            gte_comp_matrix_asm(&m1, &m2, &m1);
            gte_mul_matrix2_asm(&m1, m0);
        }

        if (geom2d_point_in_quad(&arg0->f28, g_game_state.f18290) != 0) {
            if (!(arg0->flags & 0x80000)) {
                gte_mtx_to_n64_mtx(m0, &arg1->fD0);
                t64rq_enqueue_skinned_part(arg1, &arg0->f78, 0);
            }
        }
    }
    (void)pad_b0;
}

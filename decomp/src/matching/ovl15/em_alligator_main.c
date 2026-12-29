/* Merged Pure-C TU: ovl15/ovl15_mod_01 (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
} VECTOR;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
} SVECTOR6;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x28C];
        void ***f28C;
        u8 pad290[0x17D0];
        u32 f1A60;
    } s18000;
} GameState;
typedef struct {
    u8 pad0[0x8D8];
    u8 f8D8[0x50];
    u8 f928[4];
    u16 f92C;
    u8 pad92E[0x122];
    u8 fA50[0x30];
    u8 fA80[0x14];
    VECTOR fA94;
    u8 fAA0[4];
    u16 fAA4;
} Parts15;
typedef struct {
    u32 f00;
    u8 f04;
    u8 pad05[8];
    u8 f0D;
    u8 pad0E[0x56];
    SVECTOR6 f64;
    u8 pad6A[6];
    void *f70;
    u8 pad74[0x130];
    s32 f1A4;
    u8 pad1A8[0x6C];
    u32 *f214;
    s32 f218;
    u8 pad21C[0x18];
    Parts15 *f234;
    u8 pad238[0x18];
    void *f250;
    u8 pad254[8];
    u8 f25C;
    s8 f25D;
    u8 pad25E[0x11];
    u8 f26F;
    u8 pad270[0x44];
    u16 f2B4;
    u8 pad2B6[6];
    u32 f2BC;
    u8 pad2C0[3];
    s8 f2C3;
    u16 f2C4;
    u16 f2C6;
    u8 f2C8;
    u8 pad2C9;
    u8 f2CA;
    u8 pad2CB[3];
    u8 f2CE;
    u8 f2CF;
    void (*f2D0)(void *);
    u8 f2D4;
} Work15;
typedef struct {
    u8 pad0[4];
    u32 f04_32;
} Work15Hdr;
typedef struct {
    u32 f00;
} OtherWork;
typedef struct {
    u8 pad0[0x2B8];
    OtherWork *enemies[1];
} PlayerArea;
typedef struct {
    u8 pad00[0x182E4];
    void (*f182E4)(void);
    u8 pad182E8[0x1754];
    u32 f19A3C;
    u8 pad19A40[0x264];
    s32 f19CA4;
    s32 f19CA8;
} GState;
typedef struct {
    u32 f00;
    u8 pad04[0x12C];
    s16 f130;
    s16 f132;
    s16 f134;
    s16 f136;
    s16 f138;
    s16 f13A;
    u8 pad13C[0x3C];
} Part;
typedef struct {
    u32 f00;
    s32 f04;
    u8 pad08[0x20];
    s32 f28;
    u8 pad2C[0x100];
    s16 f12C;
    s16 f12E;
    s16 f130;
    s16 f132;
    s16 f134;
    s16 f136;
    s16 f138;
    s16 f13A;
    u8 pad13C[0x10];
    s16 f14C;
    s16 f14E;
    s16 f150;
    s16 f152;
    s16 f154;
    s16 f156;
    s16 f158;
    s16 f15A;
    u8 pad15C[0x10];
    s16 f16C;
    s16 f16E;
    s16 f170;
    s16 f172;
    s16 f174;
    s16 f176;
    s16 f178;
    s16 f17A;
    u8 pad17C[0x10];
    s16 f18C;
    s16 f18E;
    s16 f190;
    s16 f192;
    s16 f194;
    s16 f196;
    s16 f198;
    s16 f19A;
    u8 pad19C[0x4C];
    s32 f1E8;
    u8 pad1EC[6];
    s16 f1F2;
    u8 pad1F4[0x14];
    u8 f208[0x1C];
    s32 f224;
    s32 f228;
    u8 pad22C[8];
    Part *f234;
    u8 pad238[0x1C];
    s32 *f254;
    u8 pad258[4];
    s8 f25C;
    s8 f25D;
    u8 pad25E[6];
    s16 f264;
    u8 pad266[2];
    s16 f268;
    u8 pad26A[2];
    s16 f26C;
    u8 pad26E[2];
    s16 f270;
    u8 pad272[0x12];
    s32 f284;
    u8 pad288[2];
    s16 f28A;
    u8 pad28C[0x28];
    s16 f2B4;
    s8 f2B6;
    u8 pad2B7[1];
    s16 f2B8;
    s16 f2BA;
    s32 f2BC;
    s8 f2C0;
    s8 f2C1;
    s8 f2C2;
    s8 f2C3;
    s16 f2C4;
    s16 f2C6;
    s8 f2C8;
    s8 f2C9;
    s8 f2CA;
    s8 f2CB;
    s8 f2CC;
    s8 f2CD;
    u8 pad2CE[1];
    s8 f2CF;
    s32 f2D0;
    s8 f2D4;
} Work;
typedef struct {
    u8 pad00[4];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f04;
    u8 pad08[0x28];
    s32 f30;
    u8 pad34[0x32];
    u16 f66;
    u8 pad68[0x181];
    u8 f1E9;
    u8 pad1EA[0x86];
    s16 f270;
    u8 pad272[0x42];
    u16 f2B4;
    u8 pad2B6[0x1E];
    s8 f2D4;
} Work_u4;
typedef struct {
    u8 pad00[0x19A5C];
    u32 f19A5C;
} GState_u4;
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
    s32 f2C;
    s32 f30;
    u8 pad34[0x1D8];
    s16 f20C;
    s16 f20E;
    s16 f210;
    u8 pad212[0x4A];
    u8 f25C;
    u8 pad25D[0x2F];
    u32 f28C;
    u8 pad290[0x24];
    u16 f2B4;
    u8 f2B6;
    u8 pad2B7;
    s16 f2B8;
    s16 f2BA;
    u8 pad2BC[6];
    u8 f2C2;
    u8 pad2C3[5];
    u8 f2C8;
    u8 pad2C9[0xB];
    u8 f2D4;
} Work_u5;
typedef struct {
    u8 pad00[0x1A5E0];
    s32 f1A5E0;
} GState_u5;
typedef struct {
    u8 pad[0x1A5E0];
    s32 f1A5E0;
} S_800c76b0;
typedef struct {
    u32 f00;
    union {
        s32 w;
        struct {
            u16 h0, h2;
        } h;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f04;
    u8 pad08[0x20];
    s32 f28;
    u8 pad2C[0x3A];
    u16 f66;
    u8 pad68[0x180];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f1E8;
    u8 pad1EC[0x38];
    s32 f224;
    s32 f228;
    u8 pad22C[0x88];
    u16 f2B4;
    u8 pad2B6[0xA];
    s8 f2C0;
    u8 pad2C1[3];
    s16 f2C4;
    s16 f2C6;
} Work_u12;
typedef struct {
    u8 pad00[0x19A3C];
    u32 f19A3C;
    u8 pad19A40[0x1C];
    u32 f19A5C;
    u8 pad19A60[0x20];
    u32 f19A80;
    s8 f19A84;
    s8 f19A85;
    u8 pad19A86[0x22];
    s32 f19AA8;
    s32 f19AAC;
    s32 f19AB0;
    u8 pad19AB4[0x32];
    u16 f19AE6;
    u8 pad19AE8[0x19C72 - 0x19AE8];
    s16 f19C72;
    s16 f19C74;
    u8 pad19C76[0x2E];
    s32 f19CA4;
    s32 f19CA8;
    u8 pad19CAC[0x24];
    Work_u12 *f19CD0;
    u8 pad19CD4[0x1B];
    u8 f19CEF;
    u8 pad19CF0[0x1A5B0 - 0x19CF0];
    s32 f1A5B0;
} GState_u12;
typedef struct {
    u8 pad[0x19C72];
    s16 unk19C72;
} S_800c76b0_u18;
typedef struct {
    u8 pad0[0x19A5C];
    s32 f19A5C;
    u8 pad1[0x19A8E - 0x19A60];
    u16 f19A8E;
    u8 pad2[0x19CEF - 0x19A90];
    u8 f19CEF;
} S_800c76b0_u1;
typedef struct {
    u8 pad00[0x1F4];
    s16 f1F4;
    u8 pad1F6[0xCA];
    s8 f2C0;
    u8 pad2C1[3];
    u16 f2C4;
    u16 f2C6;
} Work_u1;
typedef struct {
    u8 pad0[0x19A85];
    u8 unk_19A85;
    u8 pad1[0x19A8E - 0x19A86];
    u16 unk_19A8E;
    u8 pad2[0x19CD0 - 0x19A90];
    void *unk_19CD0;
    u8 pad3[0x19CEF - 0x19CD4];
    u8 unk_19CEF;
} GlobalC76B0;
typedef struct {
    s32 unk_0;
    s32 unk_4;
} GlobalE1130;
typedef struct {
    u8 pad0[0x19A80];
    s32 f_19A80;
    u8 pad1[0x19AA8 - 0x19A84];
    s32 f_19AA8;
    s32 f_19AAC;
    s32 f_19AB0;
    u8 pad2[0x19C72 - 0x19AB4];
    s16 f_19C72;
    u8 pad3[0x19CD0 - 0x19C74];
    void *f_19CD0;
    u8 pad4[0x19CEF - 0x19CD4];
    u8 f_19CEF;
} GlobalC76B0_u3;
typedef struct {
    s32 f_0;
    u8 pad0[0x230];
    u8 *f_234;
    u8 pad1[0x7C];
    u16 f_2B4;
    u8 pad2[0x12];
    s8 f_2C8;
} Work_u3;
typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;
typedef struct {
    u8 pad0[0x30];
    s32 f30;
    u8 pad34[0x1C2];
    s16 f1F6;
    u8 pad1F8[0x3C];
    s32 f234;
    u8 pad238[0x24];
    u8 f25C;
    u8 pad25D[0x65];
    u8 f2C2;
    u8 pad2C3;
    u16 f2C4;
    u16 f2C6;
} Work15_u1;
typedef struct {
    u8 pad0[0x28];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x10];
    MATRIX f44;
    s32 f64;
    u8 pad68[8];
    s32 f70;
} Player15;
typedef struct {
    u8 pad0[0x19A5C];
    s32 unk_19A5C;
} GlobalC76B0_u7;
typedef struct {
    u8 pad0[0x19A5C];
    s32 unk19A5C;
    u8 pad1[0x212];
    s16 unk19C72;
    u8 pad2[0x7988];
    s16 unk215FC;
} S_800c76b0_u8;
typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR_u11;
typedef struct {
    u8 pad00[0x18000];
    struct {
        u8 pad00[0x1A5C];
        u32 f1A5C;
        u8 pad1A60[0x20];
        u32 f1A80;
    } s18000;
    u8 pad19A84[0x657C];
    struct {
        u8 pad00[0x15FC];
        s16 f15FC;
    } s20000;
} GameState_u1;
typedef struct {
    s32 f00;
    u8 pad04[0x24];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x10];
    s32 f44;
    u8 pad48[0x10];
    s32 f58;
    s32 f5C;
    s32 f60;
    s32 f64;
    u8 pad68[8];
    void *f70;
    u8 pad74[0x702C];
    s32 f70A0;
} CutWork;
typedef struct {
    u32 f00;
    u8 pad04[2];
    u8 f06;
    u8 pad07[0x21];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x32];
    s16 f66;
    u8 pad68[0x142];
    u16 f1AA;
    u8 pad1AC[0x34];
    s16 f1E0;
    u8 pad1E2[6];
    u8 f1E8;
    u8 f1E9;
    u8 pad1EA[0x1D];
    s8 f207;
    u8 pad208[0xA];
    s16 f212;
    u8 pad214[0x20];
    u8 *f234;
    u8 pad238[0x37];
    u8 f26F;
    u8 pad270[0x44];
    u16 f2B4;
    u8 pad2B6[0xA];
    s8 f2C0;
    u8 pad2C1[1];
    s8 f2C2;
    s8 f2C3;
    s16 f2C4;
    s16 f2C6;
    u8 pad2C8[1];
    s8 f2C9;
} Work_u11;
typedef struct {
    u8 pad0[0x6];
    u8 f06;
    u8 pad7[0x21];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x32];
    u16 f66;
    u8 pad68[0x142];
    u16 f1AA;
    u8 pad1AC[0x5B];
    s8 f207;
    u8 pad208[0x67];
    u8 f26F;
    u8 pad270[0x44];
    u16 f2B4;
    u8 pad2B6[0xB];
    s8 f2C1;
} Work_u12_u1;
typedef struct {
    u8 pad0[0x19A5C];
    s32 f19A5C;
    s32 f19A60;
    u8 pad19A64[0x1C];
    s32 f19A80;
} GState_u1;
typedef struct {
    u8 pad0[0x19A5C];
    u32 f19A5C;
    u32 f19A60;
    u8 pad19A64[0x1C];
    u32 f19A80;
} GState_u13;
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
    u8 pad68[0xE4];
    s16 f14C;
    s16 f14E;
    s16 f150;
    s16 f152;
    s16 f154;
    s16 f156;
    s16 f158;
    s16 f15A;
    u8 pad15C[0x30];
    s16 f18C;
    s16 f18E;
    s16 f190;
    s16 f192;
    s16 f194;
    s16 f196;
    s16 f198;
    s16 f19A;
    u8 pad19C[0xE];
    u16 f1AA;
    u8 pad1AC[0x60];
    s16 f20C;
    s16 f20E;
    s16 f210;
    u8 pad212[0x4A];
    u8 f25C;
    u8 pad25D[0x12];
    u8 f26F;
    u8 pad270[0x44];
    u16 f2B4;
    u8 pad2B6[0xB];
    s8 f2C1;
} Work_u13;
typedef struct {
    u8 pad00[6];
    u8 f06;
    u8 pad07[0x21];
    u8 f28[0x17C];
    s32 f1A4;
    u8 pad1A8[0x40];
    union {
        s32 w;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    u8 pad1F6[0x22];
    s32 f218;
} Work_u19;
typedef struct {
    u8 pad00[0x19A60];
    u32 f19A60;
    u8 pad19A64[0x28B];
    u8 f19CEF;
} GState_u19;
typedef struct {
    u8 pad[0x19A3C];
    s32 unk19A3C;
} S_800c76b0_u20;
typedef struct {
    u8 pad00[4];
    union {
        u32 w;
        u8 b[4];
    } f04;
    u8 pad08[0x20];
    s32 f28;
    u8 pad2C[0x178];
    s32 f1A4;
    u8 pad1A8[0x38];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    u8 pad1E6[2];
    s32 f1E8;
    u8 pad1EC[0x2C];
    s32 f218;
    u8 pad21C[0x10];
    s32 f22C;
    s32 f230;
    u8 pad234[0x28];
    u8 f25C;
    u8 pad25D[0x12];
    u8 f26F;
} Work_u22;

extern s32 D_800e9028;
extern void (*ovl15_D_801660b0[])(void *, s32, s32);
extern u16 ovl15_D_80166080;
extern u16 ovl15_D_80166082;
extern s32 ovl15_D_801660d0;
extern s32 ovl15_D_801660f0;
extern s32 D_800e90f8;
extern s32 D_800e8d00;
extern u16 D_800e1136;
extern s32 D_800e8eb8;
extern s32 ovl15_D_80166110;
extern u8 D_800e9182;
extern s32 ovl15_D_80166350;
extern s16 ovl15_D_80166352;
extern s16 ovl15_D_80166354;
extern s32 ovl15_D_80166124;

extern void actor_trigger_anim_sfx(void *);
extern void ik_update_head_look_at(void *, s16);
extern void ik_update_head_yaw_only(void *, s16);
extern void gte_rot_matrix_yxz(void *, void *);
extern void col_actor_vs_actor(void *, void *);
extern void col_update_actor_cylinders(void *, VECTOR *);
extern void shadow_alloc_slot(void *, s32, s32, s32, void *);
extern void camutil_switch_camera_cut(s32);
extern void actor_sync_grapple_origin(Work_u12 *, s32, s32, s32);
extern void em_util_step_anim_primary(Work_u12 *, s32, s32, s32);
extern s32 actor_same_facing_hemi();
extern s32 alligator_damage_player();
extern s32 alligator_update_player_bite_blood();
extern s32 gte_sqrt_u32();
extern void mirror_calc_rel_matrix(s32, MATRIX *, MATRIX *);
extern void re2_memset(void *, s32, s32);
extern s32 actor_rand_u8();
extern s32 alligator_spawn_weapon_hit_fx();
extern void omodel_start_shatter(CutWork *);
extern void pad_rumble_add_small(s32, s32);
extern void alligator_spawn_canister_explosion(Work_u11 *, s32);
extern void alligator_update_head_blast_gore(Work_u11 *);
extern void alligator_detach_head_part(Work_u11 *, void *);
extern s16 actor_atan2_xz();
extern s32 alligator_spawn_chomp_blood();
void alligator_check_bite_trigger(void *arg0);
void alligator_update_jaw_bite(Work_u1 *arg0);
s32 alligator_apply_bite_hit(void *arg0);
void alligator_check_swallow_range(Work_u3 *arg0);
s32 alligator_update_canister_bite(Work15_u1 *arg0);
s32 alligator_ease_in_delta(s32 arg0, s32 arg1, s32 arg2);
s32 alligator_ease_out_delta(s32 arg0, s32 arg1, s32 arg2);
void alligator_update_blast_rumble(void *arg0);
void alligator_pl_attack_dispatch(void *arg0);

void alligator_update(Work15 *arg0) {
    extern void em_util_reset_anim_on_state(void *, u32);
    extern GameState D_800c76b0;
    extern PlayerArea D_800e1130;

    VECTOR pos;
    SVECTOR6 rot;
    Parts15 *parts = arg0->f234;
    OtherWork **p;

    if (!(D_800c76b0.s18000.f1A60 & 0x20000000)) {
        arg0->f25D = 5;
        if (arg0->f26F & 0x7F) {
            arg0->f26F--;
        }
        ovl15_D_801660b0[arg0->f04](arg0, arg0->f1A4, arg0->f218);
        em_util_reset_anim_on_state(arg0, arg0->f2BC);
        arg0->f250 = &D_800e1130;
        arg0->f2BC = ((Work15Hdr *)arg0)->f04_32;
        pos.vx = parts->fA94.vx;
        pos.vy = parts->fA94.vy;
        pos.vz = parts->fA94.vz;
        arg0->f70 = parts->fA80;
        arg0->f00 |= 0x02000000;
        rot.vx = arg0->f64.vx;
        rot.vy = arg0->f64.vy;
        rot.vz = arg0->f64.vz;
        arg0->f64.vx = 0;
        arg0->f64.vy = 0;
        arg0->f64.vz = 0;
        col_update_actor_cylinders(arg0, &pos);
        arg0->f64.vx = rot.vx;
        arg0->f64.vy = rot.vy;
        arg0->f64.vz = rot.vz;
        arg0->f00 &= ~0x02000000;
        arg0->f70 = &D_800e9028;
        arg0->f0D = 0xFF;
        for (p = D_800e1130.enemies; p != (OtherWork **)D_800c76b0.s18000.f28C; p++) {
            if ((OtherWork *)arg0 != *p && ((*p)->f00 & 1)) {
                col_actor_vs_actor(*p, arg0);
            }
        }
        alligator_update_canister_bite(arg0);
        alligator_update_jaw_bite(arg0);
        if (arg0->f2B4 & 4) {
            if (arg0->f25C & 4) {
                ik_update_head_look_at(arg0, arg0->f64.vy);
            } else {
                ik_update_head_yaw_only(arg0, arg0->f64.vy);
            }
        }
        parts->f92C += arg0->f2C6;
        gte_rot_matrix_yxz(parts->f928, parts->f8D8);
        parts->f92C -= arg0->f2C6;
        parts->fAA4 += arg0->f2C4;
        gte_rot_matrix_yxz(parts->fAA0, parts->fA50);
        parts->fAA4 -= arg0->f2C4;
        if (!(arg0->f2B4 & 2)) {
            alligator_check_swallow_range(arg0);
        }
        if ((*arg0->f214 & 0xF8000000) == 0x28000000) {
            arg0->f2C3 = 1;
        }
        alligator_update_blast_rumble(arg0);
        if ((*arg0->f214 & 0xF8000000) == 0x48000000) {
            arg0->f2CE = 0x37;
        }
        actor_trigger_anim_sfx(arg0);
        if (arg0->f2CE != 0) {
            arg0->f2CE--;
        }
        if (arg0->f2C8 != 0) {
            arg0->f2C8--;
        }
        if (arg0->f2D0 != 0) {
            arg0->f2D0(arg0);
        }
        if (arg0->f2CF != 0) {
            arg0->f2CF--;
        }
        if (arg0->f2CA != 0) {
            arg0->f2CA--;
        }
        if (arg0->f2D4 != 0) {
            arg0->f2D4--;
        }
        arg0->f25D = 6;
    }
}

void alligator_init(Work *arg0, s32 arg1, s32 arg2) {
    extern void skelanim_step_euler_keyframe(Work *, s32, s32, s32);

    extern GState D_800c76b0;
    extern s32 D_800e1130;

    Part *part = arg0->f234;
    Part *p5;
    u32 i;

    D_800c76b0.f182E4 = alligator_pl_attack_dispatch;
    arg0->f04 = 0x01000000;
    arg0->f26C = 0;
    arg0->f268 = 0;
    arg0->f264 = 0;
    if (D_800c76b0.f19A3C & 0x20) {
        arg0->f1F2 = ovl15_D_80166080 + 25000;
    } else {
        arg0->f1F2 = ovl15_D_80166082 + 25000;
    }
    arg0->f25D = 5;
    arg0->f254 = &D_800e1130;
    arg0->f25C = 0;
    p5 = &arg0->f234[5];
    p5->f134 = 0x14;
    p5->f136 = 0x14;
    p5->f138 = 0x230;
    p5->f130 = 0;
    p5->f132 = 0;
    p5->f13A = 0x138;
    for (i = 0; i < 0x16; i++) {
        part[i].f00 |= 0x9000;
    }
    D_800c76b0.f19CA4 = arg0->f224;
    D_800c76b0.f19CA8 = arg0->f228;
    arg0->f1E8 = 0x01000000;
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
    arg0->f284 = 3;
    arg0->f150 = 0x1C2;
    arg0->f14C = 0x5AA;
    arg0->f156 = 0x5AA;
    arg0->f14E = 0x5AA;
    arg0->f158 = 0x5AA;
    arg0->f2B4 = 0;
    arg0->f2B6 = 0;
    arg0->f2BA = 0;
    arg0->f2B8 = 0;
    arg0->f2BC = 0;
    arg0->f2C0 = 0;
    arg0->f2C1 = 0;
    arg0->f2C2 = 0;
    arg0->f2C3 = 0;
    arg0->f2C4 = 0;
    arg0->f2C6 = 0;
    arg0->f2C8 = 0;
    arg0->f2C9 = 0;
    arg0->f2CA = 0;
    arg0->f2CB = 0;
    arg0->f2CC = 0;
    arg0->f2CD = 0;
    arg0->f2D0 = 0;
    arg0->f2CF = 0;
    arg0->f2D4 = 0;
    arg0->f270 = 0;
    arg0->f154 = 0;
    arg0->f152 = 0;
    arg0->f15A = 0x7D0;
    arg0->f190 = -0x898;
    arg0->f00 |= 0x4C;
    arg0->f194 = 0;
    arg0->f18C = 0xAF0;
    arg0->f196 = 0xAF0;
    arg0->f18E = 0xAF0;
    arg0->f198 = 0xAF0;
    arg0->f170 = 0x76C;
    arg0->f16C = 0x3B6;
    arg0->f176 = 0x3B6;
    arg0->f16E = 0x3B6;
    arg0->f178 = 0x3B6;
    arg0->f130 = 0xBB8;
    arg0->f12C = 0x258;
    arg0->f136 = 0x258;
    arg0->f12E = 0x258;
    arg0->f138 = 0x258;
    arg0->f28A = 0x44C;
    arg0->f192 = 0;
    arg0->f19A = 0x7D0;
    arg0->f174 = 0;
    arg0->f172 = 0;
    arg0->f17A = 0x7D0;
    arg0->f134 = 0;
    arg0->f132 = 0;
    arg0->f13A = 0x7D0;
    arg0->f00 |= 0x1C000000;
    shadow_alloc_slot(arg0->f208, 0, 0, 0, &arg0->f28);
}

void alligator_ai_dispatch(void *arg0, s32 arg1, s32 arg2) {
    extern s32 em_util_reset_anim_on_state();

    ((s32 (*)(void *, s32, s32)) (&ovl15_D_801660d0)[(*(u8 *)((s8 *)(arg0) + (5)))])(arg0, arg1, arg2);
    em_util_reset_anim_on_state(arg0, (*(s32 *)((s8 *)(arg0) + (0x2BC))));
    (*(s32 *)((s8 *)(arg0) + (0x2BC))) = (s32) (*(s32 *)((s8 *)(arg0) + (4)));
    ((s32 (*)(void *, s32, s32)) (&ovl15_D_801660f0)[(*(u8 *)((s8 *)(arg0) + (5)))])(arg0, arg1, arg2);
}

void alligator_intro_check(void) {

}

void alligator_intro_update(Work_u4 *arg0) {
    extern s32 em_util_step_anim_move_xz(Work_u4 *, s32, s32, s32);
    extern GState_u4 D_800c76b0;

    switch (arg0->f04.b.b2) {
    case 0:
        if (arg0->f270 != 0) {
            arg0->f04.b.b2 = 1;
        }
        break;
    case 1:
        D_800c76b0.f19A5C |= 0x10;
        D_800e90f8 = 1;
        D_800c76b0.f19A5C |= 0x100;
        arg0->f2B4 |= 2;
        if (arg0->f1E9 == 0x46) {
            camutil_switch_camera_cut(0);
        }
        if (em_util_step_anim_move_xz(arg0, 6, 0, 0) != 0) {
            camutil_switch_camera_cut(1);
            arg0->f30 = -0x52DC;
            arg0->f04.b.b2++;
        }
        break;
    case 2:
        if (em_util_step_anim_move_xz(arg0, 3, 0, 0) != 0) {
            D_800c76b0.f19A5C &= ~0x10;
            D_800e90f8 = 1;
            D_800c76b0.f19A5C &= ~0x100;
            arg0->f2D4 = 0x6E;
            arg0->f04.w = 0x01010000;
            arg0->f2B4 &= ~2;
            arg0->f66 += 0x400;
            arg0->f2B4 |= 4;
        }
        break;
    }
}

void alligator_chase_check(Work_u5 *arg0) {
    extern Work_u5 D_800e1c60;
    extern s32 bitflag_test(void *, s32);

    extern GState_u5 D_800c76b0;

    Work_u5 *other = &D_800e1c60;
    u8 c2;

    alligator_check_bite_trigger(arg0);
    if (arg0->f2B6 == 0 && arg0->f28 < -0x45D5) {
        arg0->f2B6 = 1;
        arg0->f04.w = 0x01030000;
        arg0->f2BA = 0;
        arg0->f2B8 = -0x45D5 - arg0->f28;
        return;
    }
    if (arg0->f2B6 == 1) {
        if (arg0->f30 >= -0x1C9A) {
            arg0->f2B6 = 2;
            arg0->f2B8 = 0;
            arg0->f04.w = 0x01030000;
            arg0->f2BA = arg0->f30 + 0x1C9B;
            return;
        }
        if (arg0->f2C8 != 0) {
            return;
        }
        if (bitflag_test(&D_800e8d00, 1) != 0 && arg0->f2C2 < 2) {
            arg0->f25C |= 4;
            arg0->f20C = arg0->f28;
            arg0->f20E = arg0->f2C - 0x320;
            arg0->f210 = other->f30;
        }
        if ((D_800c76b0.f1A5E0 - arg0->f30) - 0x2328 < -0x78 && arg0->f2C2 == 0) {
            arg0->f25C &= ~4;
        }
        if (bitflag_test(&D_800e8d00, 0) != 0) {
            s32 dz = D_800c76b0.f1A5E0 - arg0->f30;
            if (dz > 0x2198 && dz < 0x2328 && arg0->f2C2 == 0) {
                arg0->f2C2 = 1;
                if (arg0->f04.b.b1 == 2) {
                    arg0->f04.w = 0x01010000;
                }
            }
            return;
        }
    }
    c2 = arg0->f2C2;
    if (c2 == 0 || c2 == 7) {
        if (arg0->f04.b.b1 == 1) {
            if (arg0->f2C8 != 0) {
                arg0->f04.w = 0x01020000;
            }
            if (arg0->f2D4 == 0) {
                if (arg0->f2B4 & 0x20) {
                    if (arg0->f28C >= 0x65U) {
                        arg0->f04.w = 0x01020000;
                    }
                } else {
                    if (arg0->f28C >= 0x65U) {
                        arg0->f04.w = 0x01020000;
                    }
                }
            }
        } else if (arg0->f2C8 == 0) {
            if (c2 != 0 && c2 != 7) {
                arg0->f04.w = 0x01010000;
            }
            if (arg0->f28C < 0x5AU) {
                arg0->f04.w = 0x01010000;
            }
            if (arg0->f2D4 != 0) {
                arg0->f04.w = 0x01010000;
            }
        }
    }
}

void alligator_walk_update(void *arg0) {
    extern s32 em_util_step_anim_move_xz();

    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        em_util_step_anim_move_xz(arg0, 0, 0x20, 0);
    }
}

void alligator_check_slow_down(void *arg0) {
    extern S_800c76b0 D_800c76b0;

    alligator_check_bite_trigger(arg0);
    if (*(u8 *)((u8 *)arg0 + 0x2B6) == 1 && (D_800c76b0.f1A5E0 - *(s32 *)((u8 *)arg0 + 0x30)) < 0x251C) {
        *(s32 *)((u8 *)arg0 + 4) = 0x01010000;
    }
    if (*(u32 *)((u8 *)arg0 + 0x28C) < 0x5AU) {
        *(s32 *)((u8 *)arg0 + 4) = 0x01010000;
    }
    if (*(u8 *)((u8 *)arg0 + 0x2D4) != 0) {
        *(s32 *)((u8 *)arg0 + 4) = 0x01010000;
    }
}

void alligator_lunge_crawl_update(void *arg0) {
    extern s32 em_util_step_anim_move_xz();

    if (((*(u8 *)((s8 *)(arg0) + (6))) == 0) && (em_util_step_anim_move_xz(arg0, 1, 4, 0) != 0)) {
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x01020000;
    }
}

void alligator_turn_corner_check(void) {

}

void alligator_turn_corner_update(void *arg0) {
    extern f32 sndmgr_queue_actor_sfx();

    extern s32 em_util_step_anim_move_xz();

    s32 temp_s0;
    s32 temp_s0_2;
    s32 var_s0;
    u8 temp_v1;

    alligator_check_bite_trigger(arg0);
    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {                              
    case 0:
        sndmgr_queue_actor_sfx(4, arg0);
        (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + 1);
        
    case 1:
        if ((*(u8 *)((s8 *)(arg0) + (0x2C8))) != 0) {
            var_s0 = em_util_step_anim_move_xz(arg0, 2, 0x10, 0) + em_util_step_anim_move_xz(arg0, 2, 0x10, 0);
        } else {
            var_s0 = em_util_step_anim_move_xz(arg0, 2, 0x10, 0);
        }
        (*(s8 *)((s8 *)(arg0) + (0x2C1))) = 1;
        (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + (var_s0 != 0));
        break;
    case 2:
        if ((*(u8 *)((s8 *)(arg0) + (0x2C8))) != 0) {
            temp_s0_2 = em_util_step_anim_move_xz(arg0, 3, 0, 0);
            var_s0 = temp_s0_2 + em_util_step_anim_move_xz(arg0, 3, 0, 0);
        } else {
            var_s0 = em_util_step_anim_move_xz(arg0, 3, 0, 0);
        }
        if (((*(u8 *)((s8 *)(arg0) + (0x2B6))) == 2) && ((*(u8 *)((s8 *)(arg0) + (0x1E8))) == 3) && ((u8) (*(u8 *)((s8 *)(arg0) + (0x1E9))) >= 0x72U)) {
            (*(u16 *)((s8 *)(arg0) + (0x2B4))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x2B4))) | 0x10);
        }
        if (var_s0 != 0) {
            (*(s8 *)((s8 *)(arg0) + (0x2C1))) = 0;
            (*(u16 *)((s8 *)(arg0) + (0x66))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x66))) + 0x400);
            if ((*(u8 *)((s8 *)(arg0) + (0x2B6))) == 2) {
                (*(s32 *)((s8 *)(arg0) + (4))) = 0x01070000;
                (*(u8 *)((s8 *)(arg0) + (0x2CA))) = 0xFF;
            } else {
                (*(s32 *)((s8 *)(arg0) + (4))) = 0x01010000;
            }
        }
        break;
    }
    if ((*(s16 *)((s8 *)(arg0) + (0x2B8))) > 0) {
        (*(s32 *)((s8 *)(arg0) + (0x28))) = (s32) ((*(s32 *)((s8 *)(arg0) + (0x28))) + 6);
        (*(s16 *)((s8 *)(arg0) + (0x2B8))) = (s16) ((u16) (*(s16 *)((s8 *)(arg0) + (0x2B8))) - 6);
    }
    if ((*(s16 *)((s8 *)(arg0) + (0x2BA))) > 0) {
        (*(s32 *)((s8 *)(arg0) + (0x30))) = (s32) ((*(s32 *)((s8 *)(arg0) + (0x30))) - 6);
        (*(s16 *)((s8 *)(arg0) + (0x2BA))) = (s16) ((u16) (*(s16 *)((s8 *)(arg0) + (0x2BA))) - 6);
    }
}

void alligator_eat_player_check(void) {

}

void alligator_eat_player_update(Work_u12 *arg0, s32 arg1, s32 arg2) {
    extern s8 D_800e9183;
    extern s32 bitflag_test(void *, s32);
    extern void actor_apply_grapple_offset(Work_u12 *, s32, s32, s32);

    extern s32 em_util_step_anim_move_xz(Work_u12 *, s32, s32, s32);
    extern GState_u12 D_800c76b0;
    extern Work_u12 D_800e1130;

    switch (arg0->f04.b.b2) {
    case 0:
        D_800c76b0.f19A5C |= 0x100;
        if ((D_800c76b0.f19A5C & 0x40000000) && bitflag_test(&D_800e8eb8, 0x10) != 0) {
            camutil_switch_camera_cut(0xE);
        } else {
            camutil_switch_camera_cut(7);
        }
        D_800e9183 = 1;
        D_800c76b0.f1A5B0 = 0;
        arg0->f2B4 |= 2;
        D_800e1136 = 0;
        D_800c76b0.f19A84 = 5;
        D_800c76b0.f19A85 = 0;
        D_800c76b0.f19C72 = -1;
        arg0->f28 = -0x5A26;
        arg0->f2C6 = 0;
        arg0->f2C4 = 0;
        arg0->f2C0 = 0;
        arg0->f2B4 &= ~4;
        D_800c76b0.f19CD0 = arg0;
        D_800c76b0.f19AA8 = arg0->f28 + 0x2993;
        D_800c76b0.f19AB0 = -0x393;
        D_800c76b0.f19CA4 = arg0->f224;
        D_800c76b0.f19CA8 = arg0->f228;
        arg0->f00 |= 0x100A;
        D_800c76b0.f19A80 |= 0x1008;
        D_800c76b0.f19CEF |= 0x80;
        arg0->f04.b.b2++;
    case 1:
        em_util_step_anim_move_xz(arg0, 4, 0, 0);
        if (arg0->f1E8.b.b1 == 0xD) {
            D_800c76b0.f19A3C |= 0x04000100;
            actor_sync_grapple_origin(&D_800e1130, arg1, arg2, 0);
            arg0->f04.b.b2++;
            D_800c76b0.f19C74 = 1;
            D_800c76b0.f19AE6 = arg0->f66;
        }
        break;
    case 2:
        actor_apply_grapple_offset(arg0, arg1, arg2, 0);
        if (em_util_step_anim_move_xz(arg0, 5, 0, 0) != 0) {
            D_800c76b0.f19A80 |= 0x80000;
            arg0->f04.b.b2++;
        }
        break;
    case 3:
        actor_apply_grapple_offset(arg0, arg1, arg2, 0);
        em_util_step_anim_primary(arg0, 0xB, 0, 0);
        break;
    }
}

void alligator_state5_check(void) {

}

void alligator_state5_update(void) {

}

void alligator_state6_check(void) {

}

void alligator_state6_update(void) {

}

void alligator_canister_approach_check(void) {

}

void alligator_canister_approach_update(void *arg0) {
    extern s32 em_util_step_anim_move_xz();
    extern S_800c76b0_u18 D_800c76b0;

    s32 var_v0;
    u16 temp_a0;
    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {
    case 0:
        alligator_check_bite_trigger(arg0);
        (*(u8 *)((s8 *)(arg0) + (0x2CA))) = 0xFF;
        em_util_step_anim_move_xz(arg0, 0, 0x20, 0);
        (*(u16 *)((s8 *)(arg0) + (0x2B4))) |= 0x10;
        if ((u8) (*(u8 *)((s8 *)(arg0) + (0x1E9))) >= 0x43U) {
            (*(u8 *)((s8 *)(arg0) + (6))) += 1;
            return;
        }
        return;
    case 1:
        temp_a0 = ((*(u16 *)((s8 *)(arg0) + (0x2B4))) | 2) & 0xFFEF;
        (*(u16 *)((s8 *)(arg0) + (0x2B4))) = temp_a0;
        if (D_800c76b0.unk19C72 < 0) {
            var_v0 = 0x01060000;
        } else {
            (*(u16 *)((s8 *)(arg0) + (0x2B4))) = (u16) (temp_a0 | 4);
            var_v0 = 0x01040000;
        }
        (*(s32 *)((s8 *)(arg0) + (4))) = var_v0;
        break;
    }
}

void alligator_check_bite_trigger(void *arg0) {
    extern S_800c76b0_u1 D_800c76b0;

    u8 temp_v1;

    if ((D_800c76b0.f19A8E != 0) && !(D_800c76b0.f19A5C & 0x10) && (D_800c76b0.f19CEF == 0) && ((*(s8 *)((s8 *)(arg0) + (0x2C0))) == 0) && !((*(u8 *)((s8 *)(arg0) + (0x25C))) & 4) && ((temp_v1 = (*(u8 *)((s8 *)(arg0) + (0x2C2))), (temp_v1 == 0)) || (temp_v1 == 7))) {
        (*(s8 *)((s8 *)(arg0) + (0x2C0))) = 1;
    }
}

void alligator_update_jaw_bite(Work_u1 *arg0) {
    s32 pad[2];

    switch (arg0->f2C0) {
    case 0:
        break;
    case 1:
        arg0->f1F4 = 0;
        arg0->f2C0++;
    case 2:
        arg0->f1F4++;
        arg0->f2C6 += alligator_ease_in_delta(4, arg0->f1F4, 0x14);
        arg0->f2C4 += alligator_ease_in_delta(4, arg0->f1F4, -0x64);
        if (arg0->f1F4 == 4) {
            arg0->f1F4 = 0;
            arg0->f2C0++;
        }
        break;
    case 3:
        arg0->f1F4++;
        arg0->f2C6 += alligator_ease_out_delta(4, arg0->f1F4, 0x14);
        arg0->f2C4 += alligator_ease_out_delta(4, arg0->f1F4, -0x64);
        if (arg0->f1F4 == 4) {
            arg0->f1F4 = 0;
            arg0->f2C0++;
        }
        break;
    case 4:
        arg0->f1F4++;
        arg0->f2C6 += alligator_ease_in_delta(3, arg0->f1F4, -0x14);
        arg0->f2C4 += alligator_ease_in_delta(3, arg0->f1F4, 0x64);
        if (arg0->f1F4 == 3) {
            arg0->f1F4 = 0;
            arg0->f2C0++;
        }
        alligator_apply_bite_hit(arg0);
        break;
    case 5:
        arg0->f1F4++;
        arg0->f2C6 += alligator_ease_out_delta(3, arg0->f1F4, -0x14);
        arg0->f2C4 += alligator_ease_out_delta(3, arg0->f1F4, 0x64);
        if (arg0->f1F4 == 3) {
            arg0->f1F4 = 0;
            arg0->f2C0 = 0;
        }
        alligator_apply_bite_hit(arg0);
        break;
    }
}

s32 alligator_apply_bite_hit(void *arg0) {
    extern s32 D_800e1130;

    extern s32 actor_turn_toward_yaw();
    extern GlobalC76B0 D_800c76b0;
    extern u32 D_800e1134;

    if (D_800c76b0.unk_19A8E != 0 && D_800c76b0.unk_19CEF == 0) {
        D_800c76b0.unk_19CD0 = arg0;
        D_800e1134 = 0x05020000;
        if (actor_same_facing_hemi(arg0, &D_800e1130) & 0xFF) {
            D_800c76b0.unk_19A85 += 1;
        }
        if (*(s32 *)((s8 *)arg0 + 0x30) >= -0x2327) {
            if (actor_same_facing_hemi(arg0, &D_800e1130) & 0xFF) {
                actor_turn_toward_yaw(&D_800e1130, 0, 0x600);
            } else {
                actor_turn_toward_yaw(&D_800e1130, 0x800, 0x600);
            }
        } else if (*(s32 *)((s8 *)arg0 + 0x28) >= -0x3CEF) {
            if (actor_same_facing_hemi(arg0, &D_800e1130) & 0xFF) {
                actor_turn_toward_yaw(&D_800e1130, 0x800, 0x600);
            } else {
                actor_turn_toward_yaw(&D_800e1130, 0, 0x600);
            }
        } else {
            if (actor_same_facing_hemi(arg0, &D_800e1130) & 0xFF) {
                actor_turn_toward_yaw(&D_800e1130, 0xC00, 0x600);
            } else {
                actor_turn_toward_yaw(&D_800e1130, 0x400, 0x600);
            }
        }
        alligator_damage_player((*(u16 *)((s8 *)arg0 + 0x2B4) & 0x20) ? 0x1E : 0x3C);
        *(s8 *)((s8 *)arg0 + 0x2D4) = 0x46;
        *(s8 *)((s8 *)arg0 + 0x2CD) = 0;
        alligator_update_player_bite_blood(arg0);
    }
}

void alligator_check_swallow_range(Work_u3 *arg0) {
    extern GlobalC76B0_u3 D_800c76b0;
    extern s32 D_800e1134;

    u8 *p;
    s32 dx;
    s32 dz;

    p = arg0->f_234;
    if (D_800c76b0.f_19CEF == 0) {
        dx = D_800c76b0.f_19AA8 - *(s32 *)(p + 0x4C);
        dz = D_800c76b0.f_19AB0 - *(s32 *)(p + 0x54);
        if (gte_sqrt_u32(dx * dx + dz * dz) < 0x1450) {
            arg0->f_2C8 = 8;
            arg0->f_2B4 |= 2;
            D_800c76b0.f_19CD0 = arg0;
            D_800e1134 = 0x05010000;
            arg0->f_0 |= 0x100A;
            D_800c76b0.f_19C72 = -1;
            D_800c76b0.f_19A80 |= 0x1008;
            D_800c76b0.f_19CEF |= 0x80;
        }
    }
}

s32 alligator_update_canister_bite(Work15_u1 *arg0) {
    extern void em_util_approach_s32(s32 *, s32, s32);
    extern void bitflag_set(void *, s32);
    extern void camutil_extract_euler_angles(s32 *, s32 *, MATRIX *, SVECTOR *);
    extern Player15 D_800e1c60;

    MATRIX mat;
    s32 pad[4];
    SVECTOR sv;
    s32 pad2[2];
    Player15 *p;
    s32 s0;

    s0 = arg0->f234;
    p = &D_800e1c60;
    re2_memset(&sv, 0, sizeof(SVECTOR));
    switch (arg0->f2C2) {
    case 0:
        break;
    case 1:
        arg0->f1F6 = 0;
        bitflag_set(&D_800e8d00, 0x1D);
        arg0->f2C2++;
    case 2:
        arg0->f2C6 += alligator_ease_in_delta(13, arg0->f1F6, 240);
        arg0->f2C4 += alligator_ease_in_delta(13, arg0->f1F6, -320);
        arg0->f1F6++;
        if (p->f30 - arg0->f30 < 8100) {
            p->f30 = arg0->f30 + 8100;
        }
        if (arg0->f1F6 == 13) {
            s32 a0 = s0 + 0x908;
            arg0->f1F6 = 0;
            p->f70 = a0;
            arg0->f25C &= ~4;
            mirror_calc_rel_matrix(a0, &p->f44, &mat);
            p->f28 = mat.t[0];
            p->f2C = mat.t[1];
            p->f30 = mat.t[2];
            p->f44 = mat;
            camutil_extract_euler_angles(&p->f28, &p->f64, &p->f44, &sv);
            arg0->f2C2++;
        }
        break;
    case 3:
        arg0->f2C6 += alligator_ease_in_delta(6, arg0->f1F6, -140);
        arg0->f2C4 += alligator_ease_in_delta(6, arg0->f1F6, -60);
        arg0->f1F6++;
        if (p->f28 != 1750) {
            em_util_approach_s32(&p->f28, 1750, 70);
        }
        if (arg0->f1F6 == 6) {
            arg0->f1F6 = 0;
            arg0->f2C2++;
        }
        break;
    case 4:
        arg0->f2C6 += alligator_ease_out_delta(6, arg0->f1F6, -140);
        arg0->f2C4 += alligator_ease_out_delta(6, arg0->f1F6, -60);
        arg0->f1F6++;
        if (p->f28 != 1750) {
            em_util_approach_s32(&p->f28, 1750, 145);
        }
        if (p->f2C != -210) {
            em_util_approach_s32(&p->f2C, -210, 25);
        }
        if (arg0->f1F6 == 6) {
            arg0->f1F6 = 0;
            arg0->f2C2++;
        }
        break;
    case 5:
        arg0->f2C6 += alligator_ease_in_delta(7, arg0->f1F6, 75);
        arg0->f2C4 += alligator_ease_in_delta(7, arg0->f1F6, 100);
        arg0->f1F6++;
        if (p->f28 != 1750) {
            em_util_approach_s32(&p->f28, 1750, 100);
        }
        if (p->f2C != -210) {
            em_util_approach_s32(&p->f2C, -210, 55);
        }
        if (arg0->f1F6 == 7) {
            arg0->f1F6 = 0;
            arg0->f2C2++;
        }
        break;
    case 6:
        arg0->f2C6 += alligator_ease_out_delta(7, arg0->f1F6, 75);
        arg0->f2C4 += alligator_ease_out_delta(7, arg0->f1F6, 100);
        arg0->f1F6++;
        if (arg0->f1F6 == 7) {
            arg0->f1F6 = 0;
            arg0->f2C2++;
        }
        break;
    case 7:
        if (p->f28 != 1750) {
            em_util_approach_s32(&p->f28, 1750, 100);
        }
        if (p->f2C != -210) {
            em_util_approach_s32(&p->f2C, -210, 30);
        }
        break;
    }
}

s32 alligator_ease_in_delta(s32 arg0, s32 arg1, s32 arg2) {
    if (arg1 == 0) {
        return 0;
    }
    return (arg2 * arg1 * arg1) / (arg0 * arg0) - (arg2 * (arg1 - 1) * (arg1 - 1)) / (arg0 * arg0);
}

s32 alligator_ease_out_delta(s32 arg0, s32 arg1, s32 arg2) {
    s32 t;
    if (arg1 == 0) {
        return arg2;
    }
    t = arg0 - arg1;
    arg1 = t + 1;
    return (arg2 * arg1 * arg1) / (arg0 * arg0) - (arg2 * t * t) / (arg0 * arg0);
}

void alligator_update_blast_rumble(void *arg0) {
    extern s32 pad_rumble_add_ramp();
    extern GlobalC76B0_u7 D_800c76b0;

    switch (*(u8 *)((s8 *)arg0 + 0x2C3)) {
    case 0:
        break;
    case 1:
        pad_rumble_add_ramp(0xA, 0x78, 0x32, 0);
        *(u8 *)((s8 *)arg0 + 0x206) = 2;
        *(u8 *)((s8 *)arg0 + 0x2C3) += 1;
    case 2:
        if (--(*(s8 *)((s8 *)arg0 + 0x206)) == 0) {
            *(u8 *)((s8 *)arg0 + 0x2C3) += 1;
        }
        break;
    case 3:
        *(u8 *)((s8 *)arg0 + 0x206) = 5;
        D_800c76b0.unk_19A5C |= 4;
        *(u8 *)((s8 *)arg0 + 0x2C3) += 1;
    case 4:
        if (--(*(s8 *)((s8 *)arg0 + 0x206)) == 0) {
            *(u8 *)((s8 *)arg0 + 0x206) = 0xA;
            pad_rumble_add_ramp(8, 0x55, 0x28, 0);
            D_800c76b0.unk_19A5C = (D_800c76b0.unk_19A5C & ~4) | 8;
            *(u8 *)((s8 *)arg0 + 0x2C3) += 1;
        }
        break;
    case 5:
        if (--(*(s8 *)((s8 *)arg0 + 0x206)) == 0) {
            D_800c76b0.unk_19A5C &= ~8;
            *(u8 *)((s8 *)arg0 + 0x2C3) = 0;
        }
        break;
    }
}

void alligator_select_damage_reaction(void *arg0) {
    extern S_800c76b0_u8 D_800c76b0;

    if ((*(s16 *)((s8 *)(arg0) + (0x1F2))) < 0x61A8) {
        (*(u16 *)((s8 *)(arg0) + (0x2B4))) |= 0x20;
    }
    if (D_800c76b0.unk19C72 >= 0) {
        if ((*(u8 *)((s8 *)(arg0) + (0x2C2))) == 7) {
            if ((*(u8 *)((s8 *)(arg0) + (0x2CC))) != 1) {
                (*(s8 *)((s8 *)(arg0) + (0x26E))) = 1;
                return;
            }
            (*(s8 *)((s8 *)(arg0) + (0x26E))) = 0;
            return;
        }
        if (((*(u16 *)((s8 *)(arg0) + (0x2B4))) & 0x10) && (D_800c76b0.unk215FC == 8) && ((*(s16 *)((s8 *)(arg0) + (0x1F2))) < 0x61A8)) {
            if (D_800c76b0.unk19A5C & 0x40000000) {
                (*(s16 *)((s8 *)(arg0) + (0x2C4))) = 0;
                (*(s16 *)((s8 *)(arg0) + (0x2C6))) = 0;
                (*(s8 *)((s8 *)(arg0) + (0x2C0))) = 0;
                (*(s8 *)((s8 *)(arg0) + (0x26E))) = 3;
            } else {
                (*(s8 *)((s8 *)(arg0) + (0x2C0))) = 0;
                (*(s8 *)((s8 *)(arg0) + (0x26E))) = 2;
            }
            return;
        }
        if ((*(s8 *)((s8 *)(arg0) + (0x2C1))) == 0) {
            if ((*(u8 *)((s8 *)(arg0) + (0x2CA))) == 0) {
                if ((actor_rand_u8() & 3) == 0) {
                    (*(s8 *)((s8 *)(arg0) + (0x26E))) = 4;
                    (*(u8 *)((s8 *)(arg0) + (0x2CA))) = (actor_rand_u8() & 0x3F) + 0x78;
                    return;
                }
            }
        }
    }
    (*(s8 *)((s8 *)(arg0) + (0x26E))) = 0;
}

s32 alligator_damage_dispatch(s32 arg0, s32 arg1, s32 arg2) {
    u8 temp_v0;
    u8 temp_v1;

    temp_v0 = (*(u8 *)((s8 *)(arg0) + (5)));
    if (temp_v0 != 0xFF) {
        (*(u8 *)((s8 *)(arg0) + (0x2CC))) = temp_v0;
        (*(u8 *)((s8 *)(arg0) + (5))) = 0xFFU;
        alligator_select_damage_reaction(arg0);
        temp_v1 = (*(u8 *)((s8 *)(arg0) + (0x1E9)));
        if (temp_v1 >= 2U) {
            (*(u8 *)((s8 *)(arg0) + (0x1E9))) = (u8) (temp_v1 - 2);
        }
    }
    return ((s32 (*)(void *, s32, s32)) (&ovl15_D_80166110)[(*(u8 *)((s8 *)((void *) arg0) + (0x26E)))])((void *) arg0, arg1, arg2);
}

void alligator_damage_hit_continue(void *arg0, s32 arg1, s32 arg2) {
    extern f32 sndmgr_queue_actor_sfx();

    if ((*(u16 *)((s8 *)(arg0) + (0x2CE))) == 0) {
        sndmgr_queue_actor_sfx(5, arg0);
    }
    alligator_spawn_weapon_hit_fx(arg0);
    (*(s32 *)((s8 *)(arg0) + (4))) = (s32) (*(s32 *)((s8 *)(arg0) + (0x298)));
    if ((*(u8 *)((s8 *)(arg0) + (4))) == 1) {
        ((s32 (*)(void *)) (&ovl15_D_801660d0)[(*(u8 *)((s8 *)(arg0) + (5)))])(arg0);
        ((s32 (*)(void *, s32, s32)) (&ovl15_D_801660f0)[(*(u8 *)((s8 *)(arg0) + (5)))])(arg0, arg1, arg2);
    }
}

void alligator_die_canister_blast(Work_u11 *arg0) {
    extern void actor_apply_local_vel_xz(Work_u11 *, s32);
    extern void actor_turn_toward_yaw(Work_u11 *, s32, s32);
    extern void actor_set_defeated_flag(Work_u11 *);
    extern void em_util_approach_s32(s32 *, s32, s32);
    extern s32 em_util_step_anim_move_xz(Work_u11 *, s32, s32, s32);
    extern void pad_rumble_add_ramp(s32, s32, s32, s32);
    extern void sndmgr_queue_sfx_3d(s32, s32 *);
    extern void sndmgr_queue_actor_sfx(s32, Work_u11 *);
    extern void bitflag_set(void *, u32);
    extern s32 bitflag_test(void *, u32);
    extern void camutil_extract_euler_angles(void *, void *, void *, void *);
    extern GameState_u1 D_800c76b0;
    extern CutWork D_800e1c60;
    extern u8 D_800e9183;

    SVECTOR_u11 sv;
    CutWork *cut = &D_800e1c60;
    u8 *parts;

    parts = arg0->f234;
    re2_memset(&sv, 0, 8);
    switch (arg0->f06) {
    case 0:
        sndmgr_queue_actor_sfx(4, arg0);
        actor_set_defeated_flag(arg0);
        D_800c76b0.s18000.f1A5C |= 0x100;
        if ((D_800c76b0.s20000.f15FC == 6 || D_800c76b0.s20000.f15FC == 0xD) && arg0->f30 < -0x33F4) {
            arg0->f2B4 |= 0x40;
            D_800c76b0.s18000.f1A80 |= 0x80400;
            camutil_switch_camera_cut(5);
            D_800e9183 = 1;
        } else {
            arg0->f2B4 &= ~0x40;
        }
        D_800c76b0.s18000.f1A5C |= 4;
        arg0->f2C2 = 0xD;
        arg0->f2C3 = 1;
        arg0->f2C6 = 0;
        arg0->f2C4 = 0;
        arg0->f2C0 = 0;
        arg0->f2B4 |= 2;
        arg0->f00 |= 0x80A;
        arg0->f26F |= 0x80;
        arg0->f212 = 0xE5E;
        cut->f70 = &D_800e9028;
        cut->f28 = cut->f58;
        cut->f2C = cut->f5C;
        cut->f30 = cut->f60;
        camutil_extract_euler_angles(&cut->f28, &cut->f64, &cut->f44, &sv);
        pad_rumble_add_small(8, 3);
        pad_rumble_add_ramp(0x32, 0xFF, 0, 0);
        omodel_start_shatter(cut);
        alligator_detach_head_part(arg0, parts + 0xA48);
        D_800e9182 = 4;
        alligator_update_head_blast_gore(arg0);
        alligator_spawn_canister_explosion(arg0, 0);
        sndmgr_queue_sfx_3d(0x020F0001, &arg0->f28);
        arg0->f207 = 9;
        arg0->f2C9 = 1;
        ovl15_D_80166350 = arg0->f66 + 0xA0;
        if (arg0->f66 == 0xC00) {
            if (arg0->f30 >= -0xBB7) {
                arg0->f30 = -0xBB8;
            }
            if (arg0->f1E8 == 2) {
                arg0->f66 += (arg0->f1E9 << 9) / 150;
            }
            if (arg0->f1E8 == 3) {
                arg0->f66 += ((arg0->f1E9 << 9) / 150) + 0x200;
            }
        }
        if (arg0->f28 >= -0x5AFE) {
            arg0->f30 -= 0x3E8;
        }
        arg0->f1E0 = -0x1F4;
        arg0->f06++;
        ovl15_D_80166354 = 0x28;
    case 1:
        if (em_util_step_anim_move_xz(arg0, 9, 0, 0) != 0) {
            if (arg0->f2B4 & 0x40) {
                arg0->f2B4 &= ~0x40;
                if ((D_800c76b0.s18000.f1A5C & 0x40000000) && bitflag_test(&D_800e8eb8, 0x10U) != 0) {
                    camutil_switch_camera_cut(0xD);
                } else {
                    camutil_switch_camera_cut(6);
                }
                D_800e9183 = 1;
                D_800c76b0.s18000.f1A80 &= ~0x80400;
            }
            arg0->f06++;
        }
        if (arg0->f1E9 == 0x1F) {
            D_800c76b0.s18000.f1A5C |= 4;
            arg0->f2C3 = 1;
        }
        if (arg0->f207 > 0) {
            arg0->f207--;
        } else {
            cut->f00 = 0;
        }
        arg0->f1E0 += ovl15_D_80166354;
        if (ovl15_D_80166354 != 0) {
            ovl15_D_80166354 -= 2;
        }
        actor_apply_local_vel_xz(arg0, 0x800);
        if (ovl15_D_80166350 == 0xCA0) {
            if (arg0->f28 != -0x64C8) {
                em_util_approach_s32(&arg0->f28, -0x64C8, 0xC8);
            }
        } else {
            if (arg0->f30 != 0x258) {
                em_util_approach_s32(&arg0->f30, 0x258, 0xC8);
            }
        }
        actor_turn_toward_yaw(arg0, ovl15_D_80166352, 0x4B);
        if (arg0->f212 >= 0xD97) {
            arg0->f212 -= 0x14;
        } else {
            arg0->f212 = 0xD96;
        }
        break;
    case 2:
        arg0->f2B4 &= ~4;
        arg0->f06++;
        break;
    case 3:
        arg0->f1AA |= 0x4000;
        bitflag_set(&cut->f70A0, 0x1EU);
        arg0->f2C6 = 0;
        arg0->f2C4 = 0;
        arg0->f2C0 = 0;
        D_800e9182 = 2;
        D_800c76b0.s18000.f1A5C &= ~0x100;
        break;
    }
}

void alligator_retreat_cutscene(Work_u12_u1 *arg0) {
    extern s32 em_util_step_anim_move_xz(Work_u12_u1 *, s32, s32, s32);
    extern void sndmgr_queue_sfx_3d(s32, void *);
    extern GState_u1 D_800c76b0;
    extern u8 D_800e9183[1];

    switch (arg0->f06) {
    case 0:
        D_800c76b0.f19A5C |= 0x10;
        D_800e90f8 = 1;
        D_800c76b0.f19A60 |= 0x01000000;
        D_800c76b0.f19A5C |= 0x100;
        arg0->f26F |= 0x80;
        arg0->f2B4 |= 2;
        arg0->f06++;
        break;
    case 1:
        if (D_800c76b0.f19A5C & 0x80) {
            break;
        }
        D_800c76b0.f19A80 |= 0x80400;
        camutil_switch_camera_cut(9);
        D_800e9183[0] = 1;
        if (arg0->f2C1 != 0) {
            arg0->f28 = -0x4E9D;
            arg0->f30 = -0x388;
            arg0->f66 = 0xC00;
        } else {
            arg0->f66 -= 0x400;
        }
        arg0->f06++;
    case 2:
        if (em_util_step_anim_move_xz(arg0, 7, 0, 0) != 0) {
            arg0->f207 = 0;
            arg0->f06++;
            sndmgr_queue_sfx_3d(0x020E0001, &arg0->f28);
        }
        break;
    case 3:
        arg0->f207 += em_util_step_anim_move_xz(arg0, 1, 7, 0);
        if (arg0->f207 == 4) {
            arg0->f2B4 |= 8;
        }
        if (arg0->f207 == 5) {
            arg0->f06++;
            camutil_switch_camera_cut(8);
            D_800e9183[0] = 1;
            D_800c76b0.f19A5C &= ~0x100;
            D_800c76b0.f19A5C &= ~0x10;
            D_800c76b0.f19A60 &= ~0x01000000;
            arg0->f1AA |= 0x4000;
            D_800e90f8 = 1;
            D_800c76b0.f19A80 &= ~0x80400;
            em_util_step_anim_move_xz(arg0, 8, 0, 0);
        }
        break;
    case 4:
        break;
    }
}

void alligator_die_gunfire(Work_u13 *arg0) {
    extern void actor_set_defeated_flag(Work_u13 *);
    extern u8 em_util_approach_s32(void *, s32, s32);
    extern s32 em_util_step_anim_move_xz(Work_u13 *, s32, s32, s32);
    extern s32 bitflag_test(void *, s32);
    extern GState_u13 D_800c76b0;
    extern u8 D_800e9183;

    switch (arg0->state.b.b2) {
    case 0:
        actor_set_defeated_flag(arg0);
        D_800e90f8 = 1;
        D_800c76b0.f19A5C |= 0x10;
        D_800c76b0.f19A60 |= 0x01000000;
        D_800c76b0.f19A5C |= 0x100;
        arg0->f20C = -0x2420;
        arg0->f20E = -0x708;
        arg0->f210 = 0x3CA;
        arg0->state.b.b3 = 0;
        arg0->f26F |= 0x80;
        arg0->f2B4 |= 2;
        arg0->f25C |= 4;
        arg0->state.b.b2++;
    case 1:
        if (D_800c76b0.f19A5C & 0x80) {
            return;
        }
        if (arg0->f2C1 != 0) {
            arg0->f28 = -0x4E9D;
            arg0->f30 = -0x388;
            arg0->f66 = 0x1000;
        }
        D_800c76b0.f19A80 |= 0x80400;
        if ((D_800c76b0.f19A5C & 0x40000000) && bitflag_test(&D_800e8eb8, 0x10) != 0) {
            camutil_switch_camera_cut(0xE);
        } else {
            camutil_switch_camera_cut(7);
        }
        D_800e9183 = 1;
        arg0->state.b.b2++;
    case 2:
        if (arg0->state.b.b3 == 0) {
            arg0->state.b.b3 = em_util_approach_s32(&arg0->f30, 0, 0x14);
        }
        if (em_util_step_anim_move_xz(arg0, 8, 0, 0) != 0) {
            arg0->f1AA |= 0x4000;
            camutil_switch_camera_cut(8);
            D_800e9183 = 1;
            D_800e90f8 = 1;
            D_800c76b0.f19A5C &= ~0x100;
            D_800c76b0.f19A5C &= ~0x10;
            D_800c76b0.f19A60 &= ~0x01000000;
            D_800c76b0.f19A80 &= ~0x80400;
            arg0->state.w = 0x01060000;
            arg0->f190 = -0x7D0;
            arg0->f192 = 0x1B58;
            arg0->f18C = 0x1BEE;
            arg0->f196 = 0x1BEE;
            arg0->f18E = 0x1BEE;
            arg0->f198 = 0x1BEE;
            arg0->f194 = 0;
            arg0->f19A = 0x7D0;
            arg0->f150 = -0x96;
            arg0->f152 = 0x12C0;
            arg0->f154 = 0;
            arg0->f14C = 0x157C;
            arg0->f156 = 0x157C;
            arg0->f15A = 0x7D0;
            arg0->f14E = 0x157C;
            arg0->f158 = 0x157C;
        }
        break;
    }
}

void alligator_damage_flinch(void *arg0) {
    extern s32 em_util_step_anim_move_xz();
    extern s32 sndmgr_queue_actor_sfx();

    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {                              
    case 0:
        if ((*(u8 *)((s8 *)(arg0) + (0x2CE))) == 0) {
            sndmgr_queue_actor_sfx(0, arg0);
        }
        (*(u8 *)((s8 *)(arg0) + (0x26F))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x26F))) | 0x80);
        alligator_spawn_weapon_hit_fx(arg0);
        (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + 1);
        
    case 1:
        if (em_util_step_anim_move_xz(arg0, 0xA, 3, 0) != 0) {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x01010000;
            (*(u8 *)((s8 *)(arg0) + (0x26F))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x26F))) & 0x7F);
        }
        return;
    }
}

void alligator_reset_death_idx(void *arg0) {
    (*(s8 *)((s8 *)(arg0) + (0x26E))) = 0;
}

s32 alligator_die_dispatch(s32 arg0, s32 arg1, s32 arg2) {
    if ((*(u8 *)((s8 *)(arg0) + (5))) != 0xFF) {
        (*(u8 *)((s8 *)(arg0) + (5))) = 0xFFU;
        alligator_reset_death_idx(arg0);
    }
    return ((s32 (*)(s32, s32, s32)) (&ovl15_D_80166124)[(*(u8 *)((s8 *)(arg0) + (0x26E)))])(arg0, arg1, arg2);
}

void alligator_unused_stub(void) {

}

void alligator_pl_attack_dispatch(void *arg0) {
    ((s32 (*)()) (&ovl15_D_80166124)[(*(u8 *)((s8 *)(arg0) + (5)))])();
}

void alligator_pl_swallowed(Work_u19 *arg0, s32 arg1, s32 arg2) {
    extern void actor_apply_grapple_offset(Work_u19 *, s32, s32, s32);

    extern void pad_rumble_add_ramp(s32, s32, s32, s32);
    extern void sndmgr_queue_sfx_3d(s32, void *);
    extern s32 skelanim_step_euler_keyframe(Work_u19 *, s32, s32, s32);
    extern GState_u19 D_800c76b0;

    switch (arg0->f06) {
    case 0:
        pad_rumble_add_ramp(0xA, 0x28, 0x96, 0xB);
        pad_rumble_add_small(3, 0x16);
        pad_rumble_add_small(3, 0x1A);
        pad_rumble_add_ramp(0x41, 0xF0, 0x78, 0x15);
        pad_rumble_add_ramp(0xA, 0xF5, 0x46, 0x56);
        pad_rumble_add_ramp(5, 0x46, 0x8C, 0x6A);
        pad_rumble_add_small(3, 0x6E);
        pad_rumble_add_ramp(0x14, 0xFF, 0x78, 0x6C);
        pad_rumble_add_ramp(0x14, 0xBE, 0x64, 0x80);
        pad_rumble_add_ramp(0x91, 0xA0, 0x1E, 0x94);
        arg0->f1F4 = 0;
        D_800c76b0.f19A60 |= 0x01000000;
        arg0->f06++;
    case 1:
        arg0->f1E8.b.b1 = 0;
        arg0->f1E8.w = 0x02000300;
        skelanim_step_euler_keyframe(arg0, arg0->f1A4, arg0->f218, 0x400);
        if (arg0->f1F4 != 0) {
            arg0->f1E8.w = 0x01000000;
            arg0->f06++;
        }
        break;
    case 2:
        actor_apply_grapple_offset(arg0, arg1, arg2, 0);
        if (arg0->f1E8.b.b1 == 3) {
            sndmgr_queue_sfx_3d(0x04020001, arg0->f28);
        }
        arg0->f06 += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x1000);
        break;
    case 3:
        D_800c76b0.f19CEF = 0x80;
        break;
    }
}

void alligator_pl_chomped_death(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_turn_toward_yaw();
    extern s32 pad_rumble_add_ramp();
    extern f32 sndmgr_queue_sfx_3d();
    extern s32 skelanim_step_euler_keyframe();
    extern S_800c76b0_u20 D_800c76b0;

    u8 temp_v1;
    void *temp_s1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    temp_s1 = (*(s32 **)((s8 *)(arg0) + (0x250)));
    switch (temp_v1) {
    case 0:
        sndmgr_queue_sfx_3d(0x04030001, (u8 *)arg0 + 0x28);
        pad_rumble_add_ramp(0x35, 0xF0, 0x28, 0);
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x30000;
        D_800c76b0.unk19A3C |= 0x04000000;
        (*(u8 *)((s8 *)(arg0) + (7))) = 0U;
        (*(u8 *)((s8 *)(arg0) + (6))) += 1;

    case 1:
        if ((u8) (*(u8 *)((s8 *)(arg0) + (7))) < 3U) {
            alligator_spawn_chomp_blood((s32) (*(u8 *)((s8 *)(arg0) + (7))));
            (*(u8 *)((s8 *)(arg0) + (7))) += 1;
        }
        actor_turn_toward_yaw(arg0, actor_atan2_xz((s32) (*(s16 *)((s8 *)(temp_s1) + (0x2A))), (s32) (*(s16 *)((s8 *)(temp_s1) + (0x32))), (s32) (*(s16 *)((s8 *)(arg0) + (0x2A))), (s32) (*(s16 *)((s8 *)(arg0) + (0x32)))), 0x80);
        (*(u8 *)((s8 *)(arg0) + (6))) += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400);
        break;
    case 2:
        break;
    }
}

void alligator_pl_knockback_front(void *arg0) {
    extern s32 actor_apply_local_vel_xz();
    extern f32 sndmgr_queue_sfx_3d();
    extern s32 skelanim_step_euler_keyframe();

    s32 temp_s0;
    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {
    case 0:
        sndmgr_queue_sfx_3d(0x04010001, (unsigned char *)(arg0) + 0x28);
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x12000300;
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s16 *)((s8 *)(arg0) + (0x1E0))) = -0x320;
        (*(s16 *)((s8 *)(arg0) + (0x1E2))) = 0;
        (*(s16 *)((s8 *)(arg0) + (0x1E4))) = 0;
        (*(u8 *)((s8 *)(arg0) + (0x26F))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x26F))) | 0x80);
        (*(u8 *)((s8 *)(arg0) + (0x25C))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x25C))) | 0x12);

    case 1:
        if ((*(u8 *)((s8 *)(arg0) + (0x1EA))) == 0) {
            (*(u8 *)((s8 *)(arg0) + (6))) = 2U;
        }
        actor_apply_local_vel_xz(arg0, 0);
        skelanim_step_euler_keyframe(arg0, (*(s32 *)((s8 *)(arg0) + (0x22C))), (*(s32 *)((s8 *)(arg0) + (0x230))), 0x400);
        (*(u16 *)((s8 *)(arg0) + (0x1E0))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x1E0))) + 0x96);
        return;
    case 2:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x13000300;
        (*(u8 *)((s8 *)(arg0) + (6))) = 3U;

    case 3:
        actor_apply_local_vel_xz(arg0, 0);
        temp_s0 = skelanim_step_euler_keyframe(arg0, (*(s32 *)((s8 *)(arg0) + (0x22C))), (*(s32 *)((s8 *)(arg0) + (0x230))), 0x400);
        temp_s0 += skelanim_step_euler_keyframe(arg0, (*(s32 *)((s8 *)(arg0) + (0x22C))), (*(s32 *)((s8 *)(arg0) + (0x230))), 0x400);
        (*(u8 *)((s8 *)(arg0) + (6))) += temp_s0;
        (*(s16 *)((s8 *)(arg0) + (0x1E0))) += 0xF;
        if ((*(s16 *)((s8 *)(arg0) + (0x1E0))) > 0) {
            (*(s16 *)((s8 *)(arg0) + (0x1E0))) = 0;
        }
        return;
    case 4:
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x01000000;
        (*(u8 *)((s8 *)(arg0) + (0x26F))) = 0U;
        (*(u8 *)((s8 *)(arg0) + (0x25C))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x25C))) & 0xED);
        break;
    default:
        return;
    }
}

void alligator_pl_knockback_back(Work_u22 *arg0) {
    extern void actor_apply_local_vel_xz(Work_u22 *, s32);
    extern void sndmgr_queue_sfx_3d(s32, void *);
    extern s32 skelanim_step_euler_keyframe(Work_u22 *, s32, s32, s32);

    s32 r;

    switch (arg0->f04.b[2]) {
    case 0:
        sndmgr_queue_sfx_3d(0x04020001, &arg0->f28);
        arg0->f1E8 = 0x14000300;
        arg0->f04.b[2] = 1;
        arg0->f1E0 = 800;
        arg0->f1E2 = 0;
        arg0->f1E4 = 0;
        arg0->f26F |= 0x80;
        arg0->f25C |= 0x12;
    case 1:
        actor_apply_local_vel_xz(arg0, 0);
        arg0->f04.b[2] += skelanim_step_euler_keyframe(arg0, arg0->f22C, arg0->f230, 0x400);
        do { arg0->f1E0 -= 120; } while (0);
        if (((u32)arg0 << 1) & 1U) { arg0->f1E2 = 0; }
        if (arg0->f1E0 < 0) {
            arg0->f1E0 = 0;
        }
        break;
    case 2:
    case 4:
        arg0->f1E8 = 0x11000300;
        arg0->f04.b[2] = 5;
        arg0->f26F = 0;
    case 5:
        r = skelanim_step_euler_keyframe(arg0, arg0->f22C, arg0->f230, 0x400);
        r += skelanim_step_euler_keyframe(arg0, arg0->f22C, arg0->f230, 0x400);
        if (r != 0) {
            arg0->f04.b[2] = 6;
            arg0->f1E8 = 0x06000300;
        }
        break;
    case 6:
        if (skelanim_step_euler_keyframe(arg0, arg0->f1A4, arg0->f218, 0x10400) != 0) {
            arg0->f04.w = 0x01000000;
            arg0->f26F = 0;
            arg0->f25C &= ~0x12;
        }
        break;
    }
}

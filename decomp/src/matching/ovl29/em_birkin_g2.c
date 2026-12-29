/* Merged Pure-C TU: ovl29/ovl29_mod_01 (3 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

typedef struct {
    s32 w[4];
} Vec16;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;
typedef struct {
    u8 pad0[0xC];
    u16 f0C;
    u8 pad0E[2];
    u16 f10;
} SubPoly;
typedef struct {
    u8 pad0[8];
    u8 f08[0x50];
    u8 f58[2];
    u16 f5A;
    u8 pad5C[0xC4];
    SubPoly *f120;
    u8 pad124[0x54];
} Part29;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x1A3C];
        u32 f1A3C;
        u8 pad1A40[0x20];
        u32 f1A60;
    } s18000;
} GameState;
typedef struct {
    u8 pad0[4];
    u8 f04;
    u8 pad05[0x61];
    s16 f66;
    u8 pad68[0x13C];
    s32 f1A4;
    u8 pad1A8[2];
    u16 f1AA;
    u8 pad1AC[0x46];
    s16 f1F2;
    u8 pad1F4[0x24];
    s32 f218;
    u8 pad21C[0x18];
    Part29 *f234;
    u8 pad238[0x18];
    void *f250;
    u8 pad254[0x1B];
    u8 f26F;
    u8 pad270[0x44];
    u8 f2B4;
    u8 f2B5;
    u8 f2B6;
    u8 f2B7;
    u16 f2B8;
    s8 f2BA;
    u8 pad2BB[5];
    u16 f2C0;
    u8 pad2C2[8];
    u8 f2CA;
} Work29;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x298];
        void (*f298[0x40])(void *);
        void (*f398[0x40])(void *);
        u8 pad498[0x19A3C - 0x18498];
        u32 f1A3C;
    } s18000;
} GameState_u2;
typedef struct {
    u8 b[15];
} Chunk15;
typedef struct {
    u32 f00;
    u8 pad04[0x5C];
    s32 f60;
    u8 pad64[0x120 - 0x64];
    u8 *f120;
    s16 f124;
    s16 f126;
    s16 f128;
    u8 pad12A[6];
    s16 f130;
    s16 f132;
    s16 f134;
    s16 f136;
    s16 f138;
    s16 f13A;
    u8 pad13C[0x178 - 0x13C];
} Part178;
typedef struct { u8 pad[5]; u8 unk5; } Work;
typedef struct {
    u8 pad[0x19AA8];
    s32 unk19AA8;
    u8 pad2[4];
    s32 unk19AB0;
} S_800c76b0;
typedef struct {
    u8 pad00[0x19A7A];
    u16 f19A7A;
    u8 pad19A7C[0x2C];
    s32 f19AA8;
    u8 pad19AAC[4];
    s32 f19AB0;
    u8 pad19AB4[0x1BE];
    s16 f19C72;
    u8 pad19C74[0x7B];
    u8 f19CEF;
} GState;
typedef struct {
    u8 pad00[4];
    s32 f04;
    u8 pad08[0x1A2];
    s16 f1AA;
    u8 pad1AC[0x46];
    s16 f1F2;
    s16 f1F4;
    u8 pad1F6[0x96];
    u32 f28C;
    u8 pad290[0x26];
    u8 f2B6;
    u8 pad2B7[9];
    u16 f2C0;
    u8 pad2C2[2];
    u8 f2C4;
} Work_u9;
typedef struct {
    u8 pad0[0x19AA8];
    s32 unk19AA8;
    s32 unk19AAC;
    s32 unk19AB0;
    u8 pad1[0x23B];
    u8 unk19CEF;
} S_800c76b0_u10;
typedef struct {
    u8 pad0[4];
    s32 f4;
    u8 pad8[0x20];
    s32 f28;
    u8 pad2C[0x17E];
    u16 f1AA;
    u8 pad1AC[0x34];
    s16 f1E0;
    u8 pad1E2[6];
    s32 f1E8;
    u8 pad1EC[8];
    u16 f1F4;
    u8 pad1F6[0x6A];
    s16 f260;
    s16 f262;
} Work_u11;
typedef struct {
    u8 pad0[0x18290];
    s32 f18290;
} GlobalC76B0;
typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;
typedef struct {
    u8 pad_a[0xC];
    union {
        s16 s;
        u16 u;
    } weight_a;
    u8 pad_b[2];
    union {
        s16 s;
        u16 u;
    } weight_b;
} BirkinG2MorphWeights;
typedef struct {
    u32 flags;
    u8 pad_a[0x34];
    union {
        MATRIX mtx;
        struct {
            u8 rot[0x14];
            union {
                s32 w;
                struct { s16 hi; s16 lo; } h;
                struct { u16 uhi; u16 ulo; } uh;
            } tx;
            union {
                s32 w;
                struct { s16 hi; s16 lo; } h;
                struct { u16 uhi; u16 ulo; } uh;
            } ty;
            union {
                s32 w;
                struct { s16 hi; s16 lo; } h;
                struct { u16 uhi; u16 ulo; } uh;
            } tz;
        } tr;
    } world;
    u8 pad_b[8];
    s32 color;
    u8 pad_c[0xBC];
    BirkinG2MorphWeights *morph_weights;
    s16 scale_x;
    s16 scale_y;
    s16 scale_z;
    u8 pad_d[6];
    union {
        struct {
            s32 rate;
            s32 color;
        } w;
        struct {
            s16 a0;
            s16 a1;
            s16 a2;
            s16 a3;
            s16 a4;
            s16 a5;
        } h;
    } stain;
    u8 pad_e[0x3C];
} BirkinG2ModelPart;
typedef struct {
    u8 pad_a[4];
    u16 width;
    u16 height;
    u8 pad_b[6];
    s8 active;
    u8 pad_c[9];
    union {
        u32 word;
        struct {
            u8 r;
            u8 g;
            u8 b;
            s8 mode;
        } bytes;
    } color_a;
    u8 pad_d[0x24];
    union {
        u32 word;
        struct {
            u8 r;
            u8 g;
            u8 b;
            u8 a;
        } bytes;
    } color_b;
} BirkinG2ShadowSlot;
typedef struct {
    u32 flags;
    union {
        s32 s;
        u32 u;
        struct { u8 main; u8 sub; u8 phase; u8 step; } b;
        struct { s8 smain; s8 ssub; s8 sphase; s8 sstep; } sb;
    } state;
    u8 actor_id;
    u8 pad_a[0x1F];
    union {
        s32 w;
        struct { s16 hi; s16 lo; } h;
    } pos_x;
    s32 pos_y;
    union {
        s32 w;
        struct { s16 hi; s16 lo; } h;
    } pos_z;
    u8 pad_b[0x32];
    union {
        s16 s;
        u16 u;
    } yaw;
    u8 pad_c[0xC4];
    union { s16 s; u16 u; } col_rx0;
    union { s16 s; u16 u; } col_rz0;
    s16 col_cx;
    s16 col_cz;
    s16 col_ymin;
    union { s16 s; u16 u; } col_rx1;
    union { s16 s; u16 u; } col_rz1;
    s16 col_ymax;
    u8 pad_d[0x6E];
    u16 mode_flags;
    u8 pad_e[0x34];
    union { s16 s; u16 u; } vel_x;
    s16 vel_y;
    s16 vel_z;
    u8 pad_f[2];
    union {
        s32 w;
        struct { u8 id; u8 frame; u8 blend; u8 mode; } b;
        struct { s8 sid; s8 sframe; s8 sblend; s8 smode; } sb;
    } anim;
    u8 pad_g;
    s8 anim_aux_a;
    s8 anim_aux_b;
    s8 anim_aux_c;
    u8 pad_h[2];
    union { s16 s; u16 u; } hp;
    s16 timer;
    union { s16 s; u16 u; } aux_counter;
    u8 pad_i[0x0E];
    union { s8 s; u8 u; } blood_timer;
    union { s8 s; u8 u; } phase_flags;
    BirkinG2ShadowSlot *shadow;
    u8 pad_j[8];
    u32 *anim_event_flags;
    u8 pad_k[0x0C];
    s32 grapple_data_a;
    s32 grapple_data_b;
    u8 pad_l[8];
    BirkinG2ModelPart *parts;
    u8 pad_m[0x24];
    union { s8 s; u8 u; } grapple_flags;
    s8 hit_zone_count;
    u8 pad_n[6];
    s16 rot_ofs_x;
    u8 pad_o[2];
    s16 rot_ofs_y;
    u8 pad_p[2];
    s16 rot_ofs_z;
    u8 hit_part_idx;
    union { s8 s; u8 u; } invuln_flags;
    u16 event_flags;
    u8 pad_q[0x12];
    s32 ai_mode;
    u8 pad_r[2];
    s16 shadow_radius;
    u32 target_dist;
    u8 pad_s[8];
    s32 saved_state;
    u8 pad_t[0x18];
    s8 flinch_decay_timer;
    union { s8 s; u8 u; } flinch_accum;
    s8 attack_cooldown;
    s8 regen_timer;
    union { s16 s; u16 u; } boss_flags;
    s8 pulse_phase;
    u8 pad_u;
    s8 eyelid_mode;
    s8 eyelid_step;
    u8 pad_v[2];
    s16 evolve_timer;
    s8 rage_count;
    u8 roof_pattern_flags;
    s8 guard_count;
    s8 blood_spray_state;
    u8 pad_w[4];
    u8 fire_fx_cooldown;
} BirkinG2Actor;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x1A5C];
        u32 f1A5C;
        u8 pad1A60[0x48];
        s32 f1AA8;
        u8 pad1AAC[4];
        s32 f1AB0;
        u8 pad1AB4[0x32];
        s16 f1AE6;
        u8 pad1AE8[0x18A];
        s16 f1C72;
        u8 pad1C74[0x30];
        s32 f1CA4;
        s32 f1CA8;
        u8 pad1CAC[8];
        u8 *f1CB4;
        u8 pad1CB8[0x18];
        void *f1CD0;
        u8 pad1CD4[0x1B];
        u8 f1CEF;
    } s18000;
} GameState_u13;
typedef struct {
    u8 pad[0x19AA8];
    s32 f19AA8;
    s32 pad19AAC;
    s32 f19AB0;
    u8 pad19AB4[0x1AC];
    s16 f19C60;
    u8 pad19C62[0x8D];
    u8 f19CEF;
} S_800c76b0_u14;
typedef struct {
    u8 pad0[4];
    s32 f4;
    u8 pad8[0x1A2];
    s16 f1AA;
    u8 pad1AC[0x3D];
    u8 f1E9;
    u8 pad1EA[8];
    s16 f1F2;
    u8 pad1F4[0x98];
    u32 f28C;
    u8 pad290[0x26];
    s8 f2B6;
    u8 pad2B7[9];
    u16 f2C0;
    u8 pad2C2[2];
    s8 f2C4;
} Work_u14;
typedef struct {
    u8 pad0[4];
    s32 f4;
    u8 pad8[0x1E0];
    s32 f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    u8 pad1F6[0x96];
    u32 f28C;
    u8 pad290[0x26];
    s8 f2B6;
} Work_u15;
typedef struct {
    u8 pad0[0x19AA8];
    s32 f19AA8;
    u8 pad19AAC[4];
    s32 f19AB0;
} GlobalC76B0_u15;
typedef struct {
    u8 pad0[0x38];
    MATRIX mtx;
    u8 pad58[0x120];
} Part29_u17;
typedef struct {
    u32 f00;
    union {
        u32 w;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } f04;
    u8 pad08[0x5E];
    s16 f66;
    u8 pad68[0x180];
    union {
        u32 w;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } f1E8;
    u8 pad1EC[0xA];
    s16 f1F6;
    u8 pad1F8[0xE];
    s8 f206;
    s8 f207;
    u8 pad208[0xC];
    u32 *f214;
    u8 pad218[0xC];
    s32 f224;
    s32 f228;
    u8 pad22C[8];
    Part29_u17 *f234;
    u8 pad238[0x37];
    u8 f26F;
    u8 pad270[0x46];
    s8 f2B6;
    u8 pad2B7;
    u16 f2B8;
} Work29_u17;
typedef struct {
    u8 pad0[0x19A3C];
    u32 f19A3C;
    u8 pad19A40[0x1C];
    u32 f19A5C;
    u8 pad19A60[0x20];
    u32 f19A80;
    u8 pad19A84[0x24];
    s32 f19AA8;
    s32 f19AAC;
    s32 f19AB0;
    u8 pad19AB4[0x32];
    s16 f19AE6;
    u8 pad19AE8[0x18A];
    s16 f19C72;
    u8 pad19C74[0x30];
    s32 f19CA4;
    s32 f19CA8;
    u8 pad19CAC[8];
    Part29_u17 *f19CB4;
    u8 pad19CB8[0x18];
    Work29_u17 *f19CD0;
    u8 pad19CD4[8];
    u8 f19CDC;
    u8 pad19CDD[0x12];
    u8 f19CEF;
} GameState_u17;
typedef struct {
    u32 w;
} U32Wrap;
typedef struct {
    u8 pad0[0x19A7A];
    u16 unk_19A7A;
    u8 pad1[0x19AA8 - 0x19A7C];
    s32 unk_19AA8;
    s32 pad2;
    s32 unk_19AB0;
    u8 pad3[0x19CEF - 0x19AB4];
    u8 unk_19CEF;
} GlobalC76B0_u18;
typedef struct {
    u8 pad0[0x19AA8];
    s32 unk19AA8;
    s32 unk19AAC;
    s32 unk19AB0;
} S_800c76b0_u19;
typedef struct {
    u8 pad00[4];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f04;
    u8 pad08[0x1A2];
    u16 f1AA;
    u8 pad1AC[0x34];
    s16 f1E0;
    u8 pad1E2[6];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    u8 pad1F6[0x96];
    u32 f28C;
} Work_u20;
typedef struct {
    u8 pad00[0x19AA8];
    s32 f19AA8;
    s32 pad19AAC;
    s32 f19AB0;
    u8 pad19AB4[0x1BE];
    s16 f19C72;
} GState_u20;
typedef struct {
    s32 m[8];
} MATRIX_u22;
typedef struct {
    u8 pad00[0x38];
    MATRIX_u22 mtx;
    u8 pad58[0x120];
} Part;
typedef struct {
    u32 f00;
    union {
        u32 w;
        struct {
            u8 f04;
            u8 f05;
            u8 f06;
            u8 f07;
        } b;
    } st;
    u8 pad08[0x5E];
    s16 f66;
    u8 pad68[0x180];
    u32 f1E8;
    u8 pad1EC[0x1A];
    s8 f206;
    u8 pad207[0xD];
    u32 *f214;
    u8 pad218[0xC];
    s32 f224;
    s32 f228;
    u8 pad22C[0x8];
    Part *f234;
    u8 pad238[0x7E];
    u8 f2B6;
    u8 pad2B7;
    u16 f2B8;
} Work_u22;
typedef struct {
    u8 pad0[0x19AA8];
    s32 f19AA8;
    s32 pad1;
    s32 f19AB0;
    u8 pad2[0x19CA4 - 0x19AB4];
    s32 f19CA4;
    s32 f19CA8;
    u8 pad3[0x19CB4 - 0x19CAC];
    u8 *f19CB4;
    u8 pad4[0x19CD0 - 0x19CB8];
    Work_u22 *f19CD0;
    u8 pad5[0x19CEF - 0x19CD4];
    u8 f19CEF;
} S_c76b0;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x1A5C];
        u32 f1A5C;
    } s18000;
} GameState_u24;
typedef struct { s16 a; s16 b; } Pos16;
typedef struct {
    s16 x;
    s16 z;
} Pair2;
typedef struct {
    u8 pad0[6];
    u8 f6;
    u8 pad7[0x21];
    s32 f28;
    u8 pad2C[4];
    s32 f30;
    u8 pad34[0x32];
    s16 f66;
    u8 pad68[0x142];
    u16 f1AA;
    u8 pad1AC[0x3C];
    s32 f1E8;
    u8 pad1EC[6];
    s16 f1F2;
    s16 f1F4;
    s16 f1F6;
    u8 pad1F8[0x77];
    u8 f26F;
    u8 pad270[0x48];
    u16 f2B8;
} Work_u26;
typedef struct {
    u32 f00;
    u8 pad04[0x34];
    MATRIX mtx;
    u8 pad58[8];
    s32 f60;
    u8 pad64[0x114];
} Part29_u28;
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
    u8 pad08[0x24];
    s32 f2C;
    u8 pad30[0x36];
    s16 f66;
    u8 pad68[0x180];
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
    s8 f207;
    u8 pad208[0xC];
    u32 *f214;
    u8 pad218[0x1C];
    Part29_u28 *f234;
    u8 pad238[0x37];
    u8 f26F;
    u16 f270;
} Work29_u28;
typedef struct {
    u8 pad0[0x19AA8];
    s32 f19AA8;
    s32 f19AAC;
    s32 f19AB0;
    u8 pad19AB4[0x200];
    Part29_u28 *f19CB4;
    u8 pad19CB8[0x18];
    Work29_u28 *f19CD0;
    u8 pad19CD4[0x1B];
    u8 f19CEF;
} GameState_u28;
typedef struct {
    u8 pad0[0x38];
    MATRIX mtx;
    u8 pad58[0x120];
} Part29_u32;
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
    u8 pad08[0x5E];
    s16 f66;
    u8 pad68[0x180];
    union {
        u32 w;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } f1E8;
    u8 pad1EC[0xA];
    s16 f1F6;
    u8 pad1F8[0xE];
    s8 f206;
    s8 f207;
    u8 pad208[0xC];
    u32 *f214;
    u8 pad218[0xC];
    s32 f224;
    s32 f228;
    u8 pad22C[8];
    Part29_u32 *f234;
    u8 pad238[0x7E];
    s8 f2B6;
    u8 pad2B7;
    u16 f2B8;
} Work29_u32;
typedef struct {
    u8 pad0[0x19A5C];
    u32 f19A5C;
    u8 pad19A60[0x48];
    s32 f19AA8;
    s32 f19AAC;
    s32 f19AB0;
    u8 pad19AB4[0x1F0];
    s32 f19CA4;
    s32 f19CA8;
    u8 pad19CAC[8];
    Part29_u32 *f19CB4;
    u8 pad19CB8[0x18];
    Work29_u32 *f19CD0;
    u8 pad19CD4[8];
    u8 f19CDC;
    u8 pad19CDD[0x12];
    u8 f19CEF;
} GameState_u32;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x1AAA];
        s16 f1AAA;
        u8 pad1AAC[6];
        s16 f1AB2;
    } s18000;
} GameState_u1;
typedef struct {
    u8 pad0[0x38];
    u8 f38[0x140];
} Part29_u1;
typedef struct {
    u8 pad0[0x66];
    s16 f66;
    u8 pad68[0x1CC];
    Part29_u1 *f234;
} Work29_u1;
typedef struct {
    u8 pad00[0x2A];
    s16 f2A;
    u8 pad2C[6];
    s16 f32;
    u8 pad34[0x234 - 0x34];
    BirkinG2ModelPart *f234;
    u8 pad238[0x26E - 0x238];
    u8 f26E;
    u8 pad26F[0x2C5 - 0x26F];
    u8 f2C5;
    s8 f2C6;
    u8 pad2C7;
    u16 f2C8;
} Enemy;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x1AAA];
        s16 f1AAA;
        u8 pad1AAC[6];
        s16 f1AB2;
    } s18000;
} GameState_u2_2;
typedef struct {
    u8 pad0[0x19A5C];
    s32 f19A5C;
    u8 pad1[0x19D40 - 0x19A60];
    s32 *f19D40;
} S_800c76b0_u2;
typedef struct {
    u32 f00;
    u8 pad04[0x34];
    u8 f38[0xF8];
    u32 f130;
    u32 f134;
    u8 pad138[0x40];
} Part29_u2;
typedef struct {
    u8 pad0[6];
    u8 f06;
    u8 pad07[0x21];
    u8 f28[0x3E];
    s16 f66;
    u8 pad68[0x180];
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
    u8 pad1F6[0x3E];
    Part29_u2 *f234;
    u8 pad238[0x24];
    u8 f25C;
    u8 pad25D[0x12];
    u8 f26F;
} Work29_u2;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x1A5C];
        u32 f1A5C;
        u8 pad1A60[0x86];
        u16 f1AE6;
    } s18000;
} GameState_u7;
typedef struct {
    u8 pad0[0xC];
    s16 fC;
} Sub120;
typedef struct {
    u8 pad0[0x120];
    Sub120 *f120;
} Work1;
typedef struct {
    u8 pad0[0x2BC];
    s8 f2BC;
    u8 f2BD;
    u16 f2BE;
} Work0;
typedef struct {
    u8 pad00[0xC];
    s16 f0C;
} Inner;
typedef struct {
    u8 pad00[0x120];
    Inner *f120;
} Sub;
typedef struct {
    u8 pad00[0x2BB];
    s8 f2BB;
    u8 pad2BC;
    u8 f2BD;
    u16 f2BE;
} Work_u2;

extern s32 g_player_actor;
extern void (*k_birkin_g2_main_state_tbl[])(void *, s32, s32);
extern s8 g_birkin_g2_eye_uv_target_x;
extern s8 g_birkin_g2_eye_uv_target_y;
extern Chunk15 k_birkin_g2_eye_poly_ids;
extern s8 g_birkin_g2_eye_uv_x;
extern s8 g_birkin_g2_eye_uv_y;
extern s16 g_birkin_g2_eye_uv_vel_x;
extern s16 g_birkin_g2_eye_uv_vel_y;
extern s32 k_birkin_g2_move_mode_tbl;
extern void (*k_birkin_g2_phase1_think_tbl[])(void *);
extern void (*k_birkin_g2_phase1_exec_tbl[])(void *, s32, s32);
extern void (*k_birkin_g2_phase2_think_tbl[])(void *);
extern void (*k_birkin_g2_phase2_exec_tbl[])(void *, s32, s32);
extern s32 k_birkin_g2_roof_think_tbl;
extern s32 k_birkin_g2_roof_exec_tbl;
extern s32 g_sca_query_hit_flags;
extern s32 k_gte_identity_mtx;
extern u8 k_birkin_g2_flinch_weight_tbl[];
extern s32 k_birkin_g2_event_grab_tbl;
extern s32 k_birkin_g2_pl_death_tbl;
extern s32 g_em_eyeball_tex_slot;
extern void (*k_birkin_g2_eyelid_morph_tbl[])(void *);

extern void actor_trigger_anim_sfx(void *);
extern void ik_calc_head_yaw_offset(void *, s32, s16 *);
extern void col_resolve_actor_all(void *);
extern void col_check_actor_bg(void *, s32);
extern void blk_path_update_enemy_route(void *, Vec16 *, s32, s32);
extern void shadow_alloc_slot(void *, s32, u32, s32, void *);
extern s32 geom2d_point_in_quad(void *, s32);
extern void actor_sync_grapple_origin(void *, s32, s32, s32);
extern s32 actor_set_defeated_flag();
extern void pad_rumble_add_ramp(s32, s32, s32, s32);
extern void sndmgr_play_footstep_sfx(s32, s32, Work29_u2 *);
extern void actor_scroll_part_tex_uv(s32, s16, s16, s32);
extern s32 gte_comp_matrix_asm();
s32 birkin_g2_stain_claws_blood(void *arg0);
void birkin_g2_spawn_fire_fx(void *arg0);
void birkin_g2_spawn_acid_fx(void *arg0);
void birkin_g2_spawn_grenade_fx(void *arg0);
void birkin_g2_spawn_rocket_fx(void *arg0);
void birkin_g2_spawn_spark_fx(Work29_u1 *arg0);
void birkin_g2_update_blood_spray(Enemy *arg0);
void birkin_g2_damage_flinch(void *arg0, s32 arg1, s32 arg2);
void birkin_g2_die_collapse(BirkinG2Actor *arg0, s32 arg1, s32 arg2);
void birkin_g2_player_grab_update(void *arg0);
void birkin_g2_player_death_update(void *arg0);
void birkin_g2_update_eyeball_uv(s32 arg0, s32 arg1);
void birkin_g2_update_eyelid_morph(void *arg0, void *arg1);
void birkin_g2_get_right_claw_matrix(void *arg0, s32 arg1);
void birkin_g2_get_left_hand_matrix(void *arg0, s32 arg1);

void birkin_g2_update(Work29 *arg0) {
    extern void gte_rot_matrix_yxz(void *, void *);

    extern u32 actor_rand_u8(void);
    extern void morph_anim_eval_part_and_bones(void *, Part29 *);
    extern GameState g_game_state;
    extern Vec16 g_player_pos;
    extern s8 k_birkin_g2_body_pulse_curve[];

    s32 pad[2];
    Vec16 vec;
    s16 lim[2] = { 500, 0 };
    s16 sp30;
    Part29 *p;
    vec = g_player_pos;
    blk_path_update_enemy_route(arg0, &vec, 0, 0);
    if (!(g_game_state.s18000.f1A60 & 0x20000000)) {
        if (arg0->f26F & 0x7F) {
            arg0->f26F--;
        }
        if (arg0->f2B8 & 2) {
            arg0->f2B4--;
            if (arg0->f2B4 == 0xFF) {
                if (arg0->f2B5 != 0) {
                    arg0->f2B5--;
                }
                arg0->f2B4 = 15;
                if (arg0->f2B5 == 0) {
                    arg0->f2B8 &= ~2;
                }
            }
        }
        if (arg0->f1F2 < 501) {
            if (arg0->f2C0 != 0) {
                arg0->f2C0--;
            }
        }
        if (!(g_game_state.s18000.f1A3C & 0x20)) {
            arg0->f2B7--;
            if (arg0->f2B7 == 0xFF && arg0->f2C0 != 0) {
                arg0->f2B7 = 7;
                if (arg0->f1F2 > 0 && arg0->f1F2 < lim[arg0->f1AA & 1]) {
                    arg0->f1F2++;
                }
            }
        }
        if (arg0->f2B6 != 0) {
            arg0->f2B6--;
        }
        if (arg0->f2CA != 0) {
            arg0->f2CA--;
        }
        if (arg0->f2B8 & 0x20) {
            p = &arg0->f234[1];
            p->f120->f0C = 0x1000 - (k_birkin_g2_body_pulse_curve[arg0->f2BA] * 16);
            morph_anim_eval_part_and_bones(arg0, p);
            p = &arg0->f234[2];
            p->f120->f0C -= (1 - ((arg0->f2BA & 1) * 2)) << 7;
            p->f120->f10 += (1 - ((arg0->f2BA & 1) * 2)) << 7;
            morph_anim_eval_part_and_bones(arg0, p);
            arg0->f2BA = (arg0->f2BA + 1) & 0x3F;
            if ((arg0->f2BA) & 0x10) {
                g_birkin_g2_eye_uv_target_x = 7 - ((actor_rand_u8() & 0xFF) % 15);
                g_birkin_g2_eye_uv_target_y = 7 - ((actor_rand_u8() & 0xFF) % 15);
            }
        }
        k_birkin_g2_main_state_tbl[arg0->f04](arg0, arg0->f1A4, arg0->f218);
        birkin_g2_update_blood_spray(arg0);
        arg0->f250 = &g_player_actor;
        ik_calc_head_yaw_offset(arg0, arg0->f66, &sp30);
        sp30 &= 0xFFF;
        if (sp30 >= 0x801) {
            sp30 -= 0xFFF;
        }
        p = &arg0->f234[3];
        p->f5A += sp30;
        gte_rot_matrix_yxz(p->f58, p->f08);
        p->f5A -= sp30;
        birkin_g2_update_eyeball_uv(arg0, &arg0->f234[4]);
        birkin_g2_update_eyelid_morph(arg0, &arg0->f234[4]);
        actor_trigger_anim_sfx(arg0);
        col_resolve_actor_all(arg0);
        col_check_actor_bg(arg0, 0x400);
    }
}

void birkin_g2_unused_stub(void) {

}

void birkin_g2_init(BirkinG2Actor *arg0, s32 arg1, s32 arg2) {
    extern u16 g_birkin_g2_eye_uv_acc_x;
    extern u16 g_birkin_g2_eye_uv_acc_y;

    extern u32 actor_rand_u8(void);
    extern void morph_anim_eval_part_and_bones(void *, void *);
    extern void skelanim_step_euler_keyframe(void *, s32, s32, s32);
    extern GameState_u2 g_game_state;

    s32 pad[2];
    Chunk15 sp20 = k_birkin_g2_eye_poly_ids;
    BirkinG2ModelPart *p;
    s32 i;

    arg0->state.s = 0x01000000;
    arg0->hp.s = 0x2BC;
    arg0->rot_ofs_z = 0;
    arg0->rot_ofs_y = 0;
    arg0->rot_ofs_x = 0;
    arg0->invuln_flags.s = 0;
    if (g_game_state.s18000.f1A3C & 0x20) {
        arg0->hp.s = 0x258;
    }
    arg0->hit_zone_count = 3;
    arg0->anim_aux_a = 0;
    arg0->anim_aux_b = 0;
    arg0->anim_aux_c = 0;
    arg0->grapple_flags.s = 0;

    p = &arg0->parts[3];
    p->stain.h.a2 = 0x20;
    p->stain.h.a3 = 0x20;
    p->stain.h.a4 = 0x264;
    p->stain.h.a5 = 0x138;
    p->stain.h.a0 = 0;
    p->stain.h.a1 = 0;

    arg0->regen_timer = 5;
    arg0->evolve_timer = 0x7D0;
    arg0->flinch_decay_timer = 0;
    arg0->flinch_accum.s = 0;
    arg0->attack_cooldown = 0;
    arg0->pulse_phase = 0;
    arg0->eyelid_mode = 0;
    arg0->eyelid_step = 0;
    arg0->rage_count = 0;
    arg0->roof_pattern_flags = 0;
    arg0->guard_count = 0;
    g_birkin_g2_eye_uv_x = 0;
    g_birkin_g2_eye_uv_y = 0;
    g_birkin_g2_eye_uv_vel_x = 0;
    g_birkin_g2_eye_uv_vel_y = 0;
    g_birkin_g2_eye_uv_acc_x = 0;
    g_birkin_g2_eye_uv_acc_y = 0;
    g_birkin_g2_eye_uv_target_x = 0;
    g_birkin_g2_eye_uv_target_y = 0;
    arg0->ai_mode = 1;
    arg0->boss_flags.s = 0;
    arg0->col_cx = 0;
    arg0->col_ymin = -0x5DC;
    arg0->col_rx1.s = 0x384;
    arg0->col_ymax = 0x5DC;
    arg0->shadow_radius = 0x320;
    arg0->flags |= 0x0C000000;
    arg0->col_rz1.s = 0x384;
    arg0->col_rx0.s = 0x384;
    arg0->col_rz0.s = 0x384;
    arg0->col_cz = 0;
    arg0->anim.w = 0;
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
    shadow_alloc_slot(&arg0->shadow, 0, 0x03200384, 0, &arg0->parts[0].world.tr.tx);
    i = 18;
    g_game_state.s18000.f298[arg0->actor_id - 0x10] = birkin_g2_player_grab_update;
    g_game_state.s18000.f398[arg0->actor_id - 0x10] = birkin_g2_player_death_update;
    p = arg0->parts;
    arg0->flags |= 4;
    do {
        p->color = 0x808080;
        p++;
        i--;
    } while (i != 0);

    p = &arg0->parts[1];
    p->morph_weights->weight_a.s = 0;
    morph_anim_eval_part_and_bones(arg0, p);

    p = &arg0->parts[2];
    p->morph_weights->weight_a.s = 0;
    p->morph_weights->weight_b.s = 0;
    morph_anim_eval_part_and_bones(arg0, p);

    arg0->state.sb.ssub = 7;
    arg0->anim.w = 0x13000000;
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);

    p = &arg0->parts[2];
    p->morph_weights->weight_a.s = 0x1000;
    p->morph_weights->weight_b.s = 0;
    morph_anim_eval_part_and_bones(arg0, p);

    p = &arg0->parts[4];
    p->morph_weights->weight_a.s = 0x1000;
    morph_anim_eval_part_and_bones(arg0, p);

    p = &arg0->parts[6];
    p->flags |= 0x400;
    p->scale_x = 0x800;
    p->scale_y = 0x200;
    p->scale_z = 0x800;

    p = &arg0->parts[7];
    p->flags |= 0x400;
    p->scale_x = 0x800;
    p->scale_y = 0x200;
    p->scale_z = 0x800;

    p = &arg0->parts[8];
    p->flags |= 0x400;
    p->scale_x = 0x800;
    p->scale_y = 0x200;
    p->scale_z = 0x800;

    p = &arg0->parts[3];
    p->flags |= 0x400;
    p->scale_x = 0x1000;
    p->scale_y = 0x200;
    p->scale_z = 0x1000;

    if ((arg0->mode_flags & 0xFFF) == 2) {
        arg0->timer = 0x3C;
        arg0->hp.s = 0x1388;
        arg0->flags |= 2;
        arg0->roof_pattern_flags |= (actor_rand_u8() & 1) * 0x10;
        arg0->shadow->active = 0;
        i = 18;
        p = arg0->parts;
        arg0->state.sb.ssub = 0;
        arg0->state.sb.sphase = 3;
        do {
            i--;
            p->flags |= 0x4000;
            p++;
        } while (i != 0);
        arg0->parts[6].flags &= ~0x400;
        arg0->parts[7].flags &= ~0x400;
        arg0->parts[8].flags &= ~0x400;
    }
    if ((arg0->mode_flags & 0xFFF) == 3) {
        arg0->hp.s = 0x1388;
        arg0->flags |= 0xA;
        arg0->shadow->active = 0;
        i = 18;
        p = arg0->parts;
        arg0->state.sb.ssub = 9;
        arg0->state.sb.sphase = 0;
        do {
            i--;
            p->flags |= 0x4000;
            p++;
        } while (i != 0);
        arg0->parts[6].flags &= ~0x400;
        arg0->parts[7].flags &= ~0x400;
        arg0->parts[8].flags &= ~0x400;
    }
}

void birkin_g2_move(void *arg0, s32 arg1, s32 arg2) {
    ((s32 (*)()) (&k_birkin_g2_move_mode_tbl)[(*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0x3F])();
}

void birkin_g2_move_phase1(void *arg0, s32 arg1, s32 arg2) {
    k_birkin_g2_phase1_think_tbl[(*(u8 *)((s8 *)(arg0) + (5)))](arg0);
    k_birkin_g2_phase1_exec_tbl[(*(u8 *)((s8 *)(arg0) + (5)))](arg0, arg1, arg2);
}

void birkin_g2_move_phase2(void *arg0, s32 arg1, s32 arg2) {
    k_birkin_g2_phase2_think_tbl[(*(u8 *)((s8 *)(arg0) + (5)))](arg0);
    k_birkin_g2_phase2_exec_tbl[(*(u8 *)((s8 *)(arg0) + (5)))](arg0, arg1, arg2);
}

void birkin_g2_move_roof_ambush(Work *arg0, s32 arg1, s32 arg2) {
    ((s32 (*)(Work *)) (&k_birkin_g2_roof_think_tbl)[arg0->unk5])(arg0);
    ((s32 (*)(Work *, s32, s32)) (&k_birkin_g2_roof_exec_tbl)[arg0->unk5])(arg0, arg1, arg2);
}

void birkin_g2_idle_think(s32 arg0) {
    extern s32 actor_calc_turn_step_xz();
    extern S_800c76b0 g_game_state;

    actor_calc_turn_step_xz(arg0, g_game_state.unk19AA8, g_game_state.unk19AB0, 0x400);
    actor_calc_turn_step_xz(arg0, g_game_state.unk19AA8, g_game_state.unk19AB0, 0x320);
    (*(s8 *)((s8 *)(arg0) + (5))) = 1;
}

s32 birkin_g2_idle_exec(s32 arg0, s32 arg1, s32 arg2) {
    extern s32 skelanim_step_euler_keyframe();

    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {                              
    case 0:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x1F00;
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s8 *)((s8 *)(arg0) + (0x207))) = 1;
        (*(s8 *)((s8 *)(arg0) + (0x206))) = 1;
        (*(u8 *)((s8 *)(arg0) + (0x25C))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x25C))) & 0xFD);
        
    case 1:
        return skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80);
    default:
        return 1;
    }
}

void birkin_g2_walk_phase1_think(Work_u9 *arg0) {
    extern s32 actor_calc_turn_step_xz(Work_u9 *, s32, s32, s32);
    extern u32 actor_rand_u8(void);
    extern GState g_game_state;

    s32 pad[14];
    s32 flag = 0;
    u32 dist = arg0->f28C;
    s16 r1, r2, r3;

    r1 = actor_calc_turn_step_xz(arg0, g_game_state.f19AA8, g_game_state.f19AB0, 0x4C8);
    r2 = actor_calc_turn_step_xz(arg0, g_game_state.f19AA8, g_game_state.f19AB0, 0x270);
    r3 = actor_calc_turn_step_xz(arg0, g_game_state.f19AA8, g_game_state.f19AB0, 0x400);

    if (arg0->f2C0 == 0 || arg0->f1F2 < 100) {
        arg0->f1AA = 1;
        arg0->f04 = 0x01060000;
        return;
    }
    if (r3 == 0 && dist < 1500) {
        arg0->f04 = 0x01050000;
        arg0->f1F4 = 40;
        return;
    }
    if (arg0->f2B6 == 0 && g_game_state.f19CEF == 0 && r3 == 0 && dist < 3400 && dist > 2500) {
        arg0->f04 = 0x01020000;
        flag = 1;
    }
    if (dist < 2500 && r1 == 0 && g_game_state.f19CEF == 0 && arg0->f2B6 < 10) {
        arg0->f04 = 0x01040000;
        flag = 1;
    }
    if (arg0->f2B6 != 0 && g_game_state.f19CEF == 0 && r2 == 0 && dist < 3400) {
        if ((g_game_state.f19A7A & 4) && !(actor_rand_u8() & 3)) {
            arg0->f04 = 0x01080000;
            flag = 1;
        }
    }
    if (g_game_state.f19C72 != 0 && g_game_state.f19C72 < 60 && flag == 1) {
        if (++arg0->f2C4 < 3) {
            arg0->f04 = 0x01030000;
        } else {
            arg0->f2C4 = 0;
        }
    }
}

void birkin_g2_walk_phase2_think(void *arg0) {
    extern s32 actor_calc_turn_step_xz();
    extern S_800c76b0_u10 g_game_state;

    u8 pad[56];
    s16 temp_s0;
    u32 temp_s2;

    temp_s2 = (*(u32 *)((s8 *)(arg0) + (0x28C)));
    actor_calc_turn_step_xz(arg0, g_game_state.unk19AA8, g_game_state.unk19AB0, 0x5F4);
    temp_s0 = actor_calc_turn_step_xz(arg0, g_game_state.unk19AA8, g_game_state.unk19AB0, 0x270);
    if (((s16) actor_calc_turn_step_xz(arg0, g_game_state.unk19AA8, g_game_state.unk19AB0, 0x400) == 0) && (temp_s2 < 0x5DCU)) {
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x01050000;
    }
    if ((*(u8 *)((s8 *)(arg0) + (0x2B6))) == 0) {
        if (g_game_state.unk19CEF == 0) {
            if ((temp_s0 == 0) && (temp_s2 < 0xBB8U)) {
                (*(s32 *)((s8 *)(arg0) + (4))) = 0x01020000;
            }
        }
    }
}

void birkin_g2_walk_exec(Work_u11 *arg0, s32 arg1, s32 arg2) {
    extern void actor_apply_local_vel_xz(void *, s32);
    extern void actor_turn_toward_xz(void *, s32, s32, s32);
    extern s32 actor_calc_turn_step_xz(void *, s32, s32, s32);
    extern void actor_extract_anim_root_delta(void *, s32, s32, s32);
    extern u32 actor_rand_u8(void);
    extern void sndmgr_queue_actor_sfx(s32, void *);
    extern s32 skelanim_step_euler_keyframe(void *, s32, s32, s32);
    extern GlobalC76B0 g_game_state;

    switch (*((u8 *)arg0 + 6)) {
    case 0:
        arg0->f1E8 = 0x01001F00;
        if (arg0->f1AA & 1) {
            arg0->f1E8 = 0x02001F00;
        }
        *((u8 *)arg0 + 6) = 1;
        arg0->f1F4 = 0;
    case 1:
        if (!(arg0->f1AA & 1)) {
            actor_turn_toward_xz(arg0, arg0->f260, arg0->f262, 0x20);
            if (actor_calc_turn_step_xz(arg0, arg0->f260, arg0->f262, 0x338) != 0) {
                actor_turn_toward_xz(arg0, arg0->f260, arg0->f262, 0x30);
            }
        } else {
            actor_turn_toward_xz(arg0, arg0->f260, arg0->f262, 8);
            if (actor_calc_turn_step_xz(arg0, arg0->f260, arg0->f262, 0x338) != 0) {
                actor_turn_toward_xz(arg0, arg0->f260, arg0->f262, 0x10);
            }
        }
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        if (*((u8 *)arg0 + 0x1EA) >= 0x10) {
            arg0->f1E0 >>= 1;
        }
        if (geom2d_point_in_quad(&arg0->f28, g_game_state.f18290) == 0) {
            arg0->f1E0 += 0x14;
        }
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80) != 0) {
            arg0->f1F4++;
            if (arg0->f1AA & 1) {
                if (actor_rand_u8() & 1) {
                    sndmgr_queue_actor_sfx(9, arg0);
                }
            }
            if (!(arg0->f1AA & 1) && !(arg0->f1F4 & 1)) {
                sndmgr_queue_actor_sfx(0xD, arg0);
            }
        }
        actor_apply_local_vel_xz(arg0, 0);
        break;
    }
}

void birkin_g2_claw_combo_think(void) {

}

void birkin_g2_claw_combo_exec(BirkinG2Actor *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_atan2_xz();

    extern s32 actor_apply_local_vel_xz();
    extern s32 actor_turn_toward_xz();
    extern s32 actor_calc_turn_step_xz();
    extern s32 actor_offset_within_xz_dist();
    extern s32 actor_extract_anim_root_delta();
    extern u32 actor_rand_u8(void);
    extern s32 esp_spawn_basic();
    extern s32 gte_apply_matrix_sv_asm();
    extern s32 pad_rumble_add_small();
    extern s32 pad_rumble_add_large();
    extern s32 pl_apply_damage();
    extern s32 sca_query_floor_ceil_y();
    extern s32 sndmgr_queue_actor_sfx();
    extern s32 skelanim_step_euler_keyframe();
    extern GameState_u13 g_game_state;
    extern s32 g_player_state_word;
    extern s32 g_player_pos;

    SVECTOR sp10;
    SVECTOR sp18;
    MATRIX sp20;
    s32 r;

    switch (arg0->state.b.phase) {
    case 0:
        arg0->anim.w = 0x06000F00;
        arg0->state.b.phase = 1;
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        arg0->phase_flags.s = 0;
        arg0->blood_timer.s = 0;
        arg0->aux_counter.s = 0;
        if (g_game_state.s18000.f1C72 >= 0x3D) {
            arg0->anim.b.frame = 0xF;
            actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        }
    case 1:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        if (arg0->anim.b.blend != 0) {
            arg0->vel_x.s >>= 1;
            arg0->vel_z >>= 1;
        }
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100) != 0) {
            arg0->state.s = 0x01010000;
            arg0->attack_cooldown = 0x14;
            arg0->boss_flags.u &= 0xFF7F;
        }
        actor_apply_local_vel_xz(arg0, 0);
        if ((u32)(arg0->anim.b.frame - 6) < 0xDU && arg0->phase_flags.s == 0) {
            actor_turn_toward_xz(arg0, g_game_state.s18000.f1AA8, g_game_state.s18000.f1AB0, 8);
            if (arg0->target_dist >= 0xED9U || actor_calc_turn_step_xz(arg0, g_game_state.s18000.f1AA8, g_game_state.s18000.f1AB0, 0x590) != 0) {
                arg0->state.s = 0x01010000;
                arg0->attack_cooldown = 0xA;
            }
        }
        if (arg0->anim.b.frame == 0x28 && arg0->target_dist < 0xBB8U && arg0->phase_flags.s == 0) {
            arg0->anim.w = 0x07000F00;
            arg0->phase_flags.s = 1;
            if ((g_game_state.s18000.f1CEF & 0x80) && g_game_state.s18000.f1C72 > 0) {
                g_game_state.s18000.f1CEF = 0;
            }
        }
        if (*arg0->anim_event_flags & 0x30000) {
            s32 hit;
            arg0->boss_flags.u |= 0x80;
            actor_turn_toward_xz(arg0, g_game_state.s18000.f1AA8, g_game_state.s18000.f1AB0, 0x20);
            if (arg0->phase_flags.s != 0) {
                if (actor_calc_turn_step_xz(arg0, g_game_state.s18000.f1AA8, g_game_state.s18000.f1AB0, 0x400) != 0) {
                    arg0->yaw.u += 0x80;
                }
            }
            sp10.vy = -0x12C;
            sp10.vx = 0;
            sp10.vz = 0;
            sp18.vx = 0;
            sp18.vy = 0x190;
            sp18.vz = 0;
            birkin_g2_get_right_claw_matrix(arg0, &sp20);
            hit = 0;
            if (actor_offset_within_xz_dist(&sp20, &g_player_pos, 0x4B0, &sp10) != 0 || actor_offset_within_xz_dist(&sp20, &g_player_pos, 0x4B0, &sp18) != 0) {
                hit = 1;
            }
            if (hit != 0 && g_game_state.s18000.f1CEF == 0) {
                s32 ang;
                s32 cond;
                s32 side;
                do {
                    do {
                        ang = ((g_game_state.s18000.f1AE6 - (s16)(actor_atan2_xz(arg0->pos_x.h.lo, arg0->pos_z.h.lo, (s16)g_game_state.s18000.f1AA8, (s16)g_game_state.s18000.f1AB0) - 0x400)) + 0x400) & 0xFFF;
                    } while (0);
                } while (0);
                cond = (ang < 0x800);
                side = cond;
                if ((((u32)side) << 1) & 1U) {
                    side = 0;
                }
                if (arg0->phase_flags.s != 0) {
                    side = cond ^ 1;
                }
                pl_apply_damage(0x14, 1);
                g_game_state.s18000.f1CD0 = arg0;
                g_game_state.s18000.f1CEF |= 0x80;
                g_game_state.s18000.f1CA4 = arg0->grapple_data_a;
                g_game_state.s18000.f1CA8 = arg0->grapple_data_b;
                g_player_state_word = ((side | 2) << 16) + 0x02000000;
                arg0->blood_timer.s = 6;
                arg0->boss_flags.u &= ~1;
                sndmgr_queue_actor_sfx(3, arg0);
                birkin_g2_stain_claws_blood(arg0);
                pad_rumble_add_small(8, 0);
                pad_rumble_add_large(8, 0xFA, 4);
            }
            sp10.vx = 0;
            sp10.vy = 0x3E8;
            sp10.vz = 0;
            gte_apply_matrix_sv_asm(&sp20, &sp10, &sp10);
            sp20.t[0] += sp10.vx;
            sp20.t[1] += sp10.vy;
            sp20.t[2] += sp10.vz;
            sca_query_floor_ceil_y(sp20.t, 0x258, 0x8000, 1);
            if (g_sca_query_hit_flags != 0) {
                BirkinG2ModelPart *p0 = arg0->parts;
                MATRIX *p0b;
                sp10.vx = 0;
                sp10.vy = 0x3E8;
                sp10.vz = 0;
                p0[6].world.mtx = sp20;
                p0b = &p0[6].world.mtx;
                esp_spawn_basic(0x01061FA0, arg0->yaw.s, p0b, &sp10);
                sp10.vx = (u16)sp10.vx - ((actor_rand_u8() & 0x7F) - 0x40U);
                esp_spawn_basic(0x01061FA0, arg0->yaw.s, p0b, &sp10);
                sp10.vy = (u16)sp10.vy - ((actor_rand_u8() & 0xFF) - 0x80U);
                esp_spawn_basic(0x01061FA0, arg0->yaw.s, p0b, &sp10);
                sp10.vz = (u16)sp10.vz - ((actor_rand_u8() & 0x7F) - 0x40U);
                esp_spawn_basic(0x01061FA0, arg0->yaw.s, p0b, &sp10);
                if (arg0->aux_counter.s == 0) {
                    sndmgr_queue_actor_sfx(7, arg0);
                    arg0->aux_counter.s = 7;
                }
            }
        }
        g_game_state.s18000.f1A5C &= ~8;
        if (arg0->aux_counter.s != 0) {
            arg0->aux_counter.s -= 1;
            g_game_state.s18000.f1A5C |= 8;
        }
        if (arg0->blood_timer.s != 0) {
            BirkinG2ModelPart *p1;
            MATRIX *p1b;
            u8 *p2;
            arg0->blood_timer.s -= 1;
            birkin_g2_get_right_claw_matrix(arg0, &sp20);
            sp10.vx = 0x100 - ((actor_rand_u8() & 0xFF) * 2);
            sp10.vy = 0x4E8 - ((actor_rand_u8() & 0xFF) * 2);
            sp10.vz = 0x100 - ((actor_rand_u8() & 0xFF) * 2);
            p1 = arg0->parts;
            p1[6].world.mtx = sp20;
            p1b = &p1[6].world.mtx;
            esp_spawn_basic(((actor_rand_u8() & 0xFF) * 4) | 0x1000, arg0->yaw.s, p1b, &sp10);
            p2 = g_game_state.s18000.f1CB4;
            sp10.vx = 0x100 - ((actor_rand_u8() & 0xFF) * 2);
            sp10.vy = 0;
            sp10.vz = 0x100 - ((actor_rand_u8() & 0xFF) * 2);
            esp_spawn_basic(((actor_rand_u8() & 0xFF) * 4) | 0x1000, 0, p2 + 0x38, &sp10);
        }
        break;
    }
}

void birkin_g2_stalk_think(Work_u14 *arg0) {
    extern u8 actor_same_facing_hemi();

    extern s32 actor_calc_turn_step_xz();
    extern S_800c76b0_u14 g_game_state;

    u32 dist;
    s16 ang;

    if (arg0->f2C0 == 0 || arg0->f1F2 < 100) {
        arg0->f1AA = 1;
        arg0->f4 = 0x01060000;
        return;
    }
    dist = arg0->f28C;
    ang = actor_calc_turn_step_xz(arg0, g_game_state.f19AA8, g_game_state.f19AB0, 0x400);
    if (g_game_state.f19CEF == 0 && arg0->f1E9 >= 11) {
        if (ang == 0) {
            if (dist < 1500) {
                if (g_game_state.f19C60 > 0) {
                    if (!actor_same_facing_hemi(arg0, &g_player_actor)) {
                        arg0->f4 = 0x01040000;
                        arg0->f2C4 = 0;
                    }
                }
                if (g_game_state.f19C60 < 0) {
                    if (actor_same_facing_hemi(arg0, &g_player_actor)) {
                        arg0->f4 = 0x01040000;
                        arg0->f2C4 = 0;
                    }
                }
            }
        }
    }
    if (ang != 0 || dist > 5000) {
        if (arg0->f1E9 >= 26) {
            arg0->f4 = 0x01010000;
            arg0->f2B6 = 10;
        }
    }
}

void birkin_g2_stalk_exec(Work_u15 *arg0, s32 arg1, s32 arg2) {
    extern void actor_apply_local_vel_xz(void *, s32);
    extern void actor_turn_toward_xz(void *, s32, s32, s32);
    extern void actor_extract_anim_root_delta(void *, s32, s32, s32);
    extern u32 actor_rand_u8(void);
    extern s32 skelanim_step_euler_keyframe(void *, s32, s32, s32);
    extern GlobalC76B0_u15 g_game_state;

    s32 pad[4];

    switch (*((u8 *)arg0 + 6)) {
    case 0:
        arg0->f1E8 = 0x17000F00;
        *((u8 *)arg0 + 6) = 1;
        arg0->f1F4 = 60;
    case 1:
        if (*((u8 *)arg0 + 0x1EA) != 0) {
            actor_turn_toward_xz(arg0, g_game_state.f19AA8, g_game_state.f19AB0, 0x20);
        }
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100) != 0) {
            if (arg0->f28C < 3400) {
                if (!(actor_rand_u8() & 3)) {
                    arg0->f1E8 = 0x06000F00;
                    *((u8 *)arg0 + 6) = 3;
                    return;
                }
                arg0->f4 = 0x01020000;
                return;
            }
            arg0->f4 = 0x01010000;
            arg0->f2B6 = 15;
        }
        actor_apply_local_vel_xz(arg0, 0);
        break;
    case 3:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        actor_apply_local_vel_xz(arg0, 0);
        if (*((u8 *)arg0 + 0x1E9) == 18) {
            arg0->f4 = 0x01010000;
            arg0->f2B6 = 15;
        }
        break;
    }
}

void birkin_g2_grab_impale_think(void) {

}

void birkin_g2_grab_impale_exec(Work29_u17 *arg0, s32 arg1, s32 arg2) {
    extern void actor_apply_grapple_offset(Work29_u17 *, s32, s32, s32);

    extern void actor_apply_local_vel_xz(Work29_u17 *, s32);
    extern void actor_turn_toward_xz(Work29_u17 *, s32, s32, s32);
    extern s32 actor_offset_within_xz_dist(MATRIX *, void *, s32, SVECTOR *);
    extern void actor_extract_anim_root_delta(Work29_u17 *, s32, s32, s32);
    extern u32 actor_rand_u8(void);
    extern void esp_spawn_basic(s32, s32, MATRIX *, SVECTOR *);
    extern void gte_apply_matrix_sv_asm(MATRIX *, SVECTOR *, SVECTOR *);
    extern void pad_rumble_add_small(s32, s32);
    extern void pad_rumble_add_large(s32, s32, s32);
    extern void pl_apply_damage(s32, s32);
    extern void sca_query_floor_ceil_y(s32 *, s32, s32, s32);
    extern void sndmgr_queue_actor_sfx(s32, Work29_u17 *);
    extern s32 skelanim_step_euler_keyframe(Work29_u17 *, s32, s32, s32);
    extern GameState_u17 g_game_state;
    extern U32Wrap g_player_state_word;
    extern s32 g_player_pos;

    SVECTOR sv1;
    SVECTOR sv2;
    MATRIX mtx;

    arg0->f2B8 |= 0x80;
    switch (arg0->f04.b.b2) {
    case 0:
        arg0->f1E8.w = 0x05000F00;
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        arg0->f04.b.b2 = 1;
        actor_turn_toward_xz(arg0, g_game_state.f19AA8, g_game_state.f19AB0, 0x20);
        arg0->f207 = 0;
        arg0->f206 = 0;
    case 1:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100) != 0) {
            g_game_state.f19CEF &= 0x7F;
            arg0->f04.b.b2 = 2;
            if (g_game_state.f19C72 >= 21) {
                arg0->f04.b.b2 = 5;
                arg0->f206 = 0;
                if (!(((s32)(actor_rand_u8() & 0xFF) >> (actor_rand_u8() & 3)) & 3)) {
                    arg0->f04.w = 0x01020000;
                }
            }
            if (arg0->f207 == 0) {
                arg0->f04.w = 0x01010000;
                arg0->f2B6 = 15;
            }
        }
        actor_apply_local_vel_xz(arg0, 0);
        birkin_g2_get_left_hand_matrix(arg0, &mtx);
        arg0->f234[9].mtx = mtx;
        if ((*arg0->f214 & 0x30000) && arg0->f207 == 0) {
            actor_turn_toward_xz(arg0, g_game_state.f19AA8, g_game_state.f19AB0, 0x80);
            sv1.vx = 0;
            sv1.vy = 0;
            sv1.vz = 0;
            if (actor_offset_within_xz_dist(&mtx, &g_player_pos, 800, &sv1) != 0 && g_game_state.f19CEF == 0) {
                g_game_state.f19CEF |= 0x80;
                g_game_state.f19CD0 = arg0;
                g_game_state.f19CDC |= 0x12;
                g_game_state.f19CA4 = arg0->f224;
                g_game_state.f19CA8 = arg0->f228;
                g_player_state_word.w = 0x05000000;
                arg0->f207 = 1;
                arg0->f2B8 &= ~1;
                sndmgr_queue_actor_sfx(8, arg0);
                pad_rumble_add_small(2, 0);
                pad_rumble_add_large(15, 120, 0);
            }
        }
        if (arg0->f207 != 0 && (*arg0->f214 & 0x30000)) {
            g_game_state.f19AA8 = mtx.t[0];
            g_game_state.f19AB0 = mtx.t[2];
            if (!(arg0->f1E8.b.b1 & 3)) {
                esp_spawn_basic(0x030B17D0, arg0->f66, &g_game_state.f19CB4[4].mtx, NULL);
                esp_spawn_basic(0x030B17D0, arg0->f66, &g_game_state.f19CB4[7].mtx, NULL);
            }
        }
        if (!(*arg0->f214 & 0x30000)) {
            if (arg0->f207 != 0 && arg0->f206 == 0) {
                g_game_state.f19CEF &= 0x7F;
                arg0->f00 &= ~0x1000;
                g_player_state_word.w = 0x01000000;
                g_game_state.f19A80 &= ~0x1000;
            }
            if (!(*arg0->f214 & 0x30000) && arg0->f207 != 0) {
                actor_turn_toward_xz(arg0, g_game_state.f19AA8, g_game_state.f19AB0, 0x40);
            }
        }
        break;
    case 2:
        arg0->f1E8.w = 0x09000700;
        arg0->f04.b.b2 = 3;
        actor_turn_toward_xz(arg0, g_game_state.f19AA8, g_game_state.f19AB0, 0x800);
        g_game_state.f19CD0 = arg0;
        actor_sync_grapple_origin(&g_player_actor, arg1, arg2, 0);
        g_game_state.f19CA4 = arg0->f224;
        g_player_state_word.w = 0x06000000;
        g_game_state.f19CA8 = arg0->f228;
        g_game_state.f19CEF |= 0x80;
        arg0->f26F |= 0x80;
        arg0->f00 |= 0x1000;
        g_game_state.f19A80 |= 0x1000;
        g_game_state.f19AE6 = arg0->f66 + 0x800;
        g_game_state.f19A3C |= 0x100;
        pl_apply_damage(500, 0);
    case 3:
        {
            Part29_u17 *p;
            actor_apply_grapple_offset(arg0, arg1, arg2, 0);
            if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200) != 0) {
                arg0->f1E8.w = 0x17000F00;
                arg0->f04.b.b2 = 4;
            }
            if (arg0->f1E8.b.b1 == 6) {
                sndmgr_queue_actor_sfx(5, arg0);
                birkin_g2_stain_claws_blood(arg0);
            }
            birkin_g2_get_right_claw_matrix(arg0, &mtx);
            p = &arg0->f234[6];
            p->mtx = mtx;
            if (arg0->f1E8.b.b1 >= 7 && !(arg0->f1E8.b.b1 & 3)) {
                sv1.vx = 0x100 - (actor_rand_u8() & 0xFF) * 2;
                sv1.vy = 0x148 - (actor_rand_u8() & 0xFF);
                sv1.vz = 0x100 - (actor_rand_u8() & 0xFF) * 2;
                esp_spawn_basic(((actor_rand_u8() & 0xFF) * 4) | 0x1000, arg0->f66, &p->mtx, &sv1);
            }
        }
        break;
    case 4:
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100) != 0) {
            arg0->f1E8.b.b2 = 15;
        }
        break;
    case 5:
        arg0->f1E8.w = 0x09010700;
        arg0->f04.b.b2 = 6;
        arg0->f207 = 0;
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        actor_turn_toward_xz(arg0, g_game_state.f19AA8, g_game_state.f19AB0, 0x20);
        arg0->f206 = 0;
        arg0->f1F6 = 0;
    case 6:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200) != 0) {
            arg0->f04.w = 0x01010000;
            arg0->f2B6 = 30;
            arg0->f2B8 &= ~0x80;
            if (arg0->f207 != 0) {
                arg0->f2B6 = (actor_rand_u8() & 7) + 10;
            }
            arg0->f26F &= 0x7F;
        }
        actor_apply_local_vel_xz(arg0, 0);
        birkin_g2_get_right_claw_matrix(arg0, &mtx);
        if (*arg0->f214 & 0x30000) {
            s32 hit;
            actor_turn_toward_xz(arg0, g_game_state.f19AA8, g_game_state.f19AB0, 0x20);
            hit = 0;
            sv1.vx = 0;
            sv1.vy = 0;
            sv1.vz = 0;
            sv2.vx = 0;
            sv2.vy = 500;
            sv2.vz = 0;
            if (actor_offset_within_xz_dist(&mtx, &g_player_pos, 800, &sv1) != 0 ||
                actor_offset_within_xz_dist(&mtx, &g_player_pos, 800, &sv2) != 0) {
                hit = 1;
            }
            if (hit != 0 && g_game_state.f19CEF == 0) {
                pl_apply_damage(15, 1);
                g_game_state.f19CD0 = arg0;
                g_game_state.f19CDC |= 0x12;
                g_game_state.f19CEF |= 0x80;
                g_game_state.f19CA4 = arg0->f224;
                g_game_state.f19CA8 = arg0->f228;
                g_player_state_word.w = 0x02020000;
                arg0->f206 = 5;
                arg0->f2B8 &= ~1;
                sndmgr_queue_actor_sfx(4, arg0);
                birkin_g2_stain_claws_blood(arg0);
                arg0->f207 = 1;
                pad_rumble_add_small(8, 0);
                pad_rumble_add_large(8, 250, 4);
            }
            sv1.vx = 0;
            sv1.vy = 1000;
            sv1.vz = 0;
            gte_apply_matrix_sv_asm(&mtx, &sv1, &sv1);
            mtx.t[0] += sv1.vx;
            mtx.t[1] += sv1.vy;
            mtx.t[2] += sv1.vz;
            sca_query_floor_ceil_y(mtx.t, 600, 0x8000, 1);
            if (g_sca_query_hit_flags != 0) {
                Part29_u17 *p = &arg0->f234[6];
                sv1.vx = 0;
                sv1.vy = 1000;
                sv1.vz = 0;
                p->mtx = mtx;
                esp_spawn_basic(0x01061FA0, arg0->f66, &p->mtx, &sv1);
                sv1.vx -= (actor_rand_u8() & 0x7F) - 0x40;
                esp_spawn_basic(0x01061FA0, arg0->f66, &p->mtx, &sv1);
                sv1.vy -= (actor_rand_u8() & 0xFF) - 0x80;
                esp_spawn_basic(0x01061FA0, arg0->f66, &p->mtx, &sv1);
                sv1.vz -= (actor_rand_u8() & 0x7F) - 0x40;
                esp_spawn_basic(0x01061FA0, arg0->f66, &p->mtx, &sv1);
                if (arg0->f1F6 == 0) {
                    sndmgr_queue_actor_sfx(7, arg0);
                    arg0->f1F6 = 7;
                }
            }
        }
        g_game_state.f19A5C &= ~8;
        if (arg0->f1F6 != 0) {
            arg0->f1F6--;
            g_game_state.f19A5C |= 8;
        }
        if (arg0->f206 != 0) {
            Part29_u17 *p;
            arg0->f206--;
            birkin_g2_get_right_claw_matrix(arg0, &mtx);
            sv1.vx = 0x100 - (actor_rand_u8() & 0xFF) * 2;
            sv1.vy = 0x4E8 - (actor_rand_u8() & 0xFF) * 2;
            sv1.vz = 0x100 - (actor_rand_u8() & 0xFF) * 2;
            p = &arg0->f234[6];
            p->mtx = mtx;
            esp_spawn_basic(((actor_rand_u8() & 0xFF) * 4) | 0x1000, arg0->f66, &p->mtx, &sv1);
            p = g_game_state.f19CB4;
            sv1.vx = 0x100 - (actor_rand_u8() & 0xFF) * 2;
            sv1.vy = 0;
            sv1.vz = 0x100 - (actor_rand_u8() & 0xFF) * 2;
            esp_spawn_basic(((actor_rand_u8() & 0xFF) * 4) | 0x1000, 0, &p->mtx, &sv1);
        }
        if (arg0->f1E8.b.b1 == 10 && arg0->f207 == 0) {
            arg0->f1E8.w = 0x0B000700;
            arg0->f207 = 1;
        }
        break;
    }
}

void birkin_g2_backstep_phase1_think(void *arg0) {
    extern s32 actor_calc_turn_step_xz();
    extern GlobalC76B0_u18 g_game_state;

    s32 pad[14];
    u32 s2;
    s16 v1;

    s2 = *(u32 *)((s8 *)arg0 + 0x28C);
    actor_calc_turn_step_xz(arg0, g_game_state.unk_19AA8, g_game_state.unk_19AB0, 0x5F4);
    actor_calc_turn_step_xz(arg0, g_game_state.unk_19AA8, g_game_state.unk_19AB0, 0x338);
    v1 = actor_calc_turn_step_xz(arg0, g_game_state.unk_19AA8, g_game_state.unk_19AB0, 0x400);
    if (*(u16 *)((s8 *)arg0 + 0x2C0) == 0) {
        *(s16 *)((s8 *)arg0 + 0x1AA) = 1;
        *(s32 *)((s8 *)arg0 + 4) = 0x01060000;
    } else if (*(s16 *)((s8 *)arg0 + 0x1F2) < 0x64) {
        *(s16 *)((s8 *)arg0 + 0x1AA) = 1;
        *(s32 *)((s8 *)arg0 + 4) = 0x01060000;
    } else {
        if (v1 == 0 && s2 >= 0x9C5U) {
            *(s32 *)((s8 *)arg0 + 4) = 0x01010000;
        }
        if (g_game_state.unk_19CEF == 0 && *(s16 *)((s8 *)arg0 + 0x1F4) < 0xA && v1 == 0 && s2 < 0x9C4U) {
            if (g_game_state.unk_19A7A & 4) {
                *(s32 *)((s8 *)arg0 + 4) = 0x01040000;
            }
        }
    }
}

void birkin_g2_backstep_phase2_think(void *arg0) {
    extern s16 actor_calc_turn_step_xz();
    extern S_800c76b0_u19 g_game_state;

    s32 pad[14];
    u32 temp_s0;

    temp_s0 = (*(u32 *)((s8 *)(arg0) + (0x28C)));
    if ((actor_calc_turn_step_xz(arg0, g_game_state.unk19AA8, g_game_state.unk19AB0, 0x400) == 0) && (temp_s0 >= 0x9C5U)) {
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x01010000;
    }
}

void birkin_g2_backstep_exec(Work_u20 *arg0, s32 arg1, s32 arg2) {
    extern void actor_apply_local_vel_xz(Work_u20 *, s32);
    extern void actor_turn_toward_xz(Work_u20 *, s32, s32, s32);
    extern s32 actor_calc_turn_step_xz(Work_u20 *, s32, s32, s32);
    extern void actor_extract_anim_root_delta(Work_u20 *, s32, s32, s32);
    extern s32 actor_rand_u8(void);
    extern void skelanim_step_euler_keyframe(Work_u20 *, s32, s32, s32);
    extern GState_u20 g_game_state;

    switch (arg0->f04.b.b2) {
    case 0:
        arg0->f1E8.w = 0x01001F00;
        if (arg0->f1AA & 1) {
            arg0->f1E8.w = 0x02001F00;
        }
        arg0->f04.b.b2 = 1;
        arg0->f1F4 = 0x28;
    case 1:
        actor_turn_toward_xz(arg0, g_game_state.f19AA8, g_game_state.f19AB0, 0x20);
        actor_extract_anim_root_delta(arg0, arg1, arg2, 1);
        if (arg0->f1E8.b.b2 >= 0x15) {
            arg0->f1E0 >>= 1;
        }
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x10080);
        actor_apply_local_vel_xz(arg0, 0);
        if (--arg0->f1F4 == -1) {
            arg0->f04.w = 0x01010000;
            if (actor_calc_turn_step_xz(arg0, g_game_state.f19AA8, g_game_state.f19AB0, 0x400) == 0 && arg0->f28C < 0xBB8U) {
                arg0->f04.w = 0x01020000;
                if ((actor_rand_u8() & 1) || g_game_state.f19C72 <= 0) {
                    arg0->f04.w = 0x01040000;
                }
            }
        }
        break;
    }
}

void birkin_g2_fast_claw_think(void) {

}

void birkin_g2_fast_claw_exec(Work_u22 *arg0, s32 arg1, s32 arg2) {
    extern void actor_apply_local_vel_xz(Work_u22 *, s32);
    extern void actor_turn_toward_xz(Work_u22 *, s32, s32, s32);
    extern s32 actor_offset_within_xz_dist(MATRIX_u22 *, void *, s32, SVECTOR *);
    extern void actor_extract_anim_root_delta(Work_u22 *, s32, s32, s32);
    extern u32 actor_rand_u8(void);
    extern void esp_spawn_basic(u32, s32, void *, SVECTOR *);
    extern void pad_rumble_add_small(s32, s32);
    extern void pad_rumble_add_large(s32, s32, s32);
    extern s32 pl_apply_damage(s32, s32);
    extern void sndmgr_queue_actor_sfx(s32, Work_u22 *);
    extern s32 skelanim_step_euler_keyframe(Work_u22 *, s32, s32, s32);
    extern S_c76b0 g_game_state;
    extern u32 g_player_state_word;
    extern s32 g_player_pos;

    SVECTOR v1;
    SVECTOR v2;
    MATRIX_u22 mtx;

    switch (arg0->st.b.f06) {
    case 0:
        arg0->f1E8 = (((actor_rand_u8() & 1) + 0xC) << 24) + 0xF00;
        arg0->st.b.f06 = 1;
        arg0->f206 = 0;
    case 1:
        actor_turn_toward_xz(arg0, g_game_state.f19AA8, g_game_state.f19AB0, 8);
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100)) {
            arg0->st.w = 0x01010000;
            arg0->f2B6 = 0x14;
            arg0->f2B8 &= ~0x80;
        }
        actor_apply_local_vel_xz(arg0, 0);
        if (*arg0->f214 & 0x30000) {
            s32 hit;
            MATRIX_u22 *pm;
            arg0->f2B8 |= 0x80;
            actor_turn_toward_xz(arg0, g_game_state.f19AA8, g_game_state.f19AB0, 0x10);
            hit = 0;
            v1.vx = 0;
            v1.vy = 0;
            v1.vz = 0;
            v2.vx = 0;
            v2.vy = 0x1F4;
            v2.vz = 0;
            pm = &arg0->f234[6].mtx;
            if (actor_offset_within_xz_dist(pm, &g_player_pos, 0x320, &v1)) {
                hit = 1;
            } else if (actor_offset_within_xz_dist(pm, &g_player_pos, 0x320, &v2)) {
                hit = 1;
            }
            if (hit != 0 && g_game_state.f19CEF == 0) {
                pl_apply_damage(5, 0);
                if (pl_apply_damage(5, 0) == 2) {
                    g_player_state_word = 0x03000000;
                } else {
                    g_player_state_word = 0x02000000;
                }
                g_game_state.f19CD0 = arg0;
                g_game_state.f19CEF |= 0x80;
                g_game_state.f19CA4 = arg0->f224;
                g_game_state.f19CA8 = arg0->f228;
                arg0->f206 = 2;
                sndmgr_queue_actor_sfx(6, arg0);
                birkin_g2_stain_claws_blood(arg0);
                pad_rumble_add_small(6, 0);
                pad_rumble_add_large(8, 0x96, 4);
            }
        }
        if (arg0->f206 != 0) {
            MATRIX_u22 *pm;
            u8 *p;
            arg0->f206--;
            birkin_g2_get_right_claw_matrix(arg0, &mtx);
            v1.vx = 0x100 - ((actor_rand_u8() & 0xFF) << 1);
            v1.vy = 0x274 - (actor_rand_u8() & 0xFF);
            v1.vz = 0x100 - ((actor_rand_u8() & 0xFF) << 1);
            pm = &arg0->f234[6].mtx;
            *pm = mtx;
            esp_spawn_basic(((actor_rand_u8() & 0xFF) << 2) + 0xC18, arg0->f66, pm, &v1);
            p = g_game_state.f19CB4;
            v1.vx = 0x100 - ((actor_rand_u8() & 0xFF) << 1);
            v1.vy = 0;
            v1.vz = 0x100 - ((actor_rand_u8() & 0xFF) << 1);
            esp_spawn_basic(((actor_rand_u8() & 0xFF) << 2) | 0x1000, 0, p + 0x38, &v1);
        }
        break;
    }
}

void birkin_g2_evolve_rage_think(void) {

}

void birkin_g2_evolve_rage_exec(BirkinG2Actor *arg0, s32 arg1, s32 arg2) {
    extern void actor_apply_local_vel_xz(void *, s32);
    extern void actor_extract_anim_root_delta(void *, s32, s32, s32);
    extern u32 actor_rand_u8(void);
    extern void esp_spawn_basic(s32, s32, void *, void *);
    extern void morph_anim_eval_part_and_bones(void *, void *);
    extern void sndmgr_queue_actor_sfx(s32, void *);
    extern s32 skelanim_step_euler_keyframe(void *, s32, s32, s32);
    extern GameState_u24 g_game_state;

    SVECTOR sv;
    BirkinG2ModelPart *p;
    BirkinG2ModelPart *p2;

    arg0->flinch_accum.s = 0;
    arg0->boss_flags.u |= 0x80;
    switch (arg0->state.b.phase) {
    case 0:
        arg0->anim.w = 0x0E000F00;
        arg0->state.b.phase = 1;
        {
            BirkinG2ModelPart *q = arg0->parts;
            sv.vx = 0x190;
            sv.vy = 0x64;
            sv.vz = 0;
            esp_spawn_basic(0x13D0, arg0->yaw.s, &q[3].world.mtx, &sv);
        }
        arg0->grapple_flags.u |= 2;
        arg0->aux_counter.u = arg0->hp.u;
        sndmgr_queue_actor_sfx(0xC, arg0);
        g_game_state.s18000.f1A5C &= ~8;
        /* fallthrough */
    case 1:
        if (arg0->anim.b.frame == 0x1E || arg0->anim.b.frame == 0x23 || arg0->anim.b.frame == 0x32) {
            BirkinG2ModelPart *q = arg0->parts;
            sv.vx = 0x12C;
            sv.vy = 0;
            sv.vz = 0;
            esp_spawn_basic(0x13D0, arg0->yaw.s, &q[3].world.mtx, &sv);
        }
        if (arg0->anim.b.frame >= 6 && arg0->anim.b.frame < 0x19) {
            p2 = arg0->parts;
            sv.vx = 0x190;
            sv.vy = -0x2C - (s32)((actor_rand_u8() & 0xFF) * 2);
            sv.vz = 0x80 - (actor_rand_u8() & 0xFF);
            p = &p2[2];
            esp_spawn_basic(0x17B8, (actor_rand_u8() & 0xFF) * 0x10, &p2[2].world.mtx, &sv);
            sv.vy = -0x2C - (s32)((actor_rand_u8() & 0xFF) * 2);
            sv.vz = 0x80 - (actor_rand_u8() & 0xFF);
            esp_spawn_basic(0x117B8, (actor_rand_u8() & 0xFF) * 0x10, &p2[2].world.mtx, &sv);
            if (arg0->anim.b.frame == 0xF) {
                p->flags |= 0x80;
                p->stain.w.rate = 0x101030;
                p->stain.w.color = 0x101020;
            }
        }
        if (arg0->col_rx1.u < 0x44CU) {
            arg0->col_rx1.u += 5;
            arg0->col_rz1.u += 5;
            arg0->col_rx0.u += 5;
            arg0->col_rz0.u += 5;
        }
        p = &arg0->parts[2];
        p->morph_weights->weight_b.u -= (arg0->anim.b.frame & 1) << 7;
        if (arg0->anim.b.frame >= 0x3D && arg0->anim.b.frame < 0x5C) {
            p->morph_weights->weight_b.u += 0x40;
            p->morph_weights->weight_a.u += 0x80;
        }
        morph_anim_eval_part_and_bones(arg0, p);
        p->morph_weights->weight_b.u += (arg0->anim.b.frame & 1) << 7;
        if (arg0->anim.b.frame >= 0x15) {
            p = &arg0->parts[1];
            p->morph_weights->weight_a.u += 0x40;
            if (p->morph_weights->weight_a.s > 0x1000) {
                p->morph_weights->weight_a.u = 0x1000;
                arg0->boss_flags.u |= 0x20;
            }
            morph_anim_eval_part_and_bones(arg0, p);
        }
        if (arg0->anim.b.frame >= 0x15 && arg0->anim.b.frame < 0x3E && !(arg0->anim.b.frame & 3)) {
            BirkinG2ModelPart *q = arg0->parts;
            MATRIX *mtx;
            sv.vx = 0x16C - (actor_rand_u8() & 0x7F);
            sv.vy = 0xC8;
            sv.vz = 0x16C - (actor_rand_u8() & 0x7F);
            mtx = &q[2].world.mtx;
            esp_spawn_basic(0x13D0, arg0->yaw.s, mtx, &sv);
            sv.vz = -0xEC - (actor_rand_u8() & 0x7F);
            esp_spawn_basic(0x13D0, arg0->yaw.s, mtx, &sv);
        }
        if (arg0->anim.b.frame == 0x28) {
            p = &arg0->parts[1];
            p->flags |= 0x80;
            p->stain.w.rate = 0x101040;
            p->stain.w.color = 0x101020;
        }
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100) != 0) {
            arg0->state.s = 0x01010000;
            arg0->attack_cooldown = 0xA;
            arg0->grapple_flags.u &= 0xFD;
            arg0->boss_flags.u = (arg0->boss_flags.u & 0xFF7F) | 0x100;
            arg0->hp.u = arg0->aux_counter.u;
            if (arg0->hp.s > 0x64) {
                arg0->hp.u = 0x64;
            }
            return;
        }
        actor_apply_local_vel_xz(arg0, 0);
        break;
    }
    arg0->hp.u = 0x2328;
}

void birkin_g2_roof_wait_think(void *arg0) {
    extern Pos16 k_birkin_g2_roof_ambush_pts[];

    if ((*(u16 *)((s8 *)(arg0) + (0x270))) & 0x10) {
        Pos16 *tbl = k_birkin_g2_roof_ambush_pts;
        Pos16 *p;
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x01010000;
        p = &tbl[(*(u16 *)((s8 *)(arg0) + (0x270))) & 0xF];
        (*(s32 *)((s8 *)(arg0) + (0x28))) = p->a;
        (*(s32 *)((s8 *)(arg0) + (0x30))) = p->b;
    }
}

void birkin_g2_roof_wait_exec(Work_u26 *arg0, s32 arg1, s32 arg2) {
    extern u32 actor_rand_u8(void);
    extern void skelanim_step_euler_keyframe(void *, s32, s32, s32);
    extern Pair2 k_birkin_g2_roof_ambush_pts[];

    s32 idx;

    arg0->f26F |= 0x80;
    switch (arg0->f6) {
    case 0:
        arg0->f1E8 = 0x10000000;
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        arg0->f1F6 = 5;
        arg0->f6 = 1;
        arg0->f2B8 |= 1;
        arg0->f1AA &= ~0x4000;
    case 1:
        if (--arg0->f1F6 == -1) {
            idx = ((u8)actor_rand_u8() % 3) & 0xFF;
            arg0->f28 = k_birkin_g2_roof_ambush_pts[idx].x;
            arg0->f30 = k_birkin_g2_roof_ambush_pts[idx].z;
            arg0->f1F6 = (actor_rand_u8() & 0xF) + 0xF;
            arg0->f66 = (actor_rand_u8() & 0xFF) << 4;
        }
        break;
    case 2:
        arg0->f1F2 = -1;
        arg0->f1AA |= 0x4000;
        break;
    case 3:
        arg0->f1F4 = 10;
        break;
    }
}

void birkin_g2_roof_slash_think(void) {

}

void birkin_g2_roof_slash_exec(Work29_u28 *arg0, s32 arg1, s32 arg2) {
    extern void actor_turn_toward_xz(Work29_u28 *, s32, s32, s32);
    extern s32 actor_offset_within_xz_dist(MATRIX *, void *, s32, SVECTOR *);
    extern u32 actor_rand_u8(void);
    extern void esp_spawn_basic(s32, s16, MATRIX *, SVECTOR *);
    extern void pad_rumble_add_small(s32, s32);
    extern void pad_rumble_add_large(s32, s32, s32);
    extern s32 pl_apply_damage(s32, s32);
    extern void sndmgr_queue_actor_sfx(s32, Work29_u28 *);
    extern s32 skelanim_step_euler_keyframe(Work29_u28 *, s32, s32, s32);
    extern GameState_u28 g_game_state;
    extern u32 g_player_state_word;
    extern s32 g_player_pos;

    SVECTOR sv;
    MATRIX mtx;

    if ((arg0->f26F & 0x7F) && arg0->f04.b.b2 < 4 && arg0->f04.b.b2 >= 2) {
        arg0->f04.b.b2 = 4;
    }

    switch (arg0->f04.b.b2) {
    case 0:
        arg0->f1E8.w = 0x10000000;
        arg0->f04.b.b2 = 1;
        arg0->f206 = 0;
        arg0->f26F &= 0x7F;
        sndmgr_queue_actor_sfx(3, arg0);
        arg0->f234[4].f60 = 0x404040;
        arg0->f234[5].f60 = 0x606060;
    case 1:
        arg0->f66 -= 0x800;
        actor_turn_toward_xz(arg0, g_game_state.f19AA8, g_game_state.f19AB0, 0x80);
        arg0->f66 += 0x800;
        arg0->f04.b.b2 += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        if (arg0->f1E8.b.b1 == 4) {
            arg0->f234[4].f00 &= ~0x4000;
            arg0->f234[5].f00 &= ~0x4000;
            arg0->f234[6].f00 &= ~0x4000;
            arg0->f234[7].f00 &= ~0x4000;
            arg0->f234[8].f00 &= ~0x4000;
        }
        if (arg0->f1E8.b.b1 >= 5 && arg0->f1E8.b.b1 < 10) {
            arg0->f2C += 300;
        }
        if (arg0->f1E8.b.b1 == 8) {
            sndmgr_queue_actor_sfx(1, arg0);
        }
        birkin_g2_get_right_claw_matrix(arg0, &mtx);
        if (*arg0->f214 & 0x30000) {
            sv.vx = 0;
            sv.vy = 0;
            sv.vz = 0;
            if (actor_offset_within_xz_dist(&mtx, &g_player_pos, 800, &sv) != 0 && g_game_state.f19CEF == 0) {
                pl_apply_damage(5, 0);
                if (pl_apply_damage(5, 0) == 2) {
                    g_player_state_word = 0x03000000;
                } else {
                    g_player_state_word = 0x02020000;
                }
                g_game_state.f19CD0 = arg0;
                g_game_state.f19CEF |= 0x80;
                arg0->f206 = 5;
                birkin_g2_stain_claws_blood(arg0);
                sndmgr_queue_actor_sfx(2, arg0);
                pad_rumble_add_small(8, 0);
                pad_rumble_add_large(6, 150, 4);
            }
        }
        if (arg0->f206 != 0) {
            Part29_u28 *p;
            arg0->f206--;
            birkin_g2_get_right_claw_matrix(arg0, &mtx);
            sv.vx = 0x100 - (actor_rand_u8() & 0xFF) * 2;
            sv.vy = 0x274 - (actor_rand_u8() & 0xFF);
            sv.vz = 0x100 - (actor_rand_u8() & 0xFF) * 2;
            p = &arg0->f234[6];
            p->mtx = mtx;
            esp_spawn_basic(((actor_rand_u8() & 0xFF) * 4) + 0xC18, arg0->f66, &p->mtx, &sv);
            p = g_game_state.f19CB4;
            sv.vx = 0x40 - ((actor_rand_u8() & 0xFF) >> 1);
            sv.vy = 0x40 - ((actor_rand_u8() & 0xFF) >> 1);
            sv.vz = 0x40 - ((actor_rand_u8() & 0xFF) >> 1);
            esp_spawn_basic(((actor_rand_u8() & 0xFF) * 4) | 0x1000, 0, &p[8].mtx, &sv);
        }
        break;
    case 2:
        arg0->f1F4 = 20;
        arg0->f04.b.b2 = 3;
        arg0->f1E8.w = 0x12000000;
        arg0->f206 = 0;
    case 3:
        if (arg0->f1E8.b.b1 >= 0x15 && arg0->f1E8.b.b1 < 0x22) {
            arg0->f66 -= 0x800;
            actor_turn_toward_xz(arg0, g_game_state.f19AA8, g_game_state.f19AB0, 8);
            arg0->f66 += 0x800;
        }
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100) != 0) {
            arg0->f04.b.b2 = 4;
            if (arg0->f270 & 0x20) {
                arg0->f04.b.b2 = 7;
            }
        }
        birkin_g2_get_right_claw_matrix(arg0, &mtx);
        if (*arg0->f214 & 0x30000) {
            sv.vx = 0;
            sv.vy = 0;
            sv.vz = 0;
            if (actor_offset_within_xz_dist(&mtx, &g_player_pos, 500, &sv) != 0 && g_game_state.f19CEF == 0) {
                pl_apply_damage(5, 0);
                if (pl_apply_damage(2, 0) == 2) {
                    g_player_state_word = 0x03000000;
                } else {
                    g_player_state_word = 0x02020000;
                }
                g_game_state.f19CD0 = arg0;
                g_game_state.f19CEF |= 0x80;
                arg0->f206 = 5;
                birkin_g2_stain_claws_blood(arg0);
                sndmgr_queue_actor_sfx(2, arg0);
                pad_rumble_add_small(8, 0);
                pad_rumble_add_large(6, 150, 4);
            }
        }
        if (arg0->f206 != 0) {
            Part29_u28 *p;
            arg0->f206--;
            birkin_g2_get_right_claw_matrix(arg0, &mtx);
            sv.vx = 0x100 - (actor_rand_u8() & 0xFF) * 2;
            sv.vy = 0x274 - (actor_rand_u8() & 0xFF);
            sv.vz = 0x100 - (actor_rand_u8() & 0xFF) * 2;
            p = &arg0->f234[6];
            p->mtx = mtx;
            esp_spawn_basic(((actor_rand_u8() & 0xFF) * 4) + 0xC18, arg0->f66, &p->mtx, &sv);
            p = g_game_state.f19CB4;
            sv.vx = 0x40 - ((actor_rand_u8() & 0xFF) >> 1);
            sv.vy = 0x40 - ((actor_rand_u8() & 0xFF) >> 1);
            sv.vz = 0x40 - ((actor_rand_u8() & 0xFF) >> 1);
            esp_spawn_basic(((actor_rand_u8() & 0xFF) * 4) | 0x1000, 0, &p[8].mtx, &sv);
        }
        break;
    case 4:
        arg0->f1E8.w = 0x11000000;
        arg0->f04.b.b2 = 5;
        arg0->f207 = 5;
        arg0->f26F |= 0x80;
    case 5:
        if (arg0->f207 != 0) {
            arg0->f207--;
            if (!(arg0->f270 & 0x20)) {
                arg0->f2C -= 300;
            }
        }
        if (arg0->f270 & 0x20) {
            arg0->f2C -= 10;
        }
        arg0->f04.b.b2 += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        break;
    case 6:
        arg0->f04.w = 0x01000000;
        arg0->f270 &= ~0x10;
        if (arg0->f270 & 0x20) {
            arg0->f04.w = 0x01000200;
        }
        arg0->f1F4 = 60;
        arg0->f234[4].f00 |= 0x4000;
        arg0->f234[5].f00 |= 0x4000;
        arg0->f234[6].f00 |= 0x4000;
        arg0->f234[7].f00 |= 0x4000;
        arg0->f234[8].f00 |= 0x4000;
        break;
    case 7:
        arg0->f04.b.b2 = 8;
        arg0->f1F4 = 20;
    case 8:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        if (--arg0->f1F4 == -1) {
            arg0->f04.b.b2 = 4;
        }
        break;
    }
}

void birkin_g2_mutate_drop_think(void) {

}

void birkin_g2_mutate_drop_exec(BirkinG2Actor *arg0, s32 arg1, s32 arg2) {
    extern void actor_apply_local_vel_xz(void *, s32);
    extern void actor_extract_anim_root_delta(void *, s32, s32, s32);
    extern u32 actor_rand_u8(void);
    extern void esp_spawn_basic(s32, s32, void *, void *);
    extern void morph_anim_eval_part_and_bones(void *, void *);
    extern void sndmgr_queue_actor_sfx(s32, void *);
    extern s32 skelanim_step_euler_keyframe(void *, s32, s32, s32);
    extern u8 k_birkin_g2_body_pulse_curve[];

    SVECTOR sv;
    BirkinG2ModelPart *p;
    BirkinG2ModelPart *part;

    switch (arg0->state.b.phase) {
    case 0:
        arg0->anim.w = 0x13000000;
        arg0->state.b.phase = 1;
        arg0->phase_flags.u = 0;
        arg0->grapple_flags.u |= 2;
        {
            part = &arg0->parts[2];
            part->flags |= 0xC00;
            part->scale_x = 0x1000;
            part->scale_y = 0x1000;
            part->scale_z = 0x1000;
            arg0->parts[4].flags |= 0x800;
            arg0->parts[3].flags |= 0x4800;
            arg0->parts[9].flags |= 0x800;
            part = &arg0->parts[1];
            part->flags |= 0xC00;
            part->scale_x = 0x1000;
            part->scale_y = 0x1000;
            part->scale_z = 0x1000;
            part = &arg0->parts[0];
            part->scale_x = 0x1000;
            part->scale_y = 0x1000;
            part->scale_z = 0x1000;
            part->flags |= 0x400;
        }
        arg0->timer = 0x96;
        arg0->blood_timer.s = 0;
        /* fallthrough */
    case 1:
        if (arg0->event_flags & 1) {
            arg0->state.b.phase = 2;
        }
        break;
    case 2:
        part = &arg0->parts[2];
        if (arg0->anim.b.frame >= 6 && arg0->anim.b.frame < 0x23) {
            part->morph_weights->weight_a.u -= (arg0->anim.b.frame - 0xA) * 8;
            part->morph_weights->weight_b.u += (arg0->anim.b.frame - 0xA) * 8;
        }
        if (arg0->anim.b.frame >= 0x24 && arg0->anim.b.frame < 0x3C) {
            part->morph_weights->weight_a.u += (arg0->anim.b.frame - 0x23) * 4;
            part->morph_weights->weight_b.u -= (arg0->anim.b.frame - 0x23) * 4;
        }
        if (arg0->anim.b.frame >= 0x3D && arg0->anim.b.frame < 0x4B) {
            part->morph_weights->weight_a.u -= (arg0->anim.b.frame - 0x3C) * 8;
            part->morph_weights->weight_b.u += (arg0->anim.b.frame - 0x3C) * 8;
        }
        if (arg0->anim.b.frame >= 0x4C) {
            part->morph_weights->weight_a.u += (arg0->anim.b.frame - 0x4B) * 2;
            part->morph_weights->weight_b.u -= (arg0->anim.b.frame - 0x4B) * 2;
        }
        part->morph_weights->weight_a.u -= (((arg0->anim.b.frame & 1) * 2) - 1) * 0x3C;
        part->morph_weights->weight_b.u += (((arg0->anim.b.frame & 1) * 2) - 1) * 0x3C;
        morph_anim_eval_part_and_bones(arg0, part);
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100) != 0) {
            arg0->anim.w = 0x14000F00;
            arg0->state.b.phase = 3;
            arg0->phase_flags.u = 0;
            arg0->timer = 0;
        }
        actor_apply_local_vel_xz(arg0, 0);
        break;
    case 3:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        if (arg0->anim.b.frame == 0) {
            arg0->anim.b.frame++;
            actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
            arg0->anim.sb.sblend = 0xF;
            arg0->anim.b.frame--;
        }
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        actor_apply_local_vel_xz(arg0, 0);
        part = &arg0->parts[2];
        if (arg0->timer >= 0x1F && !(arg0->phase_flags.u & 1)) {
            part->morph_weights->weight_a.u -= (arg0->timer - 0x1E) * 4;
            part->morph_weights->weight_b.u += (arg0->timer - 0x1E) * 4;
            if (part->morph_weights->weight_b.s > 0x1000) {
                part->morph_weights->weight_b.u = 0x1000;
                part->morph_weights->weight_a.u = 0;
                arg0->phase_flags.u |= 1;
            }
        }
        if ((arg0->phase_flags.u & 1) && !(arg0->phase_flags.u & 4)) {
            part->morph_weights->weight_b.u -= 0x80;
            if (part->morph_weights->weight_b.s < 0) {
                part->morph_weights->weight_b.u = 0;
                arg0->phase_flags.u |= 4;
            }
        }
        part->morph_weights->weight_a.u += (((arg0->anim.b.frame & 1) * 2) - 1) * 0x78;
        part->morph_weights->weight_b.u -= (((arg0->anim.b.frame & 1) * 2) - 1) * 0x78;
        morph_anim_eval_part_and_bones(arg0, part);
        if (arg0->timer == 0x29) {
            esp_spawn_basic(0x31FA0, arg0->yaw.s, &arg0->parts[3].world.mtx, NULL);
        }
        if (arg0->timer >= 0x2E) {
            BirkinG2ModelPart *q = arg0->parts;
            part = &q[3];
            if (q[3].flags & 0x400) {
                q[3].flags &= ~0x4000;
                part->scale_y += (arg0->timer - 0x2D) * 2;
                if (part->scale_y >= 0x1000) {
                    q[3].flags &= ~0x400;
                    arg0->anim.w = 0x15000F00;
                    arg0->state.b.phase = 4;
                    arg0->phase_flags.u = 0;
                }
            }
        }
        arg0->timer++;
        break;
    case 4:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        if (arg0->anim.b.frame == 0) {
            arg0->anim.b.frame++;
            actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
            arg0->anim.b.frame--;
        }
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100) != 0) {
            arg0->anim.w = 0x16000F00;
            arg0->state.b.phase = 5;
            arg0->phase_flags.u = 0;
            arg0->timer = 0;
            arg0->grapple_flags.u &= ~2;
        }
        actor_apply_local_vel_xz(arg0, 0);
        break;
    case 5:
        if (++arg0->timer == 0x2E) {
            arg0->phase_flags.u = 0;
            arg0->state.b.phase = 6;
            arg0->grapple_flags.u |= 2;
            g_birkin_g2_eye_uv_target_x = 0;
            g_birkin_g2_eye_uv_target_y = 0;
        }
        if (arg0->timer == 0x14) {
            g_birkin_g2_eye_uv_target_x = -7;
            g_birkin_g2_eye_uv_target_y = 0;
        }
        if (arg0->timer == 0x1E) {
            g_birkin_g2_eye_uv_target_x = -7;
            g_birkin_g2_eye_uv_target_y = 7;
        }
        part = &arg0->parts[4];
        if (arg0->timer > 0 && !(arg0->phase_flags.u & 1)) {
            part->morph_weights->weight_a.u -= arg0->timer * 0x10;
            if (part->morph_weights->weight_a.s < 0) {
                part->morph_weights->weight_a.u = 0;
                arg0->phase_flags.u |= 1;
            }
        }
        morph_anim_eval_part_and_bones(arg0, part);
        break;
    case 6:
        sv.vx = -0x64;
        sv.vy = 0x64;
        sv.vz = 0;
        p = arg0->parts;
        part = &p[8];
        if (arg0->anim.b.frame >= 0x10 && (p[8].flags & 0x400)) {
            part->scale_y += (arg0->anim.b.frame - 0xF) << 5;
            if (part->scale_y >= 0x1000) {
                p[8].flags &= ~0x400;
            }
            part->scale_x += (arg0->anim.b.frame - 0xF) << 5;
            part->scale_z += (arg0->anim.b.frame - 0xF) << 5;
            if (part->scale_y >= 0x1000) {
                part->scale_x = 0x1000;
                part->scale_z = 0x1000;
            }
            if (arg0->anim.b.frame & 1) {
                esp_spawn_basic(((actor_rand_u8() & 0xFF) * 8) | 0x140800, 0, &p[8].world.mtx, &sv);
            }
        }
        p = arg0->parts;
        part = &p[6];
        if (arg0->anim.b.frame >= 0x15 && (p[6].flags & 0x400)) {
            part->scale_y += (arg0->anim.b.frame - 0x14) << 5;
            if (part->scale_y >= 0x1000) {
                p[6].flags &= ~0x400;
            }
            part->scale_x += (arg0->anim.b.frame - 0x14) << 5;
            part->scale_z += (arg0->anim.b.frame - 0x14) << 5;
            if (part->scale_y >= 0x1000) {
                part->scale_x = 0x1000;
                part->scale_z = 0x1000;
            }
            if (arg0->anim.b.frame & 1) {
                esp_spawn_basic(((actor_rand_u8() & 0xFF) * 8) | 0x140800, 0, &p[6].world.mtx, &sv);
            }
        }
        p = arg0->parts;
        part = &p[7];
        if (arg0->anim.b.frame >= 0x29 && (p[7].flags & 0x400)) {
            part->scale_y += (arg0->anim.b.frame - 0x28) << 5;
            if (part->scale_y >= 0x1000) {
                p[7].flags &= ~0x400;
            }
            part->scale_x += (arg0->anim.b.frame - 0x28) << 5;
            part->scale_z += (arg0->anim.b.frame - 0x28) << 5;
            if (part->scale_y >= 0x1000) {
                part->scale_x = 0x1000;
                part->scale_z = 0x1000;
            }
            if (arg0->anim.b.frame & 1) {
                esp_spawn_basic(((actor_rand_u8() & 0xFF) * 8) | 0x140800, 0, &p[7].world.mtx, &sv);
            }
        }
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100) != 0) {
            arg0->state.b.phase = 7;
            arg0->timer = 0;
            arg0->anim.w = 0xFF00;
            arg0->event_flags |= 2;
        }
        actor_apply_local_vel_xz(arg0, 0);
        break;
    case 7:
        if (arg0->timer >= 0x1F) {
            skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x10);
        }
        arg0->timer++;
        if (arg0->event_flags & 4) {
            arg0->state.b.phase = 8;
            arg0->vel_x.s = 0xC8;
            arg0->vel_y = 0;
            arg0->vel_z = 0;
            arg0->timer = 0;
            arg0->anim.w = 0x0F000000;
            skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
            arg0->parts[2].flags &= ~0xC00;
            arg0->parts[4].flags &= ~0x800;
            arg0->parts[3].flags &= ~0x4800;
            arg0->parts[9].flags &= ~0x800;
            arg0->parts[1].flags &= ~0xC00;
            arg0->parts[0].flags &= ~0x400;
            sndmgr_queue_actor_sfx(9, arg0);
        }
        break;
    case 8:
        arg0->pos_y += arg0->timer * 0x1E;
        arg0->timer++;
        if (arg0->pos_y >= -0x7CF) {
            arg0->state.b.phase = 9;
        }
        actor_apply_local_vel_xz(arg0, 0);
        break;
    case 9:
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100) != 0) {
            arg0->state.b.phase = 10;
            arg0->grapple_flags.u &= ~2;
        }
        arg0->pos_y += arg0->timer * 0x1E;
        arg0->timer++;
        if (arg0->pos_y >= -0x18F) {
            arg0->pos_y = 0;
        }
        if (arg0->anim.b.frame < 0xC) {
            actor_apply_local_vel_xz(arg0, 0);
        }
        break;
    case 10:
        arg0->state.u = 0x01010000;
        arg0->attack_cooldown = 0xA;
        arg0->grapple_flags.u &= ~2;
        break;
    }

    part = &arg0->parts[2];
    part->scale_x = 0x1000 - (s8)k_birkin_g2_body_pulse_curve[arg0->blood_timer.s];
    part->scale_y = 0x1000 - (s8)k_birkin_g2_body_pulse_curve[arg0->blood_timer.s];
    part->scale_z = 0x1000 - (s8)k_birkin_g2_body_pulse_curve[arg0->blood_timer.s];
    part = &arg0->parts[1];
    part->scale_x = 0x1000 - (s8)k_birkin_g2_body_pulse_curve[arg0->blood_timer.s];
    part->scale_y = 0x1000 - (s8)k_birkin_g2_body_pulse_curve[arg0->blood_timer.s];
    part->scale_z = 0x1000 - (s8)k_birkin_g2_body_pulse_curve[arg0->blood_timer.s];
    part = &arg0->parts[0];
    part->scale_x = 0x1000 - (s8)k_birkin_g2_body_pulse_curve[arg0->blood_timer.s];
    part->scale_y = 0x1000 - (s8)k_birkin_g2_body_pulse_curve[arg0->blood_timer.s];
    part->scale_z = 0x1000 - (s8)k_birkin_g2_body_pulse_curve[arg0->blood_timer.s];
    arg0->blood_timer.u = (arg0->blood_timer.u + 1) & 0x3F;
}

void birkin_g2_claw_lunge_think(void) {

}

void birkin_g2_claw_lunge_exec(Work29_u32 *arg0, s32 arg1, s32 arg2) {
    extern void actor_apply_local_vel_xz(Work29_u32 *, s32);
    extern void actor_turn_toward_xz(Work29_u32 *, s32, s32, s32);
    extern s32 actor_offset_within_xz_dist(MATRIX *, void *, s32, SVECTOR *);
    extern void actor_extract_anim_root_delta(Work29_u32 *, s32, s32, s32);
    extern u32 actor_rand_u8(void);
    extern void esp_spawn_basic(s32, s32, MATRIX *, SVECTOR *);
    extern void gte_apply_matrix_sv_asm(MATRIX *, SVECTOR *, SVECTOR *);
    extern void pad_rumble_add_small(s32, s32);
    extern void pad_rumble_add_large(s32, s32, s32);
    extern void pl_apply_damage(s32, s32);
    extern void sca_query_floor_ceil_y(s32 *, s32, s32, s32);
    extern void sndmgr_queue_actor_sfx(s32, Work29_u32 *);
    extern s32 skelanim_step_euler_keyframe(Work29_u32 *, s32, s32, s32);
    extern GameState_u32 g_game_state;
    extern u32 g_player_state_word;
    extern s32 g_player_pos;

    SVECTOR sv1;
    SVECTOR sv2;
    MATRIX mtx;

    switch (arg0->f04.b.b2) {
    case 0:
        arg0->f1E8.w = 0x09010700;
        arg0->f04.b.b2 = 1;
        arg0->f207 = 0;
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        actor_turn_toward_xz(arg0, g_game_state.f19AA8, g_game_state.f19AB0, 0x20);
        arg0->f206 = 0;
        arg0->f1F6 = 0;
    case 1:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200) != 0) {
            arg0->f04.w = 0x01010000;
            arg0->f2B6 = 10;
            arg0->f2B8 &= ~0x80;
        }
        actor_apply_local_vel_xz(arg0, 0);
        if (arg0->f207 == 0) {
            actor_turn_toward_xz(arg0, g_game_state.f19AA8, g_game_state.f19AB0, 0x20);
        }
        birkin_g2_get_right_claw_matrix(arg0, &mtx);
        if (*arg0->f214 & 0x30000) {
            s32 hit;
            arg0->f2B8 |= 0x80;
            actor_turn_toward_xz(arg0, g_game_state.f19AA8, g_game_state.f19AB0, 0x20);
            hit = 0;
            sv1.vx = 0;
            sv1.vy = 0;
            sv1.vz = 0;
            sv2.vx = 0;
            sv2.vy = 500;
            sv2.vz = 0;
            if (actor_offset_within_xz_dist(&mtx, &g_player_pos, 0x320, &sv1) != 0 ||
                actor_offset_within_xz_dist(&mtx, &g_player_pos, 0x320, &sv2) != 0) {
                hit = 1;
            }
            if (hit != 0 && g_game_state.f19CEF == 0) {
                pl_apply_damage(30, 1);
                g_game_state.f19CD0 = arg0;
                g_game_state.f19CDC |= 0x12;
                g_game_state.f19CEF |= 0x80;
                g_game_state.f19CA4 = arg0->f224;
                g_player_state_word = 0x02020000;
                g_game_state.f19CA8 = arg0->f228;
                arg0->f206 = 5;
                arg0->f2B8 &= ~1;
                sndmgr_queue_actor_sfx(4, arg0);
                pad_rumble_add_small(8, 0);
                pad_rumble_add_large(8, 250, 4);
            }
            sv1.vx = 0;
            sv1.vy = 1000;
            sv1.vz = 0;
            gte_apply_matrix_sv_asm(&mtx, &sv1, &sv1);
            mtx.t[0] += sv1.vx;
            mtx.t[1] += sv1.vy;
            mtx.t[2] += sv1.vz;
            sca_query_floor_ceil_y(mtx.t, 600, 0x8000, 1);
            if (g_sca_query_hit_flags != 0) {
                Part29_u32 *p = &arg0->f234[6];
                sv1.vx = 0;
                sv1.vy = 1000;
                sv1.vz = 0;
                p->mtx = mtx;
                esp_spawn_basic(0x01061FA0, arg0->f66, &p->mtx, &sv1);
                sv1.vx -= (actor_rand_u8() & 0x7F) - 0x40;
                esp_spawn_basic(0x01061FA0, arg0->f66, &p->mtx, &sv1);
                sv1.vy -= (actor_rand_u8() & 0xFF) - 0x80;
                esp_spawn_basic(0x01061FA0, arg0->f66, &p->mtx, &sv1);
                sv1.vz -= (actor_rand_u8() & 0x7F) - 0x40;
                esp_spawn_basic(0x01061FA0, arg0->f66, &p->mtx, &sv1);
                if (arg0->f1F6 == 0) {
                    sndmgr_queue_actor_sfx(7, arg0);
                    arg0->f1F6 = 7;
                }
            }
        }
        g_game_state.f19A5C &= ~8;
        if (arg0->f1F6 != 0) {
            arg0->f1F6--;
            g_game_state.f19A5C |= 8;
        }
        if (arg0->f206 != 0) {
            Part29_u32 *p;
            arg0->f206--;
            birkin_g2_get_right_claw_matrix(arg0, &mtx);
            sv1.vx = 0x100 - (actor_rand_u8() & 0xFF) * 2;
            sv1.vy = 0x4E8 - (actor_rand_u8() & 0xFF) * 2;
            sv1.vz = 0x100 - (actor_rand_u8() & 0xFF) * 2;
            p = &arg0->f234[6];
            p->mtx = mtx;
            esp_spawn_basic(((actor_rand_u8() & 0xFF) * 4) | 0x1000, arg0->f66, &p->mtx, &sv1);
            p = g_game_state.f19CB4;
            sv1.vx = 0x100 - (actor_rand_u8() & 0xFF) * 2;
            sv1.vy = 0;
            sv1.vz = 0x100 - (actor_rand_u8() & 0xFF) * 2;
            esp_spawn_basic(((actor_rand_u8() & 0xFF) * 4) | 0x1000, 0, &p->mtx, &sv1);
        }
        if (arg0->f1E8.b.b1 == 10 && arg0->f207 == 0) {
            arg0->f1E8.w = 0x0B000700;
            arg0->f207 = 1;
        }
        break;
    }
}

void birkin_g2_ceiling_scene_think(void) {

}

void birkin_g2_ceiling_scene_exec(void *arg0) {
    extern s32 actor_apply_local_vel_xz();
    extern s32 actor_rand_u8();
    extern s32 skelanim_step_euler_keyframe();

    s32 pad[12];
    u16 temp_v0_3;
    u8 temp_v1;
    void *temp_v0;
    void *temp_v0_2;
    void *temp_v1_2;
    void *temp_v1_3;
    void *temp_v1_4;
    void *temp_v1_5;
    void *temp_v1_6;
    void *temp_v1_7;
    void *temp_v1_8;
    void *temp_v1_9;
    s32 r;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {
    case 0:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x700;
        (*(s32 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (0x234)))) + (0x640))) = 0x404040;
        (*(s32 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (0x234)))) + (0x7B8))) = 0x606060;
        (*(u16 *)((s8 *)(arg0) + (0x1E0))) = 0U;
        (*(s16 *)((s8 *)(arg0) + (0x1E4))) = 0;
        (*(s16 *)((s8 *)(arg0) + (0x1F6))) = 5;
        if ((*(u16 *)((s8 *)(arg0) + (0x270))) & 1) {
            (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
            return;
        }
        return;
    case 1:
        if ((*(u8 *)((s8 *)(arg0) + (0x1E9))) == 0x11) {
            temp_v0 = (*(s32 **)((s8 *)(arg0) + (0x234)));
            (*(s32 *)((s8 *)(temp_v0) + (0x5E0))) = (s32) ((*(s32 *)((s8 *)(temp_v0) + (0x5E0))) & ~0x4000);
        }
        if ((*(u8 *)((s8 *)(arg0) + (0x1E9))) == 0xE) {
            temp_v0_2 = (*(s32 **)((s8 *)(arg0) + (0x234)));
            (*(s32 *)((s8 *)(temp_v0_2) + (0x758))) = (s32) ((*(s32 *)((s8 *)(temp_v0_2) + (0x758))) & ~0x4000);
        }
        if ((*(u8 *)((s8 *)(arg0) + (0x1E9))) == 0xB) {
            temp_v1_2 = (*(s32 **)((s8 *)(arg0) + (0x234)));
            (*(s32 *)((s8 *)(temp_v1_2) + (0x8D0))) = (s32) ((*(s32 *)((s8 *)(temp_v1_2) + (0x8D0))) & ~0x4000);
            temp_v1_3 = (*(s32 **)((s8 *)(arg0) + (0x234)));
            (*(s32 *)((s8 *)(temp_v1_3) + (0xA48))) = (s32) ((*(s32 *)((s8 *)(temp_v1_3) + (0xA48))) & ~0x4000);
            temp_v1_4 = (*(s32 **)((s8 *)(arg0) + (0x234)));
            (*(s32 *)((s8 *)(temp_v1_4) + (0xBC0))) = (s32) ((*(s32 *)((s8 *)(temp_v1_4) + (0xBC0))) & ~0x4000);
        }
        if (skelanim_step_euler_keyframe(arg0, (*(s32 *)((s8 *)(arg0) + (0x22C))), (*(s32 *)((s8 *)(arg0) + (0x230))), 0x200) != 0) {
            (*(u8 *)((s8 *)(arg0) + (6))) = 2U;
            (*(u16 *)((s8 *)(arg0) + (0x1F4))) = 0xAU;
            (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x01000700;
            (*(s16 *)((s8 *)(arg0) + (0x1F6))) = 5;
        }
        actor_apply_local_vel_xz(arg0, 0);
        if ((u8) (*(u8 *)((s8 *)(arg0) + (0x1E9))) >= 0xBU) {
            (*(u16 *)((s8 *)(arg0) + (0x1E0))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x1E0))) + 0x46);
            return;
        }
        break;
    case 2:
        temp_v0_3 = (*(u16 *)((s8 *)(arg0) + (0x1F4))) - 1;
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = temp_v0_3;
        if ((s16) temp_v0_3 == -1) {
            (*(u8 *)((s8 *)(arg0) + (6))) = 3U;
            (*(u16 *)((s8 *)(arg0) + (0x1E0))) = 0U;
        }
        r = actor_rand_u8() & 0x1F;
        (*(s32 *)((s8 *)(arg0) + (0x28))) = (*(s32 *)((s8 *)(arg0) + (0x28))) + 0x10;
        (*(s32 *)((s8 *)(arg0) + (0x28))) -= r;
        r = actor_rand_u8() & 0x1F;
        (*(s32 *)((s8 *)(arg0) + (0x30))) = (*(s32 *)((s8 *)(arg0) + (0x30))) + 0x10;
        (*(s32 *)((s8 *)(arg0) + (0x30))) -= r;
        return;
    case 3:
        if (skelanim_step_euler_keyframe(arg0, (*(s32 *)((s8 *)(arg0) + (0x22C))), (*(s32 *)((s8 *)(arg0) + (0x230))), 0x200) != 0) {
            (*(u8 *)((s8 *)(arg0) + (6))) = 4U;
            (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x01000700;
        }
        actor_apply_local_vel_xz(arg0, 0);
        (*(u16 *)((s8 *)(arg0) + (0x1E0))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x1E0))) - 4);
        if ((*(u8 *)((s8 *)(arg0) + (0x1E9))) == 0x19) {
            temp_v1_5 = (*(s32 **)((s8 *)(arg0) + (0x234)));
            (*(s32 *)((s8 *)(temp_v1_5) + (0x5E0))) = (s32) ((*(s32 *)((s8 *)(temp_v1_5) + (0x5E0))) | 0x4000);
        }
        if ((*(u8 *)((s8 *)(arg0) + (0x1E9))) == 0x1E) {
            temp_v1_6 = (*(s32 **)((s8 *)(arg0) + (0x234)));
            (*(s32 *)((s8 *)(temp_v1_6) + (0x758))) = (s32) ((*(s32 *)((s8 *)(temp_v1_6) + (0x758))) | 0x4000);
            return;
        }
        break;
    case 4:
        temp_v1_7 = (*(s32 **)((s8 *)(arg0) + (0x234)));
        (*(u8 *)((s8 *)(arg0) + (6))) = 0U;
        (*(s32 *)((s8 *)(temp_v1_7) + (0x8D0))) = (s32) ((*(s32 *)((s8 *)(temp_v1_7) + (0x8D0))) | 0x4000);
        temp_v1_8 = (*(s32 **)((s8 *)(arg0) + (0x234)));
        (*(s32 *)((s8 *)(temp_v1_8) + (0xA48))) = (s32) ((*(s32 *)((s8 *)(temp_v1_8) + (0xA48))) | 0x4000);
        temp_v1_9 = (*(s32 **)((s8 *)(arg0) + (0x234)));
        (*(s32 *)((s8 *)(temp_v1_9) + (0xBC0))) = (s32) ((*(s32 *)((s8 *)(temp_v1_9) + (0xBC0))) | 0x4000);
        break;
    default:
        return;
    }
}

s32 birkin_g2_stain_claws_blood(void *arg0) {
    BirkinG2ModelPart *parts;
    BirkinG2ModelPart *p;

    if (!(((BirkinG2Actor *)arg0)->boss_flags.u & 0x40)) {
        parts = ((BirkinG2Actor *)arg0)->parts;
        p = &parts[6];
        p->flags |= 0x80;
        p->stain.w.rate = 0x40;
        p->stain.w.color = 0x30;
        p = &parts[7];
        p->flags |= 0x80;
        p->stain.w.rate = 0x40;
        p->stain.w.color = 0x30;
        p = &parts[8];
        p->flags |= 0x80;
        p->stain.w.rate = 0x40;
        p->stain.w.color = 0x30;
        return ((BirkinG2Actor *)arg0)->boss_flags.u |= 0x40;
    } else {
        return 0;
    }
}

void birkin_g2_damage(BirkinG2Actor *arg0, s32 arg1, s32 arg2) {
    extern GameState_u1 g_game_state;
    extern s32 actor_atan2_xz(s16, s16, s16, s16);
    extern void gte_rot_matrix_yxz(SVECTOR *, MATRIX *);
    extern void gte_apply_matrix_sv_asm(MATRIX *, SVECTOR *, SVECTOR *);

    extern u32 actor_rand_u8(void);
    extern void esp_spawn_basic(s32, s32, void *, void *);
    extern void sndmgr_queue_actor_sfx(s32, void *);

    SVECTOR sv1;
    SVECTOR sv2;
    MATRIX mat;
    s32 ang;
    BirkinG2ModelPart *p;

    if (arg0->state.b.phase == 0) {
        p = &arg0->parts[1];
        ang = actor_atan2_xz(arg0->pos_x.h.lo, arg0->pos_z.h.lo, g_game_state.s18000.f1AAA, g_game_state.s18000.f1AB2);
        if (arg0->mode_flags != 2) {
            sv1.vx = 0;
            sv1.vy = ang;
            sv1.vz = 0;
            gte_rot_matrix_yxz(&sv1, &mat);

            sv1.vx = 0xC8;
            sv1.vy = -0xC8;
            sv2.vx = (arg0->vel_x.u * 4) + 0x12C;
            sv2.vy = 0;
            sv2.vz = 0;
            if ((arg0->hit_part_idx % 3) == 0) {
                sv1.vx = 0x96;
                sv1.vy = 0x2BC;
                sv2.vx = (arg0->vel_x.u * 2) + 0x96;
                sv2.vy = 0x2BC;
            }
            gte_apply_matrix_sv_asm(&mat, &sv1, &sv1);
            sv1.vx += p->world.tr.tx.h.lo;
            sv1.vy += p->world.tr.ty.h.lo;
            sv1.vz += p->world.tr.tz.h.lo;

            gte_apply_matrix_sv_asm(&mat, &sv2, &sv2);
            sv2.vx += p->world.tr.tx.h.lo;
            sv2.vy += p->world.tr.ty.h.lo;
            sv2.vz += p->world.tr.tz.h.lo;

            if (arg0->state.b.sub != 0x10 && arg0->state.b.sub != 0xC) {
                esp_spawn_basic((((actor_rand_u8() & 0xFF) * 8) + 0x17D0) | 0x10000, (s16)ang, &k_gte_identity_mtx, &sv1);
                sv1.vy -= (u8)(actor_rand_u8() & 0x3F) - 0x40;
                esp_spawn_basic(((actor_rand_u8() & 0xFF) * 8) + 0x17D0, (s16)ang, &k_gte_identity_mtx, &sv1);
                esp_spawn_basic(((actor_rand_u8() & 0xFF) * 8) + 0x17D0, (s16)ang, &k_gte_identity_mtx, &sv2);
                sv1.vy -= (u8)(actor_rand_u8() & 0x3F) - 0x40;
                esp_spawn_basic(((actor_rand_u8() & 0xFF) * 8) + 0x17D0, (s16)ang, &k_gte_identity_mtx, &sv2);
                if (arg0->state.b.sub != 1) {
                    sndmgr_queue_actor_sfx(2, arg0);
                }
            }
        } else {
            MATRIX *mtx_p;
            p = arg0->parts;
            sv1.vx = 0x40 - ((actor_rand_u8() & 0xFF) >> 1);
            sv1.vy = 0;
            sv1.vz = 0x40 - ((actor_rand_u8() & 0xFF) >> 1);
            mtx_p = &p[5].world.mtx;
            esp_spawn_basic((((actor_rand_u8() & 0xFF) * 8) + 0x17D0) | 0x10000, (s16)ang, mtx_p, &sv1);
            sv1.vy -= (u8)(actor_rand_u8() & 0x3F) - 0x40;
            esp_spawn_basic(((actor_rand_u8() & 0xFF) * 8) + 0x17D0, (s16)ang, mtx_p, &sv1);
            p = arg0->parts;
            esp_spawn_basic(((actor_rand_u8() & 0xFF) * 8) + 0x17D0, (s16)ang, &p[6].world.mtx, &sv1);
            sndmgr_queue_actor_sfx(4, arg0);
        }
        arg0->eyelid_mode = 1;
        arg0->eyelid_step = 0;
        if (arg0->state.b.sub == 5 || arg0->state.b.sub == 6) {
            arg0->blood_spray_state = 1;
        }
        if (arg0->hit_part_idx < 3) {
            if (arg0->state.b.sub == 9) {
                birkin_g2_spawn_grenade_fx(arg0);
            }
            if (arg0->state.b.sub == 0x11) {
                birkin_g2_spawn_rocket_fx(arg0);
            }
            if (arg0->state.b.sub == 0xA) {
                birkin_g2_spawn_fire_fx(arg0);
            }
            if (arg0->state.b.sub == 0xB) {
                birkin_g2_spawn_acid_fx(arg0);
            }
        }
        if (arg0->state.b.sub == 0xE) {
            birkin_g2_spawn_spark_fx((Work29_u1 *)arg0);
        }
        if (arg0->state.b.sub == 0x10 && arg0->fire_fx_cooldown == 0) {
            birkin_g2_spawn_fire_fx(arg0);
            arg0->fire_fx_cooldown = 0x2D;
        }
        if (!(arg0->boss_flags.u & 4) && arg0->hp.s < 200) {
            arg0->flinch_accum.u = 50;
            arg0->boss_flags.u |= 4;
        }
        if (arg0->boss_flags.u & 0x200) {
            arg0->state.s = arg0->saved_state;
            birkin_g2_damage_flinch(arg0, arg1, arg2);
            return;
        }
        if (!(arg0->boss_flags.u & 1)) {
            arg0->flinch_accum.u += k_birkin_g2_flinch_weight_tbl[arg0->state.b.sub - 1];
            if (!(arg0->boss_flags.u & 2)) {
                arg0->boss_flags.u |= 2;
                arg0->flinch_decay_timer = 0xF;
            }
        }
        if ((arg0->boss_flags.u & 0x80) || arg0->flinch_accum.u < 12) {
            arg0->state.s = arg0->saved_state;
            birkin_g2_move(arg0, arg1, arg2);
            return;
        }
        arg0->flinch_accum.u = 0;
        arg0->flinch_decay_timer = 0;
        arg0->boss_flags.u &= 0xFFFD;
    }
    birkin_g2_damage_flinch(arg0, arg1, arg2);
}

void birkin_g2_spawn_fire_fx(void *arg0) {
    extern s32 actor_rand_u8();
    extern s32 esp_spawn_basic();

    s32 temp_s1;
    s32 temp_s2;
    s32 temp_s2_2;
    s32 temp_s2_3;
    s32 temp_s2_4;
    s32 temp_s2_5;
    s32 temp_s2_6;

    temp_s2 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x3AF8) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2 + 0x328, 0);
    temp_s2_2 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x2770) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_2 + 0x38, 0);
    temp_s2_3 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1000) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_3 + 0x790, 0);
    temp_s2_4 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1FA0) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_4 + 0x1640, 0);
    temp_s2_5 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x17D0) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_5 + 0x1350, 0);
    temp_s2_6 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1000) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_6 + 0xEE8, 0);
    temp_s1 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x17D0) | 0x040F0000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s1 + 0x4A0, 0);
}

void birkin_g2_spawn_acid_fx(void *arg0) {
    extern s32 actor_rand_u8();
    extern s32 esp_spawn_basic();

    s32 temp_s2;
    s32 temp_s2_2;
    s32 temp_s2_3;
    s32 temp_s2_4;
    s32 temp_s2_5;
    s32 temp_s2_6;

    temp_s2 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x17D0) | 0x040F0000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2 + 0x328, 0);
    temp_s2_2 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1FA0) | 0x040F0000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_2 + 0x38, 0);
    temp_s2_3 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1000) | 0x040F0000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_3 + 0x790, 0);
    temp_s2_4 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1000) | 0x040F0000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_4 + 0x1640, 0);
    temp_s2_5 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1000) | 0x040F0000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_5 + 0x618, 0);
    temp_s2_6 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1000) | 0x040F0000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_6 + 0xEE8, 0);
}

void birkin_g2_spawn_grenade_fx(void *arg0) {
    extern s32 actor_rand_u8();
    extern s32 esp_spawn_basic();

    s32 temp_s2;
    s32 temp_s2_2;
    s32 temp_s2_3;
    s32 temp_s2_4;
    s32 temp_s2_5;
    s32 temp_s2_6;
    s32 temp_s2_7;
    s32 temp_s2_8;

    temp_s2 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x17D0) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2 + 0x328, 0);
    temp_s2_2 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1BB8) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_2 + 0x38, 0);
    temp_s2_3 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1000) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_3 + 0x1640, 0);
    temp_s2_4 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1000) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_4 + 0x618, 0);
    temp_s2_5 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1000) | 0x040F0000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_5 + 0x328, 0);
    temp_s2_6 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x830) | 0x040F0000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_6 + 0x38, 0);
    temp_s2_7 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x448) | 0x040F0000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_7 + 0x1640, 0);
    temp_s2_8 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x448) | 0x040F0000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_8 + 0x618, 0);
}

void birkin_g2_spawn_rocket_fx(void *arg0) {
    extern s32 actor_rand_u8();
    extern s32 esp_spawn_basic();

    s32 temp_s2;
    s32 temp_s2_2;
    s32 temp_s2_3;
    s32 temp_s2_4;
    s32 temp_s2_5;
    s32 temp_s2_6;
    s32 temp_s2_7;
    s32 temp_s2_8;

    temp_s2 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x3AF8) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2 + 0x328, 0);
    temp_s2_2 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x2770) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_2 + 0x38, 0);
    temp_s2_3 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1FA0) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_3 + 0x1B0, 0);
    temp_s2_4 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1FA0) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_4 + 0x4A0, 0);
    temp_s2_5 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1FA0) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_5 + 0x790, 0);
    temp_s2_6 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1FA0) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_6 + 0xEE8, 0);
    temp_s2_7 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x17D0) | 0x040F0000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_7 + 0x328, 0);
    temp_s2_8 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x17D0) | 0x040F0000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_8 + 0x38, 0);
}

void birkin_g2_spawn_spark_fx(Work29_u1 *arg0) {
    extern u32 actor_rand_u8(void);
    extern void esp_spawn_basic(s32, s32, void *, SVECTOR *);

    SVECTOR vec;

    {
        Part29_u1 *p = arg0->f234;
        vec.vx = 0x80 - (actor_rand_u8() & 0xFF);
        vec.vy = 0xFE28 - (actor_rand_u8() & 0xFF);
        vec.vz = 0x80 - (actor_rand_u8() & 0xFF);
        esp_spawn_basic((((actor_rand_u8() & 0xFF) << 3) + 0x17D0) | 0x06000000, arg0->f66, &p[2].f38, &vec);
    }
    {
        Part29_u1 *p = arg0->f234;
        vec.vx = 0x80 - (actor_rand_u8() & 0xFF);
        vec.vy = 0x80 - (actor_rand_u8() & 0xFF);
        vec.vz = 0x80 - (actor_rand_u8() & 0xFF);
        esp_spawn_basic((((actor_rand_u8() & 0xFF) << 3) + 0x17D0) | 0x06000000, arg0->f66, &p[2].f38, &vec);
    }
    {
        Part29_u1 *p = arg0->f234;
        vec.vx = 0x80 - (actor_rand_u8() & 0xFF);
        vec.vy = 0x80 - (actor_rand_u8() & 0xFF);
        vec.vz = 0x80 - (actor_rand_u8() & 0xFF);
        esp_spawn_basic((((actor_rand_u8() & 0xFF) << 3) + 0x1BB8) | 0x06000000, arg0->f66, &p[0].f38, &vec);
    }
    {
        Part29_u1 *p = arg0->f234;
        vec.vx = 0x80 - (actor_rand_u8() & 0xFF);
        vec.vy = 0x80 - (actor_rand_u8() & 0xFF);
        vec.vz = 0x80 - (actor_rand_u8() & 0xFF);
        esp_spawn_basic((((actor_rand_u8() & 0xFF) << 3) + 0x1BB8) | 0x06000000, arg0->f66, &p[1].f38, &vec);
    }
    {
        Part29_u1 *p = arg0->f234;
        vec.vx = 0x80 - (actor_rand_u8() & 0xFF);
        vec.vy = 0x80 - (actor_rand_u8() & 0xFF);
        vec.vz = 0x80 - (actor_rand_u8() & 0xFF);
        esp_spawn_basic((((actor_rand_u8() & 0xFF) << 3) + 0x13E8) | 0x06000000, arg0->f66, &p[12].f38, &vec);
    }
    {
        Part29_u1 *p = arg0->f234;
        vec.vx = 0x80 - (actor_rand_u8() & 0xFF);
        vec.vy = 0x80 - (actor_rand_u8() & 0xFF);
        vec.vz = 0x80 - (actor_rand_u8() & 0xFF);
        esp_spawn_basic((((actor_rand_u8() & 0xFF) << 3) + 0x13E8) | 0x06000000, arg0->f66, &p[13].f38, &vec);
    }
    {
        Part29_u1 *p = arg0->f234;
        vec.vx = 0x80 - (actor_rand_u8() & 0xFF);
        vec.vy = 0x80 - (actor_rand_u8() & 0xFF);
        vec.vz = 0x80 - (actor_rand_u8() & 0xFF);
        esp_spawn_basic((((actor_rand_u8() & 0xFF) << 3) + 0x13E8) | 0x06000000, arg0->f66, &p[10].f38, &vec);
    }
    {
        Part29_u1 *p = arg0->f234;
        vec.vx = 0x80 - (actor_rand_u8() & 0xFF);
        vec.vy = 0x80 - (actor_rand_u8() & 0xFF);
        vec.vz = 0x80 - (actor_rand_u8() & 0xFF);
        esp_spawn_basic((((actor_rand_u8() & 0xFF) << 3) + 0x13E8) | 0x06000000, arg0->f66, &p[4].f38, &vec);
    }
    {
        Part29_u1 *p = arg0->f234;
        vec.vx = 0x80 - (actor_rand_u8() & 0xFF);
        vec.vy = 0x80 - (actor_rand_u8() & 0xFF);
        vec.vz = 0x80 - (actor_rand_u8() & 0xFF);
        esp_spawn_basic((((actor_rand_u8() & 0xFF) << 3) + 0x13E8) | 0x06000000, arg0->f66, &p[16].f38, &vec);
    }
    {
        Part29_u1 *p = arg0->f234;
        esp_spawn_basic((((actor_rand_u8() & 0xFF) << 2) + 0x1000) | 0x040F0000, arg0->f66, &p[1].f38, NULL);
    }
    {
        Part29_u1 *p = arg0->f234;
        esp_spawn_basic((((actor_rand_u8() & 0xFF) << 2) + 0x1000) | 0x040F0000, arg0->f66, &p[12].f38, NULL);
    }
    {
        Part29_u1 *p = arg0->f234;
        esp_spawn_basic((((actor_rand_u8() & 0xFF) << 2) + 0x1000) | 0x040F0000, arg0->f66, &p[4].f38, NULL);
    }
}

void birkin_g2_update_blood_spray(Enemy *arg0) {
    extern GameState_u1 g_game_state;
    extern s32 actor_atan2_xz(s16, s16, s16, s16);
    extern void gte_rot_matrix_yxz(SVECTOR *, MATRIX *);
    extern void gte_apply_matrix_sv_asm(MATRIX *, SVECTOR *, SVECTOR *);

    extern u32 actor_rand_u8(void);
    extern void esp_spawn_basic(s32, s32, void *, void *);

    SVECTOR sv1;
    SVECTOR sv2;
    SVECTOR sv3;
    MATRIX mat;
    u16 ang;

    switch (arg0->f2C5) {
    case 0:
        break;
    case 1:
        arg0->f2C5 = 2;
        arg0->f2C6 = 0;
        arg0->f2C8 = actor_atan2_xz(arg0->f2A, arg0->f32, g_game_state.s18000.f1AAA, g_game_state.s18000.f1AB2);
        /* fallthrough */
    case 2:
        sv1.vx = 0;
        ang = arg0->f2C8;
        sv1.vy = ang;
        sv1.vz = 0;
        gte_rot_matrix_yxz(&sv1, &mat);

        sv1.vx = -(arg0->f2C6 * 100);
        sv1.vy = 200;
        gte_apply_matrix_sv_asm(&mat, &sv1, &sv2);

        sv1.vx = -100;
        sv1.vy = -500;
        sv1.vz = 0;
        if ((arg0->f26E % 3) == 0) {
            sv1.vy = 500;
        }
        gte_apply_matrix_sv_asm(&mat, &sv1, &sv3);

        {
            BirkinG2ModelPart *p = arg0->f234;
            sv1.vx = arg0->f2A + sv2.vx;
            sv1.vy = p[2].world.tr.ty.h.lo + sv2.vy;
            sv1.vz = arg0->f32 + sv2.vz;
        }
        esp_spawn_basic(((0x65C - (arg0->f2C6 * 0x24)) - (actor_rand_u8() & 0xFF)) | 0x10000, (s16)ang, &k_gte_identity_mtx, &sv1);

        arg0->f2C6++;
        sv1.vx = (arg0->f2A + sv2.vx + sv3.vx) - ((actor_rand_u8() & 0xFF) - 0x80);
        sv1.vz = (arg0->f32 + sv2.vz + sv3.vz) - ((actor_rand_u8() & 0xFF) - 0x80);
        esp_spawn_basic(((1 - (actor_rand_u8() & 1)) << 16) | ((0x65C - (arg0->f2C6 * 0x24)) - (actor_rand_u8() & 0xFF)), (s16)ang, &k_gte_identity_mtx, &sv1);

        if (arg0->f2C6 == 1) {
            esp_spawn_basic(0x217D0, (s16)(ang + 0x800), &k_gte_identity_mtx, &sv1);
            esp_spawn_basic(0x20C18, (s16)(ang + 0x800), &k_gte_identity_mtx, &sv1);
        }

        arg0->f2C6++;
        sv1.vx = arg0->f2A + sv2.vx + ((u16)sv3.vx << 1);
        sv1.vz = arg0->f32 + sv2.vz + ((u16)sv3.vz << 1);
        esp_spawn_basic(((0x65C - (arg0->f2C6 * 0x24)) - (actor_rand_u8() & 0xFF)) | 0x10000, (s16)ang, &k_gte_identity_mtx, &sv1);

        arg0->f2C6++;
        sv1.vx = (arg0->f2A + sv2.vx + sv3.vx * 3) - ((actor_rand_u8() & 0xFF) - 0x80);
        sv1.vz = (arg0->f32 + sv2.vz + sv3.vz * 3) - ((actor_rand_u8() & 0xFF) - 0x80);
        esp_spawn_basic(((1 - (actor_rand_u8() & 1)) << 16) | ((0x65C - (arg0->f2C6 * 0x24)) - (actor_rand_u8() & 0xFF)), (s16)ang, &k_gte_identity_mtx, &sv1);

        arg0->f2C6++;
        sv1.vx = arg0->f2A + sv2.vx + ((u16)sv3.vx << 2);
        sv1.vz = arg0->f32 + sv2.vz + ((u16)sv3.vz << 2);
        esp_spawn_basic(((0x65C - (arg0->f2C6 * 0x24)) - (actor_rand_u8() & 0xFF)) | 0x10000, (s16)ang, &k_gte_identity_mtx, &sv1);

        arg0->f2C6++;
        sv1.vx = (arg0->f2A + sv2.vx + sv3.vx * 5) - ((actor_rand_u8() & 0xFF) - 0x80);
        sv1.vz = (arg0->f32 + sv2.vz + sv3.vz * 5) - ((actor_rand_u8() & 0xFF) - 0x80);
        esp_spawn_basic(((1 - (actor_rand_u8() & 1)) << 16) | ((0x65C - (arg0->f2C6 * 0x24)) - (actor_rand_u8() & 0xFF)), (s16)ang, &k_gte_identity_mtx, &sv1);

        arg0->f2C6++;
        sv1.vx = arg0->f2A + sv2.vx + sv3.vx * 6;
        sv1.vz = arg0->f32 + sv2.vz + sv3.vz * 6;
        esp_spawn_basic(((0x65C - (arg0->f2C6 * 0x24)) - (actor_rand_u8() & 0xFF)) | 0x10000, (s16)ang, &k_gte_identity_mtx, &sv1);

        arg0->f2C6++;
        sv1.vx = (arg0->f2A + sv2.vx + sv3.vx * 7) - ((actor_rand_u8() & 0xFF) - 0x80);
        sv1.vz = (arg0->f32 + sv2.vz + sv3.vz * 7) - ((actor_rand_u8() & 0xFF) - 0x80);
        esp_spawn_basic(((1 - (actor_rand_u8() & 1)) << 16) | ((0x65C - (arg0->f2C6 * 0x1E)) - (actor_rand_u8() & 0xFF)), (s16)ang, &k_gte_identity_mtx, &sv1);

        if (arg0->f2C6++ >= 17) {
            arg0->f2C5 = 0;
        }
        break;
    }
}

void birkin_g2_damage_flinch(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_apply_local_vel_xz();
    extern s32 actor_same_facing_hemi();
    extern s32 actor_extract_anim_root_delta();
    extern s32 skelanim_step_euler_keyframe();

    extern s32 sndmgr_queue_actor_sfx();

    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {                              
    case 0:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = (s32) (((4 - (actor_same_facing_hemi(arg0, &g_player_actor) & 0xFF)) << 0x18) + 0x300);
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        sndmgr_queue_actor_sfx(9, arg0);
        (*(u8 *)((s8 *)(arg0) + (0x2C4))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x2C4))) + 1);
        (*(u16 *)((s8 *)(arg0) + (0x2B8))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x2B8))) | 0x200);
        
    case 1:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400) != 0) {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x01010000;
            (*(u8 *)((s8 *)(arg0) + (0x26F))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x26F))) & 0x7F);
        }
        actor_apply_local_vel_xz(arg0, 0);
        if ((*(u8 *)((s8 *)(arg0) + (0x1E9))) == 0xF) {
            if ((*(u8 *)((s8 *)(arg0) + (5))) == 0xE) {
                birkin_g2_spawn_spark_fx(arg0);
            }
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x01010000;
            (*(u8 *)((s8 *)(arg0) + (0x26F))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x26F))) & 0x7F);
            (*(u16 *)((s8 *)(arg0) + (0x2B8))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x2B8))) & 0xFDFF);
        }
        return;
    }
}

void birkin_g2_stub_a(void) {

}

void birkin_g2_die(BirkinG2Actor *arg0, s32 arg1, s32 arg2) {
    u8 pad[40];
    (void)pad;
    birkin_g2_die_collapse(arg0, arg1, arg2);
}

void birkin_g2_die_collapse(BirkinG2Actor *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_apply_local_vel_xz();
    extern s32 actor_atan2_xz();
    extern s32 actor_extract_anim_root_delta();
    extern s32 gte_rot_matrix_yxz();
    extern s32 gte_apply_matrix_sv_asm();
    extern s32 sndmgr_queue_actor_sfx();

    extern u32 actor_rand_u8(void);
    extern s32 esp_spawn_basic();
    extern s32 skelanim_step_euler_keyframe();
    extern GameState_u2_2 g_game_state;

    s32 pad[4];
    MATRIX sp20;
    SVECTOR sp40;
    BirkinG2ShadowSlot *p208 = arg0->shadow;

    switch (arg0->state.b.phase) {
    case 0: {
        BirkinG2ModelPart *p = &arg0->parts[1];
        s16 ang = actor_atan2_xz(arg0->pos_x.h.lo, arg0->pos_z.h.lo, g_game_state.s18000.f1AAA, g_game_state.s18000.f1AB2) & 0xFF;
        sp40.vx = 0;
        sp40.vy = ang;
        sp40.vz = 0;
        gte_rot_matrix_yxz(&sp40, &sp20);
        {
            s16 vx = 0x64;
            sp40.vx = vx;
            sp40.vy = 0;
            if ((u8)(arg0->hit_part_idx % 3U) == 0) {
                sp40.vy = 0x2BC;
            }
            if (((u32)arg0 << 1) & 1U) {
                arg0->pos_x.h.lo = vx;
            }
        }
        gte_apply_matrix_sv_asm(&sp20, &sp40, &sp40);
        sp40.vx += p->world.tr.tx.uh.ulo;
        sp40.vy += p->world.tr.ty.uh.ulo;
        sp40.vz += p->world.tr.tz.uh.ulo;
        if (arg0->state.b.sub != 0x10) {
            u8 r;
            esp_spawn_basic((((actor_rand_u8() & 0xFF) * 8) + 0x17D0) | 0x10000, ang, &k_gte_identity_mtx, &sp40);
            r = actor_rand_u8() & 0x3F;
            sp40.vy -= (s32)r - 0x40;
            esp_spawn_basic(((actor_rand_u8() & 0xFF) * 8) + 0x17D0, ang, &k_gte_identity_mtx, &sp40);
        }
        if ((u32)(arg0->state.b.sub - 5) < 2U) {
            arg0->blood_spray_state = 1;
        }
        if (arg0->hit_part_idx < 3U) {
            if (arg0->state.b.sub == 9) {
                birkin_g2_spawn_grenade_fx(arg0);
            }
            if (arg0->state.b.sub == 0x11) {
                birkin_g2_spawn_rocket_fx(arg0);
            }
            if (arg0->state.b.sub == 0xA) {
                birkin_g2_spawn_fire_fx(arg0);
            }
            if (arg0->state.b.sub == 0xB) {
                birkin_g2_spawn_acid_fx(arg0);
            }
        }
        if (arg0->state.b.sub == 0xE) {
            birkin_g2_spawn_spark_fx((Work29_u1 *)arg0);
        }
        if (arg0->state.b.sub == 0x10) {
            birkin_g2_spawn_fire_fx(arg0);
        }
        if (!(arg0->boss_flags.u & 0x100)) {
            arg0->hp.s = 0xA;
            arg0->state.s = arg0->saved_state;
            break;
        }
        arg0->anim.w = 0x0A000300;
        arg0->state.b.phase = 1;
        arg0->eyelid_mode = 2;
        arg0->eyelid_step = 0;
        arg0->invuln_flags.u |= 0x80;
        arg0->boss_flags.u |= 0x11;
        actor_set_defeated_flag(arg0);
        arg0->grapple_flags.u |= 2;
    }
    case 1:
        if (arg0->anim.b.frame < 0xFU) {
            BirkinG2ModelPart *p = arg0->parts;
            sp40.vx = 0x40 - ((actor_rand_u8() & 0xFF) >> 1);
            sp40.vy = 0;
            sp40.vz = 0x40 - ((actor_rand_u8() & 0xFF) >> 1);
            esp_spawn_basic(((actor_rand_u8() & 1) << 16) | 0xC00, (actor_rand_u8() & 0xFF) * 0x10, &p[3].world.mtx, &sp40);
        }
        if ((u32)(arg0->anim.b.frame - 0x51) < 0x1CU) {
            if (arg0->anim.b.frame == 0x51) {
                sndmgr_queue_actor_sfx(9, arg0);
            }
            {
                BirkinG2ModelPart *p1 = arg0->parts;
                sp40.vx = 0x40 - ((actor_rand_u8() & 0xFF) >> 1);
                sp40.vy = -0xC8;
                sp40.vz = 0x40 - ((actor_rand_u8() & 0xFF) >> 1);
                esp_spawn_basic(((actor_rand_u8() & 1) << 16) | 0xC00, (actor_rand_u8() & 0xFF) * 0x10, &p1[3].world.mtx, &sp40);
            }
            {
                BirkinG2ModelPart *p2 = arg0->parts;
                sp40.vx = 0x100 - ((actor_rand_u8() & 0xFF) * 2);
                sp40.vy = 0xD4 - ((actor_rand_u8() & 0xFF) * 4);
                sp40.vz = 0x100 - ((actor_rand_u8() & 0xFF) * 2);
                esp_spawn_basic(((actor_rand_u8() & 1) << 16) | 0x17B8, (actor_rand_u8() & 0xFF) * 0x10, &p2[2].world.mtx, &sp40);
            }
        }
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400) != 0) {
            arg0->state.b.phase = 2;
            arg0->timer = 0xD2;
            arg0->eyelid_mode = 0;
            arg0->eyelid_step = 0;
            arg0->boss_flags.u &= 0xFFDF;
            arg0->flags |= 2;
        }
        actor_apply_local_vel_xz(arg0, 0);
        break;
    case 2:
        if (p208->color_a.bytes.r != 0x10) {
            p208->color_a.bytes.r -= 1;
            p208->color_b.bytes.r -= 1;
        }
        if (p208->color_b.word & 1) {
            p208->color_a.word += 0x10100;
            p208->color_b.word += 0x10100;
            p208->color_a.bytes.mode = 1;
        }
        if (arg0->timer != 0) {
            p208->width += 5;
            p208->height += 5;
            arg0->timer -= 1;
        }
        break;
    }
}

void birkin_g2_event(void *arg0) {
    ((s32 (*)()) (&k_birkin_g2_event_grab_tbl)[(*(u8 *)((s8 *)(arg0) + (5)))])();
}

void birkin_g2_stub_b(void) {

}

void birkin_g2_stub_c(void) {

}

void birkin_g2_player_grab_update(void *arg0) {
    ((s32 (*)()) (&k_birkin_g2_event_grab_tbl)[(*(u8 *)((s8 *)(arg0) + (5)))])();
}

void birkin_g2_player_held(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_turn_toward_xz();

    extern f32 sndmgr_queue_sfx_3d();
    extern s32 skelanim_step_euler_keyframe();
    extern S_800c76b0_u2 g_game_state;

    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {
    case 0:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x300;
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        g_game_state.f19A5C |= 0x40;
        (*(s8 *)((s8 *)(arg0) + (0x25C))) = 1;
        sndmgr_queue_sfx_3d(0x04000001, (unsigned char *)(arg0) + 0x28);
    case 1:
        (*(s8 *)((s8 *)(arg0) + (0x1E9))) = 0;
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400);
        actor_turn_toward_xz(arg0, (*(s32 *)((s8 *)(g_game_state.f19D40) + (0x28))), (*(s32 *)((s8 *)(g_game_state.f19D40) + (0x30))), 0x100);
        return;
    }
}

void birkin_g2_player_death_update(void *arg0) {
    ((s32 (*)()) (&k_birkin_g2_pl_death_tbl)[(*(u8 *)((s8 *)(arg0) + (5)))])();
}

void birkin_g2_player_impale_death(Work29_u2 *arg0, s32 arg1, s32 arg2) {
    extern void actor_apply_grapple_offset(Work29_u2 *, s32, s32, s32);
    extern void pad_rumble_add_small(s32, s32);
    extern void pad_rumble_add_large(s32, s32, s32);

    extern u32 actor_rand_u8(void);
    extern void esp_spawn_basic(s32, s32, void *, SVECTOR *);
    extern void sndmgr_queue_sfx_3d(s32, void *);
    extern u32 skelanim_step_euler_keyframe(Work29_u2 *, s32, s32, s32);
    extern GameState_u7 g_game_state;

    SVECTOR vec;
    Part29_u2 *p;

    switch (arg0->f06) {
    case 0:
        arg0->f1E8.w = 0x700;
        g_game_state.s18000.f1A5C |= 0x40;
        arg0->f25C = 1;
        arg0->f06 = 1;
        arg0->f26F |= 0x80;
        pad_rumble_add_small(30, 0);
        pad_rumble_add_large(15, 120, 15);
    case 1:
        if (arg0->f1E8.b.b1 == 10) {
            sndmgr_queue_sfx_3d(0x04030001, &arg0->f28);
            p = &arg0->f234[8];
            p->f00 |= 0x80;
            p->f130 = 0x30;
            p->f134 = 0x101030;
            p = arg0->f234;
            p->f130 = 0x60;
            p->f134 = 0x101030;
            p->f00 |= 0x80;
            pad_rumble_add_large(10, 250, 0);
            pad_rumble_add_ramp(30, 250, 110, 10);
            pad_rumble_add_large(40, 110, 40);
            pad_rumble_add_small(8, 10);
            pad_rumble_add_small(3, 20);
            pad_rumble_add_small(2, 25);
            pad_rumble_add_small(3, 30);
            pad_rumble_add_small(3, 35);
            pad_rumble_add_small(5, 40);
            pad_rumble_add_small(3, 55);
            pad_rumble_add_small(3, 70);
        }
        g_game_state.s18000.f1AE6 += 0x800;
        actor_apply_grapple_offset(arg0, arg1, arg2, 0);
        g_game_state.s18000.f1AE6 -= 0x800;
        arg0->f06 += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        if (arg0->f1E8.b.b1 >= 7 && !(arg0->f1E8.b.b1 & 3)) {
            p = arg0->f234;
            vec.vx = 200;
            vec.vy = 0x148 - (actor_rand_u8() & 0xFF);
            vec.vz = 0x100 - ((actor_rand_u8() & 0xFF) << 1);
            esp_spawn_basic(((actor_rand_u8() & 0xFF) << 2) | 0x1000, arg0->f66, &p->f38, &vec);
        }
        if (arg0->f1E8.b.b1 == 0x59 || arg0->f1E8.b.b1 == 0x62) {
            sndmgr_play_footstep_sfx(2, 0, arg0);
            p = arg0->f234;
            vec.vx = 0x80 - (actor_rand_u8() & 0xFF);
            vec.vy = 0x148 - (actor_rand_u8() & 0xFF);
            vec.vz = 0x80 - (actor_rand_u8() & 0xFF);
            esp_spawn_basic(((actor_rand_u8() & 0xFF) << 2) + 0x1000,
                          (actor_rand_u8() & 0xFF) << 4,
                          &p->f38, &vec);
            vec.vx = 0x80 - (actor_rand_u8() & 0xFF);
            vec.vy = 0x148 - (actor_rand_u8() & 0xFF);
            vec.vz = 0x80 - (actor_rand_u8() & 0xFF);
            esp_spawn_basic(((actor_rand_u8() & 0xFF) << 2) | 0x11000,
                          (actor_rand_u8() & 0xFF) << 4,
                          &p->f38, &vec);
            pad_rumble_add_small(3, 0);
            pad_rumble_add_large(6, 250, 0);
            if (arg0->f1E8.b.b1 == 0x62) {
                pad_rumble_add_ramp(60, 250, 0, 6);
            }
        }
        break;
    case 2:
        arg0->f1F4 = 30;
        arg0->f06 = 3;
    case 3:
        if (--arg0->f1F4 == -1) {
            arg0->f06 = 4;
        }
        break;
    case 4:
        break;
    }
}

void birkin_g2_update_eyeball_uv(s32 arg0, s32 arg1) {
    extern s16 g_birkin_g2_eye_uv_acc_x;
    extern s16 g_birkin_g2_eye_uv_acc_y;

    s8 arr1[3] = { 2, 46, 54 };
    s8 arr2[15] = { 14, 23, 26, 28, 29, 30, 31, 32, 41, 42, 43, 44, 45, 46, 48 };
    s16 old_x, old_y;
    s32 v;

    old_x = g_birkin_g2_eye_uv_acc_x;
    old_y = g_birkin_g2_eye_uv_acc_y;

    if (g_birkin_g2_eye_uv_x > g_birkin_g2_eye_uv_target_x) {
        g_birkin_g2_eye_uv_acc_x = -1;
    }
    if (g_birkin_g2_eye_uv_x < g_birkin_g2_eye_uv_target_x) {
        g_birkin_g2_eye_uv_acc_x = 1;
    }
    if (g_birkin_g2_eye_uv_y > g_birkin_g2_eye_uv_target_y) {
        g_birkin_g2_eye_uv_acc_y = -1;
    }
    if (g_birkin_g2_eye_uv_y < g_birkin_g2_eye_uv_target_y) {
        g_birkin_g2_eye_uv_acc_y = 1;
    }
    if (-g_birkin_g2_eye_uv_acc_x == old_x) {
        g_birkin_g2_eye_uv_vel_x = (g_birkin_g2_eye_uv_vel_x * 2) / 3;
    }
    if (-g_birkin_g2_eye_uv_acc_y == old_y) {
        g_birkin_g2_eye_uv_vel_y = (g_birkin_g2_eye_uv_vel_y * 2) / 3;
    }
    if (g_birkin_g2_eye_uv_x == g_birkin_g2_eye_uv_target_x) {
        v = g_birkin_g2_eye_uv_vel_x;
        if (v < 0) {
            v = -v;
        }
        if (v < 3) {
            g_birkin_g2_eye_uv_x = g_birkin_g2_eye_uv_target_x;
            g_birkin_g2_eye_uv_acc_x = 0;
            g_birkin_g2_eye_uv_vel_x = 0;
        }
    }
    if (g_birkin_g2_eye_uv_y == g_birkin_g2_eye_uv_target_y) {
        v = g_birkin_g2_eye_uv_vel_y;
        if (v < 0) {
            v = -v;
        }
        if (v < 3) {
            g_birkin_g2_eye_uv_y = g_birkin_g2_eye_uv_target_y;
            g_birkin_g2_eye_uv_acc_y = 0;
            g_birkin_g2_eye_uv_vel_y = 0;
        }
    }
    old_x = g_birkin_g2_eye_uv_x;
    old_y = g_birkin_g2_eye_uv_y;
    g_birkin_g2_eye_uv_vel_x += g_birkin_g2_eye_uv_acc_x;
    g_birkin_g2_eye_uv_vel_y += g_birkin_g2_eye_uv_acc_y;
    g_birkin_g2_eye_uv_x += *((s8 *)&g_birkin_g2_eye_uv_vel_x + 1);
    g_birkin_g2_eye_uv_y += *((s8 *)&g_birkin_g2_eye_uv_vel_y + 1);
    if (g_birkin_g2_eye_uv_x > 8) {
        g_birkin_g2_eye_uv_x = 8;
    }
    if (g_birkin_g2_eye_uv_x < -8) {
        g_birkin_g2_eye_uv_x = -8;
    }
    if (g_birkin_g2_eye_uv_y > 8) {
        g_birkin_g2_eye_uv_y = 8;
    }
    if (g_birkin_g2_eye_uv_y < -8) {
        g_birkin_g2_eye_uv_y = -8;
    }
    { s16 dx = g_birkin_g2_eye_uv_x - old_x; s16 dy = g_birkin_g2_eye_uv_y - old_y; actor_scroll_part_tex_uv(arg1, dy, dx, g_em_eyeball_tex_slot); }
}

void birkin_g2_update_eyelid_morph(void *arg0, void *arg1) {
    k_birkin_g2_eyelid_morph_tbl[*(u8 *)((s8 *)(arg0) + 0x2BC)](arg0);
}

void birkin_g2_eyelid_idle(void) {

}

void birkin_g2_eyelid_blink(Work0 *arg0, Work1 *arg1) {
    extern u32 actor_rand_u8(void);
    extern void morph_anim_eval_part_and_bones(void *, void *);

    switch (arg0->f2BD) {
    case 0:
        arg1->f120->fC += 0x400;
        if (arg1->f120->fC > 0x1000) {
            arg1->f120->fC = 0x1000;
            arg0->f2BD = 1;
            arg0->f2BE = 0;
            g_birkin_g2_eye_uv_target_y = 7 - (actor_rand_u8() & 0xFF) % 14U;
            g_birkin_g2_eye_uv_target_x = 7 - (actor_rand_u8() & 0xFF) % 14U;
        }
        break;
    case 1:
        arg1->f120->fC -= arg0->f2BE;
        arg0->f2BE += 100;
        if (arg1->f120->fC < 0) {
            arg1->f120->fC = 0;
            arg0->f2BC = 0;
            arg0->f2BD = 0;
            g_birkin_g2_eye_uv_target_y = 0;
            g_birkin_g2_eye_uv_target_x = 0;
        }
        break;
    }
    morph_anim_eval_part_and_bones(arg0, arg1);
}

void birkin_g2_eyelid_twitch(Work_u2 *arg0, Sub *arg1) {
    extern u8 actor_rand_u8(void);
    extern void morph_anim_eval_part_and_bones(Work_u2 *, Sub *);

    switch (arg0->f2BD) {
    case 0:
        arg1->f120->f0C += 0x400;
        if (arg1->f120->f0C > 0xC00) {
            arg1->f120->f0C = 0xC00;
            arg0->f2BD = 1;
            arg0->f2BE = 0;
            arg0->f2BB = 3;
        }
        break;
    case 1:
        arg1->f120->f0C -= 0x1F4;
        arg0->f2BE += 0x64;
        if (--arg0->f2BB == -1) {
            arg0->f2BB = 3;
            arg0->f2BD = 2;
        }
        break;
    case 2:
        arg1->f120->f0C += 0x1F4;
        arg0->f2BE -= 0x64;
        if (--arg0->f2BB == -1) {
            arg0->f2BB = 3;
            arg0->f2BD = 1;
        }
        break;
    }
    g_birkin_g2_eye_uv_target_y = 7 - (actor_rand_u8() % 15U);
    g_birkin_g2_eye_uv_target_x = 7 - (actor_rand_u8() % 15U);
    morph_anim_eval_part_and_bones(arg0, arg1);
}

void birkin_g2_get_right_claw_matrix(void *arg0, s32 arg1) {
    extern s32 gte_rot_matrix_yxz();

    s32 temp_s1;
    s32 temp_s2;

    temp_s1 = (unsigned char *)(arg0) + 0x14;
    temp_s2 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    gte_rot_matrix_yxz((unsigned char *)(arg0) + 0x64, temp_s1);
    gte_comp_matrix_asm(temp_s1, temp_s2 + 8, arg1);
    gte_comp_matrix_asm(arg1, temp_s2 + 0x180, arg1);
    gte_comp_matrix_asm(arg1, temp_s2 + 0x2F8, arg1);
    gte_comp_matrix_asm(arg1, temp_s2 + 0x5E8, arg1);
    gte_comp_matrix_asm(arg1, temp_s2 + 0x760, arg1);
    gte_comp_matrix_asm(arg1, temp_s2 + 0x8D8, arg1);
}

void birkin_g2_get_left_hand_matrix(void *arg0, s32 arg1) {
    extern s32 gte_rot_matrix_yxz();

    s32 temp_s1;
    s32 temp_s2;

    temp_s1 = (unsigned char *)(arg0) + 0x14;
    temp_s2 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    gte_rot_matrix_yxz((unsigned char *)(arg0) + 0x64, temp_s1);
    gte_comp_matrix_asm(temp_s1, temp_s2 + 8, arg1);
    gte_comp_matrix_asm(arg1, temp_s2 + 0x180, arg1);
    gte_comp_matrix_asm(arg1, temp_s2 + 0x2F8, arg1);
    gte_comp_matrix_asm(arg1, temp_s2 + 0xD40, arg1);
    gte_comp_matrix_asm(arg1, temp_s2 + 0xEB8, arg1);
    gte_comp_matrix_asm(arg1, temp_s2 + 0x1030, arg1);
}

/* Merged Pure-C TU: ovl31/ovl31_mod_01 (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x1A60];
        u32 f1A60;
        u8 pad1A64[0x46];
        u16 f1AAA;
        u8 pad1AAC[6];
        u16 f1AB2;
    } s18000;
} GameState;
typedef struct {
    u8 pad00[0xD];
    u8 f0D;
    u8 pad0E[0x132];
    s32 f140;
    s32 pad144;
    s32 f148;
    u8 pad14C[0xE8];
    u8 *f234;
} WorkTail;
typedef struct {
    u8 pad0[0xC];
    s16 f0C;
    u8 pad0E[2];
    s16 f10;
    u8 pad12[2];
    s16 f14;
    u8 pad16[2];
    s16 f18;
    u8 pad1A[2];
    s16 f1C;
} PartSub;
typedef struct {
    u32 f00;
    u8 pad04[0x11C];
    PartSub *f120;
    u8 pad124[0xC];
    s16 f130;
    s16 f132;
    s16 f134;
    s16 f136;
    s16 f138;
    s16 f13A;
    u8 pad13C[0x3C];
} Part;
typedef struct {
    u8 pad0[0xE];
    s8 f0E;
} Sub208;
typedef struct {
    u8 b0, b1, b2, b3;
    s16 h4, h6, h8, hA;
    u8 pad0C[0x10];
} Entry1C;
typedef struct {
    u32 f00;
    union {
        u32 word;
        struct {
            u8 f04;
            s8 f05;
            u8 f06;
            u8 f07;
        } b;
    } f04;
    u8 f08;
    u8 pad09[0x123];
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
    u8 pad15C[0x4E];
    u16 f1AA;
    u8 pad1AC[0x3C];
    u32 f1E8;
    u8 pad1EC[1];
    s8 f1ED;
    s8 f1EE;
    s8 f1EF;
    u8 pad1F0[2];
    s16 f1F2;
    u8 pad1F4[0x14];
    Sub208 *f208;
    u8 pad20C[0x18];
    u32 f224;
    u32 f228;
    u8 pad22C[8];
    Part *f234;
    u8 pad238[0x24];
    s8 f25C;
    s8 f25D;
    u8 pad25E[6];
    s16 f264;
    u8 pad266[2];
    s16 f268;
    u8 pad26A[2];
    s16 f26C;
    u8 pad26E[1];
    s8 f26F;
    u8 pad270[0x14];
    s32 f284;
    u8 pad288[2];
    s16 f28A;
    u8 pad28C[0x18];
    void *f2A4;
    u8 pad2A8[0xE];
    u16 f2B6;
    s8 f2B8;
    s8 f2B9;
    s8 f2BA;
    u8 pad2BB[7];
    s8 f2C2;
    s8 f2C3;
    s8 f2C4;
    s8 f2C5;
    u8 pad2C6[6];
    s16 f2CC;
    s8 f2CE;
    s8 f2CF;
    u8 pad2D0[3];
    s8 f2D3;
    s16 f2D4;
    s8 f2D6;
    u8 pad2D7[1];
    s8 f2D8;
} EnemyWork;
typedef struct {
    u8 pad0[0x18284];
    s32 f18284;
    u8 pad18288[0x10];
    void *f18298[0x40];
    void *f18398[0x40];
    u8 pad18498[0x15A4];
    u32 f19A3C;
    u8 pad19A40[0x264];
    u32 f19CA4;
    u32 f19CA8;
    u8 pad19CAC[0x24];
    EnemyWork *f19CD0;
} GState;
typedef struct {
    u8 pad[0x19AA8];
    s32 unk19AA8;
    s32 unk19AAC;
    s32 unk19AB0;
} S_800c76b0;
typedef struct {
    u8 pad0[0x120];
    u8 *f120;
    u8 pad124[0x178 - 0x124];
} Part_u7;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x1A3C];
        u32 f1A3C;
    } s18000;
} GameState_u7;
typedef struct {
    u16 x;
    u16 y;
    u16 w;
    u16 h;
} Rect;
typedef struct {
    u8 pad[0x199B8];
    Rect *f199B8;
} S_800c76b0_u9;
typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec3;
typedef struct {
    u8 pad0[6];
    u8 f6;
    u8 pad7[0x119];
    Vec3 f120;
    u8 pad12C[0x80];
    u32 f1AC;
    u8 pad1B0[0x30];
    u16 f1E0;
    u8 pad1E2[6];
    s32 f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    u8 pad1F6[0x6A];
    s16 f260;
    s16 f262;
} Work;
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
    u8 pad0[0x38];
    MATRIX mtx;
    u8 pad58[0x120];
} Part31;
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
    u8 pad08[0x20];
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } h;
    } f28;
    s32 f2C;
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } h;
    } f30;
    u8 pad34[0x32];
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
    s16 f1F6;
    u8 pad1F8[0xE];
    s8 f206;
    s8 f207;
    u8 pad208[0xC];
    u32 *f214;
    u8 pad218[0x1C];
    Part31 *f234;
    u8 pad238[0x37];
    u8 f26F;
    u8 pad270[0x1C];
    u32 f28C;
    u8 pad290[0x26];
    u16 f2B6;
    u8 pad2B8[2];
    u8 f2BA;
    u8 pad2BB[0x13];
    u8 f2CE;
} Work31;
typedef struct {
    u8 pad0[0x19A3C];
    u32 f19A3C;
    u8 pad19A40[0x68];
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } h;
    } f19AA8;
    u8 pad19AAC[4];
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } h;
    } f19AB0;
    u8 pad19AB4[0x32];
    s16 f19AE6;
    u8 pad19AE8[0x18A];
    s16 f19C72;
    u8 pad19C74[0x40];
    Part31 *f19CB4;
    u8 pad19CB8[0x18];
    Work31 *f19CD0;
    u8 pad19CD4[0x1B];
    u8 f19CEF;
} GameState_u11;
typedef struct {
    u32 w;
} U32Wrap;
typedef struct {
    u8 pad00[0x18000];
    struct {
        u8 pad00[0x1A85];
        u8 f1A85;
        u8 pad1A86[0x22];
        s32 f1AA8;
        s32 f1AAC;
        s32 f1AB0;
        u8 pad1AB4[0x1BE];
        s16 f1C72;
        u8 pad1C74[0x7B];
        u8 f1CEF;
    } s18000;
} GameState_u12;
typedef struct {
    u8 pad00[4];
    s32 f04;
    u8 pad08[0x1E8];
    u16 f1F0;
    u8 pad1F2[0x9A];
    u32 f28C;
    u8 pad290[0x26];
    u16 f2B6;
    u8 pad2B8[2];
    u8 f2BA;
    u8 pad2BB[7];
    s8 f2C2;
    u8 pad2C3[0xB];
    u8 f2CE;
    u8 pad2CF[3];
    u8 f2D2;
    u8 pad2D3[1];
    u16 f2D4;
    u8 f2D6;
    u8 f2D7;
    u8 f2D8;
} Work_u12;
typedef struct {
    u8 pad00[4];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f04;
    u8 pad08[0x1D8];
    s16 f1E0;
    u8 pad1E2[6];
    s32 f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    u8 pad1F6[0x10];
    s8 f206;
    u8 pad207[0x59];
    s16 f260;
    s16 f262;
    u8 pad264[0x28];
    u32 f28C;
    u8 pad290[0x26];
    u16 f2B6;
    u8 pad2B8[0xA];
    s8 f2C2;
    u8 pad2C3[0x10];
    u8 f2D3;
    u8 pad2D4[2];
    u8 f2D6;
} Work_u13;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x19B8];
        u8 *f19B8;
        u8 pad19BC[0xEC];
        s32 f1AA8;
        u8 pad1AAC[4];
        s32 f1AB0;
        u8 pad1AB4[0x32];
        s16 f1AE6;
        u8 pad1AE8[0x18A];
        s16 f1C72;
        u8 pad1C74[0x40];
        u8 *f1CB4;
        u8 pad1CB8[0x18];
        u8 *f1CD0;
        u8 pad1CD4[0x1B];
        u8 f1CEF;
    } s18000;
} GameState_u15;
typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
    s32 pad;
} VECTOR;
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
    u8 pad08[0x20];
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } h;
    } f28;
    s32 f2C;
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } h;
    } f30;
    u8 pad34[0x32];
    s16 f66;
    u8 pad68[0xB8];
    s32 f120;
    s32 f124;
    s32 f128;
    u8 pad12C[0x76];
    u8 f1A2;
    u8 pad1A3[0x3D];
    s16 f1E0;
    s16 f1E2;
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
    s8 f207;
    u8 pad208[0x2C];
    Part31 *f234;
    u8 pad238[0x26];
    s16 f25E;
    u8 pad260[0xF];
    u8 f26F;
    u8 pad270[0x44];
    s16 f2B4;
    u16 f2B6;
    u8 pad2B8[3];
    u8 f2BB;
    u8 pad2BC[4];
    u16 f2C0;
    u8 pad2C2[0x12];
    s16 f2D4;
} Work31_u17;
typedef struct {
    u8 pad0[0x199B8];
    void *f199B8;
    u8 pad199BC[0xEC];
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } h;
    } f19AA8;
    u8 pad19AAC[4];
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } h;
    } f19AB0;
    u8 pad19AB4[0x32];
    s16 f19AE6;
    u8 pad19AE8[0x1CC];
    Part31 *f19CB4;
    u8 pad19CB8[0x18];
    Work31_u17 *f19CD0;
    u8 pad19CD4[0x1B];
    u8 f19CEF;
} GameState_u17;
typedef struct {
    u8 pad0[0x38];
    u8 f38[0x140];
} Part31_u21;
typedef struct Work31_u21 Work31_u21;
struct Work31_u21 {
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
    u8 pad08[0x20];
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } h;
    } f28;
    s32 f2C;
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } h;
    } f30;
    u8 pad34[0x32];
    s16 f66;
    u8 pad68[0x13A];
    s8 f1A2;
    u8 pad1A3[0x3D];
    s16 f1E0;
    s16 f1E2;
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
    u8 pad1EC[0x1A];
    s8 f206;
    s8 f207;
    u8 pad208[0x2C];
    Part31_u21 *f234;
    u8 pad238[0x26];
    s16 f25E;
    u8 pad260[0xF];
    u8 f26F;
    u8 pad270[0x44];
    s16 f2B4;
    u16 f2B6;
    u8 pad2B8[3];
    u8 f2BB;
    u8 pad2BC[4];
    u16 f2C0;
};
typedef struct {
    u8 pad0[0x19AA8];
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } h;
    } f19AA8;
    u8 pad19AAC[4];
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } h;
    } f19AB0;
    u8 pad19AB4[0x32];
    s16 f19AE6;
    u8 pad19AE8[0x1CC];
    Part31_u21 *f19CB4;
    u8 pad19CB8[0x18];
    Work31_u21 *f19CD0;
    u8 pad19CD4[0x1B];
    u8 f19CEF;
} GameState_u21;
typedef struct {
    u8 pad00[4];
    u32 f04;
    u8 pad08[0x1EA];
    s16 f1F2;
    u8 pad1F4[0x7B];
    u8 f26F;
    u8 pad270[0x1C];
    u32 f28C;
    u8 pad290[0x2A];
    u8 f2BA;
} Work_u22;
typedef struct {
    u8 pad00[0x19AA8];
    s32 f19AA8;
    s32 pad;
    s32 f19AB0;
} GState_u22;
typedef struct {
    u8 pad[0x19C72];
    s16 f19C72;
} S_c76b0;
typedef struct {
    s16 x;
    s16 z;
} Point16;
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
    u8 pad08[0x20];
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } h;
    } f28;
    s32 f2C;
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } h;
    } f30;
    u8 pad34[0xEC];
    s32 f120;
    s32 f124;
    s32 f128;
    u8 pad12C[0x76];
    s8 f1A2;
    u8 pad1A3[0x3D];
    s16 f1E0;
    s16 f1E2;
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
    s16 f1F6;
    u8 pad1F8[0xF];
    s8 f207;
    u8 pad208[0x56];
    s16 f25E;
    s16 f260;
    s16 f262;
    u8 pad264[0x52];
    u16 f2B6;
    u8 pad2B8[2];
    u8 f2BA;
    u8 pad2BB[5];
    u16 f2C0;
    u8 f2C2;
    u8 pad2C3[0xC];
    u8 f2CF;
} Work31_u29;
typedef struct {
    u8 pad0[0x19AA8];
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } h;
    } f19AA8;
    u8 pad19AAC[4];
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } h;
    } f19AB0;
} GameState_u29;
typedef struct {
    u8 pad00[4];
    union {
        u32 w;
        u8 b[4];
    } f04;
    u8 pad08[0x1E0];
    u32 f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    u8 pad1F6[0x10];
    u8 f206;
    u8 pad207[0xAF];
    u16 f2B6;
    u8 pad2B8[8];
    s16 f2C0;
    u8 f2C2;
} Work_u31;
typedef struct {
    u8 pad00[0x19AA8];
    s32 f19AA8;
    s32 pad;
    s32 f19AB0;
} GState_u31;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
} SVECTOR_u35;
typedef struct {
    u8 pad00[4];
    u32 f04;
    u8 pad08[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x32];
    s16 f66;
    u8 pad68[0x180];
    u32 f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    u8 pad1F6[0x10];
    s8 f206;
    s8 f207;
    u8 pad208[0xC];
    u32 *f214;
    u8 pad218[0x1C];
    u8 *f234;
    u8 pad238[0x37];
    u8 f26F;
    u8 pad270[0x1C];
    u32 f28C;
    u8 pad290[0x26];
    u16 f2B6;
    u8 pad2B8[2];
    s8 f2BA;
    u8 pad2BB[7];
    s8 f2C2;
    u8 pad2C3[0xB];
    s8 f2CE;
    u8 pad2CF[7];
    u8 f2D6;
} EnemyWork_u35;
typedef struct {
    u8 pad00[4];
    union {
        u32 word;
        struct {
            u8 f04;
            u8 f05;
            u8 f06;
            u8 f07;
        } b;
    } state;
    u8 pad08[0x20];
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } h;
    } f28;
    s32 f2C;
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } h;
    } f30;
    u8 pad34[0x32];
    s16 f66;
    u8 pad68[0x180];
    u32 f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    u8 pad1F6[0x10];
    s8 f206;
    s8 f207;
    u8 pad208[0xC];
    u32 *f214;
    u8 pad218[0x1C];
    u8 *f234;
    u8 pad238[0x37];
    u8 f26F;
    u8 pad270[0x1C];
    u32 f28C;
    u8 pad290[0x26];
    u16 f2B6;
    u8 pad2B8[2];
    s8 f2BA;
    u8 pad2BB[7];
    s8 f2C2;
    u8 pad2C3[0xB];
    s8 f2CE;
    u8 pad2CF[7];
    u8 f2D6;
} EnemyWork2;
typedef struct {
    u8 pad0[0x19AA8];
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } h;
    } f19AA8;
    s32 f19AAC;
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } h;
    } f19AB0;
    u8 pad19AB4[0x32];
    s16 f19AE6;
    u8 pad19AE8[0x1CC];
    u8 *f19CB4;
    u8 pad19CB8[0x18];
    EnemyWork2 *f19CD0;
    u8 pad19CD4[0x1B];
    u8 f19CEF;
} GState_u35;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x1A3C];
        u32 f1A3C;
        u8 pad1A40[0x1A80 - 0x1A40];
        u32 f1A80;
        u8 pad1A84[0x1AA8 - 0x1A84];
        s32 f1AA8;
        u8 pad1AAC[4];
        s32 f1AB0;
        u8 pad1AB4[0x1C72 - 0x1AB4];
        s16 f1C72;
        u8 pad1C74[2];
        s16 f1C76;
        u8 pad1C78[8];
        u16 f1C80;
        u8 pad1C82[2];
        u16 f1C84;
        u8 pad1C86[0x1CA4 - 0x1C86];
        s32 f1CA4;
        s32 f1CA8;
        u8 pad1CAC[0x1CD0 - 0x1CAC];
        void *f1CD0;
        u8 pad1CD4[0x1CEF - 0x1CD4];
        u8 f1CEF;
    } s18000;
} GameState_u37;
typedef struct {
    u32 f00;
    s32 f04;
} Player;
typedef struct {
    s16 x;
    s16 z;
} Point2S;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x1AA8];
        s32 f1AA8;
        s32 f1AAC;
        s32 f1AB0;
    } s18000;
} GameState_u39;
typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR_u45;
typedef struct {
    u8 pad00[0x66];
    s16 f66;
    u8 pad68[0x1CC];
    u8 *f234;
} Work_u45;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x1AAA];
        s16 f1AAA;
        u8 pad1AAC[6];
        s16 f1AB2;
    } s18000;
} GameState_u46;
typedef struct {
    u8 pad00[0x2A];
    s16 f2A;
    u8 pad2C[6];
    s16 f32;
    u8 pad34[0x234 - 0x34];
    u8 *f234;
    u8 pad238[0x26E - 0x238];
    u8 f26E;
    u8 pad26F[0x2BC - 0x26F];
    u8 f2C5;
    s8 f2C6;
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
} GameState_u1;
typedef struct {
    s32 m[8];
} MATRIX_u2;
typedef struct {
    u8 pad0[0x4E];
    u16 f4E;
    u8 pad50[2];
    u16 f52;
    u8 pad54[2];
    u16 f56;
    u8 pad58[0x120];
} Part31_u1;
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
    s32 f2C;
    u8 pad30[2];
    s16 f32;
    u8 pad34[0x1AC];
    u16 f1E0;
    u8 pad1E2[0x52];
    Part31_u1 *f234;
    u8 pad238[0x36];
    u8 f26E;
    u8 pad26F[0x29];
    u32 f298;
    u8 pad29C[0x1A];
    u16 f2B6;
    u8 f2B8;
    u8 f2B9;
    u8 pad2BA[2];
    s8 f2BC;
    u8 pad2BD[5];
    s8 f2C2;
    u8 pad2C3[0xC];
    u8 f2CF;
    u8 pad2D0[4];
    u16 f2D4;
} Work31_u1;

extern s32 g_player_pos;
extern s32 g_actor_ptr_list;
extern void (*k_birkin_g4_main_state_tbl[])(void *, s32, s32);
extern s32 k_birkin_g4_dmg_table_base;
extern void *g_wpn_em_dmg_table_ptrs[];
extern Entry1C g_birkin_g4_eye_uv_states[3];
extern s16 g_birkin_g4_init_morph_param;
extern s32 k_birkin_g4_ai_form_tbl;
extern s32 k_birkin_g4_dmg_table_transformed;
extern s16 g_birkin_g4_avoid_obstacle_timer;
extern s8 k_birkin_g4_jaw_pulse_curve[];
extern s16 g_birkin_g4_avoid_obstacle_x;
extern s16 g_birkin_g4_avoid_obstacle_z;
extern s32 g_sca_query_hit_flags;
extern u8 k_birkin_g4_slash_combo_frames[][2];
extern u8 g_birkin_g4_valid_jump_node_cnt;
extern s16 g_sca_query_ceil_y_s16;
extern SVECTOR g_birkin_g4_leap_target_pos;
extern s16 k_birkin_g4_wall_kick_yaw_tbl[];
extern Point16 k_birkin_g4_evade_hop_nodes[];
extern u8 g_birkin_g4_nearest_evade_node;
extern s32 g_player_actor;
extern Point2S k_birkin_g4_crate_jump_nodes[];
extern u8 g_birkin_g4_valid_jump_node_ids[];
extern s32 k_gte_identity_mtx;
extern s32 k_birkin_g4_damage_form_tbl;
extern u8 k_birkin_g4_flinch_weight_tbl[];

extern s32 actor_trigger_anim_sfx();
extern s32 col_actor_vs_actor();
extern s32 col_update_actor_cylinders();
extern s32 blk_path_update_enemy_route();
extern s32 blk_path_find_zone_at_pos();
extern s32 birkin_g4_jaw_dispatch();
extern s32 birkin_g4_update_head_aim();
extern s32 birkin_g4_set_eye_target();
extern s32 birkin_g4_update_eye_uv();
extern s32 birkin_g4_update_jump_nodes();
extern void birkin_g4_step_morph(s32);
extern void shadow_alloc_slot(void *, s32, s32, s32, void *);
extern void morph_anim_eval_bones_only(void *, Part *);
extern void birkin_g4_player_hit_dispatch(void);
extern void birkin_g4_player_dead_dispatch(void);
extern s32 birkin_g4_init_morph(void *, s32);
extern void birkin_g4_get_right_claw_mtx(Work31 *, MATRIX *);
extern void birkin_g4_get_left_claw_mtx(Work31 *, MATRIX *);
extern s32 sca_get_box_edge_dir(void *, void *);
extern s16 birkin_g4_calc_wall_kick_yaw(Work31_u17 *, s32);
extern u32 birkin_g4_calc_leap_target(Work31_u17 *, SVECTOR *, s16, u16);
extern void actor_turn_toward_yaw(Work31_u21 *, s16, s32);
extern u32 gte_sqrt_u32(s32);
extern void actor_sync_grapple_origin(void *, s32, s32, s32);
extern void actor_apply_grapple_offset(void *, s32, s32, s32);
extern void birkin_g4_death_collapse(void *, s32, s32);
void birkin_g4_stain_claw_blood(void *arg0, s32 arg1);
void birkin_g4_update_blood_spray(Enemy *arg0);
void birkin_g4_biped_flinch(void *arg0, s32 arg1, s32 arg2);

typedef struct {
    u8 reserved_a[4];
    s16 radius_x;
    s16 radius_z;
    u8 reserved_b[6];
    u8 mode_flag;
} BirkinShadowSlot;

typedef struct {
    u8 reserved_a[0xC];
    union {
        s16 s;
        u16 u;
    } weight;
} BirkinMorphCtrl;

typedef struct {
    u32 flags;
    u8 reserved_a[0x34];
    u8 world_mtx[0x14];
    union {
        s32 full;
        struct {
            s16 hi;
            s16 lo;
        } half;
    } world_x;
    union {
        s32 full;
        struct {
            s16 hi;
            s16 lo;
        } half;
    } world_y;
    union {
        s32 full;
        struct {
            s16 hi;
            s16 lo;
        } half;
    } world_z;
    u8 reserved_b[0xC8];
    BirkinMorphCtrl *morph_ctrl;
    u8 reserved_c[0xC];
    s32 stain_timer;
    s32 stain_color;
    u8 reserved_d[0x40];
} BirkinPartWork;

typedef struct {
    u16 min_x;
    u16 min_z;
    u16 width_x;
    u16 width_z;
} BirkinScaHit;

typedef struct {
    u32 flags;
    union {
        s32 s;
        u32 u;
        struct {
            u8 main;
            u8 sub;
            u8 step;
            u8 sub_step;
        } state;
    } routine;
    u8 actor_id;
    u8 reserved_a[4];
    u8 col_slot_mask;
    u8 reserved_b[0x1A];
    union {
        s32 full;
        struct {
            s16 hi;
            s16 lo;
        } half;
    } pos_x;
    s32 pos_y;
    union {
        s32 full;
        struct {
            s16 hi;
            s16 lo;
        } half;
    } pos_z;
    u8 reserved_c[0x32];
    union {
        s16 s;
        u16 u;
    } yaw;
    u8 reserved_d[0xB8];
    s32 col_pos_x;
    s32 col_pos_y;
    s32 col_pos_z;
    u16 col_half_w;
    u16 col_half_d;
    u8 reserved_e[4];
    s16 col_ofs_y;
    u16 col_size_x;
    u16 col_size_z;
    s16 col_size_y;
    u8 reserved_f[4];
    s32 tail_col_x;
    u8 reserved_g[4];
    s32 tail_col_z;
    u8 reserved_h[8];
    s16 sec_col_ofs_y;
    u8 reserved_i[4];
    s16 sec_col_size_y;
    u8 reserved_j[0x46];
    u8 floor_no;
    u8 reserved_k;
    s32 anim_bank_a;
    u8 reserved_l[2];
    u16 form_flags;
    u32 bg_hit_flags;
    u8 reserved_m[0x30];
    union {
        s16 s;
        u16 u;
    } vel_x;
    union {
        s16 s;
        u16 u;
    } vel_y;
    s16 vel_z;
    u8 reserved_n[2];
    union {
        s32 word;
        struct {
            u8 motion;
            u8 frame;
            u8 flags;
            u8 step;
        } parts;
    } anim;
    u8 reserved_o[6];
    s16 life;
    union {
        s16 s;
        u16 u;
    } timer_a;
    union {
        s16 s;
        u16 u;
    } timer_b;
    u8 reserved_p[8];
    u16 grapple_x;
    u8 reserved_q[2];
    u16 grapple_z;
    union {
        s8 s;
        u8 u;
    } phase_a;
    union {
        s8 s;
        u8 u;
    } phase_b;
    BirkinShadowSlot *shadow_slot;
    u8 reserved_r[0xC];
    s32 anim_bank_b;
    u8 reserved_s[8];
    s32 grapple_anim_a;
    s32 grapple_anim_b;
    u8 reserved_t[8];
    BirkinPartWork *parts;
    u8 reserved_u[0x24];
    u8 hit_flags;
    u8 reserved_v;
    s16 floor_y;
    union {
        s16 s;
        u16 u;
    } target_x;
    union {
        s16 s;
        u16 u;
    } target_z;
    u8 reserved_w[0xA];
    u8 hit_zone;
    u8 damage_cnt;
    u16 event_flags;
    u8 reserved_x[0x1A];
    u32 dist_to_player;
    u8 reserved_y[8];
    s32 saved_routine;
    u8 reserved_z[0x1A];
    u16 ai_flags;
    union {
        s8 s;
        u8 u;
    } flinch_decay_timer;
    u8 flinch_meter;
    union {
        s8 s;
        u8 u;
    } attack_cooldown;
    u8 reserved_aa;
    s8 heavy_hit_flag;
    u8 reserved_ab[3];
    union {
        s16 s;
        u16 u;
    } jump_gravity;
    s8 followup_mode;
    u8 jaw_pulse_idx;
    s8 jaw_state;
    s8 blood_spray_state;
    u8 reserved_ac[8];
    union {
        s8 s;
        u8 u;
    } charge_cooldown;
    u8 special_cooldown;
    u8 reserved_ad[4];
    s16 jump_timer;
    u8 reserved_ae;
    s8 jump_stage;
    union {
        s8 s;
        u8 u;
    } roar_cooldown;
} BirkinG4Work;

void birkin_g4_main(BirkinG4Work *arg0) {
    extern u32 actor_rand_u8(void);
    extern s32 col_check_actor_bg();
    extern GameState g_game_state;

    s32 pad[2];

    blk_path_update_enemy_route(arg0, &g_player_pos, 0, 0);
    if ((blk_path_find_zone_at_pos(arg0->pos_x.half.lo, arg0->pos_z.half.lo) & 0xFF) == 0xFF) {
        arg0->target_x.u = g_game_state.s18000.f1AAA;
        arg0->target_z.u = g_game_state.s18000.f1AB2;
    }
    if (!(g_game_state.s18000.f1A60 & 0x20000000)) {
        if (arg0->damage_cnt & 0x7F) {
            arg0->damage_cnt -= 1;
        }
        if (arg0->ai_flags & 1) {
            if (--arg0->flinch_decay_timer.u == 0xFF) {
                if (arg0->flinch_meter != 0) {
                    arg0->flinch_meter -= 1;
                }
                arg0->flinch_decay_timer.u = 0xF;
                if (arg0->flinch_meter == 0) {
                    arg0->ai_flags &= 0xFFFE;
                }
            }
        }
        if (arg0->attack_cooldown.u != 0) {
            arg0->attack_cooldown.u -= 1;
        }
        if (arg0->charge_cooldown.u != 0) {
            arg0->charge_cooldown.u -= 1;
        }
        if (arg0->special_cooldown != 0) {
            arg0->special_cooldown -= 1;
        }
        if (arg0->roar_cooldown.u != 0) {
            arg0->roar_cooldown.u -= 1;
        }
        if (arg0->form_flags & 1) {
            BirkinShadowSlot *p = arg0->shadow_slot;
            p->radius_x = (arg0->pos_y * 0x17) / 100 + 0x8FC;
            p->radius_z = (arg0->pos_y * 0xD) / 100 + 0x514;
        }
        birkin_g4_update_jump_nodes(arg0);
        k_birkin_g4_main_state_tbl[arg0->routine.state.main](arg0, arg0->anim_bank_a, arg0->anim_bank_b);
        birkin_g4_update_blood_spray((Enemy *)arg0);
        birkin_g4_jaw_dispatch(arg0, &arg0->parts[10]);
        birkin_g4_update_head_aim(arg0);
        if (!(arg0->anim.parts.frame & 0x1F) && !(arg0->ai_flags & 0x800)) {
            birkin_g4_set_eye_target(0, 7 - (u8)((actor_rand_u8() & 0xFF) % 14U), 7 - (u8)((actor_rand_u8() & 0xFF) % 14U));
            birkin_g4_set_eye_target(1, (s16)(4 - (actor_rand_u8() & 7)), (s16)(4 - (actor_rand_u8() & 7)));
            birkin_g4_set_eye_target(2, 7 - (u8)((actor_rand_u8() & 0xFF) % 14U), 7 - (u8)((actor_rand_u8() & 0xFF) % 14U));
        }
        birkin_g4_update_eye_uv(arg0, 0);
        birkin_g4_update_eye_uv(arg0, 1);
        birkin_g4_update_eye_uv(arg0, 2);
        actor_trigger_anim_sfx(arg0);
        col_update_actor_cylinders(arg0, &arg0->pos_x);
        {
            BirkinPartWork *q = &arg0->parts[26];
            arg0->tail_col_x = q->world_x.full;
            arg0->tail_col_z = q->world_z.full;
            arg0->col_slot_mask = 0xFF;
        }
        col_actor_vs_actor(g_actor_ptr_list, arg0);
        if (arg0->ai_flags & 0x40) {
            col_check_actor_bg(arg0, 0x600);
        } else {
            col_check_actor_bg(arg0, 0x400);
        }
        arg0->ai_flags &= 0xFFBF;
        if (!(arg0->ai_flags & 0x1000)) {
            if (arg0->col_size_x < 0x578U) {
                arg0->col_size_x += 0xA;
                arg0->col_size_z += 0xA;
                arg0->col_half_w += 0xA;
                arg0->col_half_d += 0xA;
            }
        }
        arg0->flags &= ~0x400;
        if (arg0->floor_y != 0) {
            arg0->flags |= 0x400;
        }
    }
}

void birkin_g4_morph_callback(void *arg0) {
    if ((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 1) {
        birkin_g4_step_morph((s32)arg0);
    }
}

void birkin_g4_init(EnemyWork *arg0, s32 arg1, s32 arg2) {
    extern void morph_anim_eval_part_and_bones(void *, Part *);
    extern void skelanim_step_euler_keyframe(void *, s32, s32, s32);
    extern GState g_game_state;

    s32 pad[2];
    Part *part;
    s32 i;

    arg0->f04.word = 0x01000000;
    arg0->f26C = 0;
    arg0->f268 = 0;
    arg0->f264 = 0;
    arg0->f26F = 0;
    arg0->f1F2 = 0x3E8;
    if (g_game_state.f19A3C & 0x20) {
        arg0->f1F2 = 0x384;
    }
    arg0->f1ED = -0x7E;
    arg0->f1EE = -0x7E;
    arg0->f1EF = -0x7E;
    arg0->f25D = 0x1A;
    arg0->f25C = 0;
    part = &arg0->f234[26];
    part->f134 = 0x10;
    part->f136 = 0x20;
    part->f138 = 0xE4;
    part->f13A = 0xD4;
    part->f130 = 0;
    part->f132 = 0;
    arg0->f284 = 2;
    arg0->f130 = 0x190;
    arg0->f2B8 = 0;
    arg0->f2B9 = 0;
    arg0->f2BA = 0;
    arg0->f2B6 = 0;
    arg0->f2C4 = 0;
    arg0->f2C5 = 0;
    arg0->f2CC = 0;
    arg0->f2C2 = 0;
    arg0->f2C3 = 0;
    arg0->f2CE = 0;
    arg0->f2CF = 0;
    arg0->f2D4 = 0;
    arg0->f2D6 = 0;
    arg0->f2D3 = 0;
    arg0->f2D8 = 0;
    arg0->f134 = -0x7D0;
    arg0->f132 = 0;
    arg0->f136 = 0x44C;
    arg0->f13A = 0x7D0;
    arg0->f138 = 0x44C;
    arg0->f12C = 0x44C;
    arg0->f12E = 0x44C;
    arg0->f150 = 0;
    arg0->f154 = -0x7D0;
    arg0->f152 = 0;
    arg0->f156 = 0x3E8;
    arg0->f15A = 0x7D0;
    arg0->f158 = 0x3E8;
    arg0->f14C = 0x3E8;
    arg0->f14E = 0x3E8;
    g_birkin_g4_eye_uv_states[0].b0 = 0;
    g_birkin_g4_eye_uv_states[0].b1 = 0;
    g_birkin_g4_eye_uv_states[0].b2 = 0;
    g_birkin_g4_eye_uv_states[0].b3 = 0;
    g_birkin_g4_eye_uv_states[0].h4 = 0;
    g_birkin_g4_eye_uv_states[0].h6 = 0;
    g_birkin_g4_eye_uv_states[0].h8 = 0;
    g_birkin_g4_eye_uv_states[0].hA = 0;
    g_birkin_g4_eye_uv_states[1].b0 = 0;
    g_birkin_g4_eye_uv_states[1].b1 = 0;
    g_birkin_g4_eye_uv_states[1].b2 = 0;
    g_birkin_g4_eye_uv_states[1].b3 = 0;
    g_birkin_g4_eye_uv_states[1].h4 = 0;
    g_birkin_g4_eye_uv_states[1].h6 = 0;
    g_birkin_g4_eye_uv_states[1].h8 = 0;
    g_birkin_g4_eye_uv_states[1].hA = 0;
    g_birkin_g4_eye_uv_states[2].b0 = 0;
    g_birkin_g4_eye_uv_states[2].b1 = 0;
    g_birkin_g4_eye_uv_states[2].b2 = 0;
    g_birkin_g4_eye_uv_states[2].b3 = 0;
    g_birkin_g4_eye_uv_states[2].h4 = 0;
    g_birkin_g4_eye_uv_states[2].h6 = 0;
    g_birkin_g4_eye_uv_states[2].h8 = 0;
    g_birkin_g4_eye_uv_states[2].hA = 0;
    arg0->f28A = 0x320;
    arg0->f1E8 = 0;
    arg0->f00 |= 0x1C000000;
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
    shadow_alloc_slot(&arg0->f208, 0, 0x070805DC, 0, (u8 *)arg0->f234 + 0x4C);
    g_game_state.f18298[arg0->f08 - 0x10] = &birkin_g4_player_hit_dispatch;
    g_game_state.f18398[arg0->f08 - 0x10] = &birkin_g4_player_dead_dispatch;
    arg0->f00 = (arg0->f00 | 4) & ~0x2000;
    g_game_state.f18284 = birkin_g4_init_morph(arg0, g_game_state.f18284);
    arg0->f2A4 = &birkin_g4_morph_callback;
    g_game_state.f19CD0 = arg0;
    g_game_state.f19CA4 = arg0->f224;
    g_game_state.f19CA8 = arg0->f228;
    part = arg0->f234;
    for (i = 27; i != 0; part++, i--) {
        part->f120->f0C = 0x1000;
        morph_anim_eval_part_and_bones(arg0, part);
    }
    morph_anim_eval_bones_only(arg0, arg0->f234);
    arg0->f04.b.f05 = 1;
    arg0->f234[26].f00 &= ~0x4000;
    arg0->f1AA = 0;
    part = &arg0->f234[10];
    part->f120->f10 = 0;
    part->f120->f14 = 0;
    g_birkin_g4_init_morph_param = 0x64;
    part->f120->f18 = 0;
    part->f120->f1C = 0;
    morph_anim_eval_part_and_bones(arg0, part);
    arg0->f04.b.f05 = 0xD;
    arg0->f2B6 |= 0x1000;
    g_wpn_em_dmg_table_ptrs[(s32)arg0->f08 - 0x10] = &k_birkin_g4_dmg_table_base;
    arg0->f208->f0E = 0;
    arg0->f1AA |= 0x4000;
}

void birkin_g4_ai_dispatch(void *arg0, s32 arg1, s32 arg2) {
    (*(s32 (**)())((((s32)&k_birkin_g4_ai_form_tbl) + (((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0x3F) * 4))))();
    if (((*(u16 *)((s8 *)(arg0) + (0x2B6))) & 0x180) == 0x100) {
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x03000000;
    }
}

void birkin_g4_biped_dispatch(void *arg0, s32 arg1, s32 arg2) {
    extern s32 k_birkin_g4_move_think_tbl;
    extern s32 k_birkin_g4_move_exec_tbl;

    ((s32 (*)(void *)) (&k_birkin_g4_move_think_tbl)[(*(u8 *)((s8 *)(arg0) + (5)))])(arg0);
    ((s32 (*)(void *, s32, s32)) (&k_birkin_g4_move_exec_tbl)[(*(u8 *)((s8 *)(arg0) + (5)))])(arg0, arg1, arg2);
}

void birkin_g4_beast_dispatch(void *arg0, s32 arg1, s32 arg2) {
    extern void (*k_birkin_g4_move_think_tbl[])(void *);
    extern void (*k_birkin_g4_move_exec_tbl[])(void *, s32, s32);

    k_birkin_g4_move_think_tbl[(*(u8 *)((s8 *)(arg0) + (5)))](arg0);
    k_birkin_g4_move_exec_tbl[(*(u8 *)((s8 *)(arg0) + (5)))](arg0, arg1, arg2);
}

void birkin_g4_transform_think(void *arg0) {
    extern s32 actor_calc_turn_step_xz();
    extern S_800c76b0 g_game_state;

    actor_calc_turn_step_xz(arg0, g_game_state.unk19AA8, g_game_state.unk19AB0, 0x400);
    actor_calc_turn_step_xz(arg0, g_game_state.unk19AA8, g_game_state.unk19AB0, 0x320);
}

void birkin_g4_transform_cutscene(BirkinG4Work *arg0, s32 arg1, s32 arg2) {
    extern void actor_apply_local_vel_xz(void *, s32);
    extern void actor_extract_anim_root_delta(void *, s32, s32, s32);
    extern u32 actor_rand_u8(void);
    extern void esp_spawn_basic(s32, s32, void *, void *);
    extern void morph_anim_eval_part_and_bones(void *, void *);
    extern void sndmgr_queue_actor_sfx(s32, void *);
    extern s32 skelanim_step_euler_keyframe(void *, s32, s32, s32);
    extern GameState_u7 g_game_state;

    s32 pad[2];
    BirkinPartWork *part;
    u32 i;
    s32 delta;

    switch (arg0->routine.state.step) {
    case 0:
        arg0->anim.word = 0x0B000F00;
        arg0->routine.state.step = 1;
        arg0->life = 0x2BC;
        arg0->hit_flags |= 2;
        arg0->damage_cnt |= 0x80;
        if (g_game_state.s18000.f1A3C & 0x20) {
            arg0->life = 0x1F4;
        }
        arg0->event_flags |= 2;
        break;
    case 1:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        arg0->routine.state.step += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        actor_apply_local_vel_xz(arg0, 0);
        break;
    case 2:
        arg0->timer_a.s = 0x96;
        arg0->routine.state.step = 3;
        arg0->timer_b.u = 0x1000;
        /* fallthrough */
    case 3:
        part = &arg0->parts[10];
        part->morph_ctrl->weight.u = arg0->timer_b.u + k_birkin_g4_jaw_pulse_curve[arg0->jaw_pulse_idx] * 3;
        if (arg0->timer_a.s < 0x50) {
            part->morph_ctrl->weight.u += (actor_rand_u8() & 0x3F) * (1 - ((arg0->timer_a.u & 1) * 2));
            if (!(arg0->timer_a.u & 1)) {
                {
                    BirkinPartWork *p1 = arg0->parts;
                    esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & 0xFF) * 4) + 0x830), (actor_rand_u8() & 0xFF) * 0x10, p1[11].world_mtx, NULL);
                }
                {
                    BirkinPartWork *p2 = arg0->parts;
                    part = &p2[15];
                    esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & 0xFF) * 4) + 0x830), (actor_rand_u8() & 0xFF) * 0x10, p2[15].world_mtx, NULL);
                }
            }
        }
        if (arg0->timer_a.s < 0x1E) {
            if (!(arg0->timer_a.u & 1)) {
                {
                    BirkinPartWork *p1 = arg0->parts;
                    esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & 0xFF) * 4) + 0x1000), (actor_rand_u8() & 0xFF) * 0x10, p1[11].world_mtx, NULL);
                }
                {
                    BirkinPartWork *p2 = arg0->parts;
                    part = &p2[15];
                    esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & 0xFF) * 4) + 0x1000), (actor_rand_u8() & 0xFF) * 0x10, p2[15].world_mtx, NULL);
                }
            }
            if (arg0->timer_a.s < 0x1E) {
                part->morph_ctrl->weight.u += (actor_rand_u8() & 0x3F) * (1 - ((arg0->timer_a.u & 1) * 2));
                part = &arg0->parts[26];
                arg0->jaw_pulse_idx = (arg0->jaw_pulse_idx + 1) & 0x3F;
                part->morph_ctrl->weight.s = arg0->timer_b.u + k_birkin_g4_jaw_pulse_curve[arg0->jaw_pulse_idx] * 3;
                morph_anim_eval_part_and_bones(arg0, part);
                arg0->timer_b.u -= 0x30;
            }
        }
        if (--arg0->timer_a.s == -1) {
            arg0->routine.state.step = 4;
        }
        arg0->jaw_pulse_idx = (arg0->jaw_pulse_idx + 1) & 0x3F;
        morph_anim_eval_part_and_bones(arg0, &arg0->parts[10]);
        break;
    case 4:
        arg0->anim.word = 0x0C000F00;
        arg0->routine.state.step = 5;
        arg0->col_ofs_y = -0x5DC;
        arg0->col_size_y = 0x5DC;
        arg0->sec_col_ofs_y = -0x5DC;
        arg0->sec_col_size_y = 0x5DC;
        arg0->timer_b.u = 0;
        /* fallthrough */
    case 5:
        {
            BirkinShadowSlot *q = arg0->shadow_slot;
            q->radius_x += 0x64;
            if (q->radius_x > 0x8FC) {
                q->radius_x = 0x8FC;
            }
            q->radius_z -= 0xA;
            if (q->radius_z < 0x514) {
                q->radius_z = 0x514;
            }
        }
        arg0->routine.state.step += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        {
            BirkinPartWork *parts = arg0->parts;
            for (i = 0; i < 0x1B; i++) {
                if (i == 0xA) continue;
                do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { if (i == 0x1A) goto skip_part; } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0);
                parts[i].morph_ctrl->weight.s -= 0x40;
                if (parts[i].morph_ctrl->weight.s < 0) {
                    parts[i].morph_ctrl->weight.s = 0;
                }
                morph_anim_eval_part_and_bones(arg0, &parts[i]);
            skip_part:;
            }
        }
        if (arg0->anim.parts.frame != 0 && !(arg0->form_flags & 1)) {
            part = &arg0->parts[10];
            part->morph_ctrl->weight.s -= arg0->timer_b.u;
            part->morph_ctrl->weight.s += (actor_rand_u8() & 0xFF) * (1 - ((arg0->timer_a.u & 1) * 2));
            if (part->morph_ctrl->weight.s < 0) {
                part->morph_ctrl->weight.s = 0;
                arg0->jaw_state = 4;
                arg0->blood_spray_state = 0;
                arg0->form_flags |= 1;
            }
            part = &arg0->parts[26];
            part->morph_ctrl->weight.s -= arg0->timer_b.u;
            do { do { do { do { do { if (part->morph_ctrl->weight.s < 0) {
                part->morph_ctrl->weight.s = 0;
            } } while (0); } while (0); } while (0); } while (0); } while (0);
            morph_anim_eval_part_and_bones(arg0, part);
        }
        part = &arg0->parts[10];
        arg0->timer_b.u += 2;
        delta = (actor_rand_u8() & 0x3F) * (1 - ((arg0->timer_a.u & 1) * 2));
        part->morph_ctrl->weight.s += delta;
        morph_anim_eval_part_and_bones(arg0, part);
        part = &arg0->parts[26];
        part->morph_ctrl->weight.s += delta;
        morph_anim_eval_part_and_bones(arg0, part);
        arg0->timer_a.s++;
        if (arg0->anim.parts.frame == 0x78) {
            arg0->jaw_state = 3;
            arg0->blood_spray_state = 0;
        }
        if (arg0->anim.parts.frame == 0x8C) {
            arg0->jaw_state = 4;
            arg0->blood_spray_state = 0;
            arg0->flags |= 0x2000;
        }
        if ((arg0->anim.parts.frame & 1) && arg0->anim.parts.frame < 0x2D) {
            {
                BirkinPartWork *p1 = arg0->parts;
                esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & 0xFF) * 4) + 0x1000), (actor_rand_u8() & 0xFF) * 0x10, p1[11].world_mtx, NULL);
            }
            {
                BirkinPartWork *p2 = arg0->parts;
                esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & 0xFF) * 4) + 0xC18), (actor_rand_u8() & 0xFF) * 0x10, p2[15].world_mtx, NULL);
            }
            {
                BirkinPartWork *p3 = arg0->parts;
                esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & 0xFF) * 4) + 0x1000), (actor_rand_u8() & 0xFF) * 0x10, p3[16].world_mtx, NULL);
            }
        }
        break;
    case 6:
        arg0->anim.word = 0x0A000700;
        arg0->routine.state.step = 7;
        arg0->form_flags = 1;
        g_wpn_em_dmg_table_ptrs[arg0->actor_id - 0x10] = &k_birkin_g4_dmg_table_transformed;
        arg0->flags &= 0xEFFFFFFF;
        arg0->parts[26].morph_ctrl->weight.s = 0;
        arg0->parts[10].morph_ctrl->weight.s = 0;
        /* fallthrough */
    case 7:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200) != 0) {
            arg0->routine.state.step = 8;
            arg0->event_flags |= 8;
        }
        actor_apply_local_vel_xz(arg0, 0);
        break;
    case 8:
        arg0->anim.word = 0x05000F00;
        arg0->routine.state.step = 9;
        arg0->timer_a.s = 0;
        arg0->phase_a.s = (actor_rand_u8() & 0xF) + 1;
        g_birkin_g4_avoid_obstacle_timer = 0;
        sndmgr_queue_actor_sfx(0, arg0);
        /* fallthrough */
    case 9:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100) != 0) {
            sndmgr_queue_actor_sfx(0xB, arg0);
        }
        if (arg0->event_flags & 0x10) {
            arg0->routine.u = 0x01030000;
            arg0->jaw_state = 5;
            arg0->attack_cooldown.s = 0x5A;
            arg0->roar_cooldown.s = 0x5A;
            arg0->blood_spray_state = 0;
            arg0->charge_cooldown.s = 0;
            arg0->vel_x.s = 0;
            arg0->vel_y.s = 0;
            arg0->vel_z = 0;
            arg0->hit_flags &= ~2;
            arg0->damage_cnt &= 0x7F;
            arg0->ai_flags &= 0xEFFF;
            arg0->col_size_x -= 0x32;
            arg0->col_size_z -= 0x32;
            arg0->col_half_w -= 0x32;
            arg0->col_half_d -= 0x32;
        }
        actor_apply_local_vel_xz(arg0, 0);
        break;
    }
}

void birkin_g4_biped_walk_think(void *arg0) {
    extern s32 actor_calc_turn_step_xz();
    extern S_800c76b0 g_game_state;

    u8 pad[56];
    s16 temp_s0;
    s16 temp_v1;
    u32 temp_s2;

    temp_s2 = (*(u32 *)((s8 *)(arg0) + (0x28C)));
    actor_calc_turn_step_xz(arg0, g_game_state.unk19AA8, g_game_state.unk19AB0, 0x5F4);
    temp_s0 = actor_calc_turn_step_xz(arg0, g_game_state.unk19AA8, g_game_state.unk19AB0, 0x200);
    temp_v1 = actor_calc_turn_step_xz(arg0, g_game_state.unk19AA8, g_game_state.unk19AB0, 0x400);
    if ((temp_s0 == 0) && (temp_s2 < 0xFA0U) && ((*(u8 *)((s8 *)(arg0) + (0x2BA))) == 0)) {
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x01020000;
    }
    if ((temp_v1 == 0) && (temp_s2 < 0x7D0U)) {
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x01080000;
    }
    if ((*(s16 *)((s8 *)(arg0) + (0x1F2))) < 0x2BC) {
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x01000000;
        (*(u8 *)((s8 *)(arg0) + (0x26F))) |= 0x80;
    }
}

void birkin_g4_biped_walk(Work *arg0, s32 arg1, s32 arg2) {
    extern void actor_apply_local_vel_xz(void *, s32);
    extern void actor_turn_toward_xz(void *, s32, s32, s32);
    extern s32 actor_calc_turn_step_xz(void *, s32, s32, s32);
    extern void actor_extract_anim_root_delta(void *, s32, s32, s32);
    extern void sca_check_actor_collision(void *, s32, s32, s32);
    extern void sndmgr_queue_actor_sfx(s32, void *);
    extern void skelanim_step_euler_keyframe(void *, s32, s32, s32);
    extern S_800c76b0_u9 g_game_state;

    Vec3 pos;
    Rect *r;

    switch (arg0->f6) {
    case 0:
        arg0->f1E8 = 0x02001F00;
        arg0->f6 = 1;
        arg0->f1F4 = 0;
        g_birkin_g4_avoid_obstacle_timer = 0;
        sndmgr_queue_actor_sfx(0, arg0);
    case 1:
        if (g_birkin_g4_avoid_obstacle_timer != 0) {
            g_birkin_g4_avoid_obstacle_timer--;
            actor_turn_toward_xz(arg0, g_birkin_g4_avoid_obstacle_x, g_birkin_g4_avoid_obstacle_z, -16);
        } else {
            actor_turn_toward_xz(arg0, arg0->f260, arg0->f262, 16);
            if (actor_calc_turn_step_xz(arg0, arg0->f260, arg0->f262, 0x338) != 0) {
                actor_turn_toward_xz(arg0, arg0->f260, arg0->f262, 32);
            }
        }
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        arg0->f1E0 += 10;
        if (arg0->f1AC & 1) {
            if (++arg0->f1F4 >= 91) {
                pos.x = arg0->f120.x;
                pos.y = arg0->f120.y;
                pos.z = arg0->f120.z;
                sca_check_actor_collision(&pos, 0x6A4, 1, 0x500);
                r = g_game_state.f199B8;
                if (r != NULL) {
                    g_birkin_g4_avoid_obstacle_timer = 8;
                    g_birkin_g4_avoid_obstacle_x = r->x + (r->w >> 1);
                    g_birkin_g4_avoid_obstacle_z = r->y + (r->h >> 1);
                }
            }
        } else {
            arg0->f1F4 = 0;
        }
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80);
        actor_apply_local_vel_xz(arg0, 0);
        break;
    }
}

void birkin_g4_biped_slash_think_noop(void) {

}

void birkin_g4_biped_claw_slash(Work31 *arg0, s32 arg1, s32 arg2) {
    extern void gte_apply_matrix_sv_asm(MATRIX *, SVECTOR *, SVECTOR *);

    extern void actor_apply_local_vel_xz(Work31 *, s32);
    extern s16 actor_atan2_xz(s16, s16, s16, s16);
    extern void actor_turn_toward_xz(Work31 *, s32, s32, s32);
    extern s32 actor_calc_turn_step_xz(Work31 *, s32, s32, s32);
    extern s32 actor_offset_within_xz_dist(MATRIX *, void *, s32, SVECTOR *);
    extern void actor_extract_anim_root_delta(Work31 *, s32, s32, s32);
    extern u32 actor_rand_u8(void);
    extern void esp_spawn_basic(s32, s32, MATRIX *, SVECTOR *);
    extern void pad_rumble_add_small(s32, s32);
    extern void pad_rumble_add_large(s32, s32, s32);
    extern s32 pl_apply_damage(s32, s32);
    extern void sca_query_floor_ceil_y(s32 *, s32, s32, s32);
    extern void sndmgr_queue_actor_sfx(s32, Work31 *);
    extern s32 skelanim_step_euler_keyframe(Work31 *, s32, s32, s32);
    extern GameState_u11 g_game_state;
    extern U32Wrap g_player_state_word;

    SVECTOR sv1;
    SVECTOR sv2;
    MATRIX mtx;
    Part31 *p;

    switch (arg0->f04.b.b2) {
    case 0:
        arg0->f206 = ((s32)(actor_rand_u8() & 0xFF) >> (actor_rand_u8() & 7)) & 1;
        if (arg0->f28C < 2500) {
            arg0->f206 = 1;
        }
        arg0->f207 = 0;
        arg0->f04.b.b2 = 1;
        arg0->f1E8.w = ((arg0->f206 + 3) << 24) + 0xF00;
        actor_turn_toward_xz(arg0, g_game_state.f19AA8.w, g_game_state.f19AB0.w, 0x20);
        arg0->f1F6 = 0;
        arg0->f1F4 = 0;
        arg0->f2CE = 0;
        arg0->f2B6 &= ~2;
        sndmgr_queue_actor_sfx(0, arg0);
    case 1:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100) != 0) {
            if ((arg0->f2B6 & 2) || g_game_state.f19C72 < 0) {
                arg0->f04.b.b2 = 2;
                return;
            }
            arg0->f04.w = 0x01010000;
            arg0->f2BA = 10;
        }
        if (arg0->f1F6 == 0 && arg0->f28C < 4000 &&
            actor_calc_turn_step_xz(arg0, g_game_state.f19AA8.w, g_game_state.f19AB0.w, 0x200) == 0 &&
            arg0->f1E8.b.b1 == k_birkin_g4_slash_combo_frames[arg0->f206][0] &&
            g_game_state.f19C72 >= 0) {
            arg0->f1F6 = 1;
            arg0->f206 = ~arg0->f206 & 1;
            arg0->f1E8.w = ((arg0->f206 + 3) << 24) + (k_birkin_g4_slash_combo_frames[arg0->f206 ^ 1][1] << 16) + 0xF00;
            actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
            actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
            actor_turn_toward_xz(arg0, g_game_state.f19AA8.w, g_game_state.f19AB0.w, 0x20);
            if (g_game_state.f19C72 >= 0) {
                g_game_state.f19CEF &= 0x7F;
            }
        }
        if (*arg0->f214 & 0x10000) {
            s32 hit;
            actor_turn_toward_xz(arg0, g_game_state.f19AA8.w, g_game_state.f19AB0.w, 0x80);
            sv1.vx = 0;
            sv1.vy = 0;
            sv1.vz = 0;
            sv2.vx = 0;
            sv2.vy = 600;
            sv2.vz = 0;
            if (arg0->f206 == 0) {
                birkin_g4_get_right_claw_mtx(arg0, &mtx);
            } else {
                birkin_g4_get_left_claw_mtx(arg0, &mtx);
            }
            hit = 0;
            if (actor_offset_within_xz_dist(&mtx, &g_player_pos, 1700, &sv1) != 0 ||
                actor_offset_within_xz_dist(&mtx, &g_player_pos, 1500, &sv2) != 0) {
                hit = 1;
            }
            if (hit != 0 && g_game_state.f19CEF == 0) {
                u8 dir;
                s16 ang;
                ang = actor_atan2_xz(arg0->f28.h.lo, arg0->f30.h.lo, g_game_state.f19AA8.h.lo, g_game_state.f19AB0.h.lo) - 0x400;
                dir = ((g_game_state.f19AE6 - ang + 0x400) & 0xFFF) < 0x800;
                if (arg0->f206 != 0) {
                    dir ^= 1;
                }
                if (pl_apply_damage(15, 0) != 2) {
                    g_player_state_word.w = ((dir | 2) << 16) + 0x02000000;
                } else {
                    g_player_state_word.w = (arg0->f206 << 16) + 0x06000000;
                    arg0->f26F |= 0x80;
                    g_game_state.f19A3C |= 0x100;
                }
                g_game_state.f19CD0 = arg0;
                g_game_state.f19CEF |= 0x80;
                arg0->f207 = 6;
                arg0->f1F4 = arg0->f206;
                sndmgr_queue_actor_sfx(3, arg0);
                birkin_g4_stain_claw_blood(arg0, arg0->f206);
                arg0->f2B6 |= 2;
                pad_rumble_add_small(8, 0);
                pad_rumble_add_large(8, 250, 4);
            }
            sv1.vx = 0;
            sv1.vy = -500;
            sv1.vz = 0;
            gte_apply_matrix_sv_asm(&mtx, &sv1, &sv1);
            mtx.t[0] += sv1.vx;
            mtx.t[1] += sv1.vy;
            mtx.t[2] += sv1.vz;
            sca_query_floor_ceil_y(mtx.t, 600, 0x8000, 1);
            if (g_sca_query_hit_flags != 0) {
                p = &arg0->f234[19 - arg0->f206 * 5];
                sv1.vx = 0;
                sv1.vy = -500;
                sv1.vz = 0;
                esp_spawn_basic(0x01061FA0, arg0->f66, &p->mtx, &sv1);
                sv1.vx -= (actor_rand_u8() & 0x7F) - 0x40;
                esp_spawn_basic(0x01061FA0, arg0->f66, &p->mtx, &sv1);
                sv1.vy -= (actor_rand_u8() & 0xFF) - 0x80;
                esp_spawn_basic(0x01061FA0, arg0->f66, &p->mtx, &sv1);
                sv1.vz -= (actor_rand_u8() & 0x7F) - 0x40;
                esp_spawn_basic(0x01061FA0, arg0->f66, &p->mtx, &sv1);
                if (arg0->f2CE == 0) {
                    sndmgr_queue_actor_sfx(4, arg0);
                    arg0->f2CE = 7;
                }
            }
        }
        if (arg0->f2CE != 0) {
            arg0->f2CE--;
        }
        if (arg0->f207 != 0) {
            arg0->f207--;
            if (arg0->f1F4 == 0) {
                birkin_g4_get_right_claw_mtx(arg0, &mtx);
            } else {
                birkin_g4_get_left_claw_mtx(arg0, &mtx);
            }
            sv1.vx = 0x100 - (actor_rand_u8() & 0xFF) * 2;
            sv1.vy = 0x4E8 - (actor_rand_u8() & 0xFF) * 2;
            sv1.vz = 0x100 - (actor_rand_u8() & 0xFF) * 2;
            p = &arg0->f234[19 - arg0->f1F4 * 5];
            p->mtx = mtx;
            esp_spawn_basic(((actor_rand_u8() & 0xFF) * 4) | 0x1000, arg0->f66, &p->mtx, &sv1);
            p = g_game_state.f19CB4;
            sv1.vx = 0x100 - (actor_rand_u8() & 0xFF) * 2;
            sv1.vy = -200;
            sv1.vz = 0x100 - (actor_rand_u8() & 0xFF) * 2;
            esp_spawn_basic(((actor_rand_u8() & 0xFF) * 4) | 0x1000, 0, &p->mtx, &sv1);
            p = &g_game_state.f19CB4[8];
            sv1.vx = 0x100 - (actor_rand_u8() & 0xFF) * 2;
            sv1.vy = 0;
            sv1.vz = 0x100 - (actor_rand_u8() & 0xFF) * 2;
            esp_spawn_basic(((actor_rand_u8() & 0xFF) * 4) | 0x1000, 0, &p->mtx, &sv1);
        }
        actor_apply_local_vel_xz(arg0, 0);
        break;
    case 2:
        arg0->f1E8.w = 0x09000F00;
        arg0->f04.b.b2 = 3;
    case 3:
        if (arg0->f1E8.b.b2 != 0) {
            actor_turn_toward_xz(arg0, g_game_state.f19AA8.w, g_game_state.f19AB0.w, 0x20);
        }
        if (arg0->f1E8.b.b1 >= 0x1A &&
            (actor_calc_turn_step_xz(arg0, g_game_state.f19AA8.w, g_game_state.f19AB0.w, 0x338) != 0 || arg0->f28C > 5000)) {
            if (g_game_state.f19C72 >= 0) {
                arg0->f04.w = 0x01010000;
                arg0->f2BA = 5;
            } else {
                arg0->f04.b.b2 = 4;
                return;
            }
        }
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100) != 0) {
            if (g_game_state.f19C72 >= 0) {
                arg0->f04.w = 0x01010000;
                arg0->f2BA = 10;
            } else {
                arg0->f04.b.b2 = 4;
                return;
            }
        }
        actor_apply_local_vel_xz(arg0, 0);
        break;
    case 4:
        break;
    }
}

void birkin_g4_beast_prowl_think(Work_u12 *arg0) {
    extern s32 actor_calc_turn_step_xz(Work_u12 *, s32, s32, s32);
    extern u32 actor_rand_u8(void);
    extern GameState_u12 g_game_state;

    s32 pad[14];
    u32 dist;
    s16 c1, c2, c3, c4;

    dist = arg0->f28C;
    c1 = actor_calc_turn_step_xz(arg0, g_game_state.s18000.f1AA8, g_game_state.s18000.f1AB0, 0x5F4);
    c2 = actor_calc_turn_step_xz(arg0, g_game_state.s18000.f1AA8, g_game_state.s18000.f1AB0, 0x2C8);
    c3 = actor_calc_turn_step_xz(arg0, g_game_state.s18000.f1AA8, g_game_state.s18000.f1AB0, 0x338);
    c4 = actor_calc_turn_step_xz(arg0, g_game_state.s18000.f1AA8, g_game_state.s18000.f1AB0, 0x100);

    if (!(arg0->f2B6 & 0x20)) {
        if (g_game_state.s18000.f1CEF == 0) {
            if (c3 == 0 && dist < 0xCE4U && arg0->f2BA == 0) {
                arg0->f04 = 0x010E0000;
                if (arg0->f2D6 != 0) {
                    arg0->f2D6--;
                }
            }
            if (arg0->f2D8 == 0 && c4 == 0 && dist < 0xED8U &&
                (arg0->f2D6 == 0 || g_game_state.s18000.f1C72 < 0x1E)) {
                arg0->f04 = 0x010F0000;
                arg0->f2D6 = (actor_rand_u8() & 3) + 3;
                return;
            }
        }
        if (c3 != 0) {
            arg0->f2D4++;
        }
        if (g_birkin_g4_valid_jump_node_cnt >= 3 && c3 != 0 && arg0->f2CE == 0) {
            arg0->f04 = 0x01100000;
            arg0->f2D2 = (actor_rand_u8() & 1) + 1;
        }
        if (g_birkin_g4_valid_jump_node_cnt != 0 && c1 != 0 && arg0->f2CE < 0x2DU && arg0->f2D4 >= 0x65U) {
            arg0->f04 = 0x01100000;
            arg0->f2D2 = (actor_rand_u8() & 1) + 1;
        }
        if (c2 == 0 && dist >= 0xBB9U && arg0->f2CE == 0 && (arg0->f1F0 & 0x800)) {
            arg0->f04 = 0x01050000;
            arg0->f2D7++;
            if (g_game_state.s18000.f1A85 == 5) {
                arg0->f04 = 0x010C0000;
            }
        }
        if (arg0->f2D7 >= 5U && g_birkin_g4_valid_jump_node_cnt != 0) {
            arg0->f04 = 0x01100000;
            arg0->f2D2 = (actor_rand_u8() & 3) + 1;
        }
        if (arg0->f2D4 >= 0xC9U) {
            if (arg0->f1F0 & 0x800) {
                arg0->f04 = 0x01050000;
            } else {
                arg0->f04 = 0x01040000;
            }
            if ((actor_rand_u8() & 3) && g_birkin_g4_valid_jump_node_cnt != 0) {
                arg0->f04 = 0x01100000;
                arg0->f2D2 = (actor_rand_u8() & 1) + 1;
            }
        }
        if (dist >= 0x1F41U && arg0->f2CE == 0 && !(arg0->f1F0 & 0x800)) {
            arg0->f04 = 0x01040000;
        }
        if (c3 == 0 && dist < 0x9C4U && g_game_state.s18000.f1C72 < 0) {
            arg0->f04 = 0x010A0000;
        }
    } else {
        arg0->f2D4++;
        if (g_birkin_g4_valid_jump_node_cnt >= 3) {
            arg0->f04 = 0x01110000;
            arg0->f2D4 = 0;
            if (arg0->f2D2 != 0) {
                arg0->f2D2--;
            }
        }
        if (arg0->f2D2 == 0 && c2 == 0) {
            arg0->f04 = 0x01050000;
            arg0->f2D4 = 0;
            if (dist >= 0x1F41U || !(actor_rand_u8() & 3)) {
                arg0->f04 = 0x010B0000;
                arg0->f2C2 = 5;
            }
        }
        if (arg0->f2D4 >= 0x97U) {
            arg0->f04 = 0x01050000;
            if (dist >= 0x1F41U) {
                arg0->f04 = 0x010B0000;
                arg0->f2C2 = 5;
            }
            if (g_birkin_g4_valid_jump_node_cnt != 0) {
                arg0->f04 = 0x01110000;
                arg0->f2D4 = 0;
                if (arg0->f2D2 != 0) {
                    arg0->f2D2--;
                }
            }
        }
    }
}

void birkin_g4_beast_prowl(Work_u13 *arg0, s32 arg1, s32 arg2) {
    extern void actor_apply_local_vel_xz(Work_u13 *, s32);
    extern void actor_turn_toward_xz(Work_u13 *, s32, s32, s32);
    extern void actor_extract_anim_root_delta(Work_u13 *, s32, s32, s32);
    extern u32 actor_rand_u8(void);
    extern void sndmgr_queue_actor_sfx(s32, Work_u13 *);
    extern s32 skelanim_step_euler_keyframe(Work_u13 *, s32, s32, s32);

    s32 pad[4];

    arg0->f2B6 |= 0x40;
    switch (arg0->f04.b.b2) {
    case 0:
        arg0->f1E8 = 0x05000F00;
        arg0->f04.b.b2 = 1;
        arg0->f1F4 = 0;
        arg0->f206 = (actor_rand_u8() & 0xF) + 1;
        g_birkin_g4_avoid_obstacle_timer = 0;
        sndmgr_queue_actor_sfx(0, arg0);
    case 1:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        if (arg0->f1E0 >= 0x15) {
            actor_turn_toward_xz(arg0, arg0->f260, arg0->f262, 4);
        }
        if (arg0->f1E0 >= 0x1F) {
            actor_turn_toward_xz(arg0, arg0->f260, arg0->f262, 8);
        }
        if (arg0->f2B6 & 0x20) {
            actor_turn_toward_xz(arg0, arg0->f260, arg0->f262, 8);
            if (arg0->f206 != 0) {
                actor_turn_toward_xz(arg0, arg0->f260, arg0->f262, arg0->f206);
            }
        }
        if (arg0->f28C < 0xDACU && !(arg0->f2B6 & 0x20)) {
            if (++arg0->f2D3 >= 0x97U && arg0->f2D6 >= 2) {
                arg0->f04.w = 0x010B0000;
                arg0->f2C2 = 4;
                arg0->f2D3 = 0;
            }
        }
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100) != 0) {
            sndmgr_queue_actor_sfx(0xB, arg0);
        }
        actor_apply_local_vel_xz(arg0, 0);
        break;
    }
}

void birkin_g4_beast_charge_think_noop(void) {

}

void birkin_g4_beast_charge(BirkinG4Work *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_apply_local_vel_xz();
    extern s32 actor_atan2_xz();
    extern s32 actor_turn_toward_xz();
    extern s32 actor_calc_turn_step_xz();
    extern s32 actor_offset_within_xz_dist();
    extern s32 actor_extract_anim_root_delta();
    extern u32 actor_rand_u8(void);
    extern s32 esp_spawn_basic(u32, s16, void *, SVECTOR *);
    extern s32 pad_rumble_add_small();
    extern s32 pad_rumble_add_large();
    extern s32 pl_apply_damage();
    extern s32 sca_check_actor_collision();
    extern s32 sndmgr_queue_actor_sfx();
    extern s32 skelanim_step_euler_keyframe();
    extern GameState_u15 g_game_state;
    extern s32 g_player_state_word;

    u8 tbl[8] = { 50, 206, 40, 216, 0, 0, 80, 176 };
    SVECTOR sp18;
    s32 sp20[3];
    s16 sx, sz;

    arg0->ai_flags |= 0x40;
    switch (arg0->routine.state.step) {
    case 0: {
        u32 r;
        u8 v;
        arg0->anim.word = 0x700;
        arg0->routine.state.step = 1;
        arg0->phase_a.u = 0;
        arg0->timer_a.u = 0;
        arg0->timer_b.s = 0;
        actor_turn_toward_xz(arg0, arg0->target_x.s, arg0->target_z.s, 0x40);
        r = actor_rand_u8();
        v = tbl[((s32)(r & 0xFF) >> (actor_rand_u8() & 3)) & 7];
        arg0->ai_flags &= ~2;
        arg0->phase_b.u = v;
        g_birkin_g4_avoid_obstacle_timer = 0;
        if (actor_rand_u8() & 1) {
            sndmgr_queue_actor_sfx(0xA, arg0);
        }
    }
    case 1:
        if (!(arg0->ai_flags & 2)) {
            if (g_birkin_g4_avoid_obstacle_timer != 0) {
                g_birkin_g4_avoid_obstacle_timer--;
                actor_turn_toward_xz(arg0, g_birkin_g4_avoid_obstacle_x, g_birkin_g4_avoid_obstacle_z, -0x20);
            } else {
                actor_turn_toward_xz(arg0, arg0->target_x.s, arg0->target_z.s, 0x40);
            }
        }
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        if (actor_calc_turn_step_xz(arg0, arg0->target_x.s, arg0->target_z.s, 0x200) != 0 || (arg0->phase_a.u & 0x40)) {
            sx = (((s32)arg0->vel_x.s << 4) / 3) >> 4;
            sz = (((s32)arg0->vel_z << 4) / 3) >> 4;
            arg0->vel_x.s -= sx;
            arg0->vel_z -= sz;
        }
        if (actor_calc_turn_step_xz(arg0, arg0->target_x.s, arg0->target_z.s, 0x400) != 0 || (arg0->phase_a.u & 0x40)) {
            arg0->vel_x.s -= sx;
            arg0->vel_z -= sz;
        }
        if (arg0->ai_flags & 0x200) {
            arg0->phase_a.s = -0x40;
            sndmgr_queue_actor_sfx(0xB, arg0);
        }
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100) != 0) {
            u32 r = actor_rand_u8();
            arg0->phase_b.u = tbl[((s32)(r & 0xFF) >> (actor_rand_u8() & 3)) & 7];
            if (arg0->phase_a.s & 0x80) {
                if (!(arg0->phase_a.u & 0xF)) {
                    arg0->routine.s = 0x01030000;
                    if (actor_rand_u8() & 1) {
                        arg0->routine.s = 0x010B0000;
                        arg0->followup_mode = 4;
                    }
                    arg0->charge_cooldown.s = 0x5A;
                    if (arg0->phase_a.u & 0x40) {
                        arg0->attack_cooldown.s = 0x1E;
                        if (g_game_state.s18000.f1C72 < 0x1E) {
                            arg0->attack_cooldown.s = 0;
                        }
                    }
                }
                arg0->phase_a.u -= 1;
            }
        }
        arg0->vel_x.s += 0xA;
        if (arg0->bg_hit_flags & 1) {
            arg0->timer_a.u += 1;
            if (arg0->timer_a.s >= 0x5B) {
                sp20[0] = arg0->col_pos_x;
                sp20[1] = arg0->col_pos_y;
                sp20[2] = arg0->col_pos_z;
                sca_check_actor_collision(sp20, 0x6A4, 1, 0x500);
                if (g_game_state.s18000.f19B8 != 0) {
                    BirkinScaHit *hit = (BirkinScaHit *)g_game_state.s18000.f19B8;
                    g_birkin_g4_avoid_obstacle_timer = 4;
                    g_birkin_g4_avoid_obstacle_x = hit->min_x + (hit->width_x >> 1);
                    g_birkin_g4_avoid_obstacle_z = hit->min_z + (hit->width_z >> 1);
                }
            }
        } else {
            arg0->timer_a.u = 0;
        }
        if (arg0->vel_x.s >= 0xC9 && !(arg0->phase_a.u & 0x40)) {
            u8 *p0 = arg0->parts[10].world_mtx;
            sp18.vx = 0x578;
            sp18.vy = 0;
            sp18.vz = 0;
            if (actor_offset_within_xz_dist(p0, &g_player_pos, 0x5DC, &sp18) != 0 && g_game_state.s18000.f1CEF == 0) {
                s32 side = (((g_game_state.s18000.f1AE6 - (s16)actor_atan2_xz(arg0->pos_x.half.lo, arg0->pos_z.half.lo, (s16)g_game_state.s18000.f1AA8, (s16)g_game_state.s18000.f1AB0)) + 0x400) & 0xFFF) < 0x800;
                pl_apply_damage(0x14, 1);
                g_game_state.s18000.f1CD0 = arg0;
                g_game_state.s18000.f1CEF |= 0x80;
                arg0->timer_b.s = 6;
                arg0->ai_flags |= 2;
                g_player_state_word = ((side | 2) << 16) + 0x02000000;
                actor_turn_toward_xz(arg0, g_game_state.s18000.f1AA8, g_game_state.s18000.f1AB0, -0x80);
                sndmgr_queue_actor_sfx(7, arg0);
                pad_rumble_add_small(3, 0);
                pad_rumble_add_large(0xF, 0xFA, 0);
            }
        }
        if (arg0->dist_to_player < 0x1194U && !(arg0->phase_a.s & 0x80)) {
            arg0->phase_a.s = -0x7F;
        }
        actor_apply_local_vel_xz(arg0, 0);
        break;
    }
    if (arg0->timer_b.s != 0) {
        u8 *p1;
        u8 *p2;
        actor_turn_toward_xz(arg0, g_game_state.s18000.f1AA8, g_game_state.s18000.f1AB0, -0x10);
        arg0->timer_b.s -= 1;
        sp18.vx = 0x76C;
        sp18.vy = 0x100 - ((actor_rand_u8() & 0xFF) * 2);
        sp18.vz = 0x100 - ((actor_rand_u8() & 0xFF) * 2);
        p1 = (u8 *)arg0->parts;
        p1 += 0xEE8;
        esp_spawn_basic(((actor_rand_u8() & 0xFF) * 4) + 0xC18, arg0->yaw.s, p1, &sp18);
        sp18.vx = 0x7D0;
        esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0xC18) | 0x10000, arg0->yaw.s, p1, &sp18);
        p2 = g_game_state.s18000.f1CB4;
        sp18.vx = 0x100 - ((actor_rand_u8() & 0xFF) * 2);
        sp18.vy = -0xC8;
        sp18.vz = 0x100 - ((actor_rand_u8() & 0xFF) * 2);
        esp_spawn_basic(((actor_rand_u8() & 0xFF) * 4) + 0xC18, 0, p2 + 0x38, &sp18);
    }
}

void birkin_g4_leap_pounce_think_noop(void) {

}

void birkin_g4_leap_pounce(Work31_u17 *arg0, s32 arg1, s32 arg2) {
    extern s16 actor_atan2_xz(s16, s16, s16, s16);
    extern void actor_turn_toward_xz(Work31_u17 *, s32, s32, s32);
    extern s32 actor_calc_turn_step_xz(Work31_u17 *, s32, s32, s32);
    extern s32 actor_offset_within_xz_dist(MATRIX *, void *, s32, SVECTOR *);
    extern void actor_extract_anim_root_delta(Work31_u17 *, s32, s32, s32);
    extern u32 actor_rand_u8(void);
    extern void esp_spawn_basic(s32, s32, MATRIX *, SVECTOR *);
    extern void col_check_actor_bg(Work31_u17 *, s32);
    extern void pad_rumble_add_small(s32, s32);
    extern void pad_rumble_add_large(s32, s32, s32);
    extern s32 pl_apply_damage(s32, s32);
    extern void sca_check_actor_collision(VECTOR *, s32, s32, s32);
    extern s16 sca_query_floor_ceil_y(VECTOR *, s32, s32, s32);
    extern void sndmgr_queue_actor_sfx(s32, Work31_u17 *);
    extern u32 skelanim_step_euler_keyframe(Work31_u17 *, s32, s32, s32);
    extern void birkin_g4_set_launch_vel(Work31_u17 *, s16, SVECTOR *);
    extern GameState_u17 g_game_state;
    extern U32Wrap g_player_state_word;

    VECTOR vec;
    SVECTOR sv1;
    SVECTOR sv2;

    arg0->f1F4++;
    switch (arg0->f04.b.b2) {
    case 0:
        arg0->f1E8.w = 0x06000700;
        arg0->f04.b.b2 = 1;
        arg0->f2C0 = 0;
        arg0->f207 = 0;
        arg0->f206 = 0;
        arg0->f2D4 = 0;
        arg0->f2B6 &= ~2;
        if (actor_rand_u8() & 1) {
            arg0->f2B6 |= 4;
        }
        pad_rumble_add_large(8, 100, 15);
    case 1:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        actor_turn_toward_xz(arg0, g_game_state.f19AA8.w, g_game_state.f19AB0.w, 0x10);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        if (arg0->f1E8.b.b1 == 0x13) {
            u32 dist;
            arg0->f04.b.b2 = 2;
            dist = birkin_g4_calc_leap_target(arg0, &g_birkin_g4_leap_target_pos, 1500, arg0->f2B6 & 0x20);
            sv1.vx = dist >> 4;
            if (sv1.vx < 400 && (actor_rand_u8() & 1)) {
                sv1.vx = 400;
            }
            if (sv1.vx > 600) {
                sv1.vx = 600;
            }
            if (!(arg0->f28.w >= -20900 && arg0->f28.w <= -6200 &&
                  arg0->f30.w <= -7700 && arg0->f30.w >= -24500)) {
                if (!(actor_rand_u8() & 3)) {
                    sv1.vx += 300;
                    actor_turn_toward_xz(arg0, g_birkin_g4_leap_target_pos.vx, g_birkin_g4_leap_target_pos.vz, -0x40);
                }
            }
            if (arg0->f2B6 & 0x20) {
                sv1.vx = dist / 21;
            }
            sv1.vz = 0;
            sv1.vy = -900;
            birkin_g4_set_launch_vel(arg0, actor_atan2_xz(arg0->f28.h.lo, arg0->f30.h.lo, g_birkin_g4_leap_target_pos.vx, g_birkin_g4_leap_target_pos.vz), &sv1);
            arg0->f2B6 |= 0x84;
            actor_turn_toward_xz(arg0, g_birkin_g4_leap_target_pos.vx, g_birkin_g4_leap_target_pos.vz, 0x20);
            arg0->f1F4 = 0;
            sndmgr_queue_actor_sfx(2, arg0);
        }
        if (arg0->f1E8.b.b1 >= 0x10 && arg0->f2C >= -1499) {
            Part31 *p = &arg0->f234[10];
            sv2.vx = 1400;
            sv2.vy = 0;
            sv2.vz = 0;
            if (actor_offset_within_xz_dist(&p->mtx, &g_player_pos, 1500, &sv2) != 0 && g_game_state.f19CEF == 0) {
                s32 dir;
                dir = ((g_game_state.f19AE6 - actor_atan2_xz(arg0->f28.h.lo, arg0->f30.h.lo, g_game_state.f19AA8.h.lo, g_game_state.f19AB0.h.lo) + 0x400) & 0xFFF) < 0x800;
                pl_apply_damage(15, 1);
                g_player_state_word.w = (dir << 16) + 0x02000000;
                g_game_state.f19CD0 = arg0;
                g_game_state.f19CEF |= 0x80;
                arg0->f206 = 6;
                sndmgr_queue_actor_sfx(7, arg0);
                pad_rumble_add_small(10, 0);
                pad_rumble_add_large(5, 200, 4);
            }
        }
        break;
    case 2:
        arg0->f04.b.b2 += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        arg0->f2C += arg0->f1E2;
        {
            u16 tmp = arg0->f1E2 + 0x78;
            arg0->f1E2 = tmp - arg0->f2C0;
        }
        arg0->f2C0 += 2;
        break;
    case 3:
        arg0->f1E8.w = 0x0D000F00;
        arg0->f04.b.b2 = 4;
    case 4:
        actor_turn_toward_xz(arg0, g_game_state.f19AA8.w, g_game_state.f19AB0.w, 0x20);
        if (arg0->f2B6 & 0x10) {
            actor_turn_toward_xz(arg0, g_game_state.f19AA8.w, g_game_state.f19AB0.w, 0x80);
        }
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        arg0->f2C += arg0->f1E2;
        {
            u16 tmp = arg0->f1E2 + 0x78;
            arg0->f1E2 = tmp - arg0->f2C0;
        }
        arg0->f2C0 += 2;
        if (arg0->f1E2 > 0 && !(arg0->f2B6 & 0x10)) {
            arg0->f2B6 |= 0x10;
            arg0->f1E8.w = 0x0E000F00;
        }
        arg0->f28.w += arg0->f1E0;
        arg0->f30.w += arg0->f1E4;
        col_check_actor_bg(arg0, 0x400);
        arg0->f28.w -= arg0->f1E0;
        arg0->f30.w -= arg0->f1E4;
        if (arg0->f2C > arg0->f25E) {
            arg0->f2C = arg0->f25E;
            arg0->f1E2 = 0;
            arg0->f04.w = 0x01060000;
        }
        vec.vx = arg0->f120;
        vec.vy = arg0->f124;
        vec.vz = arg0->f128;
        sca_check_actor_collision(&vec, 1700, 1 << arg0->f1A2, 0x1100);
        if (g_game_state.f199B8 != NULL && !(arg0->f2B6 & 8) && arg0->f2C < -3200 &&
            actor_calc_turn_step_xz(arg0, g_game_state.f19AA8.w, g_game_state.f19AB0.w, 0x40) != 0) {
            arg0->f04.w = 0x01070000;
            arg0->f2B6 |= 8;
            arg0->f2BB = sca_get_box_edge_dir(&arg0->f28, g_game_state.f199B8);
            arg0->f2B4 = birkin_g4_calc_wall_kick_yaw(arg0, arg0->f2BB & 1);
        }
        if ((arg0->f2B6 & 0x10) && arg0->f2C >= -1999) {
            Part31 *p = &arg0->f234[10];
            sv2.vx = 1000;
            sv2.vy = 0;
            sv2.vz = 0;
            if (actor_offset_within_xz_dist(&p->mtx, &g_player_pos, 2000, &sv2) != 0 && g_game_state.f19CEF == 0) {
                s32 dir;
                dir = ((g_game_state.f19AE6 - actor_atan2_xz(arg0->f28.h.lo, arg0->f30.h.lo, g_game_state.f19AA8.h.lo, g_game_state.f19AB0.h.lo) + 0x400) & 0xFFF) < 0x800;
                if (pl_apply_damage(30, 0) != 2) {
                    g_player_state_word.w = ((dir | 2) << 16) + 0x02000000;
                } else {
                    g_player_state_word.w = 0x03000000;
                    arg0->f26F |= 0x80;
                }
                g_game_state.f19CD0 = arg0;
                g_game_state.f19CEF |= 0x80;
                arg0->f206 = 6;
                arg0->f2B6 |= 2;
                sndmgr_queue_actor_sfx(7, arg0);
                pad_rumble_add_small(8, 0);
                pad_rumble_add_large(13, 250, 2);
            }
        }
        {
            s16 y = sca_query_floor_ceil_y(&vec, 1400, 0x400, 0);
            if (g_sca_query_hit_flags != 0) {
                y = g_sca_query_ceil_y_s16;
            }
            if (y == 0) {
                arg0->f1A2 = 0;
            }
        }
        if (arg0->f2C >= -3599) {
            arg0->f1A2 = 0;
        }
        break;
    }
    if (arg0->f206 != 0) {
        Part31 *p;
        arg0->f206--;
        sv2.vx = 1900;
        sv2.vy = 0x100 - (actor_rand_u8() & 0xFF) * 2;
        sv2.vz = 0x100 - (actor_rand_u8() & 0xFF) * 2;
        p = &arg0->f234[10];
        esp_spawn_basic(((actor_rand_u8() & 0xFF) * 4) | 0x1000, arg0->f66, &p->mtx, &sv2);
        sv2.vx = 2000;
        esp_spawn_basic(((actor_rand_u8() & 0xFF) * 4) | 0x11000, arg0->f66, &p->mtx, &sv2);
        p = g_game_state.f19CB4;
        sv2.vx = 0x100 - (actor_rand_u8() & 0xFF) * 2;
        sv2.vy = -200;
        sv2.vz = 0x100 - (actor_rand_u8() & 0xFF) * 2;
        esp_spawn_basic(((actor_rand_u8() & 0xFF) * 4) | 0x1000, 0, &p->mtx, &sv2);
    }
    arg0->f28.w += arg0->f1E0;
    arg0->f30.w += arg0->f1E4;
}

void birkin_g4_leap_land_think_noop(void) {

}

void birkin_g4_leap_land(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_rand_u8();
    extern void pad_rumble_add_large();
    extern void sndmgr_queue_actor_sfx();
    extern s32 skelanim_step_euler_keyframe();

    switch (*(u8 *)((u8 *)arg0 + 6)) {
    case 0:
        *(s32 *)((u8 *)arg0 + 0x1E8) = 0x0F020300;
        *(u8 *)((u8 *)arg0 + 6) = 1;
        *(u16 *)((u8 *)arg0 + 0x2B6) &= 0xFF43;
        if (*(s16 *)((u8 *)arg0 + 0x25E) == -0xE10) {
            *(u16 *)((u8 *)arg0 + 0x2B6) |= 0x20;
            *(s16 *)((u8 *)arg0 + 0x136) = 0x1F4;
            *(s16 *)((u8 *)arg0 + 0x138) = 0x1F4;
            *(s16 *)((u8 *)arg0 + 0x12C) = 0x1F4;
            *(s16 *)((u8 *)arg0 + 0x12E) = 0x1F4;
            sndmgr_queue_actor_sfx(4, arg0);
        } else {
            sndmgr_queue_actor_sfx(3, arg0);
        }
        pad_rumble_add_large(8, 0x64, 0);
    case 1:
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400) != 0) {
            *(u8 *)((u8 *)arg0 + 6) = 2;
        }
        break;
    case 2:
        *(s32 *)((u8 *)arg0 + 4) = 0x01030000;
        *(s8 *)((u8 *)arg0 + 0x2CE) = 0x5A;
        if ((*(u16 *)((u8 *)arg0 + 0x2B6) & 2) && !(actor_rand_u8() & 3)) {
            *(s32 *)((u8 *)arg0 + 4) = 0x010A0000;
        }
        break;
    }
}

void birkin_g4_wall_kick_think_noop(void) {

}

void birkin_g4_wall_kick_leap(Work31_u21 *arg0, s32 arg1, s32 arg2) {
    extern void actor_apply_local_vel_xz(Work31_u21 *, s32);
    extern s16 actor_atan2_xz(s16, s16, s16, s16);
    extern void actor_turn_toward_xz(Work31_u21 *, s32, s32, s32);
    extern s32 actor_calc_turn_step_xz(Work31_u21 *, s32, s32, s32);
    extern s32 actor_offset_within_xz_dist(void *, void *, s32, SVECTOR *);
    extern u32 actor_rand_u8(void);
    extern void esp_spawn_basic(s32, s32, void *, SVECTOR *);
    extern void col_check_actor_bg(Work31_u21 *, s32);
    extern void pad_rumble_add_small(s32, s32);
    extern void pad_rumble_add_large(s32, s32, s32);
    extern s32 pl_apply_damage(s32, s32);
    extern void sndmgr_queue_actor_sfx(s32, Work31_u21 *);
    extern s32 skelanim_step_euler_keyframe(Work31_u21 *, s32, s32, s32);
    extern GameState_u21 g_game_state;
    extern u32 g_player_state_word;

    SVECTOR vec;
    Part31_u21 *p;

    switch (arg0->f04.b.b2) {
    case 0:
        arg0->f1E8.w = 0x07000F00;
        arg0->f207 = 0;
        arg0->f04.b.b2 = 1;
        if (arg0->f2B4 == k_birkin_g4_wall_kick_yaw_tbl[arg0->f2BB]) {
            arg0->f1E8.w = 0x10000F00;
            arg0->f207 = 1;
        }
        arg0->f1E0 = 400;
        arg0->f1E4 = 0;
        arg0->f1A2 = 0;
        arg0->f206 = 0;
    case 1:
        if (arg0->f1E8.b.b1 < 15) {
            actor_turn_toward_yaw(arg0, arg0->f2B4, 0x80);
            actor_apply_local_vel_xz(arg0, 0);
            arg0->f1E0 -= 40;
            if (arg0->f1E0 < 0) {
                arg0->f1E0 = 0;
            }
        }
        if ((u32)(arg0->f1E8.b.b1 - 14) < 8U) {
            s32 r = actor_rand_u8() & 0x7F;
            arg0->f2C += 20;
            arg0->f2C += r;
        }
        if (arg0->f1E8.b.b1 >= 22) {
            s16 d = actor_calc_turn_step_xz(arg0, g_game_state.f19AA8.w, g_game_state.f19AB0.w, 0x80);
            if (arg0->f207 != 0) {
                if (d > 0) {
                    arg0->f66 += d;
                }
            }
            if (arg0->f207 == 0) {
                if (d < 0) {
                    arg0->f66 += d;
                }
            }
            arg0->f1E0 += 100;
        }
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100) != 0) {
            arg0->f04.b.b2 = 2;
            arg0->f1E2 = 100;
            arg0->f1E8.w = 0x0E000300;
            arg0->f2B6 &= ~0x10;
        }
        break;
    case 2:
        actor_turn_toward_xz(arg0, g_game_state.f19AA8.w, g_game_state.f19AB0.w, 0x20);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400);
        arg0->f2C += arg0->f1E2;
        {
            s16 t = arg0->f1E2 + 120;
            arg0->f1E2 = t - arg0->f2C0;
            arg0->f2C0 += 2;
        }
        arg0->f28.w += arg0->f1E0;
        arg0->f30.w += arg0->f1E4;
        col_check_actor_bg(arg0, 0x400);
        arg0->f28.w -= arg0->f1E0;
        arg0->f30.w -= arg0->f1E4;
        if (arg0->f25E < arg0->f2C) {
            arg0->f2C = arg0->f25E;
            arg0->f1E2 = 0;
            arg0->f04.w = 0x01060000;
        }
        if (arg0->f2C >= -1499) {
            p = &arg0->f234[10];
            vec.vx = 1000;
            vec.vy = 0;
            vec.vz = 0;
            if (actor_offset_within_xz_dist(&p->f38, &g_player_pos, 2000, &vec) != 0 && g_game_state.f19CEF == 0) {
                s32 back = (((g_game_state.f19AE6 - actor_atan2_xz(arg0->f28.h.lo, arg0->f30.h.lo, g_game_state.f19AA8.h.lo, g_game_state.f19AB0.h.lo)) + 0x400) & 0xFFF) < 0x800;
                if (pl_apply_damage(30, 0) != 2) {
                    g_player_state_word = ((back | 2) << 16) + 0x02000000;
                } else {
                    g_player_state_word = 0x03000000;
                    arg0->f26F |= 0x80;
                }
                g_game_state.f19CD0 = arg0;
                g_game_state.f19CEF |= 0x80;
                arg0->f206 = 6;
                sndmgr_queue_actor_sfx(6, arg0);
                arg0->f2B6 |= 2;
                pad_rumble_add_small(8, 0);
                pad_rumble_add_large(13, 250, 2);
            }
        }
        break;
    }
    if (arg0->f206 != 0) {
        arg0->f206--;
        vec.vx = 1900;
        vec.vy = 0x100 - ((actor_rand_u8() & 0xFF) << 1);
        vec.vz = 0x100 - ((actor_rand_u8() & 0xFF) << 1);
        p = &arg0->f234[10];
        esp_spawn_basic(((actor_rand_u8() & 0xFF) << 2) | 0x1000, arg0->f66, &p->f38, &vec);
        vec.vx = 2000;
        esp_spawn_basic(((actor_rand_u8() & 0xFF) << 2) | 0x11000, arg0->f66, &p->f38, &vec);
        p = g_game_state.f19CB4;
        vec.vx = 0x100 - ((actor_rand_u8() & 0xFF) << 1);
        vec.vy = -200;
        vec.vz = 0x100 - ((actor_rand_u8() & 0xFF) << 1);
        esp_spawn_basic(((actor_rand_u8() & 0xFF) << 2) | 0x1000, 0, &p->f38, &vec);
    }
}

void birkin_g4_biped_retreat_think(Work_u22 *arg0) {
    extern s32 actor_calc_turn_step_xz(Work_u22 *, s32, s32, s32);
    extern GState_u22 g_game_state;

    s32 pad[14];
    u32 d;
    s16 r;

    d = arg0->f28C;
    actor_calc_turn_step_xz(arg0, g_game_state.f19AA8, g_game_state.f19AB0, 0x5F4);
    r = actor_calc_turn_step_xz(arg0, g_game_state.f19AA8, g_game_state.f19AB0, 0x200);
    actor_calc_turn_step_xz(arg0, g_game_state.f19AA8, g_game_state.f19AB0, 0x400);
    if (r == 0 && d >= 2501 && d < 4000 && arg0->f2BA == 0) {
        arg0->f04 = 0x01020000;
    }
    if (arg0->f1F2 < 700) {
        arg0->f04 = 0x01000000;
        arg0->f26F |= 0x80;
    }
}

void birkin_g4_biped_retreat(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_apply_local_vel_xz();
    extern s32 actor_turn_toward_xz();
    extern s32 actor_calc_turn_step_xz();
    extern s32 actor_extract_anim_root_delta();
    extern s32 skelanim_step_euler_keyframe();

    u16 temp_v0;
    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {                              
    case 0:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x02001F00;
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = 0x28U;
        
    case 1:
        actor_turn_toward_xz(arg0, (*(s16 *)((s8 *)(arg0) + (0x260))), (*(s16 *)((s8 *)(arg0) + (0x262))), 0x20);
        if (actor_calc_turn_step_xz(arg0, (*(s16 *)((s8 *)(arg0) + (0x260))), (*(s16 *)((s8 *)(arg0) + (0x262))), 0x338) != 0) {
            actor_turn_toward_xz(arg0, (*(s16 *)((s8 *)(arg0) + (0x260))), (*(s16 *)((s8 *)(arg0) + (0x262))), 0x20);
        }
        actor_extract_anim_root_delta(arg0, arg1, arg2, 1);
        if ((u8) (*(u8 *)((s8 *)(arg0) + (0x1EA))) >= 0x15U) {
            (*(u16 *)((s8 *)(arg0) + (0x1E0))) = (u16) ((s32) ((*(u16 *)((s8 *)(arg0) + (0x1E0))) << 0x10) >> 0x11);
        }
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x10080);
        actor_apply_local_vel_xz(arg0, 0);
        temp_v0 = (*(u16 *)((s8 *)(arg0) + (0x1F4))) - 1;
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = temp_v0;
        if ((s16) temp_v0 == -1) {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x01010000;
        }
        return;
    }
}

void birkin_g4_roar_think_noop(void) {

}

void birkin_g4_roar(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_apply_local_vel_xz();
    extern s32 actor_extract_anim_root_delta();
    extern s32 skelanim_step_euler_keyframe();

    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {                              
    case 0:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x0A000F00;
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        
    case 1:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100) != 0) {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x01030000;
        }
        actor_apply_local_vel_xz(arg0, 0);
        return;
    }
}

void birkin_g4_howl_think_noop(void) {

}

void birkin_g4_howl_taunt(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_apply_local_vel_xz();
    extern s32 actor_extract_anim_root_delta();
    extern s32 skelanim_step_euler_keyframe();
    extern S_c76b0 g_game_state;

    switch (*(u8 *)((u8 *)arg0 + 6)) {
    case 0:
        (*(s32 *)((u8 *)arg0 + 0x1E8)) = 0x12000F00;
        (*(u8 *)((u8 *)arg0 + 6)) = 1;
    case 1:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100) != 0) {
            (*(s32 *)((u8 *)arg0 + 4)) = 0x01030000;
            if (g_game_state.f19C72 < 0) {
                (*(s32 *)((u8 *)arg0 + 4)) = 0x010A0000;
            }
        }
        actor_apply_local_vel_xz(arg0, 0);
        break;
    }
}

void birkin_g4_evade_hop_think_noop(void) {

}

void birkin_g4_evade_hop(Work31_u29 *arg0, s32 arg1, s32 arg2) {
    extern s16 actor_atan2_xz(s16, s16, s16, s16);
    extern void actor_turn_toward_xz(Work31_u29 *, s32, s32, s32);
    extern u32 actor_rand_u8(void);
    extern void col_check_actor_bg(Work31_u29 *, s32);
    extern void pad_rumble_add_large(s32, s32, s32);
    extern s16 sca_query_floor_ceil_y(VECTOR *, s32, s32, s32);
    extern void sndmgr_queue_actor_sfx(s32, Work31_u29 *);
    extern u32 skelanim_step_euler_keyframe(Work31_u29 *, s32, s32, s32);
    extern void birkin_g4_set_launch_vel(Work31_u29 *, s16, SVECTOR *);
    extern GameState_u29 g_game_state;

    SVECTOR vec;
    VECTOR v;

    switch (arg0->f04.b.b2) {
    case 0:
        arg0->f1E8.w = 0x13000F00;
        arg0->f04.b.b2 = 1;
        arg0->f2C0 = 0;
        arg0->f207 = 0;
        arg0->f2B6 |= 4;
        pad_rumble_add_large(8, 80, 15);
    case 1:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        if (arg0->f1E8.b.b1 == 0x12) {
            s16 ang;
            sndmgr_queue_actor_sfx(2, arg0);
            arg0->f04.b.b2 = 2;
            vec.vx = 550;
            vec.vy = -400;
            vec.vz = 0;
            ang = actor_atan2_xz(arg0->f28.h.lo, arg0->f30.h.lo, g_game_state.f19AA8.h.lo, g_game_state.f19AB0.h.lo);
            switch (arg0->f2C2) {
            case 0:
                break;
            case 1:
                {
                    s32 r = actor_rand_u8();
                    s32 r2 = actor_rand_u8();
                    ang += 0x200;
                    ang -= (((r & 0xFF) >> (r2 & 3)) & 1) << 10;
                }
                break;
            case 2:
                {
                    s32 r = actor_rand_u8();
                    s32 r2 = actor_rand_u8();
                    ang += 0x400;
                    ang -= (((r & 0xFF) >> (r2 & 3)) & 1) << 11;
                }
                break;
            case 3:
                {
                    s32 r = actor_rand_u8();
                    s32 r2 = actor_rand_u8();
                    ang += 0xA00;
                    ang -= (((r & 0xFF) >> (r2 & 3)) & 1) << 10;
                }
                break;
            case 4:
                ang += 0x800;
                break;
            case 5:
                {
                    s32 dx, dz;
                    u32 r = actor_rand_u8();
                    u8 cur = g_birkin_g4_nearest_evade_node;
                    s32 t = ((r & 0xFF) % 3) + 3;
                    arg0->f207 = (cur + t) & 7;
                    if (g_birkin_g4_nearest_evade_node >= 8) {
                        arg0->f207 += 8;
                    }
                    dx = arg0->f28.w - k_birkin_g4_evade_hop_nodes[arg0->f207].x;
                    dz = arg0->f30.w - k_birkin_g4_evade_hop_nodes[arg0->f207].z;
                    vec.vx = gte_sqrt_u32(dx * dx + dz * dz) / 5;
                    vec.vy = -600;
                    ang = actor_atan2_xz(arg0->f28.h.lo, arg0->f30.h.lo, k_birkin_g4_evade_hop_nodes[arg0->f207].x, k_birkin_g4_evade_hop_nodes[arg0->f207].z);
                }
                break;
            }
            birkin_g4_set_launch_vel(arg0, ang, &vec);
            arg0->f1F4 = arg0->f1E0 / 5;
            arg0->f1F4 *= -1;
            arg0->f1F6 = arg0->f1E4 / 5;
            arg0->f1F6 *= -1;
            actor_turn_toward_xz(arg0, arg0->f260, arg0->f262, 0x80);
            arg0->f2B6 |= 0x80;
        }
        return;
    case 2:
        arg0->f04.b.b2 += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
    case 3:
        actor_turn_toward_xz(arg0, g_game_state.f19AA8.w, g_game_state.f19AB0.w, 0x100);
        arg0->f2C += arg0->f1E2;
        {
            s16 t = arg0->f1E2 + 0x8C;
            arg0->f1E2 = t - arg0->f2C0;
            arg0->f2C0 += 2;
        }
        arg0->f28.w += arg0->f1E0;
        arg0->f30.w += arg0->f1E4;
        col_check_actor_bg(arg0, 0x400);
        arg0->f28.w -= arg0->f1E0;
        arg0->f30.w -= arg0->f1E4;
        {
            s32 y = arg0->f25E;
            if (arg0->f2C > y) {
                arg0->f04.b.b2 = 4;
                arg0->f2C = y;
                arg0->f1E8.w = 0x14060800;
                arg0->f1E2 = 0;
                arg0->f2B6 &= ~0x84;
                if (arg0->f2C == 0) {
                    sndmgr_queue_actor_sfx(3, arg0);
                } else {
                    sndmgr_queue_actor_sfx(4, arg0);
                }
                pad_rumble_add_large(8, 100, 0);
            }
        }
        v.vx = arg0->f120;
        v.vy = arg0->f124;
        v.vz = arg0->f128;
        {
            s16 h = sca_query_floor_ceil_y(&v, 0x578, 0x400, 0);
            if (g_sca_query_hit_flags != 0) {
                h = g_sca_query_ceil_y_s16;
            }
            if (h == 0) {
                arg0->f1A2 = 0;
                arg0->f2B6 &= ~0x20;
            }
        }
        if (arg0->f2C >= -3599) {
            arg0->f1A2 = 0;
            arg0->f2B6 &= ~0x20;
        }
        break;
    case 4:
        arg0->f1E0 += arg0->f1F4;
        if ((arg0->f1E0 & 0x8000) == (arg0->f1F4 & 0x8000)) {
            arg0->f1E0 = 0;
        }
        arg0->f1E4 += arg0->f1F6;
        if ((arg0->f1E4 & 0x8000) == (arg0->f1F6 & 0x8000)) {
            arg0->f1E4 = 0;
        }
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200) != 0) {
            arg0->f04.w = 0x01030000;
            arg0->f2CF = 60;
            arg0->f2BA = 0;
            if (arg0->f2C2 == 5) {
                arg0->f04.w = 0x01040000;
            }
        }
        break;
    default:
        return;
    }

    arg0->f28.w += arg0->f1E0;
    arg0->f30.w += arg0->f1E4;
}

void birkin_g4_crouch_leap_think_noop(void) {

}

void birkin_g4_crouch_leap(Work_u31 *arg0, s32 arg1, s32 arg2) {
    extern void actor_apply_local_vel_xz(Work_u31 *, s32);
    extern void actor_turn_toward_xz(Work_u31 *, s32, s32, s32);
    extern s32 actor_calc_turn_step_xz(Work_u31 *, s32, s32, s32);
    extern void actor_extract_anim_root_delta(Work_u31 *, s32, s32, s32);
    extern void pad_rumble_add_large(s32, s32, s32);
    extern void sndmgr_queue_actor_sfx(s32, Work_u31 *);
    extern s32 skelanim_step_euler_keyframe(Work_u31 *, s32, s32, s32);
    extern GState_u31 g_game_state;

    switch (arg0->f04.b[2]) {
    case 0:
        arg0->f1E8 = 0x15000F00;
        arg0->f04.b[2] = 1;
        arg0->f2B6 &= ~2;
    case 1:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100) != 0) {
            arg0->f04.b[2] = 2;
            arg0->f1E8 = 0x16000F00;
            arg0->f1F4 = 30;
        }
        actor_apply_local_vel_xz(arg0, 0);
        break;
    case 2:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        actor_apply_local_vel_xz(arg0, 0);
        if (--arg0->f1F4 == -1) {
            arg0->f04.b[2] = 3;
            if (actor_calc_turn_step_xz(arg0, g_game_state.f19AA8, g_game_state.f19AB0, 0x400) != 0) {
                arg0->f04.w = 0x010B0000;
                arg0->f2C2 = 4;
            }
        }
        break;
    case 3:
        arg0->f1E8 = 0x06080700;
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        arg0->f2C0 = 0;
        actor_turn_toward_xz(arg0, g_game_state.f19AA8, g_game_state.f19AB0, 0x10);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        arg0->f04.w = 0x01050100;
        arg0->f206 = 0;
        arg0->f2B6 |= 0x80;
        sndmgr_queue_actor_sfx(2, arg0);
        pad_rumble_add_large(8, 80, 0);
        break;
    }
}

void birkin_g4_intro_drop_think_noop(void) {

}

void birkin_g4_intro_drop(BirkinG4Work *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_apply_local_vel_xz();
    extern s32 actor_extract_anim_root_delta();
    extern s32 skelanim_step_euler_keyframe();

    switch (arg0->routine.state.step) {
    case 0:
        arg0->anim.word = 0x17000000;
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        if (arg0->event_flags & 1) {
            arg0->routine.state.step = 1;
            arg0->shadow_slot->mode_flag = 7;
            arg0->form_flags &= 0xBFFF;
        }
        arg0->vel_x.s = 0;
        arg0->vel_y.s = 0;
        arg0->vel_z = 0;
        arg0->timer_a.s = 0;
        arg0->floor_no = 0;
        break;
    case 1:
        arg0->routine.state.step += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
    case 2:
        arg0->vel_y.s = (s16)((arg0->vel_y.u + 0x1E) - arg0->timer_a.u);
        arg0->pos_y += arg0->vel_y.s;
        arg0->timer_a.s -= 1;
        if (arg0->floor_y < arg0->pos_y) {
            arg0->pos_y = arg0->floor_y;
            arg0->routine.state.step = 3;
            arg0->anim.word = 0x19050300;
            actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        }
        break;
    case 3:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        arg0->routine.state.step += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400);
        actor_apply_local_vel_xz(arg0, 0);
        break;
    case 4:
        arg0->anim.word = 0x09000700;
        arg0->routine.state.step = 5;
    case 5:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        arg0->routine.state.step += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        actor_apply_local_vel_xz(arg0, 0);
        break;
    case 6:
        arg0->routine.s = 0x01010000;
        arg0->attack_cooldown.u = 0x1E;
        break;
    }
}

void birkin_g4_bite_lunge_think_noop(void) {

}

void birkin_g4_bite_lunge(EnemyWork2 *arg0, s32 arg1, s32 arg2) {
    extern void actor_apply_local_vel_xz(EnemyWork2 *, s32);
    extern s32 actor_atan2_xz(s32, s32, s32, s32);
    extern void actor_turn_toward_xz(EnemyWork2 *, s32, s32, s32);
    extern s32 actor_offset_within_xz_dist(void *, void *, s32, SVECTOR_u35 *);
    extern void actor_extract_anim_root_delta(EnemyWork2 *, s32, s32, s32);
    extern u32 actor_rand_u8(void);
    extern void esp_spawn_basic(s32, s32, void *, SVECTOR_u35 *);
    extern void pad_rumble_add_small(s32, s32);
    extern void pad_rumble_add_large(s32, s32, s32);
    extern s32 pl_apply_damage(s32, s32);
    extern void sndmgr_queue_actor_sfx(s32, EnemyWork2 *);
    extern s32 skelanim_step_euler_keyframe(EnemyWork2 *, s32, s32, s32);
    extern GState_u35 g_game_state;
    extern s32 g_player_state_word;

    SVECTOR_u35 sp10;
    u8 side;
    u8 *pos0;
    u8 *pos1;
    u8 *pos2;

    switch (arg0->state.b.f06) {
        case 0:
            arg0->f1E8 = 0x1A000F00;
            arg0->state.b.f06 = 1;
            arg0->f207 = 0;
            arg0->f206 = 0;
            arg0->f1F4 = 0;
        case 1:
            actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
            if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100) != 0) {
                arg0->state.word = 0x01030000;
                arg0->f2BA = 15;
                if (arg0->f2B6 & 2) {
                    arg0->f2BA = (actor_rand_u8() & 0xF) + 15;
                    arg0->f2CE = 90;
                    if ((actor_rand_u8() & 1) && arg0->f28C < 0xE10 && arg0->f2D6 >= 2) {
                        arg0->state.word = 0x010B0000;
                        arg0->f2C2 = (actor_rand_u8() & 1) + 3;
                    }
                }
            }
            if (*arg0->f214 & 0x10000) {
                actor_turn_toward_xz(arg0, g_game_state.f19AA8.w, g_game_state.f19AB0.w, 16);
                pos0 = arg0->f234 + 0xEE8;
                sp10.vx = 1400;
                sp10.vy = 0;
                sp10.vz = 0;
                if (actor_offset_within_xz_dist(pos0, &g_player_pos, 1500, &sp10) != 0 &&
                    g_game_state.f19CEF == 0) {
                    s32 ang = ((g_game_state.f19AE6 - (s16)(actor_atan2_xz(arg0->f28.h.lo, arg0->f30.h.lo, g_game_state.f19AA8.h.lo, g_game_state.f19AB0.h.lo) - 0x400)) + 0x400) & 0xFFF;
                    side = (ang < 0x800);
                    if (arg0->f206 != 0) {
                        side ^= 1;
                    }
                    if (pl_apply_damage(20, 0) != 2) {
                        g_player_state_word = ((side | 2) << 16) + 0x02000000;
                    } else {
                        g_player_state_word = 0x03000000;
                        arg0->f26F |= 0x80;
                    }
                    g_game_state.f19CD0 = arg0;
                    g_game_state.f19CEF |= 0x80;
                    arg0->f207 = 6;
                    arg0->f1F4 = arg0->f206;
                    sndmgr_queue_actor_sfx(6, arg0);
                    pad_rumble_add_small(8, 0);
                    pad_rumble_add_large(5, 150, 4);
                }
            }
            if (arg0->f207 != 0) {
                arg0->f207--;
                sp10.vx = 1900;
                sp10.vy = 0x100 - ((actor_rand_u8() & 0xFF) * 2);
                sp10.vz = 0x100 - ((actor_rand_u8() & 0xFF) * 2);
                pos1 = arg0->f234;
                pos1 += 0xEE8;
                esp_spawn_basic(((actor_rand_u8() & 0xFF) * 4) | 0x1000, arg0->f66, pos1, &sp10);
                sp10.vx = 2000;
                esp_spawn_basic(((actor_rand_u8() & 0xFF) * 4) | 0x11000, arg0->f66, pos1, &sp10);
                pos2 = g_game_state.f19CB4;
                sp10.vx = 0x100 - ((actor_rand_u8() & 0xFF) * 2);
                sp10.vy = -200;
                sp10.vz = 0x100 - ((actor_rand_u8() & 0xFF) * 2);
                esp_spawn_basic(((actor_rand_u8() & 0xFF) * 4) | 0x1000, 0, pos2 + 0x38, &sp10);
            }
            actor_apply_local_vel_xz(arg0, 0);
            break;
    }
}

void birkin_g4_maul_grab_think_noop(void) {

}

void birkin_g4_maul_grab(BirkinG4Work *arg0, s32 arg1, s32 arg2) {
    extern void actor_turn_toward_xz(void *, s32, s32, s32);
    extern u32 actor_rand_u8(void);
    extern void esp_spawn_basic(s32, s32, void *, void *);
    extern void pad_rumble_add_small(s32, s32);
    extern void pad_rumble_add_large(s32, s32, s32);
    extern s32 pl_apply_damage(s32, s32);
    extern s32 skelanim_step_euler_keyframe(void *, s32, s32, s32);
    extern GameState_u37 g_game_state;
    extern s32 g_player_state_word;

    SVECTOR sv;
    u8 *p;
    s32 dmg;

    switch (arg0->routine.state.step) {
    case 0:
        arg0->anim.word = 0x1B000700;
        arg0->routine.state.step = 1;
        actor_turn_toward_xz(arg0, g_game_state.s18000.f1AA8, g_game_state.s18000.f1AB0, 0x800);
        g_game_state.s18000.f1CD0 = arg0;
        actor_sync_grapple_origin(&g_player_actor, arg1, arg2, 0);
        g_player_state_word = 0x05000000;
        arg0->phase_b.u = 0;
        dmg = 0x46;
        if (g_game_state.s18000.f1C72 >= 0xAB) {
            dmg = g_game_state.s18000.f1C72 - 0x64;
        }
        if (pl_apply_damage(dmg, 0) == 2) {
            g_player_state_word = 0x06020000;
            arg0->damage_cnt |= 0x80;
            g_game_state.s18000.f1A3C |= 0x100;
            arg0->phase_b.u = 1;
        }
        g_game_state.s18000.f1CA4 = arg0->grapple_anim_a;
        g_game_state.s18000.f1CA8 = arg0->grapple_anim_b;
        g_game_state.s18000.f1CEF |= 0x80;
        arg0->damage_cnt |= 0x80;
        arg0->flags |= 0x1000;
        g_game_state.s18000.f1A80 |= 0x1000;
        g_game_state.s18000.f1C76 = arg0->yaw.u + 0x800;
        pad_rumble_add_large(0x14, 0x78, 0);
        /* fallthrough */
    case 1:
        g_game_state.s18000.f1C80 = arg0->grapple_x;
        g_game_state.s18000.f1C84 = arg0->grapple_z;
        actor_apply_grapple_offset(arg0, arg1, arg2, 0);
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200) != 0) {
            arg0->routine.s = 0x01030000;
            arg0->attack_cooldown.u = 0x96;
            arg0->charge_cooldown.u = 0x96;
            arg0->roar_cooldown.u = 0x96;
            if (arg0->phase_b.u & 1) {
                arg0->attack_cooldown.u = 0xFA;
                arg0->charge_cooldown.u = 0xFA;
            }
            arg0->damage_cnt &= 0x7F;
            arg0->flags &= ~0x1000;
        }
        if (arg0->anim.parts.frame == 8) {
            sv.vx = 0x76C;
            sv.vy = 0x100;
            sv.vz = 0;
            p = (u8 *)arg0->parts;
            p += 0xEE8;
            esp_spawn_basic(0x1BB8, arg0->yaw.s, p, &sv);
            sv.vx = 0x7D0;
            sv.vy = 0;
            esp_spawn_basic(0x11FA0, arg0->yaw.s, p, &sv);
            pad_rumble_add_small(6, 0);
            pad_rumble_add_large(8, 0xFA, 3);
            pad_rumble_add_small(3, 0xF);
            pad_rumble_add_small(2, 0x14);
            pad_rumble_add_large(0x46, 0x64, 0xB);
            pad_rumble_add_small(3, 0x19);
            pad_rumble_add_large(0xD, 0xFA, 0x19);
            pad_rumble_add_small(3, 0x28);
            pad_rumble_add_small(3, 0x2D);
            pad_rumble_add_small(3, 0x32);
            pad_rumble_add_large(0xD, 0xFA, 0x32);
            pad_rumble_add_small(3, 0x41);
            pad_rumble_add_small(0xA, 0x46);
            pad_rumble_add_large(8, 0xFA, 0x46);
        }
        if ((arg0->phase_b.u & 1) && (arg0->anim.parts.frame == 0x1E)) {
            BirkinPartWork *q = arg0->parts;
            q[10].flags |= 0x80;
            q = &q[10];
            q->stain_timer = 0x30;
            q->stain_color = 0x202020;
            sv.vx = 0x86C - ((actor_rand_u8() & 0xFF) * 2);
            sv.vy = 0x100 - ((actor_rand_u8() & 0xFF) * 2);
            sv.vz = 0x100 - ((actor_rand_u8() & 0xFF) * 2);
            p = (u8 *)arg0->parts;
            esp_spawn_basic(((actor_rand_u8() & 0xFF) * 2) + 0x1FA0, arg0->yaw.s, p + 0xEE8, &sv);
        }
        if (arg0->anim.parts.frame >= 9) {
            sv.vx = 0x86C - ((actor_rand_u8() & 0xFF) * 2);
            sv.vy = 0x100 - ((actor_rand_u8() & 0xFF) * 2);
            sv.vz = 0x100 - ((actor_rand_u8() & 0xFF) * 2);
            p = (u8 *)arg0->parts;
            p += 0xEE8;
            esp_spawn_basic(((actor_rand_u8() & 0xFF) * 2) + 0x830, arg0->yaw.s, p, &sv);
            sv.vx = 0x8D0 - ((actor_rand_u8() & 0xFF) * 2);
            esp_spawn_basic((((actor_rand_u8() & 0xFF) * 2) + 0x830) | 0x10000, arg0->yaw.s, p, &sv);
        }
        break;
    }
}

void birkin_g4_crate_jump_think_noop(void) {

}

void birkin_g4_crate_jump(BirkinG4Work *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_atan2_xz(s32, s32, s32, s32);
    extern s32 actor_turn_toward_xz();
    extern s32 actor_extract_anim_root_delta();
    extern u32 actor_rand_u8(void);
    extern s32 col_check_actor_bg();
    extern void pad_rumble_add_large(s32, s32, s32);
    extern s32 sndmgr_queue_actor_sfx();
    extern s32 skelanim_step_euler_keyframe();
    extern void birkin_g4_set_launch_vel();
    extern GameState_u39 g_game_state;

    s32 pad1[4];
    SVECTOR sp20;
    s32 pad2[2];
    s16 tx;
    s16 tz;

    if (arg0->routine.state.step == 0) {
        arg0->phase_a.u = g_birkin_g4_valid_jump_node_ids[(actor_rand_u8() & 0xFF) % g_birkin_g4_valid_jump_node_cnt];
    }
    tx = k_birkin_g4_crate_jump_nodes[arg0->phase_a.s].x;
    tz = k_birkin_g4_crate_jump_nodes[arg0->phase_a.s].z;
    arg0->timer_a.u += 1;

    switch (arg0->routine.state.step) {
    case 0:
        arg0->anim.word = 0x06000700;
        arg0->routine.state.step = 1;
        arg0->jump_gravity.s = 0;
        arg0->phase_b.s = 0;
        arg0->jump_stage = 0;
        arg0->jump_timer = 0;
        arg0->ai_flags &= ~2;
        pad_rumble_add_large(8, 0x50, 0xF);
    case 1:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        actor_turn_toward_xz(arg0, tx, tz, 0x10);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        if (arg0->anim.parts.frame == 0x13) {
            arg0->routine.state.step = 2;
            arg0->vel_y.s = -0x44C;
            arg0->phase_b.s = 0x12;
            if (arg0->routine.state.sub == 0x11) {
                arg0->vel_y.s = -0x320;
                arg0->phase_b.s = 0x10;
            }
            arg0->vel_z = 0;
            arg0->timer_a.s = 0;
            arg0->ai_flags |= 4;
            actor_turn_toward_xz(arg0, tx, tz, 0x20);
            arg0->ai_flags |= 0x80;
            sndmgr_queue_actor_sfx(2, arg0);
        }
        break;
    case 2:
        actor_turn_toward_xz(arg0, tx, tz, 0x40);
        arg0->routine.state.step += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        arg0->pos_y += arg0->vel_y.s;
        arg0->vel_y.s = arg0->vel_y.u + 0x78 - arg0->jump_gravity.u;
        arg0->jump_gravity.s += 2;
        break;
    case 3:
        arg0->anim.word = 0x0D000F00;
        arg0->routine.state.step = 4;
    case 4:
        actor_turn_toward_xz(arg0, g_game_state.s18000.f1AA8, g_game_state.s18000.f1AB0, 0x20);
        if (arg0->ai_flags & 0x10) {
            actor_turn_toward_xz(arg0, g_game_state.s18000.f1AA8, g_game_state.s18000.f1AB0, 0x20);
        }
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        arg0->pos_y += arg0->vel_y.s;
        arg0->vel_y.s = arg0->vel_y.u + 0x78 - arg0->jump_gravity.u;
        arg0->jump_gravity.s += 2;
        if (arg0->vel_y.s > 0 && !(arg0->ai_flags & 0x10)) {
            arg0->ai_flags |= 0x10;
            arg0->anim.word = 0x0E000F00;
        }
        arg0->pos_x.full += arg0->vel_x.s;
        arg0->pos_z.full += arg0->vel_z;
        col_check_actor_bg(arg0, 0x400);
        arg0->pos_x.full -= arg0->vel_x.s;
        arg0->pos_z.full -= arg0->vel_z;
        {
            s32 fy = arg0->floor_y;
            if (fy < arg0->pos_y) {
                arg0->routine.s = 0x01060000;
                arg0->pos_y = fy;
                arg0->vel_y.s = 0;
                if (arg0->floor_y == -0xE10) {
                    arg0->ai_flags |= 0x20;
                }
                pad_rumble_add_large(8, 0x64, 0);
            }
        }
        if (arg0->pos_y < -0xED8) {
            arg0->floor_no = 2;
        }
        if (arg0->pos_y >= -0xE0F) {
            arg0->floor_no = 0;
        }
        break;
    }

    if (arg0->phase_b.s != 0) {
        s32 dx = tx - arg0->pos_x.full;
        s32 dz = tz - arg0->pos_z.full;
        sp20.vx = gte_sqrt_u32(dx * dx + dz * dz) / arg0->phase_b.s;
        sp20.vy = arg0->vel_y.u;
        sp20.vz = 0;
        birkin_g4_set_launch_vel(arg0, (s16)actor_atan2_xz(arg0->pos_x.half.lo, arg0->pos_z.half.lo, tx, tz), &sp20);
        arg0->pos_x.full += arg0->vel_x.s;
        arg0->pos_z.full += arg0->vel_z;
        arg0->phase_b.s -= 1;
    }
}

void birkin_g4_stain_claw_blood(void *arg0, s32 arg1) {
    void *temp_a0;

    temp_a0 = (*(s32 *)((s8 *)(arg0) + (0x234))) + ((0x13 - (arg1 * 5)) * 0x178);
    (*(s32 *)((s8 *)(temp_a0) + (0x130))) = 0x40;
    (*(s32 *)((s8 *)(temp_a0) + (0x134))) = 0x30;
    (*(s32 *)(temp_a0)) = (s32) ((*(s32 *)(temp_a0)) | 0x80);
}

void birkin_g4_fx_flame_hit(void *arg0) {
    extern s32 actor_rand_u8();
    extern s32 esp_spawn_basic();

    s32 temp_s2;
    s32 temp_s2_2;
    s32 temp_s2_3;
    s32 temp_s2_4;
    s32 temp_s2_5;
    s32 temp_s2_6;

    temp_s2 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x17D0) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2 + 0xEE8, 0);
    temp_s2_2 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1FA0) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_2 + 0x38, 0);
    temp_s2_3 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1000) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_3 + 0x790, 0);
    temp_s2_4 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1000) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_4 + 0x1B0, 0);
    temp_s2_5 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1000) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_5 + 0x1640, 0);
    temp_s2_6 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1000) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_6 + 0x11D8, 0);
}

void birkin_g4_fx_acid_hit(void *arg0) {
    extern s32 actor_rand_u8();
    extern s32 esp_spawn_basic();

    s32 temp_s2;
    s32 temp_s2_2;
    s32 temp_s2_3;
    s32 temp_s2_4;
    s32 temp_s2_5;
    s32 temp_s2_6;

    temp_s2 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x17D0) | 0x040F0000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2 + 0xEE8, 0);
    temp_s2_2 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1FA0) | 0x040F0000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_2 + 0x38, 0);
    temp_s2_3 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1000) | 0x040F0000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_3 + 0x790, 0);
    temp_s2_4 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1000) | 0x040F0000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_4 + 0x2668, 0);
    temp_s2_5 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1000) | 0x040F0000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_5 + 0x17B8, 0);
    temp_s2_6 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1000) | 0x040F0000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_6 + 0x1B0, 0);
}

void birkin_g4_fx_grenade_hit(void *arg0) {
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
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x17D0) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2 + 0xEE8, 0);
    temp_s2_2 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1BB8) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_2 + 0x38, 0);
    temp_s2_3 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1000) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_3 + 0x1640, 0);
    temp_s2_4 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1000) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_4 + 0x790, 0);
    temp_s2_5 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1000) | 0x040F0000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_5 + 0x328, 0);
    temp_s2_6 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x830) | 0x040F0000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_6 + 0x38, 0);
    temp_s2_7 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x448) | 0x040F0000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_7 + 0x1640, 0);
    temp_s2_8 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x448) | 0x040F0000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_8 + 0x618, 0);
}

void birkin_g4_fx_heavy_explosive_hit(void *arg0) {
    extern s32 actor_rand_u8();
    extern s32 esp_spawn_basic();

    s32 temp_s2;
    s32 temp_s2_10;
    s32 temp_s2_11;
    s32 temp_s2_12;
    s32 temp_s2_13;
    s32 temp_s2_14;
    s32 temp_s2_2;
    s32 temp_s2_3;
    s32 temp_s2_4;
    s32 temp_s2_5;
    s32 temp_s2_6;
    s32 temp_s2_7;
    s32 temp_s2_8;
    s32 temp_s2_9;

    temp_s2 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x46B0) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2 + 0xEE8, 0);
    temp_s2_2 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x3AF8) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_2 + 0x38, 0);
    temp_s2_3 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x2388) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_3 + 0x1640, 0);
    temp_s2_4 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x2770) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_4 + 0x790, 0);
    temp_s2_5 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x2770) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_5 + 0x1B0, 0);
    temp_s2_6 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x2770) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_6 + 0x1060, 0);
    temp_s2_7 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x3AF8) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_7 + 0x2668, 0);
    temp_s2_8 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x2770) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_8 + 0x2200, 0);
    temp_s2_9 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x2770) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_9 + 0x1D98, 0);
    temp_s2_10 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1FA0) | 0x040F0000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_10 + 0x328, 0);
    temp_s2_11 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1FA0) | 0x040F0000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_11 + 0x38, 0);
    temp_s2_12 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1FA0) | 0x040F0000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_12 + 0x1640, 0);
    temp_s2_13 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1FA0) | 0x040F0000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_13 + 0x618, 0);
    temp_s2_14 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1FA0) | 0x040F0000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_14 + 0x2668, 0);
}

void birkin_g4_fx_rocket_hit(Work_u45 *arg0) {
    extern u32 actor_rand_u8(void);
    extern void esp_spawn_basic(u32, s32, void *, SVECTOR_u45 *);

    SVECTOR_u45 pos;
    u8 *p;
    u8 *q;

    p = arg0->f234;
    pos.vx = 0x80 - (actor_rand_u8() & 0xFF);
    pos.vy = 0xFE28 - (actor_rand_u8() & 0xFF);
    pos.vz = 0x80 - (actor_rand_u8() & 0xFF);
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 8) + 0x17D0) | 0x06000000, arg0->f66, p + 0x2668, &pos);

    p = arg0->f234;
    pos.vx = 0x80 - (actor_rand_u8() & 0xFF);
    pos.vy = 0x80 - (actor_rand_u8() & 0xFF);
    pos.vz = 0x80 - (actor_rand_u8() & 0xFF);
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 8) + 0x17D0) | 0x06000000, arg0->f66, p + 0x2668, &pos);

    p = arg0->f234;
    pos.vx = 0x80 - (actor_rand_u8() & 0xFF);
    pos.vy = 0x80 - (actor_rand_u8() & 0xFF);
    pos.vz = 0x80 - (actor_rand_u8() & 0xFF);
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 8) + 0x1BB8) | 0x06000000, arg0->f66, p + 0x38, &pos);

    p = arg0->f234;
    pos.vx = 0x80 - (actor_rand_u8() & 0xFF);
    pos.vy = 0x80 - (actor_rand_u8() & 0xFF);
    pos.vz = 0x80 - (actor_rand_u8() & 0xFF);
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 8) + 0x1BB8) | 0x06000000, arg0->f66, p + 0x1B0, &pos);

    p = arg0->f234;
    pos.vx = 0x80 - (actor_rand_u8() & 0xFF);
    pos.vy = 0x80 - (actor_rand_u8() & 0xFF);
    pos.vz = 0x80 - (actor_rand_u8() & 0xFF);
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 8) + 0x13E8) | 0x06000000, arg0->f66, p + 0x11D8, &pos);

    p = arg0->f234;
    pos.vx = 0x80 - (actor_rand_u8() & 0xFF);
    pos.vy = 0x80 - (actor_rand_u8() & 0xFF);
    pos.vz = 0x80 - (actor_rand_u8() & 0xFF);
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 8) + 0x13E8) | 0x06000000, arg0->f66, p + 0x1350, &pos);

    p = arg0->f234;
    pos.vx = 0x80 - (actor_rand_u8() & 0xFF);
    pos.vy = 0x80 - (actor_rand_u8() & 0xFF);
    pos.vz = 0x80 - (actor_rand_u8() & 0xFF);
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 8) + 0x13E8) | 0x06000000, arg0->f66, p + 0xEE8, &pos);

    p = arg0->f234;
    pos.vx = 0x80 - (actor_rand_u8() & 0xFF);
    pos.vy = 0x80 - (actor_rand_u8() & 0xFF);
    pos.vz = 0x80 - (actor_rand_u8() & 0xFF);
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 8) + 0x13E8) | 0x06000000, arg0->f66, p + 0x618, &pos);

    p = arg0->f234;
    pos.vx = 0x80 - (actor_rand_u8() & 0xFF);
    pos.vy = 0x80 - (actor_rand_u8() & 0xFF);
    pos.vz = 0x80 - (actor_rand_u8() & 0xFF);
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 8) + 0x13E8) | 0x06000000, arg0->f66, p + 0x17B8, &pos);

    q = arg0->f234;
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1000) | 0x040F0000, arg0->f66, q + 0x1B0, NULL);
    q = arg0->f234;
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1000) | 0x040F0000, arg0->f66, q + 0x11D8, NULL);
    q = arg0->f234;
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1000) | 0x040F0000, arg0->f66, q + 0x618, NULL);
}

void birkin_g4_update_blood_spray(Enemy *arg0) {
    extern void gte_apply_matrix_sv_asm(MATRIX *, SVECTOR *, SVECTOR *);
    extern void gte_rot_matrix_yxz(SVECTOR *, MATRIX *);

    extern s32 actor_atan2_xz(s16, s16, s16, s16);
    extern u32 actor_rand_u8(void);
    extern void esp_spawn_basic(s32, s32, void *, void *);
    extern GameState_u46 g_game_state;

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
            BirkinPartWork *parts = (BirkinPartWork *)arg0->f234;
            sv1.vx = arg0->f2A + sv2.vx;
            sv1.vy = parts[9].world_y.half.lo + sv2.vy;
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

void birkin_g4_damage_dispatch(void *arg0) {
    (*(s32 (**)())((((s32)&k_birkin_g4_damage_form_tbl) + (((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 1) * 4))))();
}

void birkin_g4_biped_damage(BirkinG4Work *arg0, s32 arg1, s32 arg2) {
    extern GameState_u1 g_game_state;
    extern s32 actor_atan2_xz(s16, s16, s16, s16);
    extern u32 actor_rand_u8(void);

    extern void esp_spawn_basic(s32, s32, void *, void *);
    extern void gte_rot_matrix_yxz(SVECTOR *, MATRIX *);
    extern void gte_apply_matrix_sv_asm(MATRIX *, SVECTOR *, SVECTOR *);
    extern void sndmgr_queue_actor_sfx(s32, void *);

    SVECTOR sv1;
    SVECTOR sv2;
    MATRIX mat;
    u16 ang;
    BirkinPartWork *p;

    if (arg0->routine.state.step == 0) {
        p = &arg0->parts[9];
        ang = actor_atan2_xz(arg0->pos_x.half.lo, arg0->pos_z.half.lo, g_game_state.s18000.f1AAA, g_game_state.s18000.f1AB2);
        sv1.vx = 0;
        sv1.vy = ang;
        sv1.vz = 0;
        gte_rot_matrix_yxz(&sv1, &mat);

        sv1.vx = 0xC8;
        sv1.vy = -0xC8;
        sv2.vx = (arg0->vel_x.u * 4) + 0x12C;
        sv2.vy = 0;
        sv2.vz = 0;
        if ((arg0->hit_zone % 3) == 0) {
            sv1.vx = 0x96;
            sv1.vy = 0x320;
            sv2.vx = (arg0->vel_x.u * 2) + 0x96;
            sv2.vy = 0x2BC;
        }
        if ((arg0->hit_zone % 3) == 2) {
            sv1.vx = 0xC8;
            sv1.vy = -0x2BC;
            sv2.vx = (arg0->vel_x.u * 2) + 0xC8;
            sv2.vy = -0x2BC;
        }
        gte_apply_matrix_sv_asm(&mat, &sv1, &sv1);
        sv1.vx += p->world_x.half.lo;
        sv1.vy += p->world_y.half.lo;
        sv1.vz += p->world_z.half.lo;

        gte_apply_matrix_sv_asm(&mat, &sv2, &sv2);
        sv2.vx += p->world_x.half.lo;
        sv2.vy += p->world_y.half.lo;
        sv2.vz += p->world_z.half.lo;

        if (arg0->routine.state.sub != 0x10 && arg0->routine.state.sub != 0xC) {
            esp_spawn_basic((((actor_rand_u8() & 0xFF) * 8) + 0x17D0) | 0x10000, (s16)ang, &k_gte_identity_mtx, &sv1);
            sv1.vy -= (u8)(actor_rand_u8() & 0x3F) - 0x40;
            esp_spawn_basic(((actor_rand_u8() & 0xFF) * 8) + 0x17D0, (s16)ang, &k_gte_identity_mtx, &sv1);
            esp_spawn_basic(((actor_rand_u8() & 0xFF) * 8) + 0x17D0, (s16)ang, &k_gte_identity_mtx, &sv2);
            sv1.vy -= (u8)(actor_rand_u8() & 0x3F) - 0x40;
            esp_spawn_basic(((actor_rand_u8() & 0xFF) * 8) + 0x17D0, (s16)ang, &k_gte_identity_mtx, &sv2);
            if (arg0->routine.state.sub != 1) {
                sndmgr_queue_actor_sfx(2, arg0);
            }
        }
        if (arg0->routine.state.sub == 5 || arg0->routine.state.sub == 6) {
            arg0->heavy_hit_flag = 1;
        }
        if (arg0->hit_zone < 3) {
            if (arg0->routine.state.sub == 9) {
                birkin_g4_fx_grenade_hit(arg0);
            }
            if (arg0->routine.state.sub == 0x11) {
                birkin_g4_fx_heavy_explosive_hit(arg0);
            }
            if (arg0->routine.state.sub == 0xA) {
                birkin_g4_fx_flame_hit(arg0);
            }
            if (arg0->routine.state.sub == 0xB) {
                birkin_g4_fx_acid_hit(arg0);
            }
        }
        if (arg0->routine.state.sub == 0xE) {
            birkin_g4_fx_rocket_hit(arg0);
        }
        if (arg0->ai_flags & 0x400) {
            arg0->routine.s = arg0->saved_routine;
            birkin_g4_biped_flinch(arg0, arg1, arg2);
            return;
        }
        arg0->flinch_meter += k_birkin_g4_flinch_weight_tbl[arg0->routine.state.sub - 1];
        if (!(arg0->ai_flags & 1)) {
            arg0->ai_flags |= 1;
            arg0->flinch_decay_timer.s = 0xF;
        }
        if (arg0->flinch_meter < 12) {
            arg0->routine.s = arg0->saved_routine;
            birkin_g4_ai_dispatch(arg0, arg1, arg2);
            return;
        }
        arg0->flinch_meter = 0;
        arg0->flinch_decay_timer.s = 0;
        arg0->ai_flags &= 0xFFFE;
    }
    birkin_g4_biped_flinch(arg0, arg1, arg2);
}

void birkin_g4_biped_flinch(void *arg0, s32 arg1, s32 arg2) {
    extern s32 skelanim_step_euler_keyframe();

    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {                              
    case 0:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x08050700;
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(u16 *)((s8 *)(arg0) + (0x2B6))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x2B6))) | 0x400);
        
    case 1:
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200) != 0) {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x01010000;
            (*(u8 *)((s8 *)(arg0) + (0x26F))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x26F))) & 0x7F);
            (*(u16 *)((s8 *)(arg0) + (0x2B6))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x2B6))) & 0xFBFF);
        }
        return;
    }
}

void birkin_g4_beast_damage(Work31_u1 *arg0, s32 arg1, s32 arg2) {
    extern GameState_u1 g_game_state;
    extern s32 actor_atan2_xz(s16, s16, s16, s16);
    extern u32 actor_rand_u8(void);

    extern void esp_spawn_basic(s32, s32, void *, SVECTOR *);
    extern void gte_rot_matrix_yxz(SVECTOR *, MATRIX_u2 *);
    extern void gte_apply_matrix_sv_asm(MATRIX_u2 *, SVECTOR *, SVECTOR *);
    extern void sndmgr_queue_actor_sfx(s32, Work31_u1 *);

    SVECTOR v1;
    SVECTOR v2;
    MATRIX_u2 mat;
    Part31_u1 *p;
    u16 ang;

    if (arg0->f04.b.b2 == 0) {
        p = &arg0->f234[10];
        ang = actor_atan2_xz(arg0->f2A, arg0->f32, g_game_state.s18000.f1AAA, g_game_state.s18000.f1AB2);
        v1.vx = 0;
        v1.vy = ang;
        v1.vz = 0;
        gte_rot_matrix_yxz(&v1, &mat);
        v1.vx = 200;
        v1.vy = -200;
        v2.vx = arg0->f1E0 * 4 + 300;
        v2.vy = 0;
        v2.vz = 0;
        if ((u8)(arg0->f26E % 3) == 0) {
            v1.vx = 150;
            v1.vy = 800;
            v2.vx = arg0->f1E0 * 2 + 150;
            v2.vy = 700;
        }
        gte_apply_matrix_sv_asm(&mat, &v1, &v1);
        v1.vx += p->f4E;
        v1.vy += p->f52;
        v1.vz += p->f56;
        gte_apply_matrix_sv_asm(&mat, &v2, &v2);
        v2.vx += p->f4E;
        v2.vy += p->f52;
        v2.vz += p->f56;
        if (arg0->f04.b.b1 != 0x10 && arg0->f04.b.b1 != 0xC) {
            esp_spawn_basic((((actor_rand_u8() & 0xFF) << 3) + 0x17D0) | 0x10000, (s16)ang, &k_gte_identity_mtx, &v1);
            v1.vy -= (u8)(actor_rand_u8() & 0x3F) - 0x40;
            esp_spawn_basic(((actor_rand_u8() & 0xFF) << 3) + 0x17D0, (s16)ang, &k_gte_identity_mtx, &v1);
            esp_spawn_basic(((actor_rand_u8() & 0xFF) << 3) + 0x17D0, (s16)ang, &k_gte_identity_mtx, &v2);
            v1.vy -= (u8)(actor_rand_u8() & 0x3F) - 0x40;
            esp_spawn_basic(((actor_rand_u8() & 0xFF) << 3) + 0x17D0, (s16)ang, &k_gte_identity_mtx, &v2);
            if (arg0->f04.b.b1 != 1) {
                sndmgr_queue_actor_sfx(13, arg0);
            }
        }
        if (arg0->f04.b.b1 == 5 || arg0->f04.b.b1 == 6) {
            arg0->f2BC = 1;
        }
        if (arg0->f26E < 3) {
            if (arg0->f04.b.b1 == 9) {
                birkin_g4_fx_grenade_hit(arg0);
            }
            if (arg0->f04.b.b1 == 17) {
                birkin_g4_fx_heavy_explosive_hit(arg0);
            }
            if (arg0->f04.b.b1 == 10) {
                birkin_g4_fx_flame_hit(arg0);
            }
            if (arg0->f04.b.b1 == 11) {
                birkin_g4_fx_acid_hit(arg0);
            }
        }
        if (arg0->f04.b.b1 == 14) {
            birkin_g4_fx_rocket_hit(arg0);
        }
        arg0->f2B9 += k_birkin_g4_flinch_weight_tbl[arg0->f04.b.b1 - 1];
        if (!(arg0->f2B6 & 1)) {
            arg0->f2B6 |= 1;
            arg0->f2B8 = 15;
        }
        arg0->f2D4 += 20;
        arg0->f04.w = arg0->f298;
        if (arg0->f2CF == 0 && arg0->f2C == 0 && !(actor_rand_u8() & 3)) {
            if (!(arg0->f2B6 & 4)) {
                arg0->f04.w = 0x010B0000;
                arg0->f2C2 = 1;
                if (!(actor_rand_u8() & 3)) {
                    arg0->f2C2 = 4;
                }
                if (!(actor_rand_u8() & 3)) {
                    arg0->f04.w = 0x01050000;
                }
            }
        }
        arg0->f2B6 |= 0x200;
        birkin_g4_ai_dispatch(arg0, arg1, arg2);
        arg0->f2B6 &= ~0x200;
    }
}

void birkin_g4_damage_unused_noop(void) {

}

void birkin_g4_death_dispatch(void *arg0, s32 arg1, s32 arg2) {
    birkin_g4_death_collapse(arg0, arg1, arg2);
}

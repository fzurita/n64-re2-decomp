/* Merged Pure-C TU: ovl12/ovl12_mod_01 (11 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

typedef struct {
    u8 pad0[0x19A60];
    s32 f19A60;
} GState;
typedef struct {
    u8 pad0[0x4];
    u8 f04;
    u8 pad5[0x8];
    u8 f0D;
    u8 padE[0x1A];
    s32 f28;
    s32 f2C;
    s32 f30;
    s16 f34;
    s16 f36;
    s16 f38;
    u8 pad3A[0x16A];
    s32 f1A4;
    u8 pad1A8[0x70];
    s32 f218;
    u8 pad21C[0x53];
    u8 f26F;
    u8 pad270[0x5C];
    u8 f2CC;
    u8 f2CD;
    u8 f2CE;
} Work;
typedef struct {
    u8 pad00[0x130];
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
    union {
        u32 w;
        struct {
            u8 f04;
            u8 f05;
            u8 f06;
            u8 f07;
        } b;
    } st;
    u8 pad08[0x20];
    s32 f28;
    u8 pad2C[0x100];
    s16 f12C;
    s16 f12E;
    s16 f130;
    s16 f132;
    s16 f134;
    u8 pad136[0x2];
    s16 f138;
    s16 f13A;
    u8 pad13C[0x1A];
    s16 f156;
    u8 pad158[0x52];
    u16 f1AA;
    u8 pad1AC[0x34];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    u8 pad1E6[0x2];
    u32 f1E8;
    u8 pad1EC;
    u8 f1ED;
    u8 f1EE;
    u8 f1EF;
    u8 pad1F0[0x2];
    u16 f1F2;
    u8 pad1F4[0x12];
    u8 f206;
    u8 pad207;
    u8 f208[0x2C];
    Part *f234;
    u8 pad238[0x18];
    void *f250;
    u8 pad254[0x8];
    u8 f25C;
    u8 f25D;
    u8 pad25E[0x6];
    s16 f264;
    u8 pad266[0x2];
    s16 f268;
    u8 pad26A[0x2];
    s16 f26C;
    u8 pad26E[0x16];
    u32 f284;
    u8 pad288[0x2];
    s16 f28A;
    u8 pad28C[0x28];
    u32 f2B4[12];
} Work_u1;
typedef struct {
    u8 pad0[0x183D8];
    void *f183D8;
    u8 pad1[0x19A3C - 0x183DC];
    u32 f19A3C;
} S_c76b0;
typedef struct {
    u8 pad0[0x19A78];
    u16 f19A78;
    u16 f19A7A;
    u8 pad1[0x19C22 - 0x19A7C];
    u8 f19C22;
} S_800c76b0;
typedef struct {
    u8 pad0[2];
    u16 f02;
} ElemD78;
typedef struct {
    u8 pad0[0x28];
    s32 f28;
    s32 f2C;
    s32 f30;
} Target;
typedef struct {
    s32 f00;
    u8 pad04[1];
    s8 f05;
    union {
        s16 half;
        struct {
            u8 f06;
            u8 f07;
        } b;
    } state;
    u8 pad08[0x20];
    s32 f28;
    u8 pad2C[0x3A];
    u16 f66;
    u8 pad68[0x178];
    s16 f1E0;
    u8 pad1E2[2];
    s16 f1E4;
    u8 pad1E6[0x20];
    s8 f206;
    u8 pad207[0x55];
    u8 f25C;
    u8 pad25D[3];
    s16 f260;
    s16 f262;
    u8 pad264[0xB];
    u8 f26F;
    u8 pad270[0x1C];
    u32 f28C;
    u8 pad290[0x25];
    s8 f2B5;
    u8 pad2B6[5];
    u8 f2BB;
    u8 pad2BC[8];
    s16 f2C4;
    s16 f2C6;
    u8 pad2C8[1];
    s8 f2C9;
} EnemyWork;
typedef struct {
    u8 pad0[0x19A78];
    u16 f19A78;
    u16 f19A7A;
} GState_u1;
typedef struct {
    u8 pad0[0x28];
    s32 f28;
    s32 f2C;
} Target_u6;
typedef struct {
    u8 f00;
    u8 pad01[0x16];
    u8 f17;
} SubWork;
typedef struct {
    u8 pad00[5];
    s8 f05;
    union {
        s16 half;
        struct {
            u8 f06;
            u8 f07;
        } b;
    } state;
    u8 pad08[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x32];
    s16 f66;
    u8 pad68[0x18E];
    s16 f1F6;
    u8 pad1F8[0xE];
    s8 f206;
    u8 pad207[0x59];
    s16 f260;
    s16 f262;
    u8 pad264[0x50];
    SubWork sub;
    u8 f2CC;
} EnemyWork_u6;
typedef struct {
    u8 pad0[0x38];
    s16 *f38;
} RoomData;
typedef struct {
    u8 pad0[0x1827C];
    RoomData *f1827C;
    u8 pad18280[0x1ABC];
    Target_u6 *f19D3C;
} GState_u6;
typedef struct {
    u8 pad0[0x19A78];
    u16 f_19A78;
} GlobalC76B0;
typedef struct {
    u32 f0;
    u8 pad4[3];
    u8 f7;
    u8 pad8[0x24];
    s32 f2C;
    u8 pad30[0x1B2];
    u16 f1E2;
    u8 pad1E4[5];
    u8 f1E9;
    u8 pad1EA[0x74];
    s16 f25E;
    u8 pad260[0x55];
    s8 f2B5;
} Work_u3_2;
typedef struct {
    u8 pad00[1];
    s8 f01;
    u8 pad02[3];
    u8 f05;
    s8 f06;
    s8 f07;
} Sub2B4;
typedef struct {
    u32 f00;
    u8 pad04;
    u8 f05;
    union {
        s16 h;
        struct {
            u8 f06;
            u8 f07;
        } b;
    } f06;
    u8 pad08[0x24];
    s32 f2C;
    u8 pad30[0x36];
    u16 f66;
    u8 pad68[0x178];
    s16 f1E0;
    u16 f1E2;
    u8 pad1E4[4];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    u8 pad1F6[0x68];
    s16 f25E;
    u8 pad260[0x54];
    Sub2B4 f2B4;
} Work_u1_u3;
typedef struct {
    u8 pad0[4];
    s32 f4;
    u8 pad8[0x1E0];
    s32 f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    u8 pad1F6[0x96];
    u32 f28C;
    u8 pad290[0x33];
    u8 f2C3;
} Work_u3;
typedef struct {
    u8 pad0[0x19A78];
    u16 f19A78;
    u16 f19A7A;
    u8 pad19A7C[0x2C0];
    Work_u3 *f19D3C;
} GlobalC76B0_u3;
typedef struct {
    u8 pad0[0x19D3C];
    void *f_19D3C;
} GlobalC76B0_u8;
typedef struct {
    u32 flags;
    u8 pad04[0x12C];
    u32 f130;
    u32 f134;
    u8 pad138[0x40];
} Part12;
typedef struct {
    u8 pad0[7];
    s8 f07;
    u8 f08;
} Sub2B4_u4;
typedef struct {
    u8 pad0[4];
    s32 f04;
    u8 f08;
    u8 pad09[0x5D];
    u16 f66;
    u8 pad68[0x1BC];
    s32 f224;
    s32 f228;
    u8 pad22C[8];
    Part12 *f234;
    u8 pad238[0x18];
    void *f250;
    u8 pad254[0x1B];
    u8 f26F;
} PlayerWork;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad[0x1A3C];
        u32 f1A3C;
        u8 pad1A40[0x38];
        u16 f1A78;
        u8 pad1A7A[6];
        PlayerWork pl;
    } s18000;
} GameState;
typedef struct {
    u8 pad0[4];
    u8 f04;
    u8 f05;
    u8 f06;
    u8 f07;
    u8 pad08[0x24];
    s32 f2C;
    u8 pad30[0x36];
    u16 f66;
    u8 pad68[0x178];
    s16 f1E0;
    s16 f1E2;
    u8 pad1E4[4];
    s32 f1E8;
    u8 pad1EC[0x1A];
    s8 f206;
    u8 pad207[0x1D];
    s32 f224;
    s32 f228;
    u8 pad22C[8];
    Part12 *f234;
    u8 pad238[0x26];
    s16 f25E;
    u8 pad260[0x54];
    Sub2B4_u4 f2B4;
} Work12;
typedef struct {
    u8 pad0[6];
    s16 f06_16;
    u8 pad08[0x1E1];
    u8 f1E9;
    u8 pad1EA[0xCB];
    s8 f2B5;
    u8 pad2B6[5];
    s8 f2BB;
} Work12Alt;
typedef struct {
    u8 pad0[0x19A5C];
    s32 unk_19A5C;
    u8 pad1[0x19D3C - 0x19A60];
    void *unk_19D3C;
} GlobalC76B0_u4;
typedef struct {
    u8 pad0[0x19A78];
    u16 f19A78;
    u16 f19A7A;
    u8 pad19A7C[0x1F6];
    s16 f19C72;
} GState_u5;
typedef struct {
    u8 pad0[0x4];
    u32 f04;
} Player;
typedef struct {
    u8 pad0[0x6];
    union {
        s16 s;
        struct { u8 b0, b1; } b;
    } f06;
    u8 pad8[0x1E0];
    s32 f1E8;
    u8 pad1EC[0x8];
    s16 f1F4;
    u8 pad1F6[0x1E];
    s32 *f214;
    u8 pad218[0x74];
    u32 f28C;
    u8 pad290[0x25];
    s8 f2B5;
    u8 pad2B6[0x5];
    s8 f2BB;
    u8 pad2BC[0xD];
    s8 f2C9;
} Work_u5;
typedef struct {
    s32 f0;
    u8 pad4[2];
    s16 f6;
    u8 pad8[0x1D8];
    s16 f1E0;
    u8 pad1E2[0x12];
    u16 f1F4;
    u8 pad1F6[0x66];
    u8 f25C;
    u8 pad25D[0x12];
    u8 f26F;
    u8 pad270[0x45];
    s8 f2B5;
    u8 pad2B6[0x14];
    s8 f2CA;
} Arg0;
typedef struct {
    u8 pad[0x19C22];
    u8 f19C22;
} S_800c76b0_u6;
typedef struct {
    u8 pad[0x19AE6];
    u16 f19AE6;
} S_800c76b0_u15;
typedef struct {
    u8 pad0[1];
    u8 f1;
    u8 pad2[5];
    s8 f7;
    s8 f8;
    u8 pad9[2];
    u8 fB;
    u8 padC[9];
    u8 f15;
} SubWork_u6;
typedef struct {
    u8 pad0[4];
    u8 f4;
    u8 f5;
    s16 f6;
    u8 pad8[0x5E];
    u16 f66;
    u8 pad68[0x142];
    u16 f1AA;
    u8 pad1AC[0x34];
    s16 f1E0;
    u8 pad1E2[6];
    s32 f1E8;
    u8 pad1EC[8];
    u16 f1F4;
    s16 f1F6;
    u8 pad1F8[0x64];
    u8 f25C;
    u8 pad25D[0x57];
    SubWork_u6 sub;
} Work_u6;
typedef struct {
    u8 pad0[4];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f4;
    u8 pad8[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x176];
    u16 f1AA;
    u8 pad1AC[0x3C];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    s16 f1F6;
    u8 pad1F8[0x77];
    u8 f26F;
    u8 pad270[0x4C];
    u8 f2BC;
    u8 pad2BD[2];
    u8 f2BF;
    u8 pad2C0[3];
    u8 f2C3;
    u8 pad2C4[5];
    u8 f2C9;
} Work_u17;
typedef struct {
    u8 pad[0x19D3C];
    Work_u17 *f19D3C;
} S_800c76b0_u17;
typedef struct {
    u8 pad[0x19A3C];
    s32 f19A3C;
} GlobalC76B0_u6;
typedef struct {
    s32 f0;
    u8 pad4[3];
    u8 f7;
    u8 pad8[0x1E5];
    s8 f1ED;
    s8 f1EE;
    s8 f1EF;
    u8 pad1F0[2];
    s16 f1F2;
    u8 pad1F4[0x7B];
    u8 f26F;
} Obj_ovl12_80165234;
typedef struct {
    u8 pad0[5];
    u8 f5;
    u8 pad6;
    u8 f7;
    u8 pad8[0x5E];
    u16 f66;
    u8 pad68[0x178];
    s16 f1E0;
    u8 pad1E2[0x12];
    s16 f1F4;
    u8 pad1F6[0x10];
    s8 f206;
    u8 pad207[0xB8];
    u8 f2BF;
} Obj_ovl12_8016563c;
typedef struct {
    u8 pad0[1];
    u8 f1;
    u8 pad2[8];
    u8 fA;
} Sub2B4_u7;
typedef struct {
    u8 pad0[5];
    s8 f5;
    s16 f6;
    u8 pad8[0x1E0];
    s32 f1E8;
    u8 pad1EC[0x82];
    u8 f26E;
    u8 pad26F[0x45];
    Sub2B4_u7 sub;
    u8 pad2BF[0x4];
    u8 f2C3;
} Obj_ovl12_80165cd8;
typedef struct {
    u8 pad[0x1962];
    u8 f1962;
} S_800e76b0;
typedef struct {
    u8 pad0[4];
    u16 f4;
    u16 f6;
} Sub208;
typedef struct {
    u8 pad0[9];
    u8 f9;
} Sub2B4_u9;
typedef struct {
    u8 pad0[0x207];
    s8 f207;
    Sub208 *f208;
    u8 pad20C[0xA8];
    Sub2B4_u9 sub;
} Obj_ovl12_80166370;
typedef struct {
    u8 pad0[0x19D3C];
    void *unk_19D3C;
} GlobalC76B0_u9;
typedef struct {
    u8 pad0[0x2];
    s16 f02;
    u8 pad4[0x2];
    u8 f06;
    u8 pad7[0x8];
    u8 f0F;
} SubWork_u9;
typedef struct {
    u8 pad0[0x4C];
    s32 f4C;
    u8 pad50[0x128];
} Part_u9;
typedef struct Work_u9 {
    u32 f00;
    u8 pad04[0x2];
    s16 f06;
    u8 f08;
    u8 pad09[0x1F];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x32];
    s16 f66;
    u8 pad68[0x13A];
    u8 f1A2;
    u8 pad1A3[0x3D];
    s16 f1E0;
    u8 pad1E2[0x10];
    s16 f1F2;
    u8 pad1F4[0x40];
    Part_u9 *f234;
    u8 pad238[0x26];
    s16 f25E;
    u8 pad260[0xF];
    u8 f26F;
    u8 pad270[0x44];
    SubWork_u9 sub;
} Work_u9;
typedef struct {
    u8 pad0[0x19A3C];
    u32 f19A3C;
    u8 pad19A40[0x2FC];
    Work_u9 *f19D3C;
} GState_u9;
typedef struct {
    u8 pad[0x19A5C];
    s32 f19A5C;
} GlobalC76B0_u10;
typedef struct {
    u8 pad0[0x2BA];
    u8 f2BA;
    u8 pad2BB[0xD];
    u8 f2C8;
} Obj_ovl12_801668fc;
typedef struct {
    u8 pad0[7];
    u8 f7;
} SubWork_u10;
typedef struct {
    u8 pad0[0x38];
    u8 f38[0x16];
    s16 f4E;
    u8 pad50[2];
    s16 f52;
    u8 pad54[2];
    s16 f56;
    u8 pad58[0x120];
} Part_u10;
typedef struct {
    u8 pad0[0x66];
    s16 f66;
    u8 pad68[0x1CC];
    u8 *f234;
    u8 pad238[0x7C];
    SubWork_u10 sub;
} Work_u10;
typedef struct {
    u8 f0;
    u8 f1;
    u16 f2;
    u16 f4;
} Entry6;
typedef struct {
    s16 x;
    s16 y;
    s16 z;
} SVec;
typedef struct {
    u8 pad[0x19D3C];
    void *f19D3C;
} S_800c76b0_u10;
typedef struct {
    u8 pad[0x19D3C];
    s32 *unk19D3C;
} S_800c76b0_u3;
typedef struct {
    u8 pad0[0x19A78];
    u16 unk19A78;
    u8 pad1[0x19C22 - 0x19A7A];
    u8 unk19C22;
} S_800c76b0_u4;
typedef struct {
    u8 pad[0x19A78];
    u16 unk19A78;
} S_800c76b0_u5;
typedef struct {
    u8 pad0[0x19A5C];
    s32 f19A5C;
    u8 pad1[0x19D3C - 0x19A60];
    s32 *f19D3C;
} S_c76b0_u10;

extern void (*ovl12_D_80166d08[])(Work *, s32, s32);
extern u16 ovl12_D_80166c98[];
extern u16 ovl12_D_80166cb8[];
extern u8 ovl12_D_80166d28[];
extern s32 ovl12_D_80166d34;
extern u8 ovl12_D_80166c80[];
extern ElemD78 ovl12_D_80166d78[];
extern s32 ovl12_D_80166d98;
extern u16 ovl12_D_80166da8[];
extern u8 ovl12_D_80166c90[];
extern s32 ovl12_D_80166db8;
extern s32 ovl12_D_80166dc8;
extern u8 ovl12_D_80166c88[];
extern u8 ovl12_D_80166dd8[];
extern u8 ovl12_D_80166ddc[];
extern s32 ovl12_D_80166de4;
extern s32 ovl12_D_80166df0;
extern s32 ovl12_D_80166e00;
extern s32 ovl12_D_80166e0c[];
extern s32 ovl12_D_80166e58;
extern u16 ovl12_D_80166e6c[];
extern s32 ovl12_D_80166e7c;
extern s32 ovl12_D_80166e8c;
extern void (*ovl12_D_80166ea0[])(void *);
extern void (*ovl12_D_80166eec[])(void *);
extern void (*ovl12_D_80166f38[])(void *);
extern s32 ovl12_D_80166f48;
extern S_800e76b0 D_800e76b0;
extern u8 ovl12_D_80166f50[];
extern s32 ovl12_D_80166f58;
extern s32 ovl12_D_80166f68;
extern u8 ovl12_D_80166f78[];
extern s32 D_800e9028;
extern Entry6 ovl12_D_80166f7c[];

extern void func_8004db5c(Work *);
extern void func_8004dcb8(Work *, s32);
extern void func_800339dc(void *, s32, s32, s32, void *);
extern s32 func_80036ed8();
extern s32 func_80040bb4(s32);
extern void func_800331fc(void *, s32, s32, s32);
extern void func_80052d10(s32, s32, s32, s32);
extern void func_800341dc(Sub208 *, s32);
extern s32 func_800347b0();
extern s32 func_80033024(void *, void *, s32);
extern s32 func_80059e00(s32, s32);
extern s32 func_80080e00(Work_u9 *, s32, s32);
extern void func_80037780(u32, s16, void *, SVec *);
void ovl12_80162f54(void *arg0, s16 arg1, s16 arg2);
s32 ovl12_80163060(s32 arg0, s32 arg1, s32 arg2);
s32 ovl12_8016313c(Work_u3_2 *arg0, s32 arg1, s32 arg2);
void ovl12_801638b4(Work12 *arg0, s32 arg1, s32 arg2);
s32 ovl12_80163c44(s32 arg0, s32 arg1, s32 arg2);
void ovl12_80164140(Work_u5 *arg0, s32 arg1, s32 arg2);
void ovl12_801643d0(void *arg0, s32 arg1, s32 arg2);
void ovl12_80164530(void *arg0, s32 arg1, s32 arg2);
void ovl12_80165300(void *arg0, s32 arg1, s32 arg2);
void ovl12_80165388(void *arg0, s32 arg1, s32 arg2);
void ovl12_80165a5c(void *arg0, s32 arg1);
void ovl12_80165dd4(void *arg0);
void ovl12_80166370(Obj_ovl12_80166370 *arg0);
void ovl12_80166414(void *arg0, s32 arg1, s32 arg2);
s32 ovl12_801664d8(s32 arg0);
void ovl12_80166528(void *arg0, s32 arg1, s32 arg2);
void ovl12_8016655c(void *arg0, s32 arg1, s32 arg2);
void ovl12_80166590(void *arg0, s16 arg1);
s32 ovl12_801665e8(void *arg0);
s32 ovl12_801668fc(Obj_ovl12_801668fc *arg0);
void ovl12_80166980(Work_u10 *arg0, u8 arg1, u8 arg2);
void ovl12_80166ac8(s32 arg0, s32 arg1);
void ovl12_80166b1c(s32 arg0);
void ovl12_80166b60(void *arg0);
void ovl12_80166ba0(s32 arg0);
void *ovl12_80166bd4(void *arg0);

void ovl12_80161cf0(Work *arg0) {
    extern GState D_800c76b0;

    if (D_800c76b0.f19A60 & 0x20000000) {
        return;
    }
    if (arg0->f26F & 0x7F) {
        arg0->f26F--;
    }
    if (arg0->f2CE != 0) {
        arg0->f2CE--;
    }
    ovl12_D_80166d08[arg0->f04](arg0, arg0->f1A4, arg0->f218);
    func_8004db5c(arg0);
    func_8004dcb8(arg0, 0x400);
    if ((arg0->f28 == arg0->f34 && arg0->f30 == arg0->f38) || arg0->f0D != 0xFF) {
        arg0->f2CC++;
    } else {
        arg0->f2CC = 0;
    }
}

void ovl12_80161dd0(Work_u1 *arg0, s32 arg1, s32 arg2) {
    extern s32 D_800e1130;

    extern u32 func_80033604(void);
    extern void func_80089d54(Work_u1 *, s32, s32, s32);
    extern S_c76b0 D_800c76b0;

    u8 *s2 = (u8 *)arg0->f2B4;
    u32 i;
    u32 r;

    arg0->st.w = 0x01000000;
    arg0->f26C = 0;
    arg0->f268 = 0;
    arg0->f264 = 0;
    for (i = 0; i < 12; i++) {
        arg0->f2B4[i] = 0;
    }

    r = func_80033604() & 3;
    arg0->f1F2 = ((D_800c76b0.f19A3C & 0x20) ? ovl12_D_80166cb8[func_80033604() & 0xF] : ovl12_D_80166c98[func_80033604() & 0xF]) + r;

    arg0->f1EF = 0xD;
    arg0->f1EE = 0xD;
    arg0->f1ED = 0xD;
    func_800339dc(arg0->f208, 0, 0x025804B0, 0, &arg0->f28);

    arg0->f284 = 1;
    arg0->f130 = 0x1F4;
    arg0->f132 = 0;
    arg0->f134 = -0x3E8;
    arg0->f156 = 0x258;
    arg0->f13A = 0x3E8;
    arg0->f138 = 0x258;
    arg0->f12C = 0x258;
    arg0->f12E = 0x258;
    arg0->f28A = 0x258;
    arg0->f250 = &D_800e1130;
    arg0->f25C = 0;
    arg0->f25D = 2;

    for (i = 2; i < 4; i++) {
        Part *p = &arg0->f234[i];
        p->f130 = 0;
        p->f132 = 0;
        p->f134 = 0x20;
        p->f136 = 0;
        p->f138 = 0x180;
        p->f13A = 0x80;
    }

    arg0->f1E0 = 0;
    arg0->f1E2 = 0;
    arg0->f1E4 = 0;
    arg0->st.b.f05 = ovl12_D_80166d28[arg0->f1AA & 0x7F];

    switch (arg0->f1AA) {
    case 0:
    case 1:
    case 4:
        arg0->f1E8 = ((func_80033604() & 0x3F) << 16) + 0x01000F00;
        arg0->f00 |= 0x0C000000;
        break;
    case 2:
    case 6:
        arg0->f1E8 = ((func_80033604() & 0xF) << 16) + 0x02000F00;
        arg0->f00 |= 0x0C000000;
        break;
    case 0x2003:
        arg0->f1E8 = 0x06000F00;
        arg0->f00 |= 0x04000000;
        break;
    case 7:
        arg0->f1E8 = ((func_80033604() & 0x1F) << 16) + 0x0B000F00;
        arg0->f206 = (func_80033604() & 3) + 1;
        arg0->f25C &= ~2;
        s2[0x15] = 1;
        arg0->st.b.f07 = 1;
    case 8:
        arg0->f1E8 = 0xF00;
        s2[0x15] = 1;
        arg0->f00 |= 0x08000000;
        break;
    case 9:
        arg0->f1E8 = ((func_80033604() & 0x3F) << 16) + 0x01000F00;
        s2[0x16] = 1;
        arg0->f00 |= 0x0C000000;
        break;
    default:
        arg0->f00 |= 0x0C000000;
        break;
    }

    func_80089d54(arg0, arg1, arg2, 0x100);
    D_800c76b0.f183D8 = (void *)ovl12_80166414;
}

void ovl12_80162140(void *arg0) {
    extern s32 func_80077d18();

    ((s32 (*)()) (&ovl12_D_80166d34)[(*(u8 *)((s8 *)(arg0) + (5)))])();
    if (*(*(s32 **)((s8 *)(arg0) + (0x214))) & 0x40000) {
        func_80077d18(8, arg0);
    }
}

s32 ovl12_801621a0(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80032b5c();
    extern s32 func_80032dbc();
    extern s32 func_800653d0();
    extern s32 func_80065628();

    extern s32 func_80033604();
    extern s32 func_80089d54();

    s32 var_s3;
    u16 temp_v0;
    u8 temp_v1;
    void *temp_s2;

    var_s3 = 0;
    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    temp_s2 = (unsigned char *)(arg0) + 0x2B4;
    switch (temp_v1) {
    case 0:
        (*(s16 *)((s8 *)(arg0) + (0x1E0))) = 0x1E;
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s16 *)((s8 *)(arg0) + (0x1E4))) = 0;
        (*(u8 *)((s8 *)(arg0) + (0x25C))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x25C))) | 2);
        (*(s32 *)(arg0)) = (s32) (((*(s32 *)(arg0)) & 0xEFFFFFFF) | 0x04000000);
        (*(s8 *)((s8 *)(temp_s2) + (1))) = 0;
        (*(s8 *)((s8 *)(temp_s2) + (0x15))) = 0;
        (*(u8 *)((s8 *)(arg0) + (0x26F))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x26F))) & 0x7F);
        break;
    case 1:
        func_80032b5c(arg0, 0);
        if ((*(s32 *)((s8 *)(arg0) + (0x1AC))) & 1) {
            { s32 r = func_80033604(); u8 v = 3; if (!(r & 0x1F)) v = 2; (*(u8 *)((s8 *)(arg0) + (6))) = v; }
            (*(u8 *)((s8 *)(arg0) + (0x2B4))) = func_80065628();
            if ((*(u8 *)((s8 *)(arg0) + (6))) == 2) {
                (*(u16 *)((s8 *)(arg0) + (0x1F6))) = 0x5AU;
                (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0xF00;
            }
        }
        break;
    case 2:
        temp_v0 = (*(u16 *)((s8 *)(arg0) + (0x1F6))) - 1;
        (*(u16 *)((s8 *)(arg0) + (0x1F6))) = temp_v0;
        if ((temp_v0 << 0x10) == 0) {
            (*(u8 *)((s8 *)(arg0) + (6))) = 3U;
            (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x01000F00;
        }
        break;
    case 3:
        var_s3 = func_800653d0(arg0, 0, (*(u8 *)((s8 *)(arg0) + (0x2B4))), 1) & 0xFF;
        func_80032dbc(arg0, (*(s16 *)((s8 *)(arg0) + (0x260))), (*(s16 *)((s8 *)(arg0) + (0x262))), 0x10);
        func_80032b5c(arg0, 0);
        if (!((*(s32 *)((s8 *)(arg0) + (0x1AC))) & 1)) {
            (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        }
        break;
    }
    func_80089d54(arg0, arg1, arg2, 0x100);
    ovl12_801664d8(arg0);
    if (((*(u8 *)((s8 *)(temp_s2) + (7))) == 0) && !(func_80033604() & 0x3F)) {
        (*(u8 *)((s8 *)(temp_s2) + (7))) = ovl12_D_80166c80[func_80033604() & 7];
    }
    ovl12_80166980(arg0, 4, 6);
    return var_s3;
}

void ovl12_801623cc(void *arg0, s32 arg1, s32 arg2) {
    extern S_800c76b0 D_800c76b0;

    s32 temp_a1;

    temp_a1 = ovl12_801621a0(arg0, arg1, arg2);
    if (D_800c76b0.f19C22 == (*(u8 *)((s8 *)(arg0) + (0x1A2)))) {
        if ((*(u32 *)((s8 *)(arg0) + (0x28C)) < 0xFA0U) || (temp_a1 == 1) || (D_800c76b0.f19A78 & 0x20)) {
            (*(s8 *)((s8 *)(arg0) + (5))) = 1;
            (*(s16 *)((s8 *)(arg0) + (6))) = 0;
        } else if (D_800c76b0.f19A7A & 1) {
            (*(s8 *)((s8 *)(arg0) + (5))) = 2;
            (*(s16 *)((s8 *)(arg0) + (6))) = 0;
        }
    }
    ovl12_80166ba0(arg0);
}

void ovl12_80162460(EnemyWork *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80032fac(void *, void *, s16, s16);

    extern void func_80032b5c(void *, s32);
    extern s32 func_80032e74(void *, s16, s16, s32);
    extern u32 func_80033604(void);
    extern void func_800653d0(void *, s32 *, s32, s32);
    extern void func_80089d54(void *, s32, s32, s32);
    extern GState_u1 D_800c76b0;

    s32 sp10[3];
    Target *tgt;

    if (arg0->state.b.f06 == 0) {
        arg0->state.b.f06 = 1;
        arg0->f1E0 = 0x1E;
        arg0->f1E4 = 0;
        arg0->f206 = 0;
        arg0->f2B5 = 0;
        arg0->f2C9 = 0;
        arg0->f25C &= 0xFD;
        arg0->f26F &= 0x7F;
        arg0->f00 = (arg0->f00 & 0xEFFFFFFF) | 0x04000000;
        arg0->f2C4 = ovl12_D_80166d78[func_80033604() & 7].f02;
        arg0->f2C6 = ovl12_D_80166d78[func_80033604() & 7].f02;
    }
    tgt = ovl12_80166bd4(arg0);
    sp10[0] = tgt->f28 + arg0->f2C4;
    sp10[1] = tgt->f2C;
    sp10[2] = tgt->f30 + arg0->f2C6;
    func_800653d0(arg0, sp10, 0, 0);
    arg0->f66 += func_80032e74(arg0, arg0->f260, arg0->f262, 0x10);
    func_80032b5c(arg0, 0);
    if (arg0->f28C < 0xBB8U) {
        arg0->f206++;
        if (D_800c76b0.f19A7A & 4) {
            arg0->f206 += 0x14;
        }
        if (func_80032fac(&arg0->f28, &tgt->f28, arg0->f66, 0x80) == 0 && arg0->f28C >= 0x259U) {
            arg0->f05 = 3;
            arg0->state.half = 0;
        }
    } else {
        if (arg0->f206 != 0) {
            arg0->f206--;
        }
        if (func_80032fac(&arg0->f28, &tgt->f28, arg0->f66, 0x80) == 0 && (D_800c76b0.f19A7A & 4)) {
            arg0->f206 += 0x14;
        }
    }
    if (arg0->f206 >= 0x41 || (D_800c76b0.f19A7A & 1) || (D_800c76b0.f19A78 & 0x20)) {
        arg0->f05 = 2;
        arg0->state.half = 0;
        arg0->f206 = 0;
    }
    func_80089d54(arg0, arg1, arg2, 0x100);
    ovl12_801664d8(arg0);
    if (arg0->f2BB == 0) {
        if (!(func_80033604() & 0x3F)) {
            arg0->f2BB = ovl12_D_80166c80[func_80033604() & 7];
        }
    }
    ovl12_80166980(arg0, 4, 6);
    ovl12_80166b60(arg0);
    ovl12_80166ba0(arg0);
}

void ovl12_80162748(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80089d54();

    ((s32 (*)(void *, s32, s32)) (&ovl12_D_80166d98)[(*(u8 *)((s8 *)(arg0) + (6)))])(arg0, arg1, arg2);
    func_80089d54(arg0, arg1, arg2, 0x100);
    ovl12_801664d8(arg0);
    ovl12_80166b60(arg0);
    ovl12_80166ba0(arg0);
}

void ovl12_801627c8(void *arg0) {
    extern s32 func_80033604();
    extern s32 func_80065628();

    void *temp_s0;

    temp_s0 = (unsigned char *)(arg0) + 0x2B4;
    (*(s8 *)((s8 *)(arg0) + (6))) = 1;
    (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x02000F00;
    (*(s8 *)((s8 *)(temp_s0) + (0x14))) = 0;
    (*(s8 *)((s8 *)(temp_s0) + (1))) = 0;
    (*(s8 *)((s8 *)(temp_s0) + (0x15))) = 0;
    (*(u8 *)((s8 *)(arg0) + (0x26F))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x26F))) & 0x7F);
    (*(u8 *)((s8 *)(arg0) + (0x25C))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x25C))) & 0xFD);
    (*(s32 *)(arg0)) = (s32) (((*(s32 *)(arg0)) & 0xEFFFFFFF) | 0x0C000000);
    (*(u16 *)((s8 *)(temp_s0) + (0xC))) = 0x60U;
    if (func_80036ed8(arg0, 0, 0x20, 0) != 0) {
        (*(u16 *)((s8 *)(temp_s0) + (0xC))) = ovl12_D_80166da8[func_80033604() & 7];
    }
    if ((*(u8 *)((s8 *)(temp_s0) + (0x16))) != 0) {
        (*(s16 *)((s8 *)(arg0) + (6))) = 0x300;
        (*(s8 *)((s8 *)(arg0) + (0x2B4))) = func_80065628();
        (*(s8 *)((s8 *)(temp_s0) + (0x14))) = 1;
        (*(s8 *)((s8 *)(temp_s0) + (0x18))) = 0;
        (*(s16 *)((s8 *)(arg0) + (0x1F6))) = 0;
    }
}

void ovl12_801628bc(void *arg0) {
    extern s32 func_80032b5c();
    extern s32 func_80032e74();
    extern s32 func_800653d0();

    s32 res;
    s32 var_s1;
    u8 *var_s3;
    u8 *p = (u8 *)arg0 + 0x2B4;

    ovl12_80166528(arg0, 0x28, 0xF0);
    var_s1 = 0;
    if (p[5] == 0) {
        var_s3 = ovl12_80166bd4(arg0);
        func_800653d0(arg0, var_s3 + 0x28, 0, 0);
        var_s1 = func_80032e74(arg0, *(s16 *)((u8 *)arg0 + 0x260), *(s16 *)((u8 *)arg0 + 0x262), *(s16 *)(p + 0xC));
        if (p[0x18] >= 0x10 && var_s1 == 0) {
            var_s1 = *(s16 *)(p + 0xC);
        }
        *(u16 *)((u8 *)arg0 + 0x66) += var_s1;
    } else {
        if (--p[5] == 0 || (*(s32 *)((u8 *)arg0 + 0x1AC) & 1)) {
            p[5] = 0;
            p[8] = 0;
        }
    }
    func_80032b5c(arg0, 0);
    ovl12_80166590(arg0, (s16)var_s1);
    res = ovl12_801665e8(arg0);
    if (res != 0) {
        if (res < 0) {
            *(u16 *)(p + 2) += 0xA;
            if (res == -2) {
                *(s8 *)((u8 *)arg0 + 5) = 8;
                *(s16 *)((u8 *)arg0 + 6) = 0;
                return;
            }
            if (res == -4) {
                p[4] = 1;
            }
        } else {
            *(s8 *)((u8 *)arg0 + 5) = 3;
            *(s16 *)((u8 *)arg0 + 6) = 0;
            return;
        }
    }
    if (*(s16 *)(p + 2) >= 0x1C3) {
        if (*(s16 *)(var_s3 + 0x1F2) >= 0x15) {
            *(u16 *)(p + 2) = 0;
        }
        p[4] = 1;
    }
    if (p[4] != 0) {
        p[4] = 0;
        *(s16 *)((u8 *)arg0 + 6) = 0x200;
    }
}

void ovl12_80162a4c(void *arg0) {
    extern s32 func_80032b5c();
    extern s32 func_80032e74();
    extern s32 func_800653d0();

    s16 temp_s0;
    s16 temp_v0;
    s32 var_a0;

    if ((*(u8 *)((s8 *)(arg0) + (7))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
        (*(s16 *)((s8 *)(arg0) + (0x1F4))) = 0;
    }
    func_800653d0(arg0, (u8 *)ovl12_80166bd4(arg0) + 0x28, 0, 0);
    temp_s0 = func_80032e74(arg0, (*(s16 *)((s8 *)(arg0) + (0x260))), (*(s16 *)((s8 *)(arg0) + (0x262))), 0x60);
    func_80032b5c(arg0, -(*(s16 *)((s8 *)(arg0) + (0x1F4))));
    ovl12_80166590(arg0, temp_s0);
    if ((*(u8 *)((s8 *)(arg0) + (7))) == 1) {
        ovl12_8016655c(arg0, 6, 0xA);
        if ((*(s16 *)((s8 *)(arg0) + (0x1E0))) < 0xB) {
            (*(u8 *)((s8 *)(arg0) + (7))) = (u8) ((*(u8 *)((s8 *)(arg0) + (7))) + 1);
        }
    } else {
        ovl12_80166528(arg0, 6, 0xF0);
    }
    temp_v0 = (u16) (*(s16 *)((s8 *)(arg0) + (0x1F4))) + temp_s0;
    var_a0 = temp_v0;
    (*(u16 *)((s8 *)(arg0) + (0x66))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x66))) + temp_s0);
    (*(s16 *)((s8 *)(arg0) + (0x1F4))) = temp_v0;
    if (var_a0 < 0) {
        var_a0 = -var_a0;
    }
    if ((var_a0 >= 0x800) || !(temp_s0 & 0xFFFF)) {
        (*(s8 *)((s8 *)(arg0) + (6))) = 1;
    }
}

void ovl12_80162b68(EnemyWork_u6 *arg0) {
    extern Target_u6 D_800e1130;

    extern void func_80032b5c(EnemyWork_u6 *, s32);
    extern s32 func_80032e74(EnemyWork_u6 *, s32, s32, s32);
    extern u32 func_80033604(void);
    extern s32 func_800653d0(EnemyWork_u6 *, s32, s32, s32);
    extern u8 func_80065628(void);
    extern GState_u6 D_800c76b0;

    SubWork *sub;
    Target_u6 *tgt;
    s32 res;
    s32 turn;
    s32 turn2;
    s32 dx;
    s32 dz;

    sub = &arg0->sub;
    if (*((u8 *)arg0 + 0x2C3) != 0) {
        tgt = D_800c76b0.f19D3C;
    } else {
        tgt = &D_800e1130;
    }
    if (sub->f17 != 0) {
        sub->f17--;
    }
    ovl12_80166528(arg0, 0x28, 0xF0);
    res = func_800653d0(arg0, 0, sub->f00, 1) & 0xFF;
    turn = func_80032e74(arg0, arg0->f260, arg0->f262, 0x40);
    turn2 = func_80032e74(arg0, tgt->f28, tgt->f2C, 0x80);
    if (arg0->f1F6 != 0) {
        turn = arg0->f206;
        arg0->f1F6--;
    } else if (arg0->f2CC >= 0x10) {
        arg0->f1F6 = 0x1E;
        if (turn != 0) {
            arg0->f206 = -turn;
        } else {
            arg0->f206 = -(turn2 >> 1);
        }
    }
    arg0->f66 += turn;
    func_80032b5c(arg0, 0);
    ovl12_80166590(arg0, turn);
    if (arg0->state.b.f07 == 0 ||
        (res == 1 && (dx = arg0->f28 - arg0->f260, dz = arg0->f30 - arg0->f262,
                      func_80040bb4(dx * dx + dz * dz) < 1000))) {
        arg0->state.b.f07 = 1;
        res = sub->f00;
        sub->f00 = func_80065628();
        if (res == sub->f00) {
            sub->f00 = res + 1;
        }
        sub->f00 = (s32)sub->f00 % *D_800c76b0.f1827C->f38;
    }
    if (sub->f17 == 0 && (ovl12_801665e8(arg0) != 0 || turn2 == 0)) {
        arg0->f05 = 3;
        arg0->state.half = 0;
        sub->f17 = ovl12_D_80166c90[func_80033604() & 7] + 0x1E;
    }
}

void ovl12_80162dd4(void *arg0) {

    ((s32 (*)()) (&ovl12_D_80166db8)[(*(u8 *)((s8 *)(arg0) + (6)))])();
    ovl12_801664d8(arg0);
    ovl12_80166980(arg0, 4, 0);
}

void ovl12_80162e2c(void *arg0, s32 arg1, s32 arg2) {
    extern void func_80077d18();

    extern void func_80032b5c();
    extern s32 func_80089d54();
    extern GlobalC76B0 D_800c76b0;

    if (*(u8 *)((u8 *)arg0 + 7) == 0) {
        *(u8 *)((u8 *)arg0 + 7) = 1;
        ovl12_80162f54(arg0, 0x41, -0x118);
        *(u8 *)((u8 *)arg0 + 0x25C) |= 2;
        if (*(u8 *)((u8 *)arg0 + 0x1E8) == 12) {
            *(u16 *)((u8 *)arg0 + 0x66) -= 0x20;
        } else if (*(u8 *)((u8 *)arg0 + 0x1E8) == 13) {
            *(u16 *)((u8 *)arg0 + 0x66) += 0x20;
        }
    }
    func_80032b5c(arg0, 0);
    func_80089d54(arg0, arg1, arg2, 0x200);
    if (--(*(s16 *)((u8 *)arg0 + 0x1F4)) == 0) {
        *(s16 *)((u8 *)arg0 + 6) = 0x100;
        *(s16 *)((u8 *)arg0 + 0x1E0) = 0x118;
        *(s8 *)((u8 *)arg0 + 0x2B5) = 1;
        *(s8 *)((u8 *)arg0 + 0x2BE) = 1;
        *(s32 *)arg0 = (*(s32 *)arg0 | 0x10000000) & 0xFBFFFFFF;
        func_80077d18(3, arg0);
        D_800c76b0.f_19A78 |= 0x20;
    }
}

void ovl12_80162f54(void *arg0, s16 arg1, s16 arg2) {
    (*(s16 *)((s8 *)(arg0) + (0x1F4))) = 8;
    (*(s16 *)((s8 *)(arg0) + (0x1E0))) = arg1;
    (*(s16 *)((s8 *)(arg0) + (0x1E2))) = arg2;
    (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x14000700;
    (*(s8 *)((s8 *)(arg0) + (0x2BA))) = 0;
    (*(s8 *)((s8 *)(arg0) + (0x2BB))) = 0;
    (*(s32 *)(arg0)) = (s32) (((*(s32 *)(arg0)) & 0xEFFFFFFF) | 0x04000000);
}

void ovl12_80162f98(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80052bd0();
    extern s32 func_80052c6c();

    extern s32 func_80089d54();

    s32 temp_v0;
    void *temp_s0;

    temp_s0 = (unsigned char *)(arg0) + 0x2B4;
    temp_v0 = ovl12_80163060(arg0, arg1, arg2);
    if (temp_v0 > 0) {
        func_80052bd0(5, 0);
        func_80052c6c(5, 0xC8, 0);
        return;
    }
    if (temp_v0 < 0) {
        if ((*(u8 *)((s8 *)(temp_s0) + (6))) == 2) {
            (*(s8 *)((s8 *)(arg0) + (5))) = 7;
            (*(s16 *)((s8 *)(arg0) + (6))) = 0;
            return;
        }
        (*(s16 *)((s8 *)(arg0) + (6))) = 0x200;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x15000F00;
        func_80089d54(arg0, arg1, arg2, 0x100);
        (*(s8 *)((s8 *)(temp_s0) + (0xA))) = 0;
        (*(u16 *)((s8 *)(temp_s0) + (2))) = (u16) ((*(u16 *)((s8 *)(temp_s0) + (2))) + 0x14);
    }
}

s32 ovl12_80163060(s32 arg0, s32 arg1, s32 arg2) {
    extern s32 func_80032bd8();
    extern s32 func_80089d54();

    s32 var_s1;

    func_80032bd8(arg0, 0, 0);
    (*(u16 *)((s8 *)(arg0) + (0x1E2))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x1E2))) + 0x28);
    var_s1 = ovl12_801668fc(arg0) == 1;
    if (((s16) (*(u16 *)((s8 *)(arg0) + (0x1E2))) >= 0) && (var_s1 == 0)) {
        var_s1 = -1;
    } else if ((*(u8 *)((s8 *)(arg0) + (0x1E9))) != 0) {
        func_80089d54(arg0, arg1, arg2, 0x200);
    }
    return var_s1;
}

void ovl12_80163100(void *arg0, s32 arg1, s32 arg2) {
    if (ovl12_8016313c(arg0, arg1, arg2) != 0) {
        (*(s8 *)((s8 *)(arg0) + (5))) = 2;
        (*(s16 *)((s8 *)(arg0) + (6))) = 0;
        (*(s8 *)((s8 *)(arg0) + (0x2B9))) = 0;
        (*(s8 *)((s8 *)(arg0) + (0x2BA))) = 0;
    }
}

s32 ovl12_8016313c(Work_u3_2 *arg0, s32 arg1, s32 arg2) {
    extern void func_80032b5c(void *, s32);
    extern void func_80032bd8(void *, s32, s32);
    extern void func_80077d18(s32, void *);
    extern s32 func_80089d54(void *, s32, s32, s32);

    if (arg0->f7 == 0) {
        func_80032bd8(arg0, 0, 0);
        arg0->f1E2 += 0x28;
        if (arg0->f2C >= arg0->f25E) {
            arg0->f7 = 1;
            arg0->f2B5 = 0;
            arg0->f2C = arg0->f25E;
            arg0->f0 = (arg0->f0 & ~0x10000000) | 0x04000000;
            func_80077d18(10, arg0);
        }
        if (arg0->f1E9 != 8) {
            func_80089d54(arg0, arg1, arg2, 0x100);
            return 0;
        }
    } else {
        func_80032b5c(arg0, 0);
        ovl12_8016655c(arg0, 0x40, 0xF0);
        if (func_80089d54(arg0, arg1, arg2, 0x100)) {
            return 1;
        }
    }
    return 0;
}

void ovl12_80163248(Work_u1_u3 *arg0, s32 arg1, s32 arg2) {
    extern void func_80032bd8(Work_u1_u3 *, s32, s32);
    extern u32 func_80033604(void);
    extern void func_80077d18(s32, Work_u1_u3 *);
    extern s32 func_80089d54(Work_u1_u3 *, s32, s32, s32);

    Sub2B4 *sub = &arg0->f2B4;

    switch (arg0->f06.b.f07) {
    case 0:
        arg0->f06.b.f07 = 1;
        arg0->f1E8.w = 0x16000F00;
        arg0->f1F4 = 0;
        arg0->f1E0 >>= 2;
        sub->f06 = 0;
        sub->f07 = 4;
    case 1:
        func_80032bd8(arg0, 0x800, 0);
        arg0->f1E2 += 0x28;
        if (arg0->f2C >= arg0->f25E) {
            arg0->f06.b.f07 = 2;
            arg0->f2B4.f01 = 0;
            arg0->f2C = arg0->f25E;
            arg0->f00 = (arg0->f00 & ~0x10000000) | 0x04000000;
            func_80077d18(0xA, arg0);
        }
        if (arg0->f1E8.b.b1 < 0x11) {
            func_80089d54(arg0, arg1, arg2, 0x100);
        } else {
            arg0->f1E0 = 0;
        }
        break;
    case 2:
        if (func_80089d54(arg0, arg1, arg2, 0x100) != 0) {
            arg0->f05 = 2;
            arg0->f06.h = 0;
            sub->f05 = ovl12_D_80166c80[func_80033604() & 7];
        }
        break;
    }
    if (arg0->f1F4 < 0x800) {
        arg0->f66 += 0x80;
        arg0->f1F4 += 0x80;
    }
}

void ovl12_801633f4(void *arg0) {
    ((s32 (*)()) (&ovl12_D_80166dc8)[(*(u8 *)((s8 *)(arg0) + (6)))])();
}

void ovl12_80163428(Work_u3 *arg0, s32 arg1, s32 arg2) {
    extern u32 func_80033604(void);
    extern s32 func_80089d54(void *, s32, s32, s32);
    extern GlobalC76B0_u3 D_800c76b0;
    extern Work_u3 D_800e1130;

    Work_u3 *p;
    u32 dist;

    if (arg0->f2C3 != 0) {
        p = D_800c76b0.f19D3C;
    } else {
        p = &D_800e1130;
    }
    dist = 3500;
    if ((p->f4 & 0xFFFF0000) == 0x01020000) {
        dist = 5000;
    }
    if (arg0->f28C <= dist) {
        *((s8 *)arg0 + 6) = 2;
        arg0->f1E8 = 0x08000F00;
    } else if ((D_800c76b0.f19A7A & 1) || (D_800c76b0.f19A78 & 0x20)) {
        if (!(D_800c76b0.f19A78 & 0x80)) {
            *((s8 *)arg0 + 6) = 2;
            arg0->f1E8 = 0x08000F00;
            D_800c76b0.f19A78 |= 0x80;
        } else {
            arg0->f1F4 = ovl12_D_80166c90[func_80033604() & 7];
            *((s8 *)arg0 + 6) = 1;
        }
    }
    func_80089d54(arg0, arg1, arg2, 0x100);
}

s32 ovl12_80163570(s32 arg0, s32 arg1, s32 arg2) {
    extern s32 func_80089d54();

    u16 temp_v0;

    temp_v0 = (*(u16 *)((s8 *)(arg0) + (0x1F4))) - 1;
    (*(u16 *)((s8 *)(arg0) + (0x1F4))) = temp_v0;
    if ((temp_v0 << 0x10) == 0) {
        (*(s8 *)((s8 *)(arg0) + (6))) = 2;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x08000F00;
    }
    return func_80089d54(arg0, arg1, arg2, 0x100);
}

void ovl12_801635b4(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80089d54();

    if (func_80089d54(arg0, arg1, arg2, 0x100) != 0) {
        (*(s16 *)((s8 *)(arg0) + (6))) = 0x300;
        (*(s32 *)(arg0)) = (s32) ((*(s32 *)(arg0)) | 0x08000000);
        (*(u16 *)((s8 *)(arg0) + (0x1AA))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0xDFFF);
    }
}

void ovl12_80163604(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80033604();
    extern s32 func_80089d54();

    u16 temp_v0;

    if ((*(u8 *)((s8 *)(arg0) + (7))) == 0) {
        s32 idx;
        s32 r;
        (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
        idx = func_80033604();
        r = ovl12_D_80166c88[idx & 7];
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x1F00;
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = r;
    }
    temp_v0 = (*(u16 *)((s8 *)(arg0) + (0x1F4))) - 1;
    (*(u16 *)((s8 *)(arg0) + (0x1F4))) = temp_v0;
    if ((temp_v0 << 0x10) == 0) {
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x01000F00;
        (*(s8 *)((s8 *)(arg0) + (5))) = 1;
        (*(s16 *)((s8 *)(arg0) + (6))) = 0;
    }
    func_80089d54(arg0, arg1, arg2, 0x80);
    ovl12_801664d8(arg0);
}

void ovl12_801636b8(s32 arg0, s32 arg1, s32 arg2) {
    extern f32 func_80077d18();
    extern s32 func_80089d54();

    u8 temp_v0;

    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x03000300;
        (*(s8 *)((s8 *)(arg0) + (0x2BB))) = 0x20;
        (*(u8 *)((s8 *)(arg0) + (0x25C))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x25C))) & 0xFD);
    }
    if (func_80089d54(arg0, arg1, arg2, 0x400) != 0) {
        temp_v0 = (*(u8 *)((s8 *)(arg0) + (0x1E8)));
        if (temp_v0 != 4) {
            (*(s32 *)((s8 *)(arg0) + (0x1E8))) = (s32) (((temp_v0 + 1) << 0x18) + 0x300);
            if ((*(u8 *)((s8 *)(arg0) + (0x1E8))) == 4) {
                func_80077d18(4, arg0);
            }
        } else {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x01020000;
        }
    }
    ovl12_801664d8(arg0);
    ovl12_80166980(arg0, 4, 6);
}

void ovl12_80163770(void *arg0, s32 arg1, s32 arg2) {
    extern void func_80032dbc();

    extern void func_80032b5c();
    extern s32 func_80089d54();
    extern GlobalC76B0_u8 D_800c76b0;
    extern s32 D_800e1130;

    void *target;
    u8 tmp;

    if (*(u8 *)((u8 *)arg0 + 0x2C3) != 0) {
        target = D_800c76b0.f_19D3C;
    } else {
        target = &D_800e1130;
    }
    if (*(u8 *)((u8 *)arg0 + 6) == 0) {
        *(u8 *)((u8 *)arg0 + 6) = 1;
        *(s16 *)((u8 *)arg0 + 0x1E0) = 0x32;
        *(s32 *)((u8 *)arg0 + 0x1E8) = 0x09000300;
        *(u8 *)((u8 *)arg0 + 0x25C) &= ~2;
    }
    tmp = *(u8 *)((u8 *)arg0 + 0x1E9);
    if (tmp < 0xF) {
        if (tmp >= 8) {
            ovl12_8016655c(arg0, 0x20, 0x1E);
        }
        func_80032b5c(arg0, 0x800);
        func_80032dbc(arg0, *(s32 *)((u8 *)target + 0x28), *(s32 *)((u8 *)target + 0x30), 0x40);
    }
    if (func_80089d54(arg0, arg1, arg2, 0x400) != 0) {
        *(s32 *)((u8 *)arg0 + 4) = 0x01020000;
    }
    ovl12_801664d8(arg0);
}

void ovl12_8016387c(void *arg0, s32 arg1, s32 arg2) {
    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        ovl12_801638b4(arg0, arg1, arg2);
        return;
    }
    ovl12_80163c44(arg0, arg1, arg2);
}

void ovl12_801638b4(Work12 *arg0, s32 arg1, s32 arg2) {
    extern void func_80032bd8(void *, s32, s32);
    extern void func_8003331c(void *, s32, s32, s32);
    extern void func_80052bd0(s32, s32);
    extern void func_80052c6c(s32, s32, s32);

    extern s32 func_800334c8(void *, s32, s32, s32);
    extern void func_80033648(void *);
    extern s32 func_80089d54(void *, s32, s32, s32);
    extern GameState D_800c76b0;

    PlayerWork *pl = &D_800c76b0.s18000.pl;
    Sub2B4_u4 *sub = &arg0->f2B4;
    u32 i;
    Part12 *p;

    if (arg0->f07 == 0) {
        arg0->f07 = 1;
        sub->f08 = 0;
        arg0->f1E0 = 0;
        arg0->f206 = 0xC;
        arg0->f1E8 = 0x17001F00;
        func_80089d54(arg0, arg1, arg2, 0x80);
        sub->f07 = 0;
        pl->f250 = arg0;
        func_800331fc(pl, arg1, arg2, 0);
        pl->f224 = arg0->f224;
        pl->f228 = arg0->f228;
        pl->f26F |= 0x80;
        pl->f66 = arg0->f66 + 0x800;
        pl->f04 = 0x06000000;
        func_80052d10(0x1E, 0x32, 0x96, 0);
        func_80052c6c(8, 0xFA, 0x1E);
        func_80052bd0(5, 0x32);
        func_80052c6c(0x3C, 0x78, 0x32);
        func_80052bd0(5, 0x46);
        func_80052bd0(5, 0x55);
        func_80052bd0(0x14, 0x64);
        func_80052d10(8, 0x64, 0xFA, 0x71);
        func_80052d10(0x3C, 0xFA, 0, 0x79);
    } else {
        func_800331fc(pl, arg1, arg2, 0);
        func_8003331c(arg0, arg1, arg2, 0);
        if (func_80089d54(arg0, arg1, arg2, 0x80) != 0) {
            ((Work12Alt *)arg0)->f06_16 = 0x100;
            arg0->f1E8 = 0x18001F00;
            func_800334c8(arg0, arg1, arg2, 0);
            func_80089d54(arg0, arg1, arg2, 0x80);
            ((Work12Alt *)arg0)->f2BB = 0;
            return;
        }
        if (((Work12Alt *)arg0)->f1E9 == 0x62) {
            sub->f07 = 0x12;
            p = &arg0->f234[4];
            p->flags |= 0x80;
            p->f130 = 0x60;
            p->f134 = 0x101010;
        }
        if (((Work12Alt *)arg0)->f1E9 == 0x66) {
            for (i = 0; i < 4; i++) {
                p = &D_800c76b0.s18000.pl.f234[ovl12_D_80166dd8[i]];
                p->f130 = 0x60;
                p->f134 = 0x101010;
                p->flags |= 0x80;
            }
        }
    }
    if (arg0->f206 == 0 || (pl->f08 & 1)) {
        if (sub->f08 == 0) {
            sub->f08 = 1;
            D_800c76b0.s18000.f1A3C |= 0x04000100;
            D_800c76b0.s18000.f1A78 |= 0x40;
        }
        func_80032bd8(arg0, 0, 0);
        arg0->f1E2 += 0x28;
        if (arg0->f2C >= arg0->f25E) {
            arg0->f2C = arg0->f25E;
            arg0->f1E2 = 0;
            ((Work12Alt *)arg0)->f2B5 = 0;
        }
        if (pl->f08 & 1) {
            arg0->f206--;
        }
    } else {
        arg0->f206--;
    }
    ovl12_80166980(arg0, 4, 0);
    ovl12_80166980(arg0, 8, 4);
    ovl12_80166980(arg0, 8, 4);
    func_80033648(arg0);
}

s32 ovl12_80163c44(s32 arg0, s32 arg1, s32 arg2) {
    extern s32 func_80032b5c();

    extern s32 func_800334c8();
    extern s32 func_80033648();
    extern s32 func_80089d54();

    s32 temp_s0;
    u16 temp_v0;

    if ((*(u8 *)((s8 *)(arg0) + (7))) == 0) {
        func_800334c8(arg0, arg1, arg2, 0);
        temp_s0 = func_80089d54(arg0, arg1, arg2, 0x80);
        func_80032b5c(arg0, 0);
        if (temp_s0 != 0) {
            (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
            (*(u16 *)((s8 *)(arg0) + (0x1F4))) = 2U;
            (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x19001F00;
            func_800334c8(arg0, arg1, arg2, 0);
            func_80089d54(arg0, arg1, arg2, 0x80);
        }
    } else {
        func_800334c8(arg0, arg1, arg2, 0);
        if (func_80089d54(arg0, arg1, arg2, 0x80) != 0) {
            temp_v0 = (*(u16 *)((s8 *)(arg0) + (0x1F4))) - 1;
            (*(u16 *)((s8 *)(arg0) + (0x1F4))) = temp_v0;
            if ((temp_v0 << 0x10) == 0) {
                (*(s8 *)((s8 *)(arg0) + (5))) = 0xC;
                (*(s16 *)((s8 *)(arg0) + (6))) = 0;
            }
        }
    }
    return func_80033648(arg0);
}

void ovl12_80163d60(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80032b5c();
    extern s32 func_80032e74();
    extern s32 func_80033604(void);
    extern s32 func_800653d0();
    extern s32 func_80065628();

    extern s32 func_80089d54();

    s16 temp_v0;
    u16 temp_v0_2;
    void *temp_s1;

    temp_s1 = (unsigned char *)(arg0) + 0x2B4;
    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(u8 *)((s8 *)(arg0) + (0x2B4))) = func_80065628();
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = (u16) (ovl12_D_80166c88[func_80033604() & 7] + 0x1E);
        (*(u16 *)((s8 *)(temp_s1) + (2))) = (u16) ((*(u16 *)((s8 *)(temp_s1) + (2))) + 0x12C);
    }
    ovl12_80166bd4(arg0);
    func_800653d0(arg0, 0, (*(u8 *)((s8 *)(arg0) + (0x2B4))), 1);
    temp_v0 = func_80032e74(arg0, (*(s16 *)((s8 *)(arg0) + (0x260))), (*(s16 *)((s8 *)(arg0) + (0x262))), (*(s16 *)((s8 *)(temp_s1) + (0xC))));
    (*(u16 *)((s8 *)(arg0) + (0x66))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x66))) + temp_v0);
    func_80032b5c(arg0, 0);
    temp_v0_2 = (*(u16 *)((s8 *)(arg0) + (0x1F4))) - 1;
    (*(u16 *)((s8 *)(arg0) + (0x1F4))) = temp_v0_2;
    if ((temp_v0_2 << 0x10) == 0) {
        (*(s8 *)((s8 *)(arg0) + (5))) = 2;
        (*(u16 *)((s8 *)(arg0) + (6))) = 0;
        (*(s8 *)((s8 *)(temp_s1) + (5))) = 0;
    }
    ovl12_80166590(arg0, temp_v0);
    func_80089d54(arg0, arg1, arg2, 0x100);
    ovl12_801664d8(arg0);
    ovl12_80166b60(arg0);
}

s32 ovl12_80163e94(s32 arg0, s32 arg1, s32 arg2) {
    extern s32 func_80089d54();

    u16 temp_v0;

    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = 0x3CU;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0xF00;
    }
    temp_v0 = (*(u16 *)((s8 *)(arg0) + (0x1F4))) - 1;
    (*(u16 *)((s8 *)(arg0) + (0x1F4))) = temp_v0;
    if ((temp_v0 << 0x10) == 0) {
        (*(s8 *)((s8 *)(arg0) + (5))) = 0;
        (*(s16 *)((s8 *)(arg0) + (6))) = 0;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x01000F00;
    }
    func_80089d54(arg0, arg1, arg2, 0x100);
    return ovl12_801664d8(arg0);
}

void ovl12_80163f10(void *arg0, s32 arg1, s32 arg2) {
    extern S_800c76b0 D_800c76b0;

    ovl12_801621a0(arg0, arg1, arg2);
    if ((D_800c76b0.f19C22 == (*(u8 *)((s8 *)(arg0) + (0x1A2)))) && (((u32) (*(u32 *)((s8 *)(arg0) + (0x28C))) < 0xFA0U) || (D_800c76b0.f19A78 & 0x20) || (D_800c76b0.f19A7A & 1))) {
        (*(s8 *)((s8 *)(arg0) + (5))) = 2;
        (*(s16 *)((s8 *)(arg0) + (6))) = 0;
    }
}

void ovl12_80163f90(void *arg0, s32 arg1, s32 arg2) {
    extern s32 D_800e1130;
    extern s32 func_80032b5c();
    extern s32 func_80033604(void);
    extern s32 func_800653d0();
    extern s32 func_80032dbc();
    extern s32 func_80032fac();

    extern s32 func_80089d54();
    extern GlobalC76B0_u4 D_800c76b0;

    void *s0;

    s0 = D_800c76b0.unk_19D3C;
    if (!(D_800c76b0.unk_19A5C & 0x10000000) || *(s16 *)((s8 *)s0 + 0x1F2) != 0) {
        s0 = &D_800e1130;
    }
    switch (*(u8 *)((s8 *)arg0 + 6)) {
    case 0:
        *(u8 *)((s8 *)arg0 + 6) = 1;
        *(s16 *)((s8 *)arg0 + 0x1E0) = 0x1E;
        *(s16 *)((s8 *)arg0 + 0x1E4) = 0;
        *(s8 *)((s8 *)arg0 + 0x2B5) = 0;
        *(s8 *)((s8 *)arg0 + 0x2C9) = 0;
        *(u8 *)((s8 *)arg0 + 0x25C) &= 0xFD;
        *(s32 *)((s8 *)arg0 + 0x1E8) = ((func_80033604() & 0x3F) << 0x10) + 0x01000F00;
    case 1:
        func_800653d0(arg0, (s8 *)s0 + 0x28, 0, 0);
        func_80032dbc(arg0, *(s16 *)((s8 *)arg0 + 0x260), *(s16 *)((s8 *)arg0 + 0x262), 0x10);
        func_80032b5c(arg0, 0);
        if ((func_80032fac((s8 *)arg0 + 0x28, (s8 *)s0 + 0x28, *(s16 *)((s8 *)arg0 + 0x66), 0x100) == 0 && *(u32 *)((s8 *)arg0 + 0x28C) < 0x9C4U) || *(u8 *)((s8 *)arg0 + 0xD) != 0xFF) {
            *(u8 *)((s8 *)arg0 + 6) = 2;
            *(s32 *)((s8 *)arg0 + 0x1E8) = 0xF00;
        }
        break;
    case 2:
        break;
    }
    func_80089d54(arg0, arg1, arg2, 0x100);
    ovl12_801664d8(arg0);
}

void ovl12_80164108(void *arg0, s32 arg1, s32 arg2) {
    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        ovl12_80164140(arg0, arg1, arg2);
        return;
    }
    ovl12_80163604(arg0, arg1, arg2);
}

void ovl12_80164140(Work_u5 *arg0, s32 arg1, s32 arg2) {
    extern GState_u5 D_800c76b0;
    extern Player D_800e1130;
    extern void func_80032b5c(Work_u5 *, s32);
    extern void func_800334c8(Work_u5 *, s32, s32, s32);
    extern u32 func_80033604(void);
    extern void func_80033648(Work_u5 *);
    extern void func_80089d54(Work_u5 *, s32, s32, s32);

    Player *pl = &D_800e1130;
    s32 flags;
    u32 dist;

    switch (arg0->f06.b.b1) {
    case 0:
        arg0->f06.b.b1 = 1;
        arg0->f2B5 = 0;
        arg0->f2C9 = 0;
        arg0->f1E8 = ((func_80033604() & 0x3F) << 16) + 0x0E001F00;
        func_800334c8(arg0, arg1, arg2, 0);
        func_80089d54(arg0, arg1, arg2, 0x80);
        break;
    case 1:
        if (D_800c76b0.f19C72 >= 0) {
            dist = 0xDAC;
            if ((pl->f04 & 0xFFFF0000) == 0x01020000) {
                dist = 0x1388;
            }
            if (arg0->f28C > dist) {
                if (D_800c76b0.f19A7A & 1) {
                    if (!(D_800c76b0.f19A78 & 0x80)) {
                        arg0->f06.s = 0x100;
                        D_800c76b0.f19A78 |= 0x80;
                    } else {
                        arg0->f06.b.b1 = 2;
                        arg0->f1F4 = ovl12_D_80166c90[func_80033604() & 7];
                    }
                }
            } else {
                arg0->f06.s = 0x100;
            }
        }
        break;
    case 2:
        if (--arg0->f1F4 == 0) {
            arg0->f06.s = 0x100;
        }
        break;
    }
    flags = *arg0->f214;
    if (flags & 0x30000) {
        arg0->f2BB = 1;
        ovl12_80166980(arg0, 4, 0);
        if ((flags & 0x20000) && !(func_80033604() & 3)) {
            arg0->f2BB = 1;
            ovl12_80166980(arg0, 4, (func_80033604() & 1) + 1);
        }
    }
    func_80033648(arg0);
    func_800334c8(arg0, arg1, arg2, 0);
    func_80089d54(arg0, arg1, arg2, 0x80);
    func_80032b5c(arg0, 0);
}

void ovl12_80164384(void *arg0, s32 arg1, s32 arg2) {
    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        ovl12_801643d0(arg0, arg1, arg2);
    } else {
        ovl12_80164530(arg0, arg1, arg2);
    }
    ovl12_801664d8(arg0);
}

void ovl12_801643d0(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_800334c8();
    extern s32 func_80033648();

    extern s32 func_80032b5c();
    extern s32 func_80033604();
    extern s32 func_80089d54();

    u8 temp_v0;
    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (7)));
    switch (temp_v1) {                              
    case 0:
        (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
        (*(u8 *)((s8 *)(arg0) + (0x25C))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x25C))) & 0xFD);
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = (s32) ((ovl12_D_80166ddc[func_80033604() & 7] << 0x18) + 0xF00);
        func_800334c8(arg0, arg1, arg2, 0);
        func_80089d54(arg0, arg1, arg2, 0x100);
        (*(u8 *)((s8 *)(arg0) + (0x206))) = (u8) ((func_80033604() & 3) + 1);
        
    case 1:
        func_800334c8(arg0, arg1, arg2, 0);
        if (func_80089d54(arg0, arg1, arg2, 0x100) != 0) {
            temp_v0 = (*(u8 *)((s8 *)(arg0) + (0x206))) - 1;
            (*(u8 *)((s8 *)(arg0) + (0x206))) = temp_v0;
            if ((temp_v0 << 0x18) == 0) {
                (*(s16 *)((s8 *)(arg0) + (6))) = 0x100;
            } else {
                (*(s32 *)((s8 *)(arg0) + (0x1E8))) = (s32) ((ovl12_D_80166ddc[func_80033604() & 7] << 0x18) + 0xF00);
            }
        }
        if ((*(u8 *)((s8 *)(arg0) + (0x1E8))) == 0xB) {
            func_80032b5c(arg0, 0);
        }
        break;
    }
    func_80033648(arg0);
}

void ovl12_80164530(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80032b5c();
    extern s32 func_80033604();
    extern s32 func_80089d54();

    u16 temp_v0;
    u16 temp_v1_2;
    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (7)));
    switch (temp_v1) {
    case 0:
        (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
        (*(s16 *)((s8 *)(arg0) + (0x1E0))) = 0xF0;
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = ovl12_D_80166c88[func_80033604() & 7];
        {
            s32 r = func_80033604();
            s16 v = -0x7F;
            if (r & 1) {
                v = 0x7F;
            }
            (*(s16 *)((s8 *)(arg0) + (0x1F6))) = v;
        }
        if (func_80033604() & 1) {
            (*(u16 *)((s8 *)(arg0) + (0x1F6))) = (u16) -(s32) (*(u16 *)((s8 *)(arg0) + (0x1F6)));
        }
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x02000F00;

    case 1:
        (*(u16 *)((s8 *)(arg0) + (0x66))) += (*(u16 *)((s8 *)(arg0) + (0x1F6)));
        temp_v1_2 = (*(u16 *)((s8 *)(arg0) + (0x1F4))) - 1;
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = temp_v1_2;
        if ((temp_v1_2 << 0x10) == 0) {
            (*(u8 *)((s8 *)(arg0) + (7))) = 2U;
        }
        break;
    case 2:
        temp_v0 = ((*(u16 *)((s8 *)(arg0) + (0x66))) + (*(u16 *)((s8 *)(arg0) + (0x1F6)))) & 0xFFF;
        (*(u16 *)((s8 *)(arg0) + (0x66))) = temp_v0;
        if ((u32) (temp_v0 - 0x780) < 0x101U) {
            if ((0x1B68 >> (func_80033604() & 0xF)) & 1) {
                (*(s8 *)((s8 *)(arg0) + (5))) = 0xF;
                (*(s16 *)((s8 *)(arg0) + (6))) = 1;
            } else {
                (*(u8 *)((s8 *)(arg0) + (7))) = 3U;
                (*(u16 *)((s8 *)(arg0) + (0x1F6))) = 0U;
            }
        }
        break;
    case 3:
        if ((*(s32 *)((s8 *)(arg0) + (0x1AC))) & 1) {
            (*(s16 *)((s8 *)(arg0) + (6))) = 0;
        }
        break;
    }
    func_80032b5c(arg0, 0);
    ovl12_80166590(arg0, (s16) (*(u16 *)((s8 *)(arg0) + (0x1F6))));
    func_80089d54(arg0, arg1, arg2, 0x100);
}

void ovl12_801646e4(void *arg0) {
    ((s32 (*)()) (&ovl12_D_80166de4)[(*(u8 *)((s8 *)(arg0) + (6)))])();
    ovl12_801664d8(arg0);
}

void ovl12_8016472c(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80032b5c();
    extern s32 func_80077d18();
    extern s32 func_80089d54();

    u16 temp_v0;
    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (7)));
    switch (temp_v1) {                              
    case 0:
        (*(s8 *)((s8 *)(arg0) + (0x2B5))) = 0;
        (*(u8 *)((s8 *)(arg0) + (0x26F))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x26F))) | 0x80);
        (*(u8 *)((s8 *)(arg0) + (0x25C))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x25C))) | 2);
        return;
    case 1:
        (*(u8 *)((s8 *)(arg0) + (7))) = 2U;
        ovl12_80162f54(arg0, 0x41, -0x140);
        (*(u8 *)((s8 *)(arg0) + (0x25C))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x25C))) & 0xFD);
        
    case 2:
        func_80032b5c(arg0, 0);
        func_80089d54(arg0, arg1, arg2, 0x200);
        temp_v0 = (*(u16 *)((s8 *)(arg0) + (0x1F4))) - 1;
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = temp_v0;
        if ((temp_v0 << 0x10) == 0) {
            (*(s16 *)((s8 *)(arg0) + (6))) = 0x100;
            (*(s16 *)((s8 *)(arg0) + (0x1E0))) = 0x118;
            (*(s8 *)((s8 *)(arg0) + (0x2B5))) = 1;
            func_80077d18(3, arg0);
        }
        return;
    }
}

s32 ovl12_80164838(s32 arg0, s32 arg1, s32 arg2) {
    extern s32 func_80089d54();

    s32 var_v0;

    (*(s8 *)((s8 *)(arg0) + (0x2C8))) = 1;
    var_v0 = ovl12_80163060(arg0, arg1, arg2);
    if (var_v0 < 0) {
        (*(s16 *)((s8 *)(arg0) + (6))) = 0x200;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x15000F00;
        var_v0 = func_80089d54(arg0, arg1, arg2, 0x100);
    }
    return var_v0;
}

void ovl12_801648a8(void *arg0, s32 arg1, s32 arg2) {
    if (ovl12_8016313c(arg0, arg1, arg2) != 0) {
        (*(s8 *)((s8 *)(arg0) + (5))) = 2;
        (*(s16 *)((s8 *)(arg0) + (6))) = 0;
        (*(s8 *)((s8 *)(arg0) + (0x2B9))) = 0;
        (*(s8 *)((s8 *)(arg0) + (0x2C8))) = 0;
        (*(u8 *)((s8 *)(arg0) + (0x26F))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x26F))) & 0x7F);
    }
}

void ovl12_801648f0(void *arg0) {
    ((s32 (*)()) (&ovl12_D_80166df0)[(*(u8 *)((s8 *)(arg0) + (6)))])();
    ovl12_801664d8(arg0);
}

void ovl12_80164938(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80089d54();

    (*(s8 *)((s8 *)(arg0) + (0x2C8))) = 1;
    if (ovl12_80163060(arg0, arg1, arg2) < 0) {
        (*(s16 *)((s8 *)(arg0) + (6))) = 0x200;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x15000F00;
        func_80089d54(arg0, arg1, arg2, 0x100);
    }
    if ((*(s32 *)((s8 *)(arg0) + (0x1AC))) & 1) {
        (*(s16 *)((s8 *)(arg0) + (6))) = 0x300;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x16000F00;
        func_80089d54(arg0, arg1, arg2, 0x100);
        (*(s16 *)((s8 *)(arg0) + (0x1F4))) = 0;
        (*(s16 *)((s8 *)(arg0) + (0x270))) = 1;
        (*(u16 *)((s8 *)(arg0) + (0x1E0))) = (u16) -((s32) ((*(u16 *)((s8 *)(arg0) + (0x1E0))) << 0x10) >> 0x11);
    }
}

void ovl12_801649fc(void *arg0, s32 arg1, s32 arg2) {
    if (ovl12_8016313c(arg0, arg1, arg2) != 0) {
        (*(s8 *)((s8 *)(arg0) + (5))) = 0xD;
        (*(s16 *)((s8 *)(arg0) + (6))) = 0x100;
        (*(u8 *)((s8 *)(arg0) + (0x26F))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x26F))) & 0x7F);
    }
}

void ovl12_80164a40(s32 arg0, s32 arg1, s32 arg2) {
    extern s32 func_80032bd8();

    extern f32 func_80077d18();
    extern s32 func_80089d54();

    if ((*(u8 *)((s8 *)(arg0) + (7))) == 0) {
        func_80032bd8(arg0, 0x800, 0);
        (*(u16 *)((s8 *)(arg0) + (0x1E2))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x1E2))) + 0x28);
        if ((*(s32 *)((s8 *)(arg0) + (0x2C))) >= (*(s16 *)((s8 *)(arg0) + (0x25E)))) {
            (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
            (*(s8 *)((s8 *)(arg0) + (0x2B5))) = 0;
            (*(s32 *)((s8 *)(arg0) + (0x2C))) = (s32) (*(s16 *)((s8 *)(arg0) + (0x25E)));
            (*(s32 *)(arg0)) = (s32) (((*(s32 *)(arg0)) & 0xEFFFFFFF) | 0x04000000);
            func_80077d18(0xA, arg0);
        }
        if ((u8) (*(u8 *)((s8 *)(arg0) + (0x1E9))) < 0x11U) {
            func_80089d54(arg0, arg1, arg2, 0x100);
        } else {
            (*(s16 *)((s8 *)(arg0) + (0x1E0))) = 0;
        }
    } else if (func_80089d54(arg0, arg1, arg2, 0x100) != 0) {
        (*(s8 *)((s8 *)(arg0) + (5))) = 0xD;
        (*(s16 *)((s8 *)(arg0) + (6))) = 0x100;
        (*(u8 *)((s8 *)(arg0) + (0x26F))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x26F))) & 0x7F);
    }
    if ((*(s16 *)((s8 *)(arg0) + (0x1F4))) < 0x400) {
        (*(u16 *)((s8 *)(arg0) + (0x66))) += 0x100;
        (*(s16 *)((s8 *)(arg0) + (0x1F4))) += 0x100;
    }
}

void ovl12_80164b70(void *arg0) {
    ((s32 (*)()) (&ovl12_D_80166e00)[(*(u8 *)((s8 *)(arg0) + (6)))])();
}

void ovl12_80164ba4(Arg0 *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80032b5c();
    extern f32 func_80077d18();
    extern s32 func_80089d54();

    u16 temp_v0;

    if (!((*(u8 *)((s8 *)(arg0) + (7))) & 0xF)) {
        (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
        ovl12_80162f54(arg0, 0x41, -0x140);
        arg0->f2CA = 0;
        arg0->f26F |= 0x80;
        arg0->f25C &= 0xFD;
        arg0->f0 |= 8;
    }
    func_80032b5c(arg0, 0);
    func_80089d54(arg0, arg1, arg2, 0x200);
    temp_v0 = arg0->f1F4 - 1;
    arg0->f1F4 = temp_v0;
    if ((temp_v0 << 0x10) == 0) {
        arg0->f6 = 0x100;
        arg0->f1E0 = 0x118;
        arg0->f2B5 = 1;
        func_80077d18(3, arg0);
    }
}

void ovl12_80164c7c(void *arg0, s32 arg1, s32 arg2) {
    extern S_800c76b0_u6 D_800c76b0;

    if (((*(s32 *)((s8 *)(arg0) + (0x2C))) + (*(s16 *)((s8 *)(arg0) + (0x134)))) <= (*(s32 *)((s8 *)(arg0) + (0x2C)))) {
        (*(s32 *)(arg0)) &= ~8;
    }
    if (ovl12_8016313c(arg0, arg1, arg2) != 0) {
        (*(s8 *)((s8 *)(arg0) + (5))) = 2;
        (*(s16 *)((s8 *)(arg0) + (6))) = 0;
        (*(s8 *)((s8 *)(arg0) + (0x2B9))) = 0;
        (*(s8 *)((s8 *)(arg0) + (0x2C8))) = 0;
        (*(u8 *)((s8 *)(arg0) + (0x26F))) &= 0x7F;
        (*(u8 *)((s8 *)(arg0) + (0x1A2))) = D_800c76b0.f19C22;
    }
}

void ovl12_80164d08(void *arg0, s32 arg1, s32 arg2) {
    if (!((*(u8 *)((s8 *)(arg0) + (0x2BF))) & 0x80)) {
        ((s32 (*)(void *, s32, s32)) (ovl12_D_80166e0c)[(*(u8 *)((s8 *)(arg0) + (5))) - 1])(arg0, arg1, arg2);
        return;
    }
    ovl12_80165300(arg0, arg1, arg2);
}

void ovl12_80164d5c(void *arg0, s32 arg1, s32 arg2) {
    ((s32 (*)(void *, s32, s32)) (&ovl12_D_80166e58)[(*(u8 *)((s8 *)(arg0) + (6)))])(arg0, arg1, arg2);
}

void ovl12_80164d90(Work_u6 *arg0, s32 arg1, s32 arg2) {
    extern u32 func_80033604(void);
    extern void func_80077d18(s32, void *);
    extern void func_80089d54(void *, s32, s32, s32);
    extern S_800c76b0_u15 D_800c76b0;

    SubWork_u6 *sub = &arg0->sub;

    arg0->f1F4 = (D_800c76b0.f19AE6 & 0xFFF) - (arg0->f66 & 0xFFF);
    arg0->f1F4 += ovl12_D_80166e6c[func_80033604() & 7];
    arg0->f25C |= 2;
    arg0->f1AA &= 0xDFFF;
    if (arg0->f4 == 2) {
        func_80077d18(1, arg0);
    }
    if (sub->fB != 0 && sub->f15 == 0) {
        sub->fB |= 0x80;
        ovl12_80165388(arg0, arg1, arg2);
        return;
    }
    if (sub->f1 != 0) {
        arg0->f6 = 0x100;
        arg0->f1E0 >>= 1;
    } else {
        arg0->f6 = 0x200;
        arg0->f1E0 = 0xF0;
        ovl12_80165a5c(arg0, 0);
    }
    sub->f8 = 0;
    arg0->f1E8 = 0x11000700;
    *((s8 *)arg0 + 0x2BF) = 1;
    arg0->f1F6 = 0x200;
    func_80089d54(arg0, arg1, arg2, 0x200);
    sub->f7 = 1;
    ovl12_80166980(arg0, 0, 0);
}

void ovl12_80164f14(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80032bd8();

    extern s32 func_80033604(void);
    extern f32 func_80077d18();
    extern s32 func_80089d54();

    s32 temp_a2;
    s16 var_v0;
    s8 *temp_s1;

    temp_s1 = (s8 *)arg0 + 0x2B4;
    func_80032bd8(arg0, *(s16 *)((s8 *)arg0 + 0x1F4), 0);
    *(u16 *)((s8 *)arg0 + 0x1E2) += 0x28;
    temp_a2 = *(s16 *)((s8 *)arg0 + 0x25E);
    if (*(s32 *)((s8 *)arg0 + 0x2C) >= temp_a2) {
        *(s16 *)((s8 *)arg0 + 0x1F6) = 0x200;
        *(s32 *)((s8 *)arg0 + 0x2C) = temp_a2;
        *(s8 *)(temp_s1 + 1) = 0;
        *(s8 *)(temp_s1 + 8) = 1;
        ovl12_80165a5c(arg0, 0);
        if (((0x404 >> (func_80033604() & 0xF)) & 1)
            && !(*(u8 *)(temp_s1 + 0xB) & 0x80)
            && (*(s16 *)((s8 *)arg0 + 0x1F2) >= 0)
            && (*(u8 *)(temp_s1 + 0x15) == 0)) {
            func_80077d18(0xA, arg0);
            var_v0 = 0x300;
        } else {
            func_80077d18(0xB, arg0);
            var_v0 = 0x200;
        }
        *(s16 *)((s8 *)arg0 + 6) = var_v0;
    }
    if (*(u8 *)((s8 *)arg0 + 0x1E9) != 3) {
        func_80089d54(arg0, arg1, arg2, 0x200);
    }
}

void ovl12_80165030(Work_u17 *arg0, s32 arg1, s32 arg2) {
    extern Work_u17 D_800e1130;
    extern s32 func_80032e74(void *, s32, s32, s32);

    extern void func_80032b5c(void *, s32);
    extern s32 func_80089d54(void *, s32, s32, s32);
    extern S_800c76b0_u17 D_800c76b0;

    Work_u17 *pl;

    if (arg0->f2C3 != 0) {
        pl = D_800c76b0.f19D3C;
    } else {
        pl = &D_800e1130;
    }
    if (arg0->f2BC == 0) {
        func_80032b5c(arg0, arg0->f1F4);
        ovl12_8016655c(arg0, 10, 0);
    }
    if (func_80089d54(arg0, arg1, arg2, arg0->f1F6) != 0) {
        switch (arg0->f4.b.b3) {
        case 0:
            arg0->f4.b.b3 = 1;
            arg0->f2BF = (arg0->f2BF & 0xC0) | 2;
            arg0->f1E8.w = (arg0->f1E8.b.b2 << 8) + 0x12000000;
            break;
        case 1:
            arg0->f4.b.b3 = 2;
            arg0->f1E8.w = 0x07000F00;
            arg0->f1F6 = 0x100;
            break;
        case 2:
            ovl12_80165a5c(arg0, 1);
            arg0->f1AA &= 0xDFFF;
            arg0->f2BF = 0;
            arg0->f26F &= 0x7F;
            if (arg0->f2C9 != 0) {
                arg0->f4.w = 0x010D0100;
            } else if (func_80032e74(arg0, pl->f28, pl->f30, 0x200) != 0) {
                arg0->f4.w = 0x01060000;
            } else {
                arg0->f4.w = 0x01050000;
            }
            break;
        }
    }
}

s32 ovl12_801651c0(s32 arg0, s32 arg1, s32 arg2) {
    extern s32 func_80089d54();

    s32 var_v0;

    if ((*(u8 *)((s8 *)(arg0) + (7))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x160F0300;
        (*(u8 *)((s8 *)(arg0) + (0x26F))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x26F))) & 0x7F);
    }
    var_v0 = func_80089d54(arg0, arg1, arg2, 0x400);
    if (var_v0 != 0) {
        ovl12_80165a5c(arg0, 1);
        var_v0 = 0x01020000;
        (*(s8 *)((s8 *)(arg0) + (0x2BF))) = 0;
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x01020000;
    }
    return var_v0;
}

void ovl12_80165234(Obj_ovl12_80165234 *arg0) {
    extern s32 func_80033604(void);
    extern GlobalC76B0_u6 D_800c76b0;

    s32 r;

    if (arg0->f7 == 0) {
        arg0->f7 = 1;
        r = func_80033604() & 3;
        { s32 val;
        if (D_800c76b0.f19A3C & 0x20) val = ovl12_D_80166cb8[func_80033604() & 0xF] + r;
        else val = ovl12_D_80166c98[func_80033604() & 0xF] + r;
        arg0->f1F2 = val; }
        arg0->f1EF = 0xD;
        arg0->f1EE = 0xD;
        arg0->f1ED = 0xD;
        arg0->f0 &= 0xE3FFFFFF;
        arg0->f26F |= 0x80;
    }
}

void ovl12_80165300(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80033604(void);

    ((s32 (*)(void *, s32, s32)) (&ovl12_D_80166e7c)[(*(u8 *)((s8 *)(arg0) + (6)))])(arg0, arg1, arg2);
    ovl12_80166980(arg0, func_80033604() & 0xF, 0);
    ovl12_80166980(arg0, func_80033604() & 0xF, 0);
    ovl12_80166980(arg0, func_80033604() & 0xF, 5);
}

void ovl12_80165388(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80033604(void);

    extern s32 func_80077d18();

    s32 temp_s0;
    u8 temp_v1;
    void *temp_s1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (5)));
    temp_s1 = (unsigned char *)(arg0) + 0x2B4;
    if ((temp_v1 == 0xF) || (temp_v1 == 0x12)) {
        (*(u8 *)((s8 *)(temp_s1) + (7))) = (u8) ((*(u8 *)((s8 *)(temp_s1) + (7))) + 3);
        if (!(func_80033604() & 3)) {
            (*(u8 *)((s8 *)(temp_s1) + (7))) = (u8) ((*(u8 *)((s8 *)(temp_s1) + (7))) + 1);
            temp_s0 = func_80033604() & 0xF;
            ovl12_80166980(arg0, temp_s0, (func_80033604() & 1) | 2);
        }
    } else {
        (*(u8 *)((s8 *)(temp_s1) + (7))) = 1U;
        ovl12_80166980(arg0, 0, 0);
        func_80077d18(1, arg0);
    }
    if (((*(u8 *)((s8 *)(temp_s1) + (0xB))) & 0x7F) == 1) {
        if ((*(u8 *)((s8 *)(temp_s1) + (1))) != 0) {
            (*(s16 *)((s8 *)(arg0) + (6))) = 0x100;
        } else {
            (*(s16 *)((s8 *)(arg0) + (6))) = 0x200;
        }
    } else {
        (*(s16 *)((s8 *)(arg0) + (6))) = 0x301;
        if (!((*(u8 *)((s8 *)(temp_s1) + (0xB))) & 0x40)) {
            (*(s32 *)((s8 *)(arg0) + (0x1E8))) = (s32) (((*(u8 *)((s8 *)(arg0) + (0x1EA))) << 8) + 0x12000000);
            func_80077d18(1, arg0);
            (*(u8 *)((s8 *)(temp_s1) + (0xB))) = (u8) ((*(u8 *)((s8 *)(temp_s1) + (0xB))) | 0x40);
        }
        (*(s8 *)((s8 *)(arg0) + (0x206))) = 0;
        (*(s8 *)((s8 *)(temp_s1) + (8))) = 1;
    }
    (*(s16 *)((s8 *)(arg0) + (0x1F6))) = 0;
}

void ovl12_801654c4(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80033604(void);

    extern s32 func_80032b5c();

    if ((*(u8 *)((s8 *)(arg0) + (7))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
        func_80032b5c(arg0, ((*(s16 *)((s8 *)(arg0) + (0x1F4))) + ((func_80033604() & 0xFF) * 2)) - 0x100);
        { s32 t = (func_80033604() & 0xFF) + 0xFF80; (*(u16 *)((s8 *)(arg0) + (0x66))) += t; }
    }
    ovl12_80164f14(arg0, arg1, arg2);
}

void ovl12_8016555c(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80033604(void);

    extern void func_80032b5c();
    extern s32 func_80089d54();

    u8 *p;

    p = (u8 *)arg0 + 0x2B4;
    if (p[8] == 0) {
        func_80032b5c(arg0, (*(s16 *)((s8 *)(arg0) + (0x1F4))));
        ovl12_8016655c(arg0, 0xA, 0);
        if ((*(u8 *)((s8 *)(arg0) + (7))) == 0) {
            s32 r;
            (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
            r = (func_80033604() & 0xFF) + 0xFF80;
            (*(s16 *)((s8 *)(arg0) + (0x66))) += r;
        }
    }
    if (func_80089d54(arg0, arg1, arg2, (*(s16 *)((s8 *)(arg0) + (0x1F6)))) != 0) {
        (*(s16 *)((s8 *)(arg0) + (6))) = 0x300;
        p[0xB] = (p[0xB] & 0xC0) | 2;
        (*(s8 *)((s8 *)(arg0) + (0x206))) = 0;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = ((*(u8 *)((s8 *)(arg0) + (0x1EA))) << 8) + 0x12000000;
    }
}

void ovl12_8016563c(Obj_ovl12_8016563c *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80033604(void);

    extern void func_80032b5c(void *, s32);

    if (arg0->f206 == 0) {
        arg0->f206 = 1;
        if (arg0->f5 != 0xC) {
            arg0->f1E0 = 0x28;
            func_80032b5c(arg0, arg0->f1F4);
            { u32 c = 0xFF80; arg0->f66 += (func_80033604() & 0xFF) + c; }
        }
    }
    ovl12_80165030(arg0, arg1, arg2);
    if (arg0->f7 >= 2) {
        arg0->f2BF &= 0xBF;
    }
}

void ovl12_801656ec(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80033604(void);

    u32 var_s0;
    u8 temp_v0;

    temp_v0 = 2 - ((*(u8 *)((s8 *)(arg0) + (0x26E))) / 3);
    (*(u8 *)((s8 *)(arg0) + (0x2BB))) = temp_v0;
    var_s0 = 0;
    if (temp_v0) {
        do {
            var_s0 += 1;
            ovl12_80166980(arg0, func_80033604() & 0xF, 8);
        } while (var_s0 < (u8) (*(u8 *)((s8 *)(arg0) + (0x2BB))));
    }
    (*(s8 *)((s8 *)(arg0) + (5))) = 1;
    ovl12_80164d5c(arg0, arg1, arg2);
}

void ovl12_8016579c(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80033604(void);

    u32 var_s0;
    u8 temp_v0;

    temp_v0 = 4 - ((*(u8 *)((s8 *)(arg0) + (0x26E))) / 3);
    (*(u8 *)((s8 *)(arg0) + (0x2BB))) = temp_v0;
    var_s0 = 0;
    if (temp_v0) {
        do {
            var_s0 += 1;
            ovl12_80166980(arg0, func_80033604() & 0xF, 8);
        } while (var_s0 < (u8) (*(u8 *)((s8 *)(arg0) + (0x2BB))));
    }
    (*(s8 *)((s8 *)(arg0) + (5))) = 1;
    (*(u8 *)((s8 *)(arg0) + (0x26F))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x26F))) | 0x80);
    ovl12_80164d5c(arg0, arg1, arg2);
}

void ovl12_80165858(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80033604(void);

    s32 temp_a1;

    temp_a1 = func_80033604() & 0xF;
    (*(s32 *)((s8 *)(((temp_a1 * 0x178) + (*(s32 *)((s8 *)(arg0) + (0x234))))) + (0x60))) = 0x3F2F;
    (*(s8 *)((s8 *)(arg0) + (0x2BB))) = 1;
    ovl12_80166980(arg0, temp_a1, 9);
    (*(s8 *)((s8 *)(arg0) + (5))) = 1;
    ovl12_80164d5c(arg0, arg1, arg2);
}

void ovl12_801658ec(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80033604(void);


    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        ovl12_80164d90(arg0, arg1, arg2);
        (*(s8 *)((s8 *)(arg0) + (0x2BB))) = 8;
        ovl12_80166980(arg0, func_80033604() & 0xF, 0xB);
        (*(u8 *)((s8 *)(arg0) + (0x207))) = 0U;
    }
    ovl12_80164d5c(arg0, arg1, arg2);
    (*(s8 *)((s8 *)(arg0) + (0x207))) += 1;
    if ((s8)((*(s8 *)((s8 *)(arg0) + (0x207))) % 3) == 0) {
        ovl12_80166980(arg0, func_80033604() & 0xF, 0xB);
        ovl12_80166980(arg0, func_80033604() & 0xF, 0xB);
    }
}

void ovl12_801659d8(void *arg0) {
    ((s32 (*)()) (&ovl12_D_80166e8c)[(*(u8 *)((s8 *)(arg0) + (6)))])();
}

void ovl12_80165a0c(void *arg0, s32 arg1, s32 arg2) {

    if (((*(s32 *)(arg0)) & 0x18000000) && ((*(u8 *)((s8 *)(arg0) + (0x2B5))) == 0)) {
        (*(u8 *)((s8 *)(arg0) + (0x2B5))) = 1U;
        (*(s16 *)((s8 *)(arg0) + (0x1E2))) = -0x8C;
        (*(s16 *)((s8 *)(arg0) + (0x1E0))) = 0xF0;
    }
    ovl12_80164d90(arg0, arg1, arg2);
}

void ovl12_80165a5c(void *arg0, s32 arg1) {
    if (arg1 == 0) {
        (*(s16 *)((s8 *)(arg0) + (0x134))) = -0x1F4;
        (*(s16 *)((s8 *)(arg0) + (0x13A))) = 0x1F4;
        (*(s32 *)(arg0)) = ((*(s32 *)(arg0)) & 0xE7FFFFFF) | 0x04000000;
    } else {
        (*(s16 *)((s8 *)(arg0) + (0x134))) = -0x3E8;
        (*(s16 *)((s8 *)(arg0) + (0x13A))) = 0x3E8;
        (*(s32 *)(arg0)) |= 0x0C000000;
    }
}

void ovl12_80165ab0(void *arg0) {
    ovl12_D_80166ea0[(*(u8 *)((u8 *)arg0 + 5)) - 1](arg0);
}

void ovl12_80165ae8(void *arg0) {
    if (*(u8 *)((u8 *)arg0 + 6) == 0) {
        ovl12_D_80166eec[*(u8 *)((u8 *)arg0 + 5) - 1](arg0);
    } else {
        ovl12_D_80166f38[*(u8 *)((u8 *)arg0 + 6)](arg0);
    }
}

void ovl12_80165b38(void *arg0, s32 arg1, s32 arg2) {
    extern void func_80035b84();
    extern void func_80077d18();

    u8 temp_v0;

    func_80035b84();
    temp_v0 = (*(u8 *)((s8 *)(arg0) + (0x2BF))) & 0x3F;
    (*(u8 *)((s8 *)(arg0) + (0x2BF))) = 0U;
    ovl12_80164d90(arg0, arg1, arg2);
    if ((*(u8 *)((s8 *)(arg0) + (0x2CD))) == 0) {
        func_80077d18(7, arg0);
    }
    if (temp_v0 == 2) {
        (*(s16 *)((s8 *)(arg0) + (0x1E0))) = 0;
    }
}

void ovl12_80165bb4(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80032b5c();
    extern s32 func_80089d54();

    if ((*(u8 *)((s8 *)(arg0) + (0x2BC))) == 0) {
        func_80032b5c(arg0, (*(s16 *)((s8 *)(arg0) + (0x1F4))));
        ovl12_8016655c(arg0, 0xA, 0);
    }
    if (func_80089d54(arg0, arg1, arg2, (*(s16 *)((s8 *)(arg0) + (0x1F6)))) != 0) {
        if ((*(u8 *)((s8 *)(arg0) + (7))) == 0) {
            (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
            (*(s32 *)((s8 *)(arg0) + (0x1E8))) = (s32) (((*(u8 *)((s8 *)(arg0) + (0x1EA))) << 8) + 0x12000000);
            return;
        }
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x07000000;
    }
}

void ovl12_80165c5c(void *arg0) {
    extern s32 func_80033604(void);

    ((s32 (*)()) (&ovl12_D_80166f48)[(*(u8 *)((s8 *)(arg0) + (6)))])();
    ovl12_80166980(arg0, 3, 0);
    ovl12_80166980(arg0, 2, 0);
    ovl12_80166980(arg0, 2, (func_80033604() & 1) + 1);
}

void ovl12_80165cd8(Obj_ovl12_80165cd8 *arg0, s32 arg1, s32 arg2) {
    extern s32 D_800e1130;
    extern s32 func_80033604(void);
    extern s32 func_80033144(void *, void *);

    extern void func_80035b84(void *);
    extern void func_80089d54(void *, s32, s32, s32);

    Sub2B4_u7 *sub = &arg0->sub;

    if (sub->f1 == 0 || sub->fA == 0 || !(func_80033604() & 5) || arg0->f26E >= 3) {
        arg0->f5 = 1;
        ovl12_80165b38(arg0, arg1, arg2);
        return;
    }
    func_80035b84(arg0);
    arg0->f6 = 0x100;
    ovl12_80165dd4(arg0);
    if (arg0->f2C3 == 0) {
        ovl12_80166ac8(0, func_80033144(arg0, &D_800e1130) & 0xFF);
    }
    *((s8 *)arg0 + 0x2BB) = 0x12;
    arg0->f1E8 = 0x11000700;
    func_80089d54(arg0, arg1, arg2, 0x200);
}

void ovl12_80165dd4(void *arg0) {
    u32 i;
    u8 *p;
    s32 flags;
    u16 rot;

    (*(u8 *)((s8 *)(arg0) + (0x25C))) |= 1;
    for (i = 0; i < 7U; i++) {
        p = (*(u8 **)((s8 *)(arg0) + (0x234))) + ovl12_D_80166f50[i] * 0x178;
        flags = (*(s32 *)(p));
        if (D_800e76b0.f1962 & 8) {
            flags |= 0x4A;
        }
        (*(s32 *)(p)) = flags;
        rot = (*(u16 *)((s8 *)(arg0) + (0x66)));
        (*(s16 *)(p + 0x138)) = 0;
        (*(s16 *)(p + 0x134)) = 0x320;
        (*(s16 *)(p + 0x132)) = -0x96;
        (*(s16 *)(p + 0x136)) = 0xA;
        (*(s16 *)(p + 0x13C)) = -0x64;
        (*(s32 *)(p + 0x60)) = 0x101040;
        (*(u16 *)(p + 0x130)) = rot;
    }
}

void ovl12_80165e80(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80032bd8();

    extern s32 func_80089d54();

    s32 temp_a0;
    s8 *temp_s1;

    temp_s1 = (s8 *)arg0 + 0x2B4;
    func_80032bd8(arg0, 0, 0);
    if (*(u8 *)(temp_s1 + 1) != 0) {
        if ((*(u8 *)((s8 *)arg0 + 7) == 0) && (*(u32 *)((s8 *)arg0 + 0x28C) < 0x578U)) {
            *(s16 *)((s8 *)arg0 + 0x1E0) = 0;
            *(u8 *)((s8 *)arg0 + 7) = 1;
        }
        *(u16 *)((s8 *)arg0 + 0x1E2) += 0x28;
        temp_a0 = *(s16 *)((s8 *)arg0 + 0x25E);
        if (*(s32 *)((s8 *)arg0 + 0x2C) >= temp_a0) {
            *(s32 *)((s8 *)arg0 + 0x2C) = temp_a0;
            *(u16 *)((s8 *)arg0 + 0x1E2) = 0;
            *(u8 *)(temp_s1 + 1) = 0;
            *(u8 *)((s8 *)arg0 + 7) = 0;
        }
        if (*(u8 *)((s8 *)arg0 + 0x1E9) != 3) {
            func_80089d54(arg0, arg1, arg2, 0x200);
        }
    } else if (func_80089d54(arg0, arg1, arg2, 0x200) != 0) {
        if (*(u8 *)((s8 *)arg0 + 7) == 0) {
            *(u8 *)((s8 *)arg0 + 7) = 1;
            *(s32 *)((s8 *)arg0 + 0x1E8) = (*(u8 *)((s8 *)arg0 + 0x1EA) << 8) + 0x12000000;
            return;
        }
        *(s32 *)((s8 *)arg0 + 4) = 0x07000000;
    }
}

void ovl12_80165f9c(void *arg0) {
    extern s32 func_80033604(void);

    ((s32 (*)()) (&ovl12_D_80166f58)[(*(u8 *)((s8 *)(arg0) + (6)))])();
    ovl12_80166980(arg0, 3, 0);
    ovl12_80166980(arg0, 2, 0);
    ovl12_80166980(arg0, 2, (func_80033604() & 1) + 1);
}

void ovl12_80166018(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80033604();


    s32 idx;
    u32 base;
    u32 off;

    if (*(u8 *)((u8 *)arg0 + 5) == 9 && *(u8 *)((u8 *)arg0 + 0x26E) >= 3) {
        ovl12_80165b38(arg0, arg1, arg2);
        return;
    }
    *(s8 *)((u8 *)arg0 + 0x2CD) = 1;
    ovl12_80165b38(arg0, arg1, arg2);
    ovl12_80165dd4(arg0);
    if (*(u8 *)((u8 *)arg0 + 5) == 9) {
        *(s8 *)((u8 *)arg0 + 0x2BB) = 1;
        idx = func_80033604() & 0xF;
        off = idx * 0x178;
        base = *(u32 *)((u8 *)arg0 + 0x234);
        if (!(*(s32 *)(base + off) & 0x4A)) {
            ovl12_80166980(arg0, idx, 7);
        }
    }
    *(s8 *)((u8 *)arg0 + 0x2BB) = 0x12;
}

void ovl12_801660e0(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80033604();


    s32 var_v1;
    u32 var_s0;
    s32 col;

    ovl12_80165b38(arg0, arg1, arg2);
    if (((u8) (*(u8 *)((s8 *)(arg0) + (0x26E))) < 3U) || ((*(u8 *)((s8 *)(arg0) + (5))) == 0x10)) {
        (*(s8 *)((s8 *)(arg0) + (0x2BB))) = 6;
        var_s0 = 0;
        do {
            var_s0 += 1;
            ovl12_80166980(arg0, func_80033604() & 0xF, 7);
        } while (var_s0 < 6U);
        var_s0 = 0;
        col = 0x202020;
        var_v1 = 0;
        do {
            var_s0 += 1;
            (*(s32 *)((s8 *)(((*(s32 *)((s8 *)(arg0) + (0x234))) + var_v1)) + (0x60))) = col;
            var_v1 += 0x178;
        } while (var_s0 < 0x11U);
    }
}

void ovl12_80166180(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80033604();


    u32 i;

    ovl12_80165b38(arg0, arg1, arg2);
    if ((u8) (*(u8 *)((s8 *)(arg0) + (0x26E))) < 3U) {
        for (i = 0; i < 0x11U; i++) {
            u8 *p = (*(u8 **)((s8 *)(arg0) + (0x234))) + i * 0x178;
            (*(s32 *)(p + 0x60)) = 0x3F2F;
        }
        (*(s8 *)((s8 *)(arg0) + (0x2BB))) = 2;
        ovl12_80166980(arg0, func_80033604() & 7, 9);
        ovl12_80166980(arg0, (func_80033604() & 7) | 8, 0xA);
    }
}

void ovl12_80166210(void *arg0) {
    extern s32 func_80033604();


    u8 temp_v0;

    ((s32 (*)()) (&ovl12_D_80166f68)[(*(u8 *)((s8 *)(arg0) + (6)))])();
    temp_v0 = (*(u8 *)((s8 *)(arg0) + (0x207))) + 1;
    (*(u8 *)((s8 *)(arg0) + (0x207))) = temp_v0;
    if (temp_v0 & 1) {
        ovl12_80166980(arg0, func_80033604() & 0xF, 0xB);
        ovl12_80166980(arg0, func_80033604() & 0xF, 0xB);
    }
}

void ovl12_80166298(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80033604();


    u32 i;
    s32 off;
    s32 val;

    ovl12_80165b38(arg0, arg1, arg2);
    i = 0;
    val = 0x3F203F;
    off = 0;
    do {
        i += 1;
        (*(s32 *)((s8 *)(((*(s32 *)((s8 *)(arg0) + (0x234))) + off)) + (0x60))) = val;
        off += 0x178;
    } while (i < 0x11U);
    (*(s8 *)((s8 *)(arg0) + (0x2BB))) = 0x14;
    (*(s8 *)((s8 *)(arg0) + (0x207))) = 0;
    ovl12_80166980(arg0, func_80033604() & 0xF, 0xB);
    ovl12_80166980(arg0, func_80033604() & 0xF, 0xC);
    ovl12_80166980(arg0, 1, 0xC);
}

void ovl12_80166330(void) {

}

void ovl12_80166338(void *arg0) {
    if ((*(u8 *)((s8 *)(arg0) + (5))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (5))) = 1U;
        (*(s32 *)(arg0)) = (s32) ((*(s32 *)(arg0)) | 2);
    }
    ovl12_80166370(arg0);
}

void ovl12_80166370(Obj_ovl12_80166370 *arg0) {
    extern s32 D_800c76b0;

    Sub2B4_u9 *sub = &arg0->sub;
    Sub208 *s0 = arg0->f208;

    switch (sub->f9) {
    case 0:
        sub->f9 = 1;
        func_800341dc(s0, D_800c76b0);
        arg0->f207 = 0x5A;
    case 1:
        s0->f4 += 8;
        s0->f6 += 8;
        if (--arg0->f207 == 0) {
            sub->f9 = 2;
        }
        break;
    case 2:
        break;
    }
}

void ovl12_80166414(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_8003331c();
    extern s32 func_80089d54();

    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (5)));
    switch (temp_v1) {                              
    case 0:
        (*(u8 *)((s8 *)(arg0) + (5))) = 1U;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x1F00;
        (*(u8 *)((s8 *)(arg0) + (0x25C))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x25C))) | 1);
        return;
    case 1:
        (*(u16 *)((s8 *)(arg0) + (0x66))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x66))) + 0x800);
        func_8003331c(arg0, arg1, arg2, 0);
        (*(u16 *)((s8 *)(arg0) + (0x66))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x66))) - 0x800);
        (*(s32 *)((s8 *)(arg0) + (0x2C))) = (s32) (*(s16 *)((s8 *)(arg0) + (0x25E)));
        if (func_80089d54(arg0, arg1, arg2, 0x80) != 0) {
            (*(u8 *)((s8 *)(arg0) + (5))) = 2U;
        }
        return;
    }
}

s32 ovl12_801664d8(s32 arg0) {
    s32 temp_v0;

    (*(s8 *)((s8 *)(arg0) + (0x25D))) = 2;
    func_800347b0(arg0, (s32) (*(s16 *)((s8 *)(arg0) + (0x66))));
    (*(s8 *)((s8 *)(arg0) + (0x25D))) = 3;
    temp_v0 = func_800347b0(arg0, (s32) (*(s16 *)((s8 *)(arg0) + (0x66))));
    (*(s8 *)((s8 *)(arg0) + (0x25D))) = 2;
    return temp_v0;
}

void ovl12_80166528(void *arg0, s32 arg1, s32 arg2) {
    if ((*(s16 *)((s8 *)(arg0) + (0x1E0))) < arg2) {
        (*(s16 *)((s8 *)(arg0) + (0x1E0))) += arg1;
        if ((*(s16 *)((s8 *)(arg0) + (0x1E0))) > arg2) {
            (*(s16 *)((s8 *)(arg0) + (0x1E0))) = arg2;
        }
    }
}

void ovl12_8016655c(void *arg0, s32 arg1, s32 arg2) {
    if ((*(s16 *)((s8 *)(arg0) + (0x1E0))) > arg2) {
        (*(s16 *)((s8 *)(arg0) + (0x1E0))) -= arg1;
        if ((*(s16 *)((s8 *)(arg0) + (0x1E0))) < arg2) {
            (*(s16 *)((s8 *)(arg0) + (0x1E0))) = arg2;
        }
    }
}

void ovl12_80166590(void *arg0, s16 arg1) {
    u8 temp_v1;

    temp_v1 = ovl12_D_80166f78[arg1 != 0 ? (arg1 > 0) * 2 : 1];
    if ((*(u8 *)((s8 *)(arg0) + (0x1E8))) != temp_v1) {
        (*(u8 *)((s8 *)(arg0) + (0x1E8))) = temp_v1;
        if ((u8)(*(u8 *)((s8 *)(arg0) + (0x1EA))) < 7U) {
            (*(u8 *)((s8 *)(arg0) + (0x1EA))) = 0xFU;
        }
    }
}

s32 ovl12_801665e8(void *arg0) {
    extern s32 func_80032fac();

    extern s32 func_80033144();
    extern GlobalC76B0_u9 D_800c76b0;
    extern s32 D_800e1130;

    u8 *s2;
    void *s0;
    s32 dist;

    s2 = (u8 *)arg0 + 0x2B4;
    if (s2[0xF] != 0) {
        s0 = D_800c76b0.unk_19D3C;
    } else {
        s0 = &D_800e1130;
    }
    if (*(s16 *)((s8 *)s0 + 0x1F2) < 0) {
        return -2;
    }
    if (s2[0xF] != 0) {
        dist = *(s32 *)((s8 *)arg0 + 0x290) & 0x3FFFFFFF;
    } else {
        dist = *(s32 *)((s8 *)arg0 + 0x28C);
    }
    if (dist >= 0xFA0) {
        return 0;
    }
    if (*(u8 *)((s8 *)s0 + 0x1A2) != *(u8 *)((s8 *)arg0 + 0x1A2)) {
        return 0;
    }
    if (func_80032fac((s8 *)arg0 + 0x28, (s8 *)s0 + 0x28, *(s16 *)((s8 *)arg0 + 0x66), 0x100) != 0) {
        return -1;
    }
    if (*(u8 *)((s8 *)s0 + 0x26F) & 0x80) {
        return -4;
    }
    if (*(s16 *)((s8 *)s0 + 0x1F2) < 0x15) {
        if ((func_80033144(arg0, s0) & 0xFF) == 0) {
            return 1;
        }
        if (*(s16 *)(s2 + 2) < 0x258) {
            return -2;
        }
    }
    return 1;
}

s32 ovl12_801666f8(Work_u9 *arg0, s32 arg1) {
    extern u8 func_80033144(Work_u9 *, Work_u9 *);
    extern GState_u9 D_800c76b0;
    extern Work_u9 D_800e1130;

    Part_u9 *part;
    SubWork_u9 *sub = &arg0->sub;
    Work_u9 *target;
    s32 dist;
    s32 res;

    part = arg0->f234;
    part += 4;

    if (arg1 != 0) {
        target = D_800c76b0.f19D3C;
    } else {
        target = &D_800e1130;
    }
    dist = 0x2BC;
    if (target->f1F2 >= 0x15) {
        dist = 0x3E8;
    }
    if (sub->f06 == 0) {
        if (!(target->f26F & 0x80) &&
            func_80033024(&target->f28, &part->f4C, dist) != 0 &&
            (arg0->f25E - 0x708) < arg0->f2C &&
            target->f1A2 == arg0->f1A2) {
            sub->f02 = 0;
            if (arg1 == 0) {
                res = func_80059e00(0x14, 0);
            } else {
                res = func_80080e00(arg0, 0x14, 0);
            }
            if (res == 2 && !func_80033144(arg0, target) && sub->f0F == 0 && target->f08 != 0xF) {
                sub->f06 = res;
                arg0->f1E0 = 0;
                target->f26F = 0xFF;
                target->f00 |= 0xA;
                target->f66 = arg0->f66 + 0x800;
                D_800c76b0.f19A3C &= ~0x04000000;
                arg0->f26F |= 0x80;
            } else {
                arg0->f06 = 0x300;
                sub->f06 = 1;
                if (target->f1F2 >= 0) {
                    ovl12_80166ac8(arg1, func_80033144(arg0, target));
                } else {
                    ovl12_80166b1c(arg1);
                    arg0->f00 |= 2;
                }
            }
        }
    }
    return sub->f06;
}

s32 ovl12_801668fc(Obj_ovl12_801668fc *arg0) {
    extern GlobalC76B0_u10 D_800c76b0;

    if (arg0->f2C8 != 0) {
        return 0;
    }
    do {
        if (ovl12_801666f8(arg0, 0) != 0) {
            return arg0->f2BA;
        }
        if ((D_800c76b0.f19A5C & 0x10000000) && ovl12_801666f8(arg0, 1) != 0) {
            return arg0->f2BA;
        }
    } while (0);
    return 0;
}

void ovl12_80166980(Work_u10 *arg0, u8 arg1, u8 arg2) {
    extern u32 func_80033604(void);

    extern Work_u10 D_800e1130;

    SVec vec;
    SubWork_u10 *sub = &arg0->sub;
    Entry6 *ent;
    Work_u10 *p;
    Part_u10 *part;
    s32 ang;
    u8 r;
    u8 flags;
    u32 type;

    if (sub->f7 != 0) {
        ent = &ovl12_D_80166f7c[arg2];
        if (arg2 == 4) {
            p = &D_800e1130;
        } else {
            p = arg0;
        }
        r = func_80033604();
        part = (Part_u10 *)p->f234;
        part += (arg1 & 0x7F);
        ang = p->f66 + (r & ((ent->f2 << 1) - 1)) - ent->f2;
        flags = ent->f0;
        type = flags & 0x7F;
        if (flags & 0x80) {
            vec.x = 0;
            vec.y = 0;
            vec.z = 0;
            func_80037780((type << 24) | (ent->f1 << 16) | ent->f4, ang, part->f38, &vec);
        } else {
            vec.x = part->f4E;
            vec.y = part->f52;
            vec.z = part->f56;
            func_80037780((type << 24) | (ent->f1 << 16) | ent->f4, ang, &D_800e9028, &vec);
        }
        sub->f7--;
    }
}

void ovl12_80166ac8(s32 arg0, s32 arg1) {
    extern S_800c76b0_u10 D_800c76b0;
    extern s32 D_800e1130;

    u8 *p;

    if (arg0 != 0) {
        p = D_800c76b0.f19D3C;
    } else {
        p = (u8 *)&D_800e1130;
    }
    p[4] = 2;
    p[5] = arg1 + 2;
    p[6] = 0;
    p[7] = 0;
    p[0x26F] |= 0x80;
}

void ovl12_80166b1c(s32 arg0) {
    extern S_800c76b0_u3 D_800c76b0;
    extern s32 D_800e1130;

    s32 *var_v1;

    if (arg0 != 0) {
        var_v1 = D_800c76b0.unk19D3C;
    } else {
        var_v1 = &D_800e1130;
    }
    (*(s8 *)((s8 *)(var_v1) + (4))) = 3;
    (*(s8 *)((s8 *)(var_v1) + (5))) = 0;
    (*(s8 *)((s8 *)(var_v1) + (6))) = 0;
    (*(s8 *)((s8 *)(var_v1) + (7))) = 0;
}

void ovl12_80166b60(void *arg0) {
    extern S_800c76b0_u4 D_800c76b0;

    if (D_800c76b0.unk19C22 != (*(u8 *)((s8 *)(arg0) + (0x1A2)))) {
        (*(s8 *)((s8 *)(arg0) + (5))) = 9;
        (*(s16 *)((s8 *)(arg0) + (6))) = 0;
        D_800c76b0.unk19A78 &= 0xFFDF;
    }
}

void ovl12_80166ba0(s32 arg0) {
    extern S_800c76b0_u5 D_800c76b0;

    if (D_800c76b0.unk19A78 & 0x40) {
        (*(s8 *)((s8 *)(arg0) + (5))) = 0xB;
        (*(s16 *)((s8 *)(arg0) + (6))) = 0;
    }
}

void *ovl12_80166bd4(void *arg0) {
    extern S_c76b0_u10 D_800c76b0;
    extern s32 D_800e1130;

    s32 *var_a2;
    s32 temp_a1;

    var_a2 = &D_800e1130;
    *(s8 *)((s8 *)arg0 + 0x2C3) = 0;
    if (D_800c76b0.f19A5C & 0x10000000) {
        if ((*(s32 *)((s8 *)arg0 + 0x290) & 0xC0000000) == 0x40000000) {
            var_a2 = D_800c76b0.f19D3C;
            *(s8 *)((s8 *)arg0 + 0x2C3) = 1;
        }
        temp_a1 = *(s32 *)((s8 *)arg0 + 0x290);
        if (((temp_a1 & 0xC0000000) == (s32)0x80000000)
            && ((u32)(temp_a1 & 0x3FFFFFFF) < *(u32 *)((s8 *)arg0 + 0x28C))
            && (*(s16 *)((s8 *)D_800c76b0.f19D3C + 0x1F2) >= 0x15)) {
            var_a2 = D_800c76b0.f19D3C;
            *(s8 *)((s8 *)arg0 + 0x2C3) = 1;
        }
    }
    return var_a2;
}

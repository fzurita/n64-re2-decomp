typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    u8 a;
    u8 b;
    u8 c;
    u8 pad;
} Slot4;

typedef struct {
    u8 pad0[0x19A3C];
    u32 f19A3C;
    u8 pad19A40[0x19A5C - 0x19A40];
    s32 f19A5C;
    u8 pad19A60[0x19C70 - 0x19A60];
    u16 f19C70;
    u8 pad19C72[0x2148E - 0x19C72];
    u8 f2148E;
    u8 pad2148F[0x214A8 - 0x2148F];
    u8 f214A8[0x21818 - 0x214A8];
    Slot4 f21818[12];
} GlobalC76B0;

typedef struct {
    u8 f00[8];
    u8 f08;
    u8 pad09[7];
    u8 f10;
    u8 pad11[0xA];
    u8 f1B;
    u8 pad1C[0x10];
    s16 f2C;
    u8 pad2E[0x358A - 0x2E];
    u8 f358A;
    u8 f358B;
} S_12bf98;

typedef struct {
    u8 pad0[0xF];
    u8 f0F;
    u8 pad10[0xF];
    u8 f1F;
    u8 pad20[0xF];
    u8 f2F;
    u8 pad30[0x50];
    u8 f80;
    u8 f81;
    u8 f82;
    u8 f83;
    s16 f84;
    s16 f86;
    u8 pad88[0x9F - 0x88];
    u8 f9F;
    u8 padA0[0xF];
    u8 fAF;
} SubCB4;

typedef struct {
    SubCB4 *arr[1];
    u8 pad04[4];
} EntCB4; /* stride 8 */

extern void func_80083758(void *, s32);
extern void func_80083780(void *, s32);
extern void func_8008b130(void);
extern GlobalC76B0 D_800c76b0;
extern s32 D_800e8dac;
extern S_12bf98 D_8012bf98;
extern EntCB4 D_80130cb4[];
extern u8 *D_80130d3c;

void func_8008b548(void) {
    func_8008b130();
    D_8012bf98.f10 = 0;
    D_8012bf98.f2C = 0;
    D_8012bf98.f1B = 0;
    D_8012bf98.f358A = 0;
    D_8012bf98.f358B = 0;
    D_8012bf98.f00[0] = 0;
    D_8012bf98.f00[1] = 0;
    D_8012bf98.f00[2] = 0;
    D_8012bf98.f00[3] = 0;
    D_8012bf98.f00[4] = 0;
    D_8012bf98.f00[5] = 0;
    D_8012bf98.f00[6] = 0;
    D_8012bf98.f00[7] = 0;
    if (D_800c76b0.f21818[D_8012bf98.f08].b != 0) {
        D_800c76b0.f19C70 |= 1;
    }
    if (D_800c76b0.f2148E & 1) {
        func_80083780(D_800c76b0.f214A8, 0x1F);
    } else {
        func_80083758(D_800c76b0.f214A8, 0x1F);
    }
    if (D_800c76b0.f19A5C & 0x40000000) {
        D_80130d3c[0x42] = 0x2C;
    } else {
        D_80130d3c[0x42] = 0x5F;
    }
    if (D_800c76b0.f19A5C >= 0) {
        if (D_800c76b0.f19A5C & 0x02000000) {
            SubCB4 *p = D_80130cb4[6].arr[0];
            if ((D_800c76b0.f19A3C & 0x200000) == 0) {
                func_80083758(&D_800e8dac, 4);
            }
            p->f0F = 0;
            p->f1F = 0;
            p->f2F = 0;
            p->f9F = 0;
            p = D_80130cb4[5].arr[0];
            p->f1F = 0;
            p->f9F = 0;
            p->fAF = 0;
        } else {
            SubCB4 *p = D_80130cb4[6].arr[0];
            p->f0F = 1;
            p->f1F = 1;
            p->f2F = 1;
            p->f9F = 1;
            p = D_80130cb4[5].arr[0];
            p->f1F = 1;
            p->f9F = 1;
            p->fAF = 1;
        }
    } else {
        if (D_800c76b0.f19A5C & 0x42000000) {
            SubCB4 *p = D_80130cb4[6].arr[0];
            p->f80 = 0x30;
            p->f81 = 0x48;
            p->f82 = 0x28;
            p->f83 = 0x21;
            p->f84 = 0x67;
            p->f86 = 0x67;
            if ((D_800c76b0.f19A3C & 0x200000) == 0) {
                func_80083758(&D_800e8dac, 4);
            }
            p->f0F = 0;
            p->f1F = 0;
            p->f2F = 0;
            p->f9F = 0;
            p = D_80130cb4[5].arr[0];
            p->f1F = 0;
            p->f9F = 0;
            p->fAF = 0;
        } else {
            SubCB4 *p = D_80130cb4[6].arr[0];
            p->f80 = 0x28;
            p->f81 = 0x78;
            p->f82 = 0x14;
            p->f83 = 0x12;
            p->f84 = 0x7B;
            p->f86 = 0x66;
            p->f0F = 1;
            p->f1F = 1;
            p->f2F = 1;
            p->f9F = 1;
            p = D_80130cb4[5].arr[0];
            p->f1F = 1;
            p->f9F = 1;
            p->fAF = 1;
        }
    }
}

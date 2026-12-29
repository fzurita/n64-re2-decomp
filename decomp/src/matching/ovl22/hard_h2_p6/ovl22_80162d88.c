typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef unsigned long long u64;
typedef long long s64;
typedef float f32;
typedef double f64;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    u8 pad00[0x18000];
    struct {
        u8 pad00[0x284];
        s32 f284;
        u8 pad288[0x78];
        void (*f300)(void);
        u8 pad304[0x1738];
        u32 f1A3C;
        u8 pad1A40[0x264];
        s32 f1CA4;
        s32 f1CA8;
    } s18000;
    u8 pad19CAC[0x6354];
    struct {
        u8 pad00[0x15F8];
        s16 f15F8;
        s16 f15FA;
    } s20000;
} GameState;

typedef struct {
    u32 f00;
    u8 f04;
    u8 f05;
    u8 f06;
    u8 f07;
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
    u8 pad13C[0x68];
    s32 f1A4;
    u8 pad1A8[2];
    u16 f1AA;
    u8 pad1AC[0x3C];
    s32 f1E8;
    u8 pad1EC[6];
    s16 f1F2;
    u8 pad1F4[0x14];
    u8 f208[0x10];
    s32 f218;
    s32 f21C;
    s32 f220;
    s32 f224;
    s32 f228;
    u8 pad22C[8];
    u32 *f234;
    u8 pad238[0x1C];
    void *f254;
    u8 pad258[4];
    s8 f25C;
    s8 f25D;
    u8 pad25E[6];
    s16 f264;
    u8 pad266[2];
    s16 f268;
    u8 pad26A[2];
    s16 f26C;
    u8 pad26E[0x16];
    s32 f284;
    u8 pad288[2];
    s16 f28A;
    u8 pad28C[0x18];
    void (*f2A4)(void);
    u8 pad2A8[0x10];
    s16 f2B8;
    s16 f2BA;
    s32 f2BC;
    u16 f2C0;
    u8 pad2C2[2];
    s8 f2C4;
    u8 pad2C5[1];
    s8 f2C6;
    s8 f2C7;
    s8 f2C8;
    s8 f2C9;
} Work;

extern void func_800339dc(void *, s32, s32, s32, void *);
extern void func_80089d54(Work *, s32, s32, s32);
extern s32 ovl22_80161cf0(Work *, s32);
extern void ovl22_80162d6c(void);
extern void ovl22_80165d24(void);

extern GameState D_800c76b0;
extern s32 D_800e1130;
extern u16 ovl22_D_801661f4[];
extern u8 ovl22_D_80166824[];

void ovl22_80162d88(Work *arg0, s32 arg1, s32 arg2) {
    s32 room;
    u8 *p2;
    u32 *parts;

    parts = arg0->f234;
    if ((arg0->f1AA & 0xF) != 7) {
        s32 tmp;
        tmp = arg0->f21C;
        arg0->f21C = arg0->f1A4;
        arg0->f1A4 = tmp;
        arg1 = tmp;
        tmp = arg0->f220;
        arg0->f220 = arg0->f218;
        arg0->f218 = tmp;
        arg2 = tmp;
    }

    D_800c76b0.s18000.f300 = ovl22_80165d24;
    *(s32 *)&arg0->f04 = 0x01010000;
    arg0->f2C0 = 0;
    arg0->f1E8 = 0xFF000000;
    if (arg0->f1AA & 0x4000) {
        arg0->f05 = ovl22_D_80166824[arg0->f1AA & 0xF];
    }

    switch ((arg0->f1AA & 0x300) >> 8) {
    case 0:
        arg0->f1F2 = 0x4F1A;
        break;
    case 1:
        arg0->f2C0 |= 6;
        if (D_800c76b0.s18000.f1A3C & 0x20) {
            arg0->f1F2 = ovl22_D_801661f4[10] + 0x4E20;
        } else {
            arg0->f1F2 = ovl22_D_801661f4[0] + 0x4E20;
        }
        break;
    case 2:
        arg0->f2C0 |= 0x4B;
        if (D_800c76b0.s18000.f1A3C & 0x20) {
            arg0->f1F2 = ovl22_D_801661f4[11] + 0x4E20;
        } else {
            arg0->f1F2 = ovl22_D_801661f4[1] + 0x4E20;
        }
        break;
    case 3:
        arg0->f2C0 |= 0x1A;
        if (D_800c76b0.s18000.f1A3C & 0x20) {
            arg0->f1F2 = ovl22_D_801661f4[12] + 0x4E20;
        } else {
            arg0->f1F2 = ovl22_D_801661f4[2] + 0x4E20;
        }
        break;
    }

    room = ((D_800c76b0.s20000.f15F8 + 1) << 8) + D_800c76b0.s20000.f15FA;
    if (room == 0x117) {
        if (D_800c76b0.s18000.f1A3C & 0x20) {
            arg0->f1F2 = ovl22_D_801661f4[13] + 0x4E20;
        } else {
            arg0->f1F2 = ovl22_D_801661f4[3] + 0x4E20;
        }
        arg0->f1AA = (arg0->f1AA & 0xFCFF) | 0x100;
    }
    if (room == 0x10D) {
        if (D_800c76b0.s18000.f1A3C & 0x20) {
            arg0->f1F2 = ovl22_D_801661f4[14] + 0x4E20;
        } else {
            arg0->f1F2 = ovl22_D_801661f4[4] + 0x4E20;
        }
        arg0->f1AA = (arg0->f1AA & 0xFCFF) | 0x100;
    }
    if (room == 0x507) {
        if (D_800c76b0.s18000.f1A3C & 0x20) {
            arg0->f1F2 = ovl22_D_801661f4[15] + 0x4E20;
        } else {
            arg0->f1F2 = ovl22_D_801661f4[5] + 0x4E20;
        }
        arg0->f1AA = (arg0->f1AA & 0xFCFF) | 0x100;
    }
    if (room == 0x109) {
        if (D_800c76b0.s18000.f1A3C & 0x20) {
            arg0->f1F2 = ovl22_D_801661f4[16] + 0x4E20;
        } else {
            arg0->f1F2 = ovl22_D_801661f4[6] + 0x4E20;
        }
        arg0->f1AA = (arg0->f1AA & 0xFCFF) | 0x100;
    }
    if (room == 0x20D) {
        if (D_800c76b0.s18000.f1A3C & 0x20) {
            arg0->f1F2 = ovl22_D_801661f4[17] + 0x4E20;
        } else {
            arg0->f1F2 = ovl22_D_801661f4[7] + 0x4E20;
        }
        arg0->f1AA = (arg0->f1AA & 0xFCFF) | 0x100;
    }
    if (room == 0x20C) {
        if (D_800c76b0.s18000.f1A3C & 0x20) {
            arg0->f1F2 = ovl22_D_801661f4[18] + 0x4E20;
        } else {
            arg0->f1F2 = ovl22_D_801661f4[8] + 0x4E20;
        }
        arg0->f1AA = (arg0->f1AA & 0xFCFF) | 0x200;
    }
    if (room == 0x602) {
        if (D_800c76b0.s18000.f1A3C & 0x20) {
            arg0->f1F2 = ovl22_D_801661f4[19] + 0x4E20;
        } else {
            arg0->f1F2 = ovl22_D_801661f4[9] + 0x4E20;
        }
        arg0->f1AA = (arg0->f1AA & 0xFCFF) | 0x200;
    }

    arg0->f00 = 1;
    arg0->f26C = 0;
    arg0->f268 = 0;
    arg0->f264 = 0;
    arg0->f2BA = 0;
    arg0->f2B8 = 0;
    arg0->f2C4 = 0;
    arg0->f2BC = 0;
    arg0->f2C6 = 0;
    arg0->f2C7 = 0;
    arg0->f2C8 = 0;
    arg0->f2C9 = 0;
    D_800c76b0.s18000.f1CA4 = arg0->f224;
    D_800c76b0.s18000.f1CA8 = arg0->f228;
    arg0->f25D = 9;
    arg0->f254 = &D_800e1130;
    arg0->f25C = 0;
    p2 = (u8 *)arg0->f234 + 0x34E * 4;
    *(s16 *)(p2 + 0x134) = 0x14;
    *(s16 *)(p2 + 0x136) = 0x14;
    *(s16 *)(p2 + 0x138) = 0x230;
    *(s16 *)(p2 + 0x13A) = 0x138;
    *(s16 *)(p2 + 0x130) = 0;
    *(s16 *)(p2 + 0x132) = 0;
    arg0->f1E8 = 0x01000000;
    func_80089d54(arg0, arg1, arg2, 0x100);
    *parts |= 0x4000;
    arg0->f2A4 = ovl22_80162d6c;
    D_800c76b0.s18000.f284 = ovl22_80161cf0(arg0, D_800c76b0.s18000.f284);
        arg0->f12C = 0x2BC;
    arg0->f134 = -0x6A4;
    arg0->f13A = 0x6A4;
        arg0->f284 = 1;
    arg0->f28A = 0x320;
    {
        u32 tmp = arg0->f00;
        arg0->f136 = 0x2BC;
        arg0->f12E = 0x2BC;
        arg0->f138 = 0x2BC;
        arg0->f130 = 0;
        arg0->f132 = 0;
        arg0->f00 = tmp | 0x1C000000;
    }
    func_800339dc(arg0->f208, 0, 0x02EE0226, 0, &arg0->f28);
}

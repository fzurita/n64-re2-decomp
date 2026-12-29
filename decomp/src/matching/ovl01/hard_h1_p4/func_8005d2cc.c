typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    s16 v[5];
} Init10;

typedef struct {
    s16 x, y, z;
} Vec3s;

typedef struct {
    u8 f0, f1, f2;
} Entry3;

typedef struct {
    u8 pad0[0x18210];
    s8 f18210;
    u8 pad18211[0x1869];
    u16 f19A7A;
} GlobalC76B0;

typedef struct {
    u8 pad0[0x1028];
    u8 f1028[0x38];
    u8 f1060[0x18];
    s32 f1078;
    u8 pad107C[0x44C];
    u8 f14C8[0x18];
    s32 f14E0;
} Sub234;

typedef struct {
    u32 f0;
    u8 pad4[2];
    union {
        s16 s;
        struct {
            u8 hi;
            u8 lo;
        } b;
    } f6;
    u8 f8;
    u8 pad9[0x5D];
    s16 f66;
    u8 pad68[0x140];
    s16 f1A8;
    u16 f1AA;
    u8 pad1AC[0x34];
    s32 f1E0;
    s16 f1E4;
    u8 pad1E6[2];
    s32 f1E8;
    u8 pad1EC[4];
    u16 f1F0;
    u8 pad1F2[0x42];
    Sub234 *f234;
    u8 pad238[0x26];
    s16 f25E;
} Player5D;

extern void func_80032b5c(Player5D *, s32);
extern void func_800334c8(Player5D *, s32, s32, s32);
extern u32 func_80033604(void);
extern void func_80037780(u32, s32, void *, Vec3s *);
extern void func_80059f1c(Player5D *, void *);
extern void func_8005ab10(Player5D *, void *);
extern void func_8005ab48(Player5D *, u32, void *);
extern void func_8005bdf4(Player5D *, s32, s32);
extern void func_8005c3e8(Player5D *);
extern void func_8005d700(Player5D *);
extern s32 func_80089d54(Player5D *, s32, s32, s32);

typedef struct {
    u32 a, b;
} S8;

extern Init10 D_800b90ac;
extern GlobalC76B0 D_800c76b0;
extern s8 D_8010dc05;
extern s8 D_8010dc06;
extern S8 D_80110370[][3];
extern Entry3 D_80110e24[];
extern u8 D_80111024[];
extern void (*D_8011102c[])(Player5D *);
extern void (*D_80111078[])(Player5D *);

void func_8005d2cc(Player5D *arg0, s32 arg1, s32 arg2, s32 arg3) {
    Init10 sp10 = D_800b90ac;
    Vec3s sp20;
    s32 stick;

    if (arg0->f6.b.lo == 0) {
        arg0->f6.b.lo = 1;
        arg0->f1E8 = (sp10.v[arg0->f1F0 >> 13] << 24) + 0x700;
        D_800c76b0.f19A7A |= 1;
        D_8011102c[(arg0->f1AA & 0xFFF) - 1](arg0);
        {
            s32 a2;
            if ((arg0->f8 == 8 || arg0->f8 == 10) && (a2 = arg0->f1AA & 0xFFF) == 2) {
                { u32 z = (u32)arg0; if ((z << 1) & 1U) { a2 = 0; } }
                func_8005bdf4(arg0, arg0->f234->f1078, a2);
            } else {
                func_8005bdf4(arg0, arg0->f234->f14E0, arg0->f1AA & 0xFFF);
            }
        }
        func_8005ab10(arg0, &D_80110370[arg0->f1AA & 0xFFF][D_80111024[arg0->f0 >> 29]]);
        arg0->f1E0 = 0;
        arg0->f1E4 = 0;
        func_80059f1c(arg0, arg0->f234->f1028);
        func_8005d700(arg0);
    }

    {
        s32 wpn = arg0->f1AA & 0xFFF;
        if (wpn < 9 || wpn >= 13) {
            u32 idx = wpn & 0xFFFF;
            func_8005ab48(arg0, ((idx - 1) << 16) | (arg0->f0 >> 29), &D_80110370[idx][D_80111024[arg0->f0 >> 29]]);
        }
    }

    stick = D_800c76b0.f18210;
    if ((arg3 & 8) || stick < D_8010dc06) {
        arg0->f66 -= 8;
    }
    if ((arg3 & 2) || D_8010dc05 < stick) {
        arg0->f66 += 8;
    }
    if ((arg3 & 0x100) == 0 && (u32)(D_80110e24[(arg0->f1AA & 0xFFF) - 1].f2 & 0x7F) < *((u8 *)arg0 + 0x1E9)) {
        arg0->f6.s = 0x100;
        arg0->f1E0 = 0;
        arg0->f1E4 = 0;
        return;
    }

    {
        s32 wpn2 = arg0->f1AA & 0xFFF;
        if (wpn2 == 8 || wpn2 == 6) {
            func_800334c8(arg0, arg1, arg2, 0);
        }
    }
    if (func_80089d54(arg0, arg1, arg2, 0x200) != 0) {
        arg0->f6.s = 0x100;
        arg0->f1E0 = 0;
        arg0->f1E4 = 0;
    }
    if (arg0->f1A8 != 0) {
        if (arg0->f1A8 < arg0->f25E) {
            u8 t = *((u8 *)arg0 + 0x1E9);
            if (t < 6U && (t & 1)) {
                func_8005c3e8(arg0);
            }
        }
        {
            Sub234 *sub = arg0->f234;
            sp20.x = 0;
            sp20.y = 300;
            sp20.z = 0;
            if (arg0->f1A8 < sub->f1078 + 300) {
                func_80037780(((func_80033604() & 0xFF) * 4 + 0x60C) | 0x1A000000, arg0->f66, sub->f1060, &sp20);
            }
            sub = arg0->f234;
            if (arg0->f1A8 < sub->f14E0 + 200) {
                func_80037780(((func_80033604() & 0xFF) * 4 + 0x60C) | 0x1A000000, arg0->f66, sub->f14C8, &sp20);
            }
        }
    }
    func_80032b5c(arg0, 0);
    D_80111078[(arg0->f1AA & 0xFFF) - 1](arg0);
}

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
    u8 pad0[0x18210];
    s8 f18210;
    u8 pad18211[0x184B];
    s32 f19A5C;
    u8 pad19A60[0x1A];
    u16 f19A7A;
} Sys61CCC;

typedef struct {
    u8 pad0[6];
    s16 f06;
    u8 pad08[0x5E];
    s16 f66;
    u8 pad68[0x140];
    s16 f1A8;
    u16 f1AA;
    u8 pad1AC[0x34];
    s32 f1E0;
    s16 f1E4;
    u8 pad1E6[2];
    union {
        s32 w;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } f1E8;
    u8 pad1EC[0x48];
    s32 f234;
    u8 pad238[0x26];
    s16 f25E;
    u8 pad260[0x14];
    s32 f274;
} Player61CCC;

typedef struct {
    u8 f00;
    u8 f01;
    u8 f02;
} Entry61CCC;

typedef struct {
    s32 a;
    s32 b;
} Ent8;

typedef struct {
    s8 v[3];
} Arr3;

extern void func_80032b5c(Player61CCC *, s32);
extern void func_800334c8(Player61CCC *, s32, s32, s32);
extern void func_80037780(s32, s32, s32, s16 *);
extern void func_8005ab10(Player61CCC *, void *);
extern s32 func_8005ab48(Player61CCC *, s32, void *);
extern void func_8005c3e8(Player61CCC *);
extern void func_8005d700(Player61CCC *);
extern s32 func_80089d54(Player61CCC *, s32, s32, s32);
extern void func_8008cea0(s32, s32);

extern Arr3 D_800b9138;
extern Sys61CCC D_800c76b0;
extern s8 D_8010dc05;
extern s8 D_8010dc06;
extern Ent8 D_80110370[];
extern Entry61CCC D_80110e24[];
extern u8 D_80111024[];
extern void (*D_8011102c[])(Player61CCC *);

void func_80061ccc(Player61CCC *p, s32 arg1, s32 arg2, s32 arg3) {
    s16 sp10[3];
    Arr3 sp18 = D_800b9138;
    u8 st = ((u8 *)p)[7];
    s32 stick;

    switch (st) {
    case 0:
        {
            u8 i;
            ((u8 *)p)[7] = 1;
            p->f1E8.w = 0x0A000700;
            D_800c76b0.f19A7A |= 1;
            D_8011102c[(p->f1AA & 0xFFF) - 1](p);
            i = 2;
            do {
                u8 idx = sp18.v[i];
                s32 off = (p->f1AA & 0xFFF) * 0x18;
                u32 base = (u32)&D_80110370[D_80111024[idx]];
                void *ptr = (void *)(off + base);
                func_8005ab10(p, ptr);
                p->f274 = func_8005ab48(p, (((p->f1AA & 0xFFF) - 1) << 16) | idx | 0x8000, ptr);
                if (p->f274 != 0) {
                    break;
                }
            } while (--i != 0);
            func_8008cea0(p->f1AA & 0xFFF, 0);
        }
        /* fallthrough */
    case 1:
        if (func_80089d54(p, arg1, arg2, 0x200) != 0) {
            p->f06 = 0x100;
        }
        if (p->f1E8.b.b1 == 4 && p->f274 != 0) {
            ((u8 *)p)[7] = 2;
            p->f1E8.w = 0x0B000000;
            func_8008cea0(p->f1AA & 0xFFF, 1);
            func_8005d700(p);
        }
        if (p->f1E8.b.b1 == 1) {
            s32 m = p->f234;
            sp10[0] = 0x82;
            sp10[1] = 0x514;
            sp10[2] = 0;
            func_80037780(0x01281800, 0, m + 0x1060, sp10);
            if (p->f1E8.b.b1 == 1 && p->f274 == 0) {
                m = p->f234;
                sp10[0] = 0x82;
                sp10[1] = 0x6B8;
                sp10[2] = 0;
                func_80037780(0x06031000, p->f66, m + 0x1060, sp10);
            }
        }
        if (p->f1A8 != 0 && p->f1A8 < p->f25E) {
            if (p->f1E8.b.b1 < 6 && (p->f1E8.b.b1 & 1)) {
                func_8005c3e8(p);
            }
        }
        break;
    case 2:
        func_800334c8(p, arg1, arg2, 0);
        if (func_80089d54(p, arg1, arg2, 0x200) != 0) {
            p->f06 = 0x100;
            p->f1E0 = 0;
            p->f1E4 = 0;
        }
        func_80032b5c(p, 0);
        if (p->f1A8 != 0 && p->f1A8 < p->f25E) {
            if (p->f1E8.b.b1 < 6 && (p->f1E8.b.b1 & 1)) {
                func_8005c3e8(p);
            }
        }
        if (p->f1E8.b.b1 == 1) {
            s32 m = p->f234;
            sp10[0] = 0x82;
            sp10[1] = 0x6B8;
            sp10[2] = 0;
            func_80037780(0x06021000, p->f66, m + 0x1060, sp10);
        }
        D_800c76b0.f19A5C &= ~0x80;
        break;
    }
    stick = D_800c76b0.f18210;
    if ((arg3 & 8) || (stick < D_8010dc06)) {
        p->f66 -= 8;
    }
    if ((arg3 & 2) || (D_8010dc05 < stick)) {
        p->f66 += 8;
    }
    if (!(arg3 & 0x100)) {
        if ((D_80110e24[(p->f1AA & 0xFFF) - 1].f02 & 0x7F) < p->f1E8.b.b1) {
            p->f06 = 0x100;
        }
    }
}

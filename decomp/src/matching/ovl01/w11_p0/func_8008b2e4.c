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
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
} Slot4;

typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
} Entry3;

typedef struct {
    u8 pad0[8];
    u8 f08;
    u8 pad09;
    u8 f0A;
} Global12BF98;

typedef struct {
    u8 pad0[0x19A3C];
    u32 f19A3C;
    u8 pad19A40[0x1C];
    s32 f19A5C;
    u8 pad19A60[0x28];
    u8 f19A88;
    u8 pad19A89[0x79FF];
    u8 f21488;
    u8 pad21489[0x1F];
    s32 f214A8;
    u8 pad214AC[0x378];
    u8 f21824;
    u8 f21825;
    u8 f21826;
    u8 pad21827[0x11D];
    u8 f21944[24];
    u8 pad2195C[7];
    u8 f21963[8];
    u8 f2196B;
} GlobalC76B0;

extern void func_80083758(void *, s32);
extern void func_80083780(void *, s32);
extern GlobalC76B0 D_800c76b0;
extern s32 D_800e8b58;
extern s32 D_800e8ce0;
extern Slot4 D_800e8ec8[11];
extern Slot4 D_800e8ef4[64];
extern Entry3 D_8012bd90[];
extern Global12BF98 D_8012bf98;
extern u8 D_80160c18;

void func_8008b2e4(void) {
    Slot4 *slot;
    s32 i;
    s32 base;
    Global12BF98 *bf;

    slot = D_800e8ec8;
    i = 11;
    base = 0;
    bf = &D_8012bf98;
    if (D_800c76b0.f19A5C < 0) {
        base = 11;
    }
    if (D_800c76b0.f19A88 == 12) {
        base = 22;
    }
    if (D_800c76b0.f19A88 == 13) {
        base = 33;
    }
    do {
        Entry3 *e;
        i--;
        e = &D_8012bd90[i + base];
        slot[i].f0 = e->f0;
        slot[i].f1 = e->f1;
        slot[i].f2 = e->f2;
    } while (i != 0);
    i = 64;
    slot = D_800e8ef4;
    {
        u8 v = D_8012bd90[base].f0;
        bf->f08 = 0;
        bf->f0A = v;
    }
    do {
        i--;
        slot[i].f0 = 0;
        slot[i].f1 = 0;
        slot[i].f2 = 0;
    } while (i != 0);
    D_800c76b0.f21488 = 8;
    D_800c76b0.f214A8 = 0;
    func_80083758(&D_800e8b58, 18);
    func_80083780(&D_800e8ce0, 126);
    i = 24;
    do {
        i--;
        D_800c76b0.f21944[i] = 0xFF;
    } while (i != 0);
    if (D_80160c18 == 0) {
        i = 8;
        do {
            i--;
            D_800c76b0.f21963[i] = 0;
        } while (i != 0);
        D_800c76b0.f2196B = 0xFF;
    }
    if (D_800c76b0.f19A5C & 0x04000000) {
        if (!(D_800c76b0.f19A3C & 0x200000) && !(D_800c76b0.f19A5C & 0x40000000)) {
            if (D_800c76b0.f19A5C >= 0) {
                D_800c76b0.f21944[0] = 23;
            } else {
                D_800c76b0.f21944[0] = 24;
            }
        }
        D_800c76b0.f21824 = 20;
        D_800c76b0.f21825 = 120;
        D_800c76b0.f21826 = 0;
        slot[1].f0 = 35;
        slot[1].f1 = 1;
        slot[1].f2 = 0;
        slot[2].f0 = 35;
        slot[2].f1 = 1;
        slot[2].f2 = 0;
        slot[3].f0 = 35;
        slot[3].f1 = 1;
        slot[3].f2 = 0;
    }
}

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
    u8 pad_0[0x18534];
    s32 unk_18534;
    u8 pad_18538;
    u8 unk_18539;
    u8 pad_1853A[0x19A3C - 0x1853A];
    s32 unk_19A3C;
    u8 pad_19A40[0x19A5C - 0x19A40];
    s32 unk_19A5C;
    u8 pad_19A60[0x19A88 - 0x19A60];
    u8 unk_19A88;
    u8 pad_19A89[0x19AAA - 0x19A89];
    u16 unk_19AAA;
    u16 pad_19AAC;
    u16 unk_19AAE;
    u16 pad_19AB0;
    u16 unk_19AB2;
    u8 pad_19AB4[0x19AE6 - 0x19AB4];
    u16 unk_19AE6;
    u8 pad_19AE8[0x19C72 - 0x19AE8];
    u16 unk_19C72;
    u8 pad_19C74[0x19D34 - 0x19C74];
    u16 unk_19D34;
    u8 unk_19D36;
    u8 pad_19D37[0x21480 - 0x19D37];
    s32 unk_21480;
    u8 pad_21484[0x21489 - 0x21484];
    u8 unk_21489;
    u8 unk_2148A;
    u8 pad_2148B;
    u8 unk_2148C;
    u8 unk_2148D;
    u8 unk_2148E;
    u8 unk_2148F;
    u16 unk_21490;
    u16 pad_21492;
    s32 unk_21494;
    u8 unk_21498;
    u8 unk_21499;
    u16 unk_2149A;
    u8 pad_2149C[0x214A2 - 0x2149C];
    u16 unk_214A2;
    u16 unk_214A4;
    u16 unk_214A6;
    u8 pad_214A8[0x2195C - 0x214A8];
    u16 unk_2195C;
} GlobalC76B0;

typedef struct {
    u8 pad[8];
    u8 unk_8;
    u8 pad9;
    u8 unk_A;
} Global12BF98;

extern s32 func_8006bb0c();
extern GlobalC76B0 D_800c76b0;
extern u8 D_800e923e;
extern u8 D_80119e73;
extern u8 D_80119e74;
extern Global12BF98 D_8012bf98;

void ovl04_8017f61c(void) {
    GlobalC76B0 *g = &D_800c76b0;

    g->unk_2148A = g->unk_19A88;
    g->unk_214A2 = g->unk_19AAA;
    g->unk_214A4 = g->unk_19AAE;
    g->unk_214A6 = g->unk_19AB2;
    g->unk_2195C = g->unk_19AE6;
    if (g->unk_19A3C & 0x200000) {
        g->unk_21480 = 0;
    } else {
        g->unk_21480 += func_8006bb0c(-1) - g->unk_18534;
        g->unk_18534 = func_8006bb0c(-1);
    }
    g->unk_21498 = D_8012bf98.unk_A;
    g->unk_21499 = D_8012bf98.unk_8;
    if (D_800c76b0.unk_19A3C & 0x20) {
        D_800c76b0.unk_19A5C |= 0x04000000;
    }
    g->unk_21494 = g->unk_19A5C;
    g->unk_2149A = g->unk_19C72;
    g->unk_2148F = g->unk_19D36;
    g->unk_21490 = g->unk_19D34;
    g->unk_2148C = D_80119e73;
    g->unk_2148D = D_80119e74;
    g->unk_21489 = g->unk_18539;
    g->unk_2148E = D_800e923e;
}

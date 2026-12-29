typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    s16 f00;
    s16 f02;
    s16 f04;
    s16 f06;
    u8 pad08[6];
} Entry21;

typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x288];
        u8 *f288;
        u8 pad28C[0x2AC];
        u8 f538;
        u8 pad539[0x1503];
        u32 f1A3C;
        u8 pad1A40[0x20];
        u32 f1A60;
        u8 pad1A64[0x21];
        u8 f1A85;
        u8 pad1A86[0x26];
        s32 f1AAC;
        u8 pad1AB0[0x1C2];
        s16 f1C72;
        u8 pad1C74[0xCC];
        void *f1D40;
    } s18000;
} GameState;

typedef struct {
    u32 f00;
    u32 f04;
    u8 pad08[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x170];
    s32 f1A4;
    u8 pad1A8[0x4A];
    s16 f1F2;
    u8 pad1F4[0x24];
    s32 f218;
    u8 pad21C[0x53];
    u8 f26F;
    u8 pad270[0x1C];
    u32 f28C;
    u8 pad290[0x2A];
    u16 f2BA;
    u8 pad2BC[6];
    u8 f2C2;
    u8 f2C3;
    u8 f2C4;
} Work21;

typedef struct {
    u8 pad0[4];
    u8 f04_b0;
    u8 f05;
    u8 f06;
    u8 f07;
} Work21Bytes;

extern void func_80033648(void *);
extern void func_8004da40(void *, void *);
extern void func_80052bd0(s32, s32);
extern void func_80052c6c(s32, s32, s32);
extern void ovl21_801636e4(void *, s32, s32, s32);

extern GameState D_800c76b0;
extern s32 ovl21_D_80163860[];
extern void (*ovl21_D_801638ec[])(void *, s32, s32);
extern Entry21 ovl21_D_8016393c[];
extern u32 ovl21_D_80163b04;
extern s32 ovl21_D_80163b08;
extern s32 ovl21_D_80163b0c;
extern u32 ovl21_D_80163b10;

void ovl21_80161cf0(Work21 *arg0) {
    Entry21 *ent = &ovl21_D_8016393c[arg0->f2C2];

    if (arg0 == D_800c76b0.s18000.f1D40) {
        if (ovl21_D_80163b04 != 0) {
            if (D_800c76b0.s18000.f1C72 > 0 && !(D_800c76b0.s18000.f1A3C & 0x04000000)) {
                func_80052c6c(1, ovl21_D_80163860[ovl21_D_80163b04], 0);
                ovl21_D_80163860[32] = 0xBE;
            } else {
                func_80052c6c(1, ovl21_D_80163860[32], 0);
                if (D_800c76b0.s18000.f538 != 0 && ovl21_D_80163860[31] != 0) {
                    ovl21_D_80163860[32]--;
                }
                ovl21_D_80163b10++;
            }
        }
    }
    if ((arg0->f04 & ~0xFF) == 0x01030100) {
        arg0->f28 = ent->f02;
        arg0->f2C = ent->f04;
        arg0->f30 = ent->f06;
    }
    if (!(D_800c76b0.s18000.f1A60 & 0x20000000)) {
        if (arg0->f26F & 0x7F) {
            arg0->f26F--;
        }
        ovl21_D_801638ec[((Work21Bytes *)arg0)->f04_b0](arg0, arg0->f1A4, arg0->f218);
        func_80033648(arg0);
        if (arg0->f2BA & 8) {
            if (arg0->f28 >= -0x1C83) {
                arg0->f28 = -0x1C84;
            }
            if (arg0->f28 < -0x6978) {
                arg0->f28 = -0x6978;
            }
            if (arg0->f28C < 0x226U && (D_800c76b0.s18000.f1AAC - 0x20) < arg0->f2C && arg0->f2C3 == 0) {
                if ((u32)(D_800c76b0.s18000.f1A85 - 1) < 4U) {
                    arg0->f2C3 = 1;
                    arg0->f1F2 = -1;
                    arg0->f2BA |= 4;
                    arg0->f00 |= 0xA;
                    if (ovl21_D_80163b10 < 0xA0U) {
                        func_80052bd0(2, 0);
                    }
                    arg0->f04 = 0x03000000;
                }
            }
        }
        if (ovl21_D_80163b04 < 3U) {
            ovl21_D_80163b0c = 0;
        }
        if (ovl21_D_80163b08 != 0 && !(arg0->f2BA & 1)) {
            arg0->f04 = 0x01020000;
        }
        if (arg0->f2C4 != 0) {
            if (arg0->f2C4 == 1) {
                ovl21_801636e4(arg0, 6, 0, 0xC00);
            }
            arg0->f2C4--;
        }
        func_8004da40(arg0, D_800c76b0.s18000.f288 + 0x28);
    }
}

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
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
} Slot8def4;

typedef struct {
    u8 pad0[0x19C70];
    u16 f19C70;
    s16 f19C72;
    u8 pad19C74[0xA];
    s16 f19C7E;
    u8 pad19C80[0xB4];
    s16 f19D34;
    u8 pad19D36[0x7768];
    u16 f2149E;
    u8 pad214A0[0x12C];
    u16 f215CC;
    u8 pad215CE[0x24A];
    Slot8def4 slots[10];
} S_c76b0;

typedef struct {
    u8 pad0[0xD00C];
    u8 fD00C;
} S_fe288;

typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    u8 f4;
    u8 f5;
    u8 f6;
    u8 f7;
    u8 f8;
    u8 f9;
    u8 fA;
    u8 fB;
    u8 fC;
    u8 padD[9];
    u8 f16;
    u8 pad17[0x4B];
    s8 f62;
    u8 pad63[0x3525];
    s16 f3588;
} S_bf98;

extern void func_8004ac04(u32, u32, s32, s32);
extern s32 func_800837ac(void *, u32);
extern void func_8008c314(u32, s32, s32, s32);
extern void func_8008cc1c(u32);

extern S_c76b0 D_800c76b0;
extern s32 D_800e1114;
extern S_fe288 D_800fe288;
extern S_bf98 D_8012bf98;

void func_8008def4(void) {
    S_bf98 *bf = &D_8012bf98;
    S_c76b0 *g = &D_800c76b0;
    s16 heal;

    bf->f16 = 0;
    if (g->slots[bf->fC].f0 < 20) {
        bf->f2 = 4;
        bf->f3 = 0;
        if (bf->f8 == bf->fC) {
            bf->f8 = 0x80;
            bf->fA = 0;
        } else {
            bf->f8 = bf->fC;
            bf->fA = g->slots[bf->fC].f0;
        }
        return;
    }

    switch (bf->f4) {
        case 0:
            if (g->slots[bf->fC].f0 < 30) {
                func_8004ac04(0x00AF0010, 0xE400, 5, 0);
                bf->f4 = 1;
                break;
            }
            switch (g->slots[bf->fC].f0) {
                case 35:
                    g->f2149E++;
                    bf->f3588 = g->f19C7E;
                m1_f62:
                    bf->f62 = 1;
                    break;
                case 38:
                    bf->f3588 = g->f19C7E >> 2;
                    goto m1_f62;
                case 40:
                    bf->f3588 = 0;
                    g->f19D34 = 0;
                    bf->f62 = 2;
                    break;
                case 41:
                    bf->f3588 = g->f19C7E >> 1;
                    goto m1_f62;
                case 42:
                    bf->f3588 = g->f19C7E;
                    goto m1_f62;
                case 43:
                    heal = g->f19C7E >> 2;
                    goto m3;
                case 44:
                    bf->f3588 = g->f19C7E;
                    goto m1_f62;
                case 45:
                    heal = g->f19C7E >> 1;
                    goto m3;
                case 46:
                    heal = g->f19C7E;
                m3:
                    do { bf->f3588 = heal; } while (0);
                    g->f19D34 = 0;
                    bf->f62 = 3;
                    break;
                default:
                    goto do_default;
            }
            bf->f4 = 4;
            break;
        do_default:
            if (func_800837ac(&D_800e1114, g->slots[bf->fC].f0) != 0) {
                bf->f4 = 3;
            } else {
                func_8004ac04(0x00AF0010, 0xE400, 7, 0);
                bf->f4 = 1;
            }
            break;
        case 1:
            if (!(D_800fe288.fD00C & 0x80)) {
                bf->f2 = 4;
                bf->f3 = 0;
            }
            break;
        case 2:
            func_8008c314(bf->fC, 0, 0, 0);
            { u32 c = bf->fC; func_8008cc1c((c >> 1) + c); }
            bf->f3 = 1;
            bf->f4 = 2;
            bf->f6 = 0;
            bf->f5 = 0;
            break;
        case 3:
            g->f215CC = g->slots[bf->fC].f0;
            bf->f1 = 0;
            break;
        case 4:
            if (bf->f62 == 0) {
                bf->f4 = 2;
                g->f19C70 &= ~0x1000;
                g->f19C72 += bf->f3588;
                if (g->f19C72 >= g->f19C7E) {
                    g->f19C72 = g->f19C7E;
                }
            }
            break;
    }
}

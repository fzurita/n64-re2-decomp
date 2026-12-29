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
    u32 f00;
    u32 f04;
    u8 f08;
    u8 f09;
    s16 f0A;
    void *f0C;
    u32 f10;
} Sprt20;

typedef struct {
    Sprt20 arr[256];
    u8 pad1400[0xB400];
    Sprt20 *ptr;
} GlobalFE288;

typedef struct {
    u8 pad0[0x18204];
    s32 f18204;
} GlobalC76B0;

extern s32 func_80043868(s32, Sprt20 *, Sprt20 *);
extern GlobalC76B0 D_800c76b0;
extern s8 D_800f9ec0[];
extern GlobalFE288 D_800fe288;
extern s32 D_8010b2bc;

void func_8004c21c(s32 arg0, s32 arg1, u8 *arg2, s32 arg3) {
    Sprt20 *p;
    Sprt20 *end;
    u32 raw;
    s32 clut;
    s32 prop;
    u8 c;

    raw = arg3 & 0xF0;
    prop = arg3 & 0x4000;
    p = D_800fe288.ptr;
    c = *arg2;
    end = &D_800fe288.arr[256];
    clut = raw << 3;
    if (c != 0xFE) {
        do {
            s32 adv = 14;
            if (c != 0) {
                switch (*arg2) {
                case 0xF6:
                    arg0 += 7;
                    goto next;
                case 0xEE:
                    arg2++;
                    p->f09 = (u8)(*arg2 / 18U) * 14 - 0x2E;
                    break;
                case 0xEF:
                    arg2++;
                    p->f09 = (u8)(*arg2 / 18U) * 14;
                    break;
                case 0xF0:
                    arg2++;
                    p->f09 = (u8)(*arg2 / 18U) * 14 - 0x3C;
                    break;
                case 0xF5:
                    goto next;
                case 0xF7:
                case 0xFE:
                    return;
                default:
                    do { do { p->f09 = (u8)(*arg2 / 18U) * 14 + 0x1C; } while (0); } while (0);
                    if (((u32)arg2 << 1) & 1U) { prop = 1; }
                    if (prop != 0) {
                        raw = *arg2;
                        if (raw < 87) {
                            raw *= 2;
                            arg0 -= D_800f9ec0[raw];
                            adv = D_800f9ec0[raw + 1] + D_800f9ec0[raw];
                        }
                    }
                    break;
                }
                {
                    u8 u;
                    p->f00 = 0x64808080;
                    p->f10 = 0x000E000E;
                    p->f04 = arg1 | (arg0 << 16);
                    u = (u8)(*arg2 % 18U) * 14;
                    *((u8 *)p + 3) = 0;
                    p->f0A = clut;
                    p->f08 = u;
                    p->f0C = &D_8010b2bc;
                }
                p++;
                if (p == end) {
                    break;
                }
                arg0 += adv;
            } else {
                if (prop != 0) {
                    arg0 -= D_800f9ec0[0];
                    adv = D_800f9ec0[1] + D_800f9ec0[0];
                }
                arg0 += adv;
            }
        next:
            arg2++;
            c = *arg2;
        } while (c != 0xFE);
    }
    if (D_800fe288.ptr != p) {
        D_800c76b0.f18204 = func_80043868(D_800c76b0.f18204, D_800fe288.ptr, p);
    }
    D_800fe288.ptr = p;
}

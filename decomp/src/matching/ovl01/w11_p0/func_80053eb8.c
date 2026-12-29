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
    u8 pad0[0x18200];
    s32 f18200;
    u8 pad18204[0x334];
    u8 f18538;
} GlobalC76B0;

typedef struct {
    u32 f00;
    u32 f04;
    u32 f08;
    void *f0C;
    u32 f10;
} Sprt20;

typedef struct {
    u32 f00;
    u32 f04;
    u32 f08;
    u8 f0C;
    u8 f0D;
    u8 f0E;
    u8 f0F;
} Entry16;

extern void func_80043620(void);
extern s32 func_80043988(s32, void *, s32, s32);
extern void func_800540d4(void);
extern GlobalC76B0 D_800c76b0;
extern u8 *D_8010d940;
extern s32 D_8010d944;

void func_80053eb8(s32 arg0) {
    Sprt20 saved;
    u8 *base;
    Sprt20 *dst;
    Entry16 *src;
    Entry16 *end;
    Entry16 *mid;

    func_80043620();
    base = D_8010d940;
    dst = (Sprt20 *)(base + (D_800c76b0.f18538 * 0x1C70 + 0x19C0));
    src = (Entry16 *)(base + 0x300);
    end = src + arg0;
    mid = (Entry16 *)(base + 0x320);
    do {
        if (src->f0F != 0) {
            u32 d = src->f0D << 24;
            u8 c = src->f0E;
            u32 t = c + 0x64000000U;
            dst->f00 = d + t + (c << 8) + (c << 16);
            dst->f04 = src->f00;
            dst->f10 = src->f04;
            dst->f08 = src->f08;
            if (src->f0D != 0) {
                *((u8 *)dst + 3) = 2;
            } else {
                *((u8 *)dst + 3) = 0;
            }
            dst->f0C = &D_8010d944;
            if (src == mid) {
                saved = *dst;
            } else {
                D_800c76b0.f18200 = func_80043988(D_800c76b0.f18200, dst, 0, 0);
            }
            dst++;
        }
        src++;
    } while (src < end);
    if (*(u8 *)(base + 0x32F) != 0) {
        D_800c76b0.f18200 = func_80043988(D_800c76b0.f18200, &saved, 0, 0);
    }
    func_800540d4();
}

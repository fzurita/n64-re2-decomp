/* @rodata_f64 0x40dfffc000000000=D_800b9828 0x3fe0000000000000=D_800b9830 0x3ff0000000000000=D_800b9838 0x4042000000000000=D_800b9898 0x401c000000000000=D_800b98a0,D_800b98d0 0x402e000000000000=D_800b98a8,D_800b98d8 0x4020000000000000=D_800b98b0 0x4018000000000000=D_800b98b8,D_800b98c0 0x4022000000000000=D_800b98c8 */
typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    u8 f00;
    u8 pad01[0xB];
    u16 f0C;
    s16 f0E;
    u16 f10;
    u8 f12;
} ItemObj;

typedef struct {
    u8 pad00[0x368];
} Obj368;

typedef struct {
    u8 pad00[0x184B0];
    ItemObj *f184B0[64];
    u8 pad185B0[0x14AC];
    u32 f19A5C;
    u8 pad19A60[0x28];
    u8 f19A88;
    u8 pad19A89[0x883];
    struct {
        s32 f00;
        u8 pad04[0x364];
    } f1A30C[31];
    u8 pad20CA4[0x2B0];
    u8 f20F54;
    u8 pad20F55[0x6A3];
    union {
        s16 s;
        s32 w;
    } u215F8;
    u8 pad215FC[0x366];
    u8 f21962;
} GlobalC76B0;

typedef struct {
    u8 *f00;
    u8 *f04;
} RandTable;

extern GlobalC76B0 D_800c76b0;
extern s32 D_800f9e30;
extern u8 *D_80113894;
extern s32 D_80115124;
extern RandTable *D_80129e44[2];
extern s32 D_80129e50[];

void func_8004f9f0(u32, u8 *, u8 *, u8 *);

#define RAND_ROUND(out, scale, bias) \
    { \
        f32 v, av, frac; \
        D_800f9e30 = D_800f9e30 * 0x41C64E6D + 0x3039; \
        v = (f32)((((f64)(((D_800f9e30 >> 16) & 0x7FFF) % 32767) / 32767.0) * (scale)) + (bias)); \
        frac = av = (v < 0.0f) ? -v : v; \
        frac = frac - (f32)(s32)av; \
        if ((f64)frac > 0.5) { \
            if ((f64)v > 0.0) { \
                v = (f32)((f64)v + (1.0 - (f64)frac)); \
            } else { \
                v = v - frac; \
            } \
        } else if ((f64)v >= 0.0) { \
            v = v - frac; \
        } else { \
            v = (f32)((f64)v - (1.0 - (f64)frac)); \
        } \
        (out) = v; \
    }

void func_80070708(void) {
    s32 saved_rng;
    s32 idx;
    s32 r_idx;
    u32 count;
    u32 total;
    u32 char_idx;

    if (D_800c76b0.u215F8.s == 0 || D_800c76b0.u215F8.w == 0x10000) {
        return;
    }
    if (D_800c76b0.f19A88 == 14 || D_800c76b0.f19A88 == 15) {
        D_80115124 = D_800c76b0.f19A88;
        return;
    }
    if (D_80115124 == 14 || D_80115124 == 15) {
        D_80115124 = D_800c76b0.f19A88;
        return;
    }

    idx = 0;
    count = 0;
    saved_rng = D_800f9e30;
    total = D_800c76b0.f20F54;
    char_idx = D_800c76b0.f19A5C >> 31;
    D_80115124 = D_800c76b0.f19A88;

    while (1) {
        ItemObj *item;
        u8 *entry = NULL;

        if (count >= total) {
            break;
        }
        item = D_800c76b0.f184B0[idx++];

        if (item == NULL) {
            continue;
        }
        do { count++; } while (0);
        if (item->f00 != 2) {
            continue;
        }

        D_800f9e30 = D_80129e50[D_800c76b0.f21962 >> 4] * item->f10 * 0x41C64E6D + 0x3039;

        switch (item->f0C) {
        case 29:
            RAND_ROUND(item->f0E, 36.0, 36.0);
            goto pick_ammo;
        case 21:
            RAND_ROUND(item->f0E, 7.0, 7.0);
            goto pick_ammo;
        case 20:
            RAND_ROUND(item->f0E, 15.0, 15.0);
            goto pick_ammo;
        case 22:
            RAND_ROUND(item->f0E, 8.0, 8.0);
            goto pick_ammo;
        case 25:
            RAND_ROUND(item->f0E, 6.0, 6.0);
            goto pick_ammo;
        case 24:
            RAND_ROUND(item->f0E, 6.0, 6.0);
        pick_ammo:
            { f32 r; RAND_ROUND(r, 9.0, 0.0); r_idx = (s32)r; entry = D_80129e44[char_idx | (((u32)item << 1) & 1U)]->f00 + r_idx * 2; }
            if (entry == NULL) {
                continue;
            }
            if (entry[0] == 0x26) {
                item->f0E = 1;
            }
            break;
        case 35:
        case 38:
        case 39:
        case 40:
            { f32 r; RAND_ROUND(r, 7.0, 0.0); r_idx = (s32)r; entry = D_80129e44[char_idx | (((u32)item << 1) & 1U)]->f04 + r_idx * 2; }
            if (entry == NULL) {
                continue;
            }
            if (entry[0] == 0x14) {
                RAND_ROUND(item->f0E, 15.0, 15.0);
            }
            break;
        default:
            continue;
        }

        if (entry != NULL) {
            u32 slot = item->f12;
            item->f0C = entry[0];
            if (slot < 0x20U) {
                s32 has_obj = D_800c76b0.f1A30C[slot].f00;
                u8 *base = D_80113894;
                if (base != NULL && has_obj != 0) {
                    func_8004f9f0(slot, base + entry[1] * 0xB0 + 8, base, entry);
                }
            }
        }
    }

    D_800f9e30 = saved_rng;
}

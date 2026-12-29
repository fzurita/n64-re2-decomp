/* Merged Pure-C TU: ovl01/game/ovl01_mod_180 (2 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    u8 pad00[0x1C];
    u8 *f1C;
} CamMaskEntry;
typedef struct {
    u8 pad00[0x24];
    CamMaskEntry *f24;
} Sub27C;
typedef struct {
    u8 pad00[0x1827C];
    Sub27C *f1827C;
    u8 pad18280[0x17BC];
    u32 f19A3C;
    u8 pad19A40[0x7BBC];
    s16 f215FC;
} GlobalC76B0;
typedef struct {
    s16 f00;
    s16 f02;
    s16 f04;
    u16 f06;
    u16 f08;
    u16 f0A;
} MaskHdr;
typedef struct {
    u32 f00;
    u32 f04;
    u32 f08;
    u32 f0C;
    u32 f10;
    u32 f14;
    u32 f18;
} MaskState;
typedef struct {
    u16 f00;
    u8 f02;
    u8 f03;
    u16 f04;
    u8 f06;
    u8 f07;
} InHdr632d8;
typedef struct {
    u16 f00;
    u16 f02;
    u16 f04;
    u16 f06;
    u16 f08;
    u16 f0A;
} OutHdr632d8;

extern f32 D_8011119c;
extern f32 D_800efc54;
extern f32 D_800efc58;
extern GlobalC76B0 D_800c76b0;
extern u8 D_800e8db4[][0x10];
extern u16 *D_8010b6f8;
extern u32 D_801137d8;
extern u32 D_801137dc;
extern u8 *D_80139bf0[];
extern u16 D_80139df0;
extern u16 D_80139df2;
extern f32 D_80139df4;
extern f32 D_80139df8;
extern u32 D_80139dfc;
extern MaskState D_80139e00;

extern u16 func_80062b80(s32);
s32 func_800837ac(u8 *, u32);

u16 func_80062c70(f32 arg0) {
    f32 z;

    arg0 *= D_8011119c;
    if (arg0 < 512.0) {
        arg0 = 512.0f;
    }
    arg0 = -arg0;
    z = (((arg0 * D_800efc54 + D_800efc58) / -arg0) * 16352.0f) + 16352.0f;
    return func_80062b80(((s16)z) << 3);
}

void func_80062cfc(u8 arg0) {
    s16 cam;
    u16 x;
    u16 y;
    u16 x0;
    u16 y0;
    u16 x_end;
    u16 y_end;
    u8 *ptr;
    u32 count;
    u8 *flag_tbl;
    MaskHdr *hdr;
    u32 run;

    if ((D_800c76b0.f19A3C & 0x40200000) != 0x40000000) {
        return;
    }

    cam = D_800c76b0.f215FC;
    ptr = D_800c76b0.f1827C->f24[cam].f1C;
    if (ptr == (u8 *)-1) {
        return;
    }

    D_80139df0 = *(u16 *)ptr;
    ptr += 2;
    D_80139df2 = *(u16 *)ptr;
    ptr += 2;
    count = *(u16 *)ptr;
    ptr += 2;
    D_80139dfc = count;

    flag_tbl = D_800e8db4[cam];
    D_80139df4 = (f32)D_801137d8 / (f32)D_80139df0;
    D_80139df8 = (f32)D_801137dc / (f32)D_80139df2;

    if (arg0 != 0) {
        while (1) {
            s32 active;

            if (count-- == 0) {
                break;
            }
            hdr = (MaskHdr *)ptr;
            active = func_800837ac(flag_tbl, (*(u16 *)ptr) & 0x7FFF);
            ptr += sizeof(MaskHdr);
            if (hdr->f00 & 0x8000) {
                ptr = (u8 *)(((u32)ptr + 7) & ~7);
                ptr += (u32)hdr->f08 * (u32)hdr->f0A;
            } else {
                u16 z;

                D_80139bf0[count] = 0;
                x0 = hdr->f02;
                if (hdr->f02 < 0) {
                    x0 = 0;
                }
                y0 = hdr->f04;
                x = x0;
                if (hdr->f04 < 0) {
                    y0 = 0;
                }
                y = y0;
                z = func_80062c70((f32)hdr->f06) | 1;
                x_end = hdr->f08 + x0;
                y_end = hdr->f0A + y0;

                while (1) {
                    if (y >= y_end) {
                        break;
                    }
                    while (1) {
                        if (x == x_end) {
                            break;
                        }
                        run = *ptr++;
                        if (run & 0x80) {
                            run &= 0x7F;
                            x += run;
                            continue;
                        }
                        if (active != 0) {
                            u16 cy;
                            u16 sx1;
                            u16 sx0;
                            u16 cx;
                            u16 sy1;
                            u16 sy0;
                            cy = y;
                            sx1 = x + run;
                            sx0 = (u32)(x * D_80139df4);
                            cx = sx0;
                            sx1 = (u32)(sx1 * D_80139df4);
                            sy1 = (u32)((cy + 1) * D_80139df8);
                            sy0 = (u32)(cy * D_80139df8);
                            cy = sy0;

                            while (cy++ < sy1) {
                                u16 *dst = D_8010b6f8 + cx + cy * D_801137d8;
                                do {
                                    if (z < *dst) {
                                        *dst = z;
                                    }
                                    dst++;
                                } while (cx++ < sx1);
                                cx = sx0;
                            }
                        }
                        x += run;
                        if ((count << 1) & 1U) { u32 t = run; t ^= run + 1; do { t ^= x; } while (0); D_80139dfc = t; }
                    }
                    x = x0;
                    y++;
                }
            }
            if ((u32)ptr & 1) {
                ptr++;
            }
        }
    } else {
        D_80139e00.f0C = 0x100;
        D_80139e00.f18 = 0;
        D_80139e00.f10 = 1;
        D_80139e00.f00 = 1;

        while (count-- != 0) {
            hdr = (MaskHdr *)ptr;
            D_80139bf0[count] = ptr;
            ptr += sizeof(MaskHdr);
            if (hdr->f00 & 0x8000) {
                D_80139e00.f18 = 1;
                ptr = (u8 *)(((u32)ptr + 7) & ~7);
                ptr += (u32)hdr->f08 * (u32)hdr->f0A;
            } else {
                D_80139bf0[count] = 0;
                x0 = hdr->f02;
                if (hdr->f02 < 0) {
                    x0 = 0;
                }
                y0 = hdr->f04;
                x = x0;
                if (hdr->f04 < 0) {
                    y0 = 0;
                }
                y = y0;
                x_end = hdr->f08 + x0;
                y_end = hdr->f0A + y0;

                while (y < y_end) {
                    while (x != x_end) {
                        run = *ptr++;
                        if (run & 0x80) {
                            run &= 0x7F;
                        }
                        x += run;
                    }
                    x = x0;
                    y++;
                }
            }
            if ((u32)ptr & 1) {
                ptr++;
            }
        }

        ptr = (u8 *)(((u32)ptr + 7) & ~7);
        if (D_80139e00.f18 != 0) {
            D_80139e00.f18 = (u32)ptr;
        }
    }
}

s32 func_800632d8(u8 *arg0, s32 arg1) {
    u8 *src;
    u8 *dst;
    u8 *dst_start;
    s32 cnt;
    u16 has_pal;
    s32 size;
    InHdr632d8 *in_hdr;
    OutHdr632d8 *out_hdr;
    u16 x0, y0, z;
    u16 x, y, x_end, y_end;

    has_pal = 0;
    src = arg0;
    dst = (u8 *)(((u32)(src + arg1 + 7)) & ~7);
    dst_start = dst;

    *(u16 *)dst = *(u16 *)src;
    src += 2;
    dst += 2;
    *(u16 *)dst = *(u16 *)src;
    src += 2;
    dst += 2;
    cnt = *(u16 *)src;
    src += 2;
    *(u16 *)dst = cnt;
    dst += 2;

    while (1) {
        cnt--;
        if (cnt == -1) {
            break;
        }
        in_hdr = (InHdr632d8 *)src;
        src += 8;
        out_hdr = (OutHdr632d8 *)dst;
        dst += 12;

        {
            u16 tmp = in_hdr->f04;
            u16 ww = in_hdr->f06;
            u16 hh = in_hdr->f07;
            x0 = in_hdr->f02 | ((tmp & 0xC000) >> 6);
            x = x0;
            y0 = in_hdr->f03 | ((tmp & 0x2000) >> 5);
            y = y0;
            z = tmp & 0x1FFF;
            x_end = ww + x0;
            out_hdr->f00 = in_hdr->f00;
            out_hdr->f02 = x0;
            out_hdr->f04 = y0;
            out_hdr->f06 = z;
            out_hdr->f08 = ww;
            out_hdr->f0A = hh;
            y_end = hh + y0;
        }

        if ((s16)in_hdr->f00 & 0x8000) {
            s32 zv = (s32)out_hdr->f06 << 5;
            has_pal = 1;
            if ((f64)zv < 512.0) {
                zv = 512;
            }
            zv = -zv;
            dst = (u8 *)(((u32)(dst + 7)) & ~7);
            out_hdr->f06 = (s32)(((((f32)zv * D_800efc54) + D_800efc58) / (f32)(-zv)) * 16352.0f + 16352.0f);
            while (y < y_end) {
                while (x != x_end) {
                    *dst++ = *src++;
                    x++;
                }
                y++;
                x = x0;
            }
        } else {
            while (y < y_end) {
                while (x != x_end) {
                    u32 run = *(u32 *)src >> 24;
                    run &= 0x7F;
                    *dst++ = *src++;
                    x += run;
                }
                y++;
                x = x0;
            }
        }
        if ((u32)src & 1) {
            src++;
            dst++;
        }
    }

    if (has_pal != 0) {
        has_pal = 256;
        dst = (u8 *)(((u32)(dst + 7)) & ~7);
        do {
            *(u16 *)dst = *(u16 *)src;
            src += 2;
            dst += 2;
            has_pal--;
        } while (has_pal != 0);
    }

    size = dst - dst_start;
    dst = dst_start;
    src = arg0;
    {
        s32 n = size;
        while (--n != -1) {
            *src++ = *dst++;
        }
    }
    return size;
}

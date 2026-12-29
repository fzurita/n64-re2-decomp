#include "common.h"

typedef struct {
    u8 pad0[0xA];
    u8 f0A;
    u8 f0B;
    u8 padC[8];
    u32 f14;
    u8 pad18[8];
    u16 f20;
    u8 pad22[0x5E];
} SaveSlot;

typedef struct {
    u8 f00;
    u8 f01;
    u8 f02;
    s8 f03;
    u8 f04[0x11];
    u8 f15;
    u8 f16;
    u8 f17;
    union {
        s16 h;
        struct {
            u8 hi;
            u8 lo;
        } b;
    } f18;
    s16 f1A;
    u8 pad1C[3];
    u8 f1F;
    u32 f20;
    s16 f24;
    s16 f26;
    s16 f28;
    s16 f2A;
    u8 pad2C[0x9C8];
    SaveSlot slots[15];
} Work04;

typedef struct {
    u8 pad0[4];
    u8 r;
    u8 g;
    u8 b;
    u8 a;
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} Rect46f98;

typedef struct {
    u8 pad0[0x18204];
    void *f18204;
} GameState;

extern void func_800275c0(s32, s32, s32, void *);
extern void *func_80046f98(void *, Rect46f98 *);
extern void func_8004a7c8(s32, s32, s32, s32, void *, s32);
extern void func_8004c21c(s32, s32, u8 *, s32);
extern void func_80077adc(s32, s32);
extern void func_80082474(void *, void *, s32);
extern s16 ovl04_8017b4c8(s32);
extern s16 ovl04_8017b580(s32);
extern void ovl04_8017f150(s32, s32);

extern GameState D_800c76b0;
extern s32 ovl04_D_8018025c;
extern u8 ovl04_D_801803f0[];
extern u16 ovl04_D_801806dc[];
extern Work04 *ovl04_D_80180770;
extern u8 ovl04_D_80181fb0;

void ovl04_8017e31c(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    u8 buf[0x48];
    Rect46f98 box;
    Work04 *p = ovl04_D_80180770;
    s32 fade_flag = 0;

    switch (arg0) {
    case 2:
        if (arg1 == 0) {
            func_8004c21c(ovl04_8017b4c8(5), 0x40, &ovl04_D_801803f0[ovl04_D_801806dc[5]], 0x4002);
            func_8004c21c(ovl04_8017b4c8(3), 0x90, &ovl04_D_801803f0[ovl04_D_801806dc[0]], 0x4002);
        } else {
            func_8004c21c(ovl04_8017b4c8(6), 0x40, &ovl04_D_801803f0[ovl04_D_801806dc[6]], 0x4002);
            func_8004c21c(ovl04_8017b4c8(3), 0x90, &ovl04_D_801803f0[ovl04_D_801806dc[1]], 0x4002);
        }
        func_8004c21c(ovl04_8017b4c8(3), 0x60, &ovl04_D_801803f0[ovl04_D_801806dc[2]], 0x4002);
        func_8004c21c(ovl04_8017b4c8(3), 0x78, &ovl04_D_801803f0[ovl04_D_801806dc[3]], 0x4002);
        ovl04_8017f150(ovl04_8017b4c8(3) - 0x10, arg2 * 0x18 + 0x60);
        break;
    case 15:
        func_8004c21c(ovl04_8017b4c8(8), 0xB2, &ovl04_D_801803f0[ovl04_D_801806dc[8]], 0x4012);
        func_8004c21c(0x8B, 0xC4, &ovl04_D_801803f0[ovl04_D_801806dc[9]], 0x4002);
        func_8004c21c(0x8B, 0xD6, &ovl04_D_801803f0[ovl04_D_801806dc[10]], 0x4002);
        ovl04_8017f150(0x7B, arg2 * 0x12 + 0xC4);
        func_8004a7c8(((0x68 - ovl04_8017b580(0x21)) / 2) - 7, p->f1F * 0x14 + 0x38, 3, 0, &ovl04_D_8018025c, 0);
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 14:
    case 16:
    case 17:
        {
            u32 i;
            {
                u8 c = p->f18.b.lo + p->f18.b.lo * 2 + (p->f18.h >> 1);
                box.a = c;
                box.g = c;
                box.b = c;
                box.r = c;
            }
            box.x = p->f24;
            box.y = p->f26;
            box.w = p->f28;
            box.h = p->f2A;
            D_800c76b0.f18204 = func_80046f98(D_800c76b0.f18204, &box);
            for (i = 0; i < (p->f1A != 0 ? 6U : 5U); i++) {
                u32 slot;
                s32 y;
                s32 color = 0;
                if (arg0 == 17) {
                    slot = i + p->f15 - 1;
                } else {
                    slot = i + p->f15;
                }
                if (slot < 9U) {
                    buf[0] = 0;
                } else {
                    buf[0] = (slot + 1) / 10 + 12;
                }
                buf[1] = (slot + 1) % 10 + 12;
                buf[2] = 0xFE;
                {
                    s32 x = ((0x68 - ovl04_8017b580(0x21)) / 2) + 2;
                    y = i * 20 + 0x38;
                    func_8004c21c(x, p->f1A + y, buf, 0x4002);
                }
                buf[0] = 1;
                buf[1] = 0xFE;
                func_8004c21c(((0x68 - ovl04_8017b580(0x21)) / 2) + 0x19, p->f1A + y, buf, 2);
                if (p->f04[slot] < 15U) {
                    SaveSlot *s = &p->slots[slot];
                    u8 *q;
                    u8 len;
                    u32 k;
                    if (s->f14 & 0x40000000) {
                        if (s->f0A & 1) {
                            func_80082474(buf, &ovl04_D_801803f0[ovl04_D_801806dc[33]], 14);
                            color = 2;
                        } else {
                            func_80082474(buf, &ovl04_D_801803f0[ovl04_D_801806dc[32]], 14);
                            color = 4;
                        }
                    } else {
                        if (s->f0A & 1) {
                            func_80082474(buf, &ovl04_D_801803f0[ovl04_D_801806dc[31]], 14);
                            color = 2;
                        } else {
                            func_80082474(buf, &ovl04_D_801803f0[ovl04_D_801806dc[30]], 14);
                            color = 4;
                        }
                    }
                    if (s->f14 & 0x04000000) {
                        color = 0;
                    }
                    if (s->f0A == 12) {
                        func_80082474(buf, &ovl04_D_801803f0[ovl04_D_801806dc[34]], 14);
                        color = 3;
                    }
                    if (s->f0A == 13) {
                        func_80082474(buf, &ovl04_D_801803f0[ovl04_D_801806dc[35]], 14);
                        color = 0;
                    }
                    for (q = buf, len = 0; *q != 0xFE; q++, len++) {
                    }
                    k = len;
                    func_80082474(&buf[k], &ovl04_D_801803f0[ovl04_D_801806dc[36]], 4);
                    buf[k + 1] += s->f20 / 10;
                    buf[k + 2] += s->f20 % 10;
                    func_80082474(&buf[k + 4], &ovl04_D_801803f0[ovl04_D_801806dc[s->f0B + 37]], 24);
                    if (arg0 == 9 && i == (u32)arg2) {
                        u8 done = 0;
                        if (p->f02 == 1) {
                            done = (buf[p->f03 + 1] == 0xFE);
                        }
                        if (p->f03 >= 0) {
                            if ((u8)(buf[p->f03] + 0x12) < 3U) {
                                p->f03++;
                            }
                            if (ovl04_D_80181fb0 != p->f03) {
                                if (buf[p->f03] != 0) {
                                    func_80077adc(0x02220000, 0);
                                } else {
                                    func_80077adc(0x02240000, 0);
                                    p->f02 = 10;
                                }
                            }
                            buf[p->f03 + 1] = 0xFE;
                        } else {
                            buf[0] = 0xFE;
                        }
                        if (p->f03 >= (s32)len) {
                            s16 w1 = ovl04_8017b580(0x21);
                            s16 w2 = ovl04_8017b580(0x21);
                            s32 x = (0x68 - w1) / 2;
                            s32 x2 = w2 + 0x25;
                            s32 y0;
                            s32 y2;
                            y0 = p->f1A;
                            y2 = i * 20 + 0x38;
                            func_8004c21c(x + x2, y0 + y2, &buf[len], 0x4002);
                        }
                        if (done != 0) {
                            p->f03 = -2;
                        }
                    } else {
                        s16 w1 = ovl04_8017b580(0x21);
                        s16 w2 = ovl04_8017b580(0x21);
                        s32 x = (0x68 - w1) / 2;
                        s32 x2 = w2 + 0x25;
                        s32 y0;
                        s32 y2;
                        y0 = p->f1A;
                        y2 = i * 20 + 0x38;
                        func_8004c21c(x + x2, y0 + y2, &buf[len], 0x4002);
                    }
                    buf[len] = 0xFE;
                } else {
                    if (p->f20 == 0x1E000) {
                        color = 3;
                    }
                    func_80082474(buf, &ovl04_D_801803f0[ovl04_D_801806dc[17]], 15);
                }
                {
                    s32 x2 = ((0x68 - ovl04_8017b580(0x21)) / 2) + 0x25;
                    s32 y2 = i * 20 + 0x38;
                    func_8004c21c(x2, p->f1A + y2, buf, (color << 4) | 0x4002);
                }
            }
            if (p->f00 == 0) {
                func_8004c21c(ovl04_8017b4c8(2), 0x14, &ovl04_D_801803f0[ovl04_D_801806dc[2]], 0x4002);
            } else {
                func_8004c21c(ovl04_8017b4c8(3), 0x14, &ovl04_D_801803f0[ovl04_D_801806dc[3]], 0x4002);
            }
            if (arg0 != 14 && arg0 != 15 && arg0 != 9) {
                ovl04_8017f150(((0x68 - ovl04_8017b580(0x21)) / 2) - 7, arg2 * 20 + 0x38);
            }
            if (arg0 == 14 && (arg3 == 2 || arg3 == 3 || arg3 == 7 || arg3 == 8)) {
                func_8004a7c8(((0x68 - ovl04_8017b580(0x21)) / 2) - 7, p->f1F * 20 + 0x38, 3, 0, &ovl04_D_8018025c, 0);
            }
            fade_flag = 1;
            if (arg0 != 9) {
                buf[0] = 0xFE;
                buf[1] = 0xFE;
                p->f16++;
                if (p->f16 >= 0x20U) {
                    p->f16 = 0;
                }
                if (p->f16 < 0x10U || p->f1A != 0) {
                    if (p->f15 != 0) {
                        buf[0] = 0x9C;
                        func_8004c21c(0x99, 0x24, buf, 2);
                    }
                    if (p->f15 < 10U) {
                        buf[0] = 0x0B;
                        func_8004c21c(0x99, 0x9C, buf, 2);
                    }
                }
            }
        }
        break;
    case 12:
        if (p->f00 == 0) {
            func_8004c21c(ovl04_8017b4c8(2), 0x14, &ovl04_D_801803f0[ovl04_D_801806dc[2]], 0x4002);
        } else {
            func_8004c21c(ovl04_8017b4c8(3), 0x14, &ovl04_D_801803f0[ovl04_D_801806dc[3]], 0x4002);
        }
        func_8004c21c(ovl04_8017b4c8(11), 0x40, &ovl04_D_801803f0[ovl04_D_801806dc[11]], 0x4012);
        func_8004c21c(ovl04_8017b4c8(13), 0x60, &ovl04_D_801803f0[ovl04_D_801806dc[12]], 0x4002);
        func_8004c21c(ovl04_8017b4c8(13), 0x78, &ovl04_D_801803f0[ovl04_D_801806dc[13]], 0x4002);
        ovl04_8017f150(ovl04_8017b4c8(13) - 0x10, arg2 * 0x18 + 0x60);
        break;
    case 1:
        func_8004c21c(ovl04_8017b4c8(15), 0x60, &ovl04_D_801803f0[ovl04_D_801806dc[14]], 0x4002);
        func_8004c21c(ovl04_8017b4c8(15), 0x78, &ovl04_D_801803f0[ovl04_D_801806dc[15]], 0x4002);
        ovl04_8017f150(ovl04_8017b4c8(15) - 0x10, arg2 * 0x18 + 0x60);
        break;
    case 3:
        if (arg3 != 4) {
            if (ovl04_D_80180770->f00 == 0) {
                func_8004c21c(ovl04_8017b4c8(2), 0x14, &ovl04_D_801803f0[ovl04_D_801806dc[2]], 0x4002);
            } else {
                func_8004c21c(ovl04_8017b4c8(3), 0x14, &ovl04_D_801803f0[ovl04_D_801806dc[3]], 0x4002);
            }
        }
        func_8004c21c(ovl04_8017b4c8(arg3 + 20), 0x60, &ovl04_D_801803f0[ovl04_D_801806dc[arg3 + 20]], 0x4012);
        break;
    case 20:
        func_8004c21c(ovl04_8017b4c8(18), 0x40, &ovl04_D_801803f0[ovl04_D_801806dc[18]], 0x4012);
        func_8004c21c(ovl04_8017b4c8(18), 0x54, &ovl04_D_801803f0[ovl04_D_801806dc[19]], 0x4012);
        func_8004c21c(ovl04_8017b4c8(10), 0x74, &ovl04_D_801803f0[ovl04_D_801806dc[9]], 0x4002);
        func_8004c21c(ovl04_8017b4c8(10), 0x8C, &ovl04_D_801803f0[ovl04_D_801806dc[10]], 0x4002);
        ovl04_8017f150(ovl04_8017b4c8(10) - 0x10, arg2 * 0x18 + 0x74);
        break;
    case 0:
    case 4:
    case 5:
    case 11:
    case 13:
    case 18:
    case 19:
        break;
    }

    if (fade_flag != 0) {
        p->f18.h += 3;
        if (p->f18.h > 30) {
            p->f18.h = 30;
        }
    } else {
        p->f18.h = 0;
    }
    ovl04_D_80181fb0 = p->f03;
    func_800275c0(3, p->f18.h << 7, 0, &p->f24);
}

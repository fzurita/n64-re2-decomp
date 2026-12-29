/* Merged Pure-C TU: ovl04/ovl04_mod_03 (13 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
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
typedef struct {
    u8 pad0[0x2148A];
    u8 unk_2148A;
    u8 unk_2148B;
    u8 pad1[0x21494 - 0x2148C];
    s32 unk_21494;
    u8 pad2[0x214A0 - 0x21498];
    u16 unk_214A0;
} GlobalC76B0;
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
} GlobalC76B0_u7;
typedef struct {
    u8 pad[8];
    u8 unk_8;
    u8 pad9;
    u8 unk_A;
} Global12BF98;
typedef struct {
    u8 pad0[0x18539];
    u8 unk18539;
    u8 pad1[0x1502];
    s32 unk19A3C;
    u8 pad2[0x1C];
    s32 unk19A5C;
    u8 pad3[0x212];
    u16 unk19C72;
    u8 pad4[0xC0];
    u16 unk19D34;
    u8 unk19D36;
    u8 pad5[0x7752];
    u8 unk21489;
    u8 pad6[2];
    u8 unk2148C;
    u8 unk2148D;
    u8 unk2148E;
    u8 unk2148F;
    u16 unk21490;
    u8 pad7[2];
    s32 unk21494;
    u8 unk21498;
    u8 unk21499;
    u16 unk2149A;
} S_800c76b0;
typedef struct {
    u8 pad[8];
    u8 unk8;
    u8 unk9;
    u8 unkA;
} S_8012bf98;
typedef struct {
    u8 b[6];
} Str6;
typedef struct {
    u32 w[8];
} Chunk32;
typedef struct {
    s32 f00;
    void *f04;
} MsgCmd;
typedef struct {
    u32 f00;
    void *f04;
    s32 f08;
    s32 f0C;
    s32 f10;
    union {
        Chunk32 c;
        struct {
            u32 f14;
            s32 f18;
            s16 f1C;
            u8 f1E[4];
            u8 f22[0x12];
        } s;
    } u;
    void *f34;
    void *f38;
} SaveReq;
typedef struct {
    u8 pad00[8];
    s32 checksum;
    Chunk32 hdr;
    u8 body[0x7F8];
} SaveSlot_u12;

extern s32 ovl04_D_8018025c;
extern u8 ovl04_D_801803f0[];
extern u16 ovl04_D_801806dc[];
extern u8 ovl04_D_80181fb0;
extern s32 ovl04_D_80180ad4;
extern u16 ovl04_D_801806ea;
extern u8 ovl04_D_801802b4[];
extern u8 ovl04_D_801802dc[];
extern u8 ovl04_D_80180304[];
extern u8 ovl04_D_8018032c[];
extern u8 ovl04_D_80180354[];
extern u8 ovl04_D_8018037c[];
extern u8 ovl04_D_801803a4[];
extern u8 ovl04_D_801803a8[];
extern u8 ovl04_D_80180774[];
extern u8 D_800e923e;
extern u8 D_80119e73;
extern u8 D_80119e74;
extern s32 D_800c52d0;
extern Str6 ovl04_D_801803ac;
extern volatile s32 ovl04_D_80180ad8;
extern MsgCmd ovl04_D_80180adc;
extern SaveReq ovl04_D_80180d3c;
extern void *ovl04_D_80180d74;
extern s32 ovl04_D_80181f94;
extern SaveSlot_u12 ovl04_D_80181fc0[];

extern void func_800275c0(s32, s32, s32, void *);
extern void *func_80046f98(void *, Rect46f98 *);
extern void func_80077adc(s32, s32);
extern s16 ovl04_8017b580(s32);
extern s32 ovl04_8017facc();
extern s32 ovl04_8017fc34();
extern s32 ovl04_8017fdbc();
extern s32 ovl04_8017fe54();
extern s32 func_8004cd88();
extern s32 func_8006bb0c();
extern s32 func_800750b0();
extern void func_8007604c();
extern void func_8000c9e0(void *, s32, s32);
extern void func_8000cb60(void *, s32, s32);
extern void func_8000de9c(void *, void *, u32);
extern void func_80082200(void *, s32, s32);
extern void func_80082224(void *, void *, s32);
extern void func_800823b0(void *, s32);
extern void func_800879a0(void *);
extern s32 func_8009c0c4(void);
extern s32 func_8009c28c(void *, s32);
void ovl04_8017f150(s32 arg0, s32 arg1);

void ovl04_8017e31c(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    extern void func_8004a7c8(s32, s32, s32, s32, void *, s32);
    extern void func_8004c21c(s32, s32, u8 *, s32);
    extern void func_80082474(void *, void *, s32);
    extern s16 ovl04_8017b4c8(s32);
    extern GameState D_800c76b0;
    extern Work04 *ovl04_D_80180770;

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

void ovl04_8017f150(s32 arg0, s32 arg1) {
    extern s32 func_8004a7c8();
    extern u8 *ovl04_D_80180770;

    if (ovl04_D_80180770[1] == 0) {
        func_8004a7c8(arg0, arg1, 0, 0, &ovl04_D_8018025c, 0);
    }
}

void ovl04_8017f190(u8 *arg0) {
    extern u8 *ovl04_D_80180770;

    u32 i;
    u8 *base;
    u8 *ent;

    for (i = 0; i < 0xFU; i++) {
        arg0[i] = 0xF;
    }
    for (i = 0; i < 0xFU; i++) {
        s32 y;
        base = ovl04_D_80180770;
        if (i >= base[0x176]) {
            break;
        }
        ent = base + i * 0x16;
        y = ent[0x3E];
        y -= 0x1A;
        arg0[(y * 10 + ent[0x3F]) - 0x1A] = i;
    }
}

s32 ovl04_8017f210(u8 *arg0) {
    extern s32 func_80082474();
    extern u8 *ovl04_D_80180770;

    u8 *s1;
    u32 i;
    s32 off;
    s32 res;

    s1 = ovl04_D_80180770;
    ovl04_D_80180ad4 = 6;
    ovl04_8017fc34(*s1, s1 + 0x2C, 0xFEED, 0xDEADBEEF);
    ovl04_D_80180ad4 = 7;
    ovl04_8017f190(arg0);
    ovl04_D_80180ad4 = 8;
    if (s1[0x176] != 0) {
        ovl04_D_80180ad4 = 9;
        i = 0;
        while (i < 0xFU) {
            if (arg0[i] != 0xF) {
                ovl04_D_80180ad4 = 0xA;
                res = ovl04_8017facc(s1 + 0x3F4, s1 + (arg0[i] * 0x16 + 0x2C), 0xFEED, 0xDEADBEEF, 0x80, 0x200);
                ovl04_D_80180ad4 = 0xB;
                if (res != 0) {
                    goto fail;
                }
                func_80082474(s1 + (i * 0x80 + 0x9F4), s1 + 0x3F4, 0x80);
            }
            i++;
        }
        return 0;
    }
fail:
    ovl04_D_80180ad4 = 0xC;
    res = ovl04_8017fdbc(*s1);
    ovl04_D_80180ad4 = 0xD;
    if (res != 0) {
        if (res == 3) {
            return 3;
        }
        res = ovl04_8017fe54(*s1);
        ovl04_D_80180ad4 = 0xE;
        return res;
    }
    return 0;
}

s32 ovl04_8017f3b4(s32 arg0) {
    return 0;
}

s32 ovl04_8017f3bc(void) {
    extern s32 func_8004c21c();
    extern s16 ovl04_8017b4c8();

    s32 a;

    func_8004c21c((s16)ovl04_8017b4c8(7), 0xC0, &ovl04_D_801803f0[ovl04_D_801806ea], 0x4002);
    func_8004cd88(2);
    do {
        a = ovl04_8017fdbc(0) & 1;
    } while (0);
    return a | ((ovl04_8017fdbc(1) & 1) << 1);
}

void ovl04_8017f430(u8 *arg0, s32 arg1, u8 arg2) {
    extern s32 func_80082474();
    extern GlobalC76B0 D_800c76b0;

    GlobalC76B0 *g = &D_800c76b0;
    u8 s2;
    u8 a0;

    s2 = arg2 + 1;
    a0 = g->unk_2148A;
    if (a0 != 0xC && a0 != 0xD) {
        if (g->unk_21494 & 0x40000000) {
            if (a0 & 1) {
                func_80082474(arg0, ovl04_D_801802b4, 0x2E);
            } else {
                func_80082474(arg0, ovl04_D_801802dc, 0x2E);
            }
        } else {
            if (a0 & 1) {
                func_80082474(arg0, ovl04_D_80180304, 0x2E);
            } else {
                func_80082474(arg0, ovl04_D_8018032c, 0x2E);
            }
        }
    } else {
        if (a0 == 0xC) {
            func_80082474(arg0, ovl04_D_80180354, 0x2E);
        } else {
            func_80082474(arg0, ovl04_D_8018037c, 0x2E);
        }
    }
    if (s2 >= 0xAU) {
        arg0[0x13] += (u32)s2 / 10U;
    } else {
        func_80082474(arg0 + 0x12, ovl04_D_801803a4, 2);
    }
    if (g->unk_21494 & 0x04000000) {
        func_80082474(arg0 + 0x10, ovl04_D_801803a8, 2);
    }
    arg0[0x15] += (u32)s2 % 10U;
    arg0[0x29] += (u32)g->unk_214A0 / 10U;
    arg0[0x2B] += (u32)g->unk_214A0 % 10U;
    func_80082474(arg0 + 0x2E, &ovl04_D_80180774[g->unk_2148B * 0x1D], 0x1B);
}

void ovl04_8017f61c(void) {
    extern GlobalC76B0_u7 D_800c76b0;
    extern Global12BF98 D_8012bf98;

    GlobalC76B0_u7 *g = &D_800c76b0;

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

void ovl04_8017f770(void) {
    extern S_800c76b0 D_800c76b0;
    extern S_8012bf98 D_8012bf98;

    D_800c76b0.unk19A5C = D_800c76b0.unk21494;
    if (D_800c76b0.unk21494 & 0x04000000) {
        D_800c76b0.unk19A3C |= 0x20;
    }
    func_8007604c(D_800c76b0.unk21489);
    D_8012bf98.unkA = D_800c76b0.unk21498;
    D_8012bf98.unk8 = D_800c76b0.unk21499;
    D_800c76b0.unk19C72 = D_800c76b0.unk2149A;
    D_800c76b0.unk19D36 = D_800c76b0.unk2148F;
    D_800c76b0.unk19D34 = D_800c76b0.unk21490;
    D_80119e73 = D_800c76b0.unk2148C;
    D_80119e74 = D_800c76b0.unk2148D;
    func_800750b0(1);
    D_800c76b0.unk18539 = D_800c76b0.unk21489;
    D_800e923e = D_800c76b0.unk2148E;
}

void ovl04_8017f844(void) {

}

void ovl04_8017f84c(void) {

}

void ovl04_8017f854(void) {

}

s32 ovl04_8017f85c(u8 *arg0, u8 arg1, u8 *arg2, u16 arg3, s32 arg4, s32 arg5, u32 arg6) {
    extern u8 *ovl04_D_80180770;

    u8 pad[0x200];
    u8 buf[0x20];
    s32 idx;

    *(Str6 *)buf = ovl04_D_801803ac;
    func_80082200(buf + 6, 0, 0x1A);
    arg0[3] = (arg6 / 0x2000) + ((arg6 % 0x2000) != 0);
    func_800823b0(arg0 + 4, arg5);
    ovl04_D_80180adc.f00 = 7;
    ovl04_D_80180adc.f04 = &ovl04_D_80180d3c;
    ovl04_D_80180d3c.f00 = arg1;
    ovl04_D_80180d3c.f04 = (void *)&ovl04_D_80180ad8;
    ovl04_D_80180d3c.u.s.f14 = arg6;
    ovl04_D_80180d3c.u.s.f18 = arg4;
    ovl04_D_80180d3c.u.s.f1C = arg3;
    func_80082224(ovl04_D_80180d3c.u.s.f22, arg2, 0x10);
    func_80082224(ovl04_D_80180d3c.u.s.f1E, arg2 + 0x10, 4);
    ovl04_D_80180d3c.f0C = 1;
    ovl04_D_80180d3c.f08 = 0;
    ovl04_D_80180d3c.f34 = arg0;
    ovl04_D_80180d3c.f38 = &ovl04_D_80181f94;
    if (*ovl04_D_80180770 == 0) {
        Chunk32 *hdr;
        s32 csum;
        SaveSlot_u12 *b;
        idx = (arg2[0x12] - 0x1A) * 10 + (arg2[0x13] - 0x1A);
        {
            u8 *hbase = (u8 *)&ovl04_D_80181fc0[0].hdr;
            hdr = (Chunk32 *)(hbase + idx * (s32)sizeof(SaveSlot_u12));
        }
        *hdr = ovl04_D_80180d3c.u.c;
        func_8000de9c(ovl04_D_80181fc0[idx].body, ovl04_D_80180d3c.f34, ovl04_D_80180d3c.u.s.f14);
        csum = func_8009c28c(hdr, 0x820);
        b = ovl04_D_80181fc0;
        b[idx].checksum = csum;
        if (D_800c52d0 != 0) {
            if (((u32)b << 1) & 1U) { func_800879a0(b); }
            if (func_8009c0c4() != 0) {
                do { ovl04_D_80180ad8 = 0xB; } while (0);
            } else {
                ovl04_D_80180ad8 = 0;
            }
        } else {
            ovl04_D_80180ad8 = 0;
        }
        func_8000cb60(ovl04_D_80180d74, 0, 0);
        return ovl04_D_80180ad8;
    }
    func_800879a0(&ovl04_D_80180adc);
    func_8000c9e0(&ovl04_D_80181f94, 0, 1);
    return ovl04_D_80180ad8;
}

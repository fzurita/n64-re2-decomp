typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    u8 pad_0[0x18208];
    s32 f_18208;      /* 0x18208 */
    u8 pad_1820C[0x19A5C - 0x1820C];
    s32 f_19A5C;      /* 0x19A5C */
    u8 pad_19A60[0x19AA8 - 0x19A60];
    s32 f_19AA8;      /* 0x19AA8 */
    u8 pad_19AAC[4];
    s32 f_19AB0;      /* 0x19AB0 */
    u8 pad_19AB4[0x19AE6 - 0x19AB4];
    s16 f_19AE6;      /* 0x19AE6 */
    u8 pad_19AE8[0x215F8 - 0x19AE8];
    s16 f_215F8;      /* 0x215F8 */
    s16 f_215FA;      /* 0x215FA */
} S_800c76b0;

typedef struct {
    u8 pad_0[0x208];
    s32 f_208;        /* 0x208 */
    u8 pad_20C[0x1A5C - 0x20C];
    s32 f_1A5C;       /* 0x1A5C */
    u8 pad_1A60[0x1A88 - 0x1A60];
    u8 f_1A88;        /* 0x1A88 */
} S_800df6b0;

typedef struct {
    u8 pad_0[0x1A];
    u8 f_1A;
    u8 pad_1B[0xD];
    u8 f_28;
    u8 f_29;
    u8 pad_2A[0x2A];
    u16 f_54;
    u16 f_56;
    u16 f_58;
    u16 f_5A;
} S_8012bf98;

typedef struct {
    u8 f_0;
    u8 pad_1[3];
    u16 f_4;
    u16 f_6;
    u16 f_8;
    u16 f_A;
    u8 f_C;
    u8 f_D;
    u8 f_E;
    u8 f_F;
} RoomEnt;            /* size 0x10 */

typedef struct {
    RoomEnt *ptr;
    u8 count;
    u8 f_5;
    u8 pad[2];
} MapDesc;            /* size 8 */

typedef struct {
    u8 pad_0[0xA];
    u16 f_A;
    u8 pad_C[0x28 - 0xC];
} Spr91;              /* size 0x28 */

extern void func_80043620(void);
extern s32 func_80043988(s32, Spr91 *, s32, s32);
extern void func_8004786c(Spr91 *, s32, s32, s32);
extern void func_800478ac(Spr91 *, s32, s32);
extern void func_800478b8(Spr91 *, s32, s32);
extern s32 func_800837ac(void *, s32);
extern void func_80090ca0(void);
extern s32 func_80091738(s32, s32);
extern s32 func_80091a70(s32, s32);

extern u8 *D_800c52dc;
extern S_800c76b0 D_800c76b0;
extern S_800df6b0 D_800df6b0;
extern u8 D_800e8d94[];
extern u8 D_800e8d98[];
extern u8 D_800e8dac[];
extern u8 D_800e8db0[];
extern S_8012bf98 D_8012bf98;
extern u8 D_8012f970[];
extern u8 D_8012f988[];
extern MapDesc D_80130cb4[];

void func_8009109c(void) {
    S_8012bf98 *p;
    s32 sp10;
    s32 sp14;
    Spr91 *spr;
    s32 cnt;
    u16 col;
    RoomEnt *base;

    func_80043620();
    spr = (Spr91 *)(D_800c52dc + 0x40800);
    cnt = 2;
    col = 0x40;
    p = &D_8012bf98;
    sp14 = func_80091738(D_800c76b0.f_215F8, D_800c76b0.f_215FA);
    spr++;
    sp10 = func_80091a70(p->f_1A, D_800c76b0.f_215FA);
    base = D_80130cb4[p->f_1A].ptr;

    if (p->f_1A >= 2U) {
        do {
            u8 *q;
            if (((u32)spr << 1) & 1U) { D_800e8d94[0] = 0; D_800df6b0.f_208 = 0; }
            cnt--;
            func_800478b8(spr, 0x98, (u16)(cnt * 0xC2 + 0x14));
            if (p->f_29 != 0) {
                func_8004786c(spr, 0x40, 0x40, 0x40);
            } else {
                func_8004786c(spr, 0x80, 0x80, 0x80);
            }
            if (cnt != 0) {
                q = &D_8012f988[p->f_1A];
            } else {
                q = &D_8012f970[p->f_1A];
            }
            if (*q >= 2U) {
                if (func_800837ac(D_800e8d94, *q) != 0) {
                    D_800df6b0.f_208 = func_80043988(D_800df6b0.f_208, spr, 0, 0);
                }
            }
            spr++;
        } while (cnt != 0);
    } else {
        spr += 2;
    }

    cnt = 2;
    do {
        cnt--;
        func_800478b8(spr, (u16)(cnt * 0xF0 + 0x0A), (u16)(cnt * 5 + 0x10));
        D_800df6b0.f_208 = func_80043988(D_800df6b0.f_208, spr, 0, 0);
        spr++;
    } while (cnt != 0);

    {
        cnt = D_80130cb4[p->f_1A].count;
        do {
            cnt--;
            func_800478b8(spr, (u16)(base[cnt].f_4 + p->f_58), (u16)(base[cnt].f_6 + p->f_5A));
            if (p->f_1A == 2 && cnt == 0xE) {
                if (D_800c76b0.f_215FA == 0xE) {
                    if (func_800837ac(D_800e8dac, 8) != 0) {
                        if (func_800837ac(D_800e8dac, 0xC) != 0) {
                            func_800478ac(spr, base[0xE].f_0, 0x50);
                            col = 0x120;
                        } else {
                            func_800478ac(spr, base[0xE].f_0, 0x98);
                            col = 0xA0;
                        }
                    }
                    if (func_800837ac(D_800e8dac, 9) != 0) {
                        if (func_800837ac(D_800e8dac, 0xB) != 0) {
                            func_800478ac(spr, base[cnt].f_0, 0x98);
                            col = 0x120;
                        } else {
                            func_800478ac(spr, base[cnt].f_0, 0x50);
                            col = 0xA0;
                        }
                    }
                    goto draw_spr;
                } else {
                    if (func_800837ac(D_800e8d98, 0x2C) != 0 ||
                        func_800837ac(D_800e8d98 + 0x18, D_80130cb4[p->f_1A].f_5) != 0) {
                        if (func_800837ac(D_800e8dac, 0xB) != 0) {
                            func_800478ac(spr, base[0xE].f_0, 0x98);
                            col = 0x80;
                            func_800837ac(D_800e8dac, 0xC);
                        } else {
                            func_800478ac(spr, base[0xE].f_0, 0x50);
                            col = (func_800837ac(D_800e8dac, 0xC) != 0) ? 0x80 : 0x20;
                        }
                        goto draw_spr;
                    }
                    goto skip_spr;
                }
            } else {
                col = (func_800837ac(D_800e8dac, base[cnt].f_D) != 0) ? 0x120 : 0x80;
                if (p->f_1A == sp14 && cnt == sp10) {
                    col += 0x20;
                }
                if (((u32)spr << 3) & 4U) { D_800df6b0.f_208 = D_800df6b0.f_1A5C; }
                if (func_800837ac(D_800e8db0, D_80130cb4[p->f_1A].f_5) != 0) {
                    if (func_800837ac(D_800e8db0 - 0x18, base[cnt].f_C) == 0) {
                        u8 mask = (D_800df6b0.f_1A88 & 1) ? base[cnt].f_F : base[cnt].f_E;
                        if ((mask & 1) && !(D_800df6b0.f_1A5C & 0x40000000)) {
                            goto skip_spr;
                        }
                        if ((mask & 2) && (D_800df6b0.f_1A5C & 0x40000000)) {
                            goto skip_spr;
                        }
                        col = (func_800837ac(D_800e8dac, base[cnt].f_D) != 0) ? 0xC0 : 0x20;
                    }
                } else {
                    if (func_800837ac(D_800e8db0 - 0x18, base[cnt].f_C) == 0) {
                        goto skip_spr;
                    }
                }
            }
        draw_spr:
            spr->f_A = col;
            D_800df6b0.f_208 = func_80043988(D_800df6b0.f_208, spr, 0, 0);
        skip_spr:
            if (((u32)spr << 2) & 2U) { u32 _t = ((col ^ 1) + (col ^ 2)) + (D_800df6b0.f_208 + D_800df6b0.f_1A5C + D_800df6b0.f_1A88 + D_800df6b0.f_208 + D_800df6b0.f_1A5C + D_800df6b0.f_1A88); D_800df6b0.f_208 = (s32)_t; spr->f_A = (u16)_t; *(u16 *)((u8 *)spr + 10) = 2; *(u16 *)((u8 *)spr + 10) = 3; }
            spr++;
        } while (cnt != 0);
    }

    spr = (Spr91 *)(D_800c52dc + 0x40800);
    sp10 = func_80091a70(p->f_1A, D_800c76b0.f_215FA);
    base = D_80130cb4[p->f_1A].ptr;
    if (p->f_1A == sp14) {
        cnt = ((D_800c76b0.f_19AE6 + 0x100) >> 9) & 7;
        p->f_54 = (D_800c76b0.f_19AA8 + 0x6D60) / 450;
        p->f_56 = -((D_800c76b0.f_19AB0 + 0x6D60) / 450);
        p->f_54 += p->f_58;
        p->f_56 += p->f_5A;
        func_800478ac(spr, cnt * 12, 0);
        cnt = p->f_28 + 0x28;
        func_8004786c(spr, (u8)cnt, (u8)cnt, (u8)cnt);
        func_800478b8(spr, (u16)(D_8012bf98.f_54 + base[sp10].f_8),
                      (u16)(D_8012bf98.f_56 + base[sp10].f_A));
        D_800c76b0.f_18208 = func_80043988(D_800c76b0.f_18208, spr, 0, 0);
    }

    if (!(D_800c76b0.f_19A5C & 0x02000000)) {
        func_80090ca0();
    }
}

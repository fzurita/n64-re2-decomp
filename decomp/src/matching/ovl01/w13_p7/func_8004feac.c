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
    s32 f_0x0;
    u8 f_0x4;
    u8 pad_5[3];
    u8 f_0x8;
    u8 pad_9[0x1F];
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } h;
    } f_0x28;
    s32 f_0x2C;
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } h;
    } f_0x30;
    u8 pad_34[0xEE];
    u16 f_0x122;
    u8 pad_124[6];
    u16 f_0x12A;
    u8 pad_12C[0x76];
    u8 f_0x1A2;
    u8 pad_1A3[5];
    s16 f_0x1A8;
    u8 pad_1AA[0xA];
    u16 f_0x1B4;
    u16 f_0x1B6;
    u8 pad_1B8[0x28];
    u8 f_0x1E0;
    u8 pad_1E1[0x187];
} Obj4F;

typedef struct {
    u8 pad_0[0x1828C];
    Obj4F **f_0x1828C;
    u8 pad_18290[0x19A5C - 0x18290];
    s32 f_0x19A5C;
    s32 f_0x19A60;
    u8 pad_19A64[0x1C];
    u8 f_0x19A80[5];
    u8 f_0x19A85;
    u8 pad_19A86[0x19C22 - 0x19A86];
    u8 f_0x19C22;
    u8 pad_19C23[0x19C70 - 0x19C23];
    u16 f_0x19C70;
    u8 pad_19C72[0x19D00 - 0x19C72];
    Obj4F *f_0x19D00;
    u8 pad_19D04[0x38];
    Obj4F *f_0x19D3C[32];
    u8 pad_19DBC[0x1A248 - 0x19DBC];
    Obj4F f_0x1A248[32];
    u8 pad_20F48[0x20F48 - (0x1A248 + 32 * 0x368)];
    Obj4F *f_0x20F48;
} S_800c76b0;

extern s32 func_8004dd50(void *, Obj4F *, s32);
extern s32 func_8004e100(Obj4F *, Obj4F *);
extern s32 func_8004e2cc(void *, Obj4F *);
extern void func_8004ed84(void *, Obj4F *);
extern void func_8004f9bc(void *);
extern void func_8004fc44(void);
extern void func_80050964(Obj4F *);
extern void func_80050e1c(Obj4F *);
extern void func_80050eb8(Obj4F *);
extern s32 func_80066c40(Obj4F *, s32, s32);

extern S_800c76b0 D_800c76b0;
extern s32 D_800e1130;

void func_8004feac(void) {
    S_800c76b0 *g = &D_800c76b0;
    s32 hit_cnt;
    Obj4F *hit_obj;
    Obj4F *p;
    Obj4F **ep;

    if (g->f_0x19A60 & 0x08000000) {
        return;
    }
    hit_cnt = 0;
    hit_obj = NULL;
    g->f_0x19A5C &= ~0x2000;
    func_8004fc44();
    func_8004f9bc(&D_800e1130);

    for (p = g->f_0x1A248; p != g->f_0x20F48; p++) {
        if (p->f_0x0 & 1) {
            if (p->f_0x8 == 2) {
                func_80050964(p);
            }
            func_80050eb8(p);
            p->f_0x1A2 = p->f_0x2C / -1800;
            if (g->f_0x19A85 != 1 && g->f_0x19A85 != 0xA && g->f_0x19A85 != 2) {
                p->f_0x1E0 = 0;
            }
            for (ep = g->f_0x19D3C; ep != g->f_0x1828C; ep++) {
                if ((*ep)->f_0x0 & 1) {
                    func_8004dd50(*ep, p, 0);
                }
            }
            if (p->f_0x0 & 0x200) {
                func_8004dd50(g->f_0x19A80, p, 1);
            } else if (p != g->f_0x19D00) {
                if (func_8004dd50(&D_800e1130, p, 2) != 0) {
                    hit_cnt++;
                    if (g->f_0x19C22 == p->f_0x1A2) {
                        if (func_8004e2cc(&D_800e1130, p) != 0) {
                            hit_obj = p;
                        }
                    }
                }
            } else {
                func_8004ed84(g->f_0x19A80, p);
            }
            if (p->f_0x8 == 2 && p->f_0x4 == 0 && (func_80066c40(p, 0x4000, 0x100) & 4)) {
                func_80050e1c(p);
                p->f_0x4 = 1;
            }
        }
        p->f_0x1A8 = 0;
    }

    if (hit_cnt == 1 && hit_obj != NULL) {
        p = hit_obj;
        if (!(p->f_0x0 & 2)) {
            if (p->f_0x0 & 0x80) {
                s16 sx = p->f_0x28.h.lo;
                s16 sz = p->f_0x30.h.lo;
                p->f_0x1E0++;
                if (p->f_0x1E0 >= 6) {
                    Obj4F *q;
                    func_8004dd50(g->f_0x19A80, p, 1);
                    if (func_80066c40(p, 0x4000, 0) & 1) {
                        p->f_0x1E0 = 0;
                        goto restore;
                    }
                    hit_cnt = 0;
                    for (ep = g->f_0x19D3C; ep != g->f_0x1828C; ep++) {
                        if ((*ep)->f_0x0 & 1) {
                            hit_cnt += func_8004dd50(*ep, p, 1);
                        }
                    }
                    for (q = g->f_0x1A248; q != g->f_0x20F48; q++) {
                        if (p != q && (q->f_0x0 & 1)) {
                            hit_cnt += func_8004e100(q, p);
                        }
                    }
                    if (hit_cnt != 0) {
                        p->f_0x1E0 = 0;
                        goto restore;
                    }
                    D_800c76b0.f_0x19A5C |= 0x2000;
                    if (p->f_0x1E0 == 6) {
                        goto restore;
                    }
                    p->f_0x1E0 = 7;
                } else {
                restore:
                    p->f_0x28.w = sx;
                    p->f_0x30.w = sz;
                    func_80050eb8(p);
                    func_80066c40(p, 0x4000, 0);
                }
            }
        }
    }

    for (p = g->f_0x1A248; p != g->f_0x20F48; p++) {
        if (p->f_0x0 & 1) {
            func_8004dd50(g->f_0x19A80, p, 0);
        }
        p->f_0x1B4 = p->f_0x122;
        p->f_0x1B6 = p->f_0x12A;
    }

    if (g->f_0x19D00 == NULL) {
        g->f_0x19C70 &= ~0x600;
    }
}

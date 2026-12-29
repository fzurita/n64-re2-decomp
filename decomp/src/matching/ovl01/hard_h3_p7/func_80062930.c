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
    u8 pad0[0x1C];
    s32 f1C;
} S_cam;

typedef struct {
    u8 pad0[0x24];
    S_cam *f24;
} S_rdt;

typedef struct {
    u8 pad0[0x18204];
    s32 f18204;
    u8 pad18208[0x74];
    S_rdt *f1827C;
    u8 pad18280[0x17BC];
    u32 f19A3C;
    u8 pad19A40[0x7BBC];
    s16 f215FC;
} S_800c76b0;

typedef struct {
    u16 f0;
    u16 f2;
    s16 f4;
    u16 f6;
    u16 f8;
    u16 fA;
} S_item;

typedef struct {
    u8 pad0[4];
    u16 f4;
    s16 f6;
    u8 pad8[4];
    s16 fC;
    s16 fE;
    u8 f10;
    u8 pad11[3];
    u16 f14;
    s16 f16;
    u8 pad18;
    u8 f19;
    u16 f1A;
    s16 f1C;
    s16 f1E;
    u8 f20;
    u8 f21;
} S_80111170;

typedef struct {
    u32 f0;
    s32 f4;
    s32 f8;
    u32 fC;
    u32 f10;
    u32 f14;
    s32 f18;
} S_80139e00;

typedef struct {
    u32 w[4];
} S_flag16;

extern void func_80043620(void);
extern s32 func_80044fdc(s32, S_80111170 *, s32);
extern s32 func_800837ac(S_flag16 *, u16);
extern S_800c76b0 D_800c76b0;
extern S_flag16 D_800e8db4[];
extern S_80111170 D_80111170;
extern S_item *D_80139bf0[];
extern s32 D_80139dfc;
extern S_80139e00 D_80139e00;

void func_80062930(void) {
    f32 scale = 15.0f / 14.0f;
    S_flag16 *flags;
    s32 i;
    S_item *p;
    u32 aligned;
    u16 w, h;
    s16 x2, y2, y1;
    u16 x1;
    S_80139e00 *r;
    S_80111170 *q;

    func_80043620();
    if (D_80139e00.f18 != 0 && (D_800c76b0.f19A3C & 0x40000000)) {
        s16 cam = D_800c76b0.f215FC;
        aligned = D_800c76b0.f1827C->f24[cam].f1C;
        if (aligned != (u32)-1) {
            flags = &D_800e8db4[cam];
            i = 0;
            for (;;) {
                r = &D_80139e00;
                q = &D_80111170;
                if (i >= D_80139dfc) {
                    return;
                }
                p = D_80139bf0[i];
                if (p != NULL) {
                    aligned = ((u32)p + 0x13) & ~7;
                    if (func_800837ac(flags, p->f0 & 0x7FFF) != 0) {
                        r->f14 = aligned;
                        w = p->f8;
                        r->f4 = w;
                        do { q->f20 = w; } while (0);
                        q->f10 = w;
                        x2 = p->f2 + (u8)w;
                        q->f1C = x2;
                        q->fC = x2;
                        h = p->fA;
                        r->f8 = h;
                        q->f21 = h;
                        q->f19 = h;
                        y2 = (u32)((f32)(p->f4 + (u8)h) * scale);
                        q->f1E = y2;
                        q->f16 = y2;
                        x1 = p->f2;
                        q->f14 = x1;
                        q->f4 = x1;
                        q->f1A = p->f6;
                        y1 = (u32)((f32)p->f4 * scale);
                        q->fE = y1;
                        q->f6 = y1;
                        D_800c76b0.f18204 = func_80044fdc(D_800c76b0.f18204, &D_80111170, 1);
                    }
                }
                i++;
            }
        }
    }
}

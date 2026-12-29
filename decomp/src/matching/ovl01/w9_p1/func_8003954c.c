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
    u8 pad3[5];
} Entry8;

typedef struct {
    u8 f0;
    u8 f1;
    u8 pad2[6];
    u8 f8;
    u8 f9;
    u8 fA;
    u8 padB;
    u16 fC;
    u16 fE;
    u16 f10;
    u8 pad12[6];
    union {
        u16 h;
        struct {
            u8 hi;
            u8 lo;
        } b;
    } f18;
    u8 pad1A[2];
    u32 f1C;
    u8 f20;
    u8 f21;
    u8 pad22[2];
    u16 f24;
    u16 f26;
    u16 f28;
    u8 pad2A[0x46];
    Entry8 *f70;
} S_800ebb94;

extern void func_80039738(void);
extern void func_80039b5c(s32, s32, s32);
extern void (*D_800eb9b0[])(void);
extern S_800ebb94 *D_800ebb94;

void func_8003954c(s32 arg0) {
    S_800ebb94 *e;
    Entry8 *p;

    if (arg0 != 0) {
        D_800eb9b0[D_800ebb94->f0]();
    }
    if ((D_800ebb94->f1C & 0xFF00FF00) == 0x04001D00) {
        func_80039b5c(255, 255, 200);
    }
    func_80039738();
    D_800eb9b0[D_800ebb94->f1]();
    if (D_800ebb94->f18.h & 2) {
        D_800ebb94->f24 += D_800ebb94->fC;
        D_800ebb94->f26 += D_800ebb94->fE;
        D_800ebb94->f28 += D_800ebb94->f10;
        D_800ebb94->fC += (s8)D_800ebb94->f8;
        D_800ebb94->fE += (s8)D_800ebb94->f9;
        D_800ebb94->f10 += (s8)D_800ebb94->fA;
    }
    if (D_800ebb94->f18.h & 1) {
        if (D_800ebb94->f20 == 0) {
            D_800ebb94->f21 += D_800ebb94->f18.b.lo & 1;
            e = D_800ebb94;
            p = &e->f70[e->f21];
            if (p->f2 == 0) {
                if (p->f0 == 0) {
                    e->f1 = 0;
                    e->f0 = 0;
                    e->f18.h = 0;
                }
            } else if (p->f2 == 0xFF) {
                e->f21 = p->f0;
                p = D_800ebb94->f70;
                p += D_800ebb94->f21;
            }
            D_800ebb94->f20 = p->f2;
        }
        D_800ebb94->f20--;
    }
}

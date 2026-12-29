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
    u8 f3;
} S_item;

typedef struct {
    u8 pad0[0x21818];
    S_item items[16];
} S_800c76b0;

typedef struct {
    u8 pad0[0xC];
    u8 fC;
    u8 fD;
    u8 padE[0xE];
    s8 f1C;
    s8 f1D;
    u8 pad1E[2];
    s8 f20;
    s8 f21;
} S_8012bf98;

extern S_800c76b0 D_800c76b0;
extern S_8012bf98 D_8012bf98;

void func_8008d160(s32 arg0) {
    S_8012bf98 *p = &D_8012bf98;
    u8 flag;
    u32 a, b;

    if (arg0 != 0) {
        a = p->fD;
        flag = D_800c76b0.items[a].f2;
        if (p->fC & 1) {
            if (flag != 0) {
                p->f1C = -2;
            } else if (p->fD & 1) {
                p->f1C = 0;
            } else {
                p->f1C = -4;
            }
        } else {
            if (flag != 0) {
                p->f1C = 2;
            } else if (p->fD & 1) {
                p->f1C = 4;
            } else {
                p->f1C = 0;
            }
        }
        b = p->fC;
        do { a = p->fD; } while (0);
        p->f1D = ((a >> 1) - (b >> 1)) * 3;
    } else {
        flag = D_800c76b0.items[p->fC].f2;
        if (p->fC & 1) {
            if (flag != 0) {
                if (p->fD & 1) {
                    p->f20 = -2;
                } else {
                    p->f20 = 2;
                }
            } else {
                if (p->fD & 1) {
                    p->f20 = 0;
                } else {
                    p->f20 = 4;
                }
            }
        } else {
            if (flag != 0) {
                if (p->fD & 1) {
                    p->f20 = -2;
                } else {
                    p->f20 = 2;
                }
            } else {
                if (p->fD & 1) {
                    p->f20 = -4;
                } else {
                    p->f20 = 0;
                }
            }
        }
        a = p->fC;
        b = p->fD;
        p->f21 = ((a >> 1) - (b >> 1)) * 3;
    }
}

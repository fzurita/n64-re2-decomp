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
} S_slot4;

typedef struct {
    u8 pad0[0x21488];
    u8 f21488;
    u8 pad21489[0x38F];
    S_slot4 f21818[16];
} S_800c76b0;

typedef struct {
    u8 pad0[8];
    u8 f8;
    u8 pad9;
    s8 fA;
} S_8012bf98;

extern void func_8008c314(s32, s32, s32, s32);
extern void func_8008cb48(s32, s32);
extern void func_8008cc1c(s32);
extern S_800c76b0 D_800c76b0;
extern S_8012bf98 D_8012bf98;

void func_8008c6c8(s32 arg0) {
    S_800c76b0 *g = &D_800c76b0;
    S_8012bf98 *m = &D_8012bf98;
    u32 i;

    if (arg0 == 1) {
        i = g->f21488 - 2;
        do {
            i--;
            g->f21818[i + 2].f0 = g->f21818[i].f0;
            g->f21818[i + 2].f1 = g->f21818[i].f1;
            g->f21818[i + 2].f2 = g->f21818[i].f2;
            func_8008cb48((i >> 1) + i, (i >> 1) + i + 3);
        } while (i != 0);
        if (m->f8 < g->f21488 - 2 && m->f8 != 0x80) {
            m->f8 += 2;
            return;
        }
        m->f8 = 0x80;
        m->fA = 0;
        return;
    }
    i = 0;
    do {
        g->f21818[i].f0 = g->f21818[i + 2].f0;
        g->f21818[i].f1 = g->f21818[i + 2].f1;
        g->f21818[i].f2 = g->f21818[i + 2].f2;
        func_8008cb48((i >> 1) + i + 3, (i >> 1) + i);
        i++;
    } while (i < (u32)(g->f21488 - 2));
    func_8008c314(g->f21488 - 1, 0, 0, 0);
    func_8008cc1c(0xB);
    func_8008c314(g->f21488 - 2, 0, 0, 0);
    func_8008cc1c(0xC);
    if (m->f8 < 2 || m->f8 == 0x80) {
        m->f8 = 0x80;
        m->fA = 0;
    } else {
        m->f8 -= 2;
    }
}

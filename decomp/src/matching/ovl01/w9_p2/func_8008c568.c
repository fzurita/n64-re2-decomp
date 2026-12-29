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

extern s32 func_8008c4b8(s32);
extern void func_8008cb48(s32, s32);
extern void func_8008cc1c(s32);

typedef struct {
    u8 id;
    u8 qty;
    u8 f2;
    u8 pad;
} Item4;

typedef struct {
    u8 pad0[0x21488];
    u8 f21488;
    u8 pad21489[0x38F];
    Item4 f21818[12];
} S_800c76b0;

typedef struct {
    u8 pad0[8];
    u8 f8;
    u8 pad9[0x3583];
    u8 f358C;
} S_8012bf98;

extern S_800c76b0 D_800c76b0;
extern S_8012bf98 D_8012bf98;

void func_8008c568(void) {
    S_800c76b0 *g = &D_800c76b0;
    S_8012bf98 *m = &D_8012bf98;
    s32 slot = func_8008c4b8(0);
    u32 i = slot + 1;

    if (slot == 9) {
        func_8008cc1c(13);
        g->f21818[slot].id = 0;
        g->f21818[slot].qty = 0;
        g->f21818[slot].f2 = 0;
        return;
    }
    if (slot >= 0 && i < 10) {
        do {
            func_8008cb48((i >> 1) + i, ((i - 1) >> 1) + (i - 1));
            g->f21818[i - 1].id = g->f21818[i].id;
            g->f21818[i - 1].qty = g->f21818[i].qty;
            g->f21818[i - 1].f2 = g->f21818[i].f2;
            if (m->f8 == i) {
                m->f8 = i - 1;
            }
            if (m->f358C == i) {
                m->f358C = i - 1;
            }
            i++;
        } while (i < g->f21488);
        func_8008cc1c(((i - 1) >> 1) + (i - 1));
        g->f21818[i - 1].id = 0;
        g->f21818[i - 1].qty = 0;
        g->f21818[i - 1].f2 = 0;
    }
}

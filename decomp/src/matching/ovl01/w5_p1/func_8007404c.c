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
    s32 f00;
    u8 pad[0x24];
    s32 pos[3];
} Ent7404c;

typedef struct {
    u8 pad[0x18288];
    Ent7404c *f18288;
} G800c76b0;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
} Vec16;

extern G800c76b0 D_800c76b0;

s32 func_8007404c(Vec16 *arg0) {
    s32 *pos = D_800c76b0.f18288->pos;
    pos[0] += arg0->x;
    pos[1] += arg0->y;
    pos[2] += arg0->z;
    D_800c76b0.f18288->f00 |= 0x20000;
    return 0;
}

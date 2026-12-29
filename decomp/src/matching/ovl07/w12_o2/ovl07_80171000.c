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
    u8 data[0x6EC];
} Copy6EC;

typedef struct {
    u8 pad00[0x18284];
    s32 f18284;
    u8 pad18288[0x17C2];
    u8 f19A4A;
    u8 pad19A4B[0x11];
    u32 f19A5C;
    u8 pad19A60[0x7820];
    union {
        Copy6EC block;
        struct {
            u8 pad00[0x6E2];
            u8 f21962;
            u8 f21963[8];
            u8 f2196B;
        } s;
    } u;
} GState;

extern void func_80004cfc(s32, void *, s32, void *);
extern s32 D_800c52d8;
extern GState D_800c76b0;
extern s32 ovl07_D_80171848;

void ovl07_80171000(void) {
    u8 saved_arr[9];
    u8 saved_62;
    s32 i;
    Copy6EC *buf;
    GState *g = &D_800c76b0;

    buf = (Copy6EC *)((D_800c52d8 + 7) & ~7);
    g->f18284 = D_800c52d8;
    func_80004cfc(0x1F94, buf, 0, &ovl07_D_80171848);

    buf = &buf[g->f19A4A];
    saved_62 = g->u.s.f21962;
    for (i = 0; i < 8; i++) {
        saved_arr[i] = D_800c76b0.u.s.f21963[i];
    }
    saved_arr[8] = D_800c76b0.u.s.f2196B;

    g->u.block = *buf;

    D_800c76b0.u.s.f21962 = saved_62;
    if (D_800c76b0.f19A5C & 0x40000000) {
        for (i = 0; i < 8; i++) {
            D_800c76b0.u.s.f21963[i] = saved_arr[i];
        }
        D_800c76b0.u.s.f2196B = saved_arr[8];
    } else {
        D_800c76b0.u.s.f2196B = 0xFF;
    }
}

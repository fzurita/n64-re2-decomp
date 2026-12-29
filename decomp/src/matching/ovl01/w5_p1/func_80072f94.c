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
    u16 f00;
    u8 pad[0xA];
} Elem72f94;

typedef struct {
    u8 pad[0x34];
    Elem72f94 *f34;
} Sub72f94;

typedef struct {
    u8 pad[0x1827C];
    Sub72f94 *f1827c;
} G800c76b0;

typedef struct {
    u8 pad[0x1C];
    u8 *f1c;
} Arg72f94;

extern G800c76b0 D_800c76b0;

s32 func_80072f94(Arg72f94 *arg0) {
    u8 *p = arg0->f1c;
    Elem72f94 *arr = D_800c76b0.f1827c->f34;
    u32 idx = p[1];

    if (idx < arr[0].f00) {
        Elem72f94 *e = (Elem72f94 *)((u8 *)&arr[idx] + (12 | (((u32)idx << 1) & 1U)));
        if (p[2] == 1) {
            e->f00 &= ~0x80;
        } else {
            e->f00 |= 0x80;
        }
    }
    arg0->f1c += 3;
    return 1;
}

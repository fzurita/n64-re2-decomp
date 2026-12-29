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
    u8 pad0[0x18];
    s16 f18;
    u8 pad1[0x7C - 0x1A];
} S37428Ent;

typedef struct {
    u8 pad0[0x50];
    s32 *f50;
    u8 pad1[4];
    s32 f58;
    s32 f5c;
} S37428Sub;

typedef struct {
    u8 pad0[0x1827C];
    S37428Sub *f1827c;
    u8 pad1[4];
    s32 f18284;
} S37428Glob;

extern s32 func_8003751c(s32 *, s32, s32);
extern void func_8003765c(s32, s32);
extern S37428Glob D_800c76b0;
extern u8 D_800ebb98[16];
extern s32 D_800ebba8[];
extern s32 D_800ebca8[];
extern S37428Ent D_800ebda8[96];

s32 func_80037428(void) {
    u32 i = 96;
    S37428Ent *e = D_800ebda8;
    s32 *p;

    e += 96;
    do {
        e--;
        i--;
        e->f18 = 0;
    } while (i != 0);

    i = 8;
    do {
        u8 *q = &D_800ebb98[i];
        u8 v = *q;
        i++;
        if (v == 0xFF) {
            i = 16;
        } else {
            D_800ebba8[v] = -1;
            D_800ebca8[v] = -1;
            *q = 0xFF;
        }
    } while (i < 16);

    p = D_800c76b0.f1827c->f50;
    if (p == NULL) {
        return 0;
    }
    if (*p != -1) {
        D_800c76b0.f18284 = func_8003751c(p, D_800c76b0.f18284, 8);
    }
    func_8003765c(D_800c76b0.f1827c->f5c, D_800c76b0.f1827c->f58);
    return 0;
}

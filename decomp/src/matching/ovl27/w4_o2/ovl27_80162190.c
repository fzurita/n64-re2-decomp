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
    u8 pad[0x19D3C];
    u8 *f19D3C;
} S_c76b0;
extern s32 ovl27_8016375c();
extern S_c76b0 D_800c76b0;
extern u8 D_800e1130[];
extern void (*ovl27_D_80163d9c[])(void *);
void ovl27_80162190(void *arg0) {
    u8 *p;
    ovl27_D_80163d9c[(*(u8 *)((u8 *)arg0 + 6))](arg0);
    if ((*(u8 *)((*(u8 **)((u8 *)arg0 + 0x250)) + 0x2B4)) != 0) {
        p = D_800c76b0.f19D3C;
    } else {
        p = D_800e1130;
    }
    if (p[0x26F] & 0x80) {
        (*(s8 *)((u8 *)arg0 + 0x2C5)) = 1;
    }
    ovl27_8016375c(arg0, 0);
}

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
    u8 pad[0x38];
    u16 *f38;
} Sub65628;

typedef struct {
    u8 pad[0x1827C];
    Sub65628 *f1827c;
} G800c76b0;

extern s32 func_80033604(void);
extern G800c76b0 D_800c76b0;

u32 func_80065628(void) {
    u16 n = *D_800c76b0.f1827c->f38;
    if (n == 0) {
        return 0xFF;
    }
    return (u32)(func_80033604() & 0xFF) % n;
}

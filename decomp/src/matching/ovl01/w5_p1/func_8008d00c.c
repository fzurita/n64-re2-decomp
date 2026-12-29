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
} Item8d00c;

typedef struct {
    u8 pad[0x21818];
    Item8d00c items[16];
} G800c76b0;

typedef struct {
    u8 pad[8];
    u8 f8;
    u8 f9;
    u8 fa;
} S8012bf98;

typedef struct {
    s32 f0;
    u8 *f4;
} S8012ffa8;

extern s32 func_8008c51c(s32);
extern G800c76b0 D_800c76b0;
extern S8012bf98 D_8012bf98;
extern S8012ffa8 D_8012ffa8[];

u32 func_8008d00c(void) {
    s32 res = func_8008c51c(*D_8012ffa8[D_800c76b0.items[D_8012bf98.f8].f0].f4);
    if (D_8012bf98.fa == 0x11) {
        return 0;
    }
    return ~(u32)res >> 31;
}

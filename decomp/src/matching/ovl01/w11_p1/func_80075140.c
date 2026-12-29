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
    u16 f0;
    u16 a[4];
    u16 b[4];
} Arg75140;

typedef struct {
    u8 pad0[0x14];
    u32 ptrs[4];
    u8 pad24[4];
    s8 used;
    u8 pad29;
    Arg75140 info;
} Slot75140;

extern u32 func_80004cfc(u32, u32, s32, void *);
extern s32 D_800b99f0;
extern Slot75140 D_8011a37c[15];

s32 func_80075140(Arg75140 arg0, u32 arg1) {
    s32 j = 0;
    s32 i = 0;
    u32 cur = arg1;

    while (D_8011a37c[i].used != 0) {
        if (i >= 15) {
            break;
        }
        i++;
    }
    if (i == 15) {
        while (1) {
        }
    }
    D_8011a37c[i].used = 1;
    D_8011a37c[i].info = arg0;
    for (; j < 4; j++) {
        if (arg1 & 0xF) {
            arg1 = (arg1 + 15) & ~0xF;
        }
        if (arg0.a[j] != 0xFFFF) {
            cur += func_80004cfc(arg0.b[j], arg1, 0, &D_800b99f0);
            D_8011a37c[i].ptrs[j] = arg1;
            arg1 = cur;
        } else {
            D_8011a37c[i].ptrs[j] = 0;
        }
    }
    return i;
}

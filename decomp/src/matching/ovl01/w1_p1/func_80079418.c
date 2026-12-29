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
    u8 pad0[4];
    s32 unk4;
    u8 pad8[0x20];
    s8 unk28;
    u8 pad29[0x13];
} S_3C;
extern s32 func_800a21a8(s32);
extern S_3C D_8011a37c[];
u8 func_80079418(s16 arg0) {
    if (D_8011a37c[arg0].unk28 == 0) {
        return 0;
    }
    return func_800a21a8(D_8011a37c[arg0].unk4);
}

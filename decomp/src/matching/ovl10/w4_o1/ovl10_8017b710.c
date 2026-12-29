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
    u16 unk0;
    u16 unk2;
    u8 pad4[0x34];
    s16 unk38;
} Ovl10Struct;

extern Ovl10Struct ovl10_D_8017e700;

void ovl10_8017b710(void) {
    if (--ovl10_D_8017e700.unk38 < 0) {
        ovl10_D_8017e700.unk2++;
    }
}

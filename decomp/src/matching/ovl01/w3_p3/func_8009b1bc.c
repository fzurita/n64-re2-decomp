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
    u8 pad[0x21962];
    u8 unk21962;
} S_800c76b0;

extern S_800c76b0 D_800c76b0;
extern s8 D_801314c5;
void func_8009b1bc(void) {
    if (D_801314c5 == -1) {
        D_801314c5 = (s8)(D_800c76b0.unk21962 >> 4);
    } else {
        D_800c76b0.unk21962 = (D_800c76b0.unk21962 & 0xF) | (((u8)D_801314c5 & 0xF) << 4);
    }
}

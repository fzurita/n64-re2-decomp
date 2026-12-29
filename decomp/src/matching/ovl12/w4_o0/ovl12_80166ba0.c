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
    u8 pad[0x19A78];
    u16 unk19A78;
} S_800c76b0;

extern S_800c76b0 D_800c76b0;
void ovl12_80166ba0(s32 arg0) {
    if (D_800c76b0.unk19A78 & 0x40) {
        (*(s8 *)((s8 *)(arg0) + (5))) = 0xB;
        (*(s16 *)((s8 *)(arg0) + (6))) = 0;
    }
}

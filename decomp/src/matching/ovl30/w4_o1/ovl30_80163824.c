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
    u8 pad[0x19C72];
    s16 f19C72;
} S_800c76b0;

extern S_800c76b0 D_800c76b0;

void ovl30_80163824(void *arg0) {
    if (D_800c76b0.f19C72 < 0) {
        *(s8 *)((u8 *)arg0 + 5) = 1;
        *(s16 *)((u8 *)arg0 + 6) = 0;
        *(s32 *)arg0 |= 0x4A;
    }
}

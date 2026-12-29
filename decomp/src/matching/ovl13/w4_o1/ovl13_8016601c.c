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
    u16 f19A78;
} S_800c76b0;

extern S_800c76b0 D_800c76b0;

void ovl13_8016601c(void *arg0) {
    if ((*(u16 *)((u8 *)arg0 + 0x2C6) & 4) && (u32)(*(u8 *)((u8 *)arg0 + 5) - 0xB) >= 4U) {
        D_800c76b0.f19A78 &= ~1;
        *(u16 *)((u8 *)arg0 + 0x2C6) &= ~4;
    }
    if (*(u16 *)((u8 *)arg0 + 0x2C6) & 0x80) {
        *(u16 *)((u8 *)arg0 + 0x2C6) &= ~0x80;
        *(s8 *)((u8 *)arg0 + 0x2BD) = 0x78;
    }
}

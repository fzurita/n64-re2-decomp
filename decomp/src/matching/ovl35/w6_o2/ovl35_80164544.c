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
    u8 pad[0x19A3C];
    u32 f19A3C;
} S_800c76b0;

extern S_800c76b0 D_800c76b0;
void ovl35_80164544(void *arg0) {
    u32 var_v1;
    u8 *p;

    p = (u8 *)arg0 + 0x2B4;
    if (p[0x11] != 0) {
        p[0xF] = 1U;
    }
    var_v1 = 0xFA;
    if (D_800c76b0.f19A3C & 0x20) {
        var_v1 = 0xC8;
    }
    if ((p[0x15] != 0) && (p[0xF] == 0) && (p[9] & 1) && ((u32)(*(s16 *)((s8 *)(arg0) + (0x1F2))) < ((p[0x15] * var_v1) / 3U))) {
        p[0xF] = 1U;
        p[0x15]--;
    }
}

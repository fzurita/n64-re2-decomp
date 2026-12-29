typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef short s16;
typedef unsigned int u32; typedef int s32; typedef unsigned long long u64; typedef long long s64;
typedef float f32; typedef double f64;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    u8 pad[0x80];
    s32 x, y, z;
} S_131550;
typedef struct {
    s16 x, y, z;
} S_139a70;
extern s32 func_80040bb4(s32);
extern S_131550 D_80131550;
extern S_139a70 D_80139a70;
s32 func_80043398(s32 *arg0) {
    s32 dx = D_80139a70.x - D_80131550.x;
    s32 dy = D_80139a70.y - D_80131550.y;
    s32 dz = D_80139a70.z - D_80131550.z;
    s32 r = func_80040bb4(dx * dx + dy * dy + dz * dz);
    *arg0 = r;
    return r;
}

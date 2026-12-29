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
    u8 pad[0x28];
    void *f28;
} S83cecSub;

typedef struct {
    u8 pad[0x1827C];
    S83cecSub *f1827c;
} S83cec;

extern S83cec D_800c76b0;

void *func_80083cec(s32 arg0) {
    u8 *var_v1;

    var_v1 = (u8 *)D_800c76b0.f1827c->f28;
    while (var_v1[2] != arg0) {
        var_v1 += 0x14;
    }
    return var_v1;
}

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
    u8 pad0[0x21818];
    struct {
        u8 f0;
        u8 pad[3];
    } arr[256];
} S8c4b8A;

typedef struct {
    u8 pad0[0x1488];
    u8 f1488;
} S8c4b8B;

extern S8c4b8A D_800c76b0;
extern S8c4b8B D_800e76b0;

s32 func_8008c4b8(s32 arg0) {
    u32 i = 0;
    u32 cnt = 0;

    do {
        if (D_800c76b0.arr[i].f0 == 0) {
            cnt++;
            if (arg0 == 0) {
                return i;
            }
        }
        i++;
    } while (i < D_800e76b0.f1488);
    return arg0 ? (s32)cnt : -1;
}

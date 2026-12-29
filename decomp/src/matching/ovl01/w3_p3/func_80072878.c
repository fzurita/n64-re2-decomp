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
    s8 a;
    s8 b;
    s8 c;
    s8 d;
} S4;

typedef struct {
    u8 pad[0x21818];
    S4 unk21818[64];
} S_800c76b0;

extern s32 func_8008c51c(u32);
extern void func_8008c568(void);
extern S_800c76b0 D_800c76b0;
s32 func_80072878(void *arg0) {
    s32 temp_v0;

    temp_v0 = func_8008c51c(*(u8 *)((s8 *)(*(s32 **)((s8 *)(arg0) + (0x1C))) + (1)));
    if (temp_v0 >= 0) {
        D_800c76b0.unk21818[temp_v0].a = 0;
        D_800c76b0.unk21818[temp_v0].b = 0;
        D_800c76b0.unk21818[temp_v0].c = 0;
    }
    func_8008c568();
    (*(s32 **)((s8 *)(arg0) + (0x1C))) = (void *)((unsigned char *)(*(s32 **)((s8 *)(arg0) + (0x1C))) + 2);
    return 1;
}

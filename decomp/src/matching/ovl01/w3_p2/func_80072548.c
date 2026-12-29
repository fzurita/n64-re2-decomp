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
    u8 pad[0x19A5C];
    u32 unk19A5C;
} S_800c76b0;

extern void func_80004a6c(u8, u16);
extern S_800c76b0 D_800c76b0;

s32 func_80072548(void *arg0) {
    void *temp_v0;

    temp_v0 = (*(void **)((s8 *)(arg0) + (0x1C)));
    func_80004a6c((*(u8 *)((s8 *)(temp_v0) + (1))), (*(u16 *)((s8 *)(temp_v0) + (2))));
    D_800c76b0.unk19A5C |= 0x20;
    (*(void **)((s8 *)(arg0) + (0x1C))) = (void *)((u8 *)(*(void **)((s8 *)(arg0) + (0x1C))) + 4);
    return 1;
}

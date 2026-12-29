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
    u8 f21962;
} G800c76b0;

extern G800c76b0 D_800c76b0;

s32 func_800732d8(void *arg0) {
    s32 var_v1;
    void *temp_a0;
    void *temp_a1;

    temp_a1 = (*(s32 **)((s8 *)(arg0) + (0x1C)));
    temp_a0 = (u8 *)(*(s32 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (0x154)))) + (0x234))) + ((*(u8 *)((s8 *)(temp_a1) + (1))) * 0x178);
    var_v1 = (*(s32 *)(temp_a0));
    if (D_800c76b0.f21962 & 8) {
        var_v1 |= 0x1062;
    }
    (*(s32 *)(temp_a0)) = var_v1;
    (*(s16 *)((s8 *)(temp_a0) + (0x11E))) = 0;
    (*(u16 *)((s8 *)(temp_a0) + (0x28))) = (*(u16 *)((s8 *)(temp_a1) + (2)));
    (*(u16 *)((s8 *)(temp_a0) + (0x2C))) = (*(u16 *)((s8 *)(temp_a1) + (4)));
    (*(u16 *)((s8 *)(temp_a0) + (0x2A))) = (*(u16 *)((s8 *)(temp_a1) + (6)));
    (*(u8 *)((s8 *)(temp_a0) + (0x111))) = (*(u8 *)((s8 *)(temp_a1) + (9)));
    (*(u16 *)((s8 *)(temp_a0) + (0x2E))) = (*(u16 *)((s8 *)(temp_a1) + (0xA)));
    (*(u16 *)((s8 *)(temp_a0) + (0x30))) = (*(u16 *)((s8 *)(temp_a1) + (0xC)));
    (*(u16 *)((s8 *)(temp_a0) + (0x32))) = (*(u16 *)((s8 *)(temp_a1) + (0xE)));
    (*(s32 **)((s8 *)(arg0) + (0x1C))) = (void *) ((unsigned char *)((*(s32 **)((s8 *)(arg0) + (0x1C)))) + 0x10);
    return 1;
}

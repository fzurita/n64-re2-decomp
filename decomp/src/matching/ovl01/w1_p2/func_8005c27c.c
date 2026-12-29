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

extern s32 func_80040e58();
extern u16 D_80110f44[];
void func_8005c27c(void *arg0) {
    s32 temp_a1;
    u16 temp_v0;
    void *temp_a0;

    if (((u32) (((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0xFFF) - 9) < 3U) && (temp_a1 = (*(s32 *)((s8 *)(arg0) + (0x234))), temp_a0 = (void *)(temp_a1 + 0x1D60), ((*(s16 *)((s8 *)(temp_a0) + (0x11E))) != 0xFF))) {
        temp_v0 = D_80110f44[(*(s8 *)((s8 *)(temp_a0) + (0x112)))];
        (*(u16 *)((s8 *)(temp_a0) + (0x5C))) = temp_v0;
        if (temp_v0 == 0x8000) {
            (*(u16 *)((s8 *)(temp_a0) + (0x5C))) = 0U;
            (*(s16 *)((s8 *)(temp_a0) + (0x11E))) = 0xFF;
            return;
        }
        (*(s8 *)((s8 *)(temp_a0) + (0x112))) = (s8) ((u8) (*(s8 *)((s8 *)(temp_a0) + (0x112))) + 1);
        func_80040e58(temp_a1 + 0x1DB8, temp_a1 + 0x1D68, 0xFF);
    }
}

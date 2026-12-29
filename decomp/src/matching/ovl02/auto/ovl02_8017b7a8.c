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

extern s32 ovl02_8017bbe8();
void ovl02_8017b7a8(void) {
    s32 temp_v1;
    void *temp_v0;

    temp_v0 = *(void **)0x80186C94;
    (*(s32 *)((s8 *)(temp_v0) + (0x10))) = 0;
    (*(s32 *)((s8 *)(temp_v0) + (0x14))) = 0;
    (*(s32 *)((s8 *)(temp_v0) + (0xC))) = 0;
    temp_v1 = (*(s32 *)(temp_v0)) + 0x800;
    (*(s32 *)((s8 *)(temp_v0) + (8))) = temp_v1;
    (*(s32 *)((s8 *)(temp_v0) + (0x18))) = temp_v1;
    ovl02_8017bbe8(0);
}

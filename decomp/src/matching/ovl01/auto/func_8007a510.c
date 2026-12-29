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

void func_8007a510(void *arg0) {
    (*(s32 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (0x234)))) + (0x20))) = 0;
    (*(s8 *)((s8 *)(arg0) + (0x25C))) = 1;
    (*(s8 *)((s8 *)(arg0) + (4))) = 4;
    (*(s8 *)((s8 *)(arg0) + (0x25D))) = 0;
    (*(s8 *)((s8 *)(arg0) + (5))) = 0x14;
    (*(s32 *)(arg0)) = (s32) ((*(s32 *)(arg0)) | 0xA);
}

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

void ovl27_80163b24(void *arg0, s8 arg1) {
    if (!(arg1 & 0x40)) {
        (*(s8 *)((s8 *)(arg0) + (5))) = arg1;
        (*(s16 *)((s8 *)(arg0) + (6))) = 0;
        return;
    }
    (*(s32 *)((s8 *)(arg0) + (4))) = (s32) (((arg1 & 0xF) << 0x10) + 0x02000000);
}

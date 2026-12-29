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
void ovl35_80165bd0(void *arg0, s32 arg1, s16 arg2, s16 arg3) {
    void *temp_s0;

    temp_s0 = (*(s32 *)((s8 *)(arg0) + (0x234))) + ((arg1 & 0x3F) * 0x178);
    if (!(arg1 & 0x40)) {
        (*(s16 *)((s8 *)(temp_s0) + (0x58))) = (s16) -arg2;
        (*(s16 *)((s8 *)(temp_s0) + (0x5A))) = (s16) -arg3;
        func_80040e58((unsigned char *)(temp_s0) + 0x58, (unsigned char *)(temp_s0) + 8);
    }
    if (!(arg1 & 0x80)) {
        temp_s0 = (unsigned char *)(temp_s0) + 0x2F0;
        (*(s16 *)((s8 *)(temp_s0) + (0x58))) = arg2;
        (*(s16 *)((s8 *)(temp_s0) + (0x5A))) = arg3;
        func_80040e58((unsigned char *)(temp_s0) + 0x58, (unsigned char *)(temp_s0) + 8);
    }
}

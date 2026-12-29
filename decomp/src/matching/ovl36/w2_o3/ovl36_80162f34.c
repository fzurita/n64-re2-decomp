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

extern s32 func_80031ff0();
void *ovl36_80162f34(void *arg0, s16 arg1, s32 arg2, s32 arg3) {
    void *temp_s0;
    void *temp_v0;

    temp_s0 = (unsigned char *)(arg0) + 0x2B4;
    if ((u8) (*(u8 *)((s8 *)(temp_s0) + (2))) < (u8) (*(u8 *)((s8 *)(temp_s0) + (0xA)))) {
        temp_v0 = func_80031ff0(0x3B);
        if (temp_v0 != NULL) {
            if ((*(s32 *)(arg0)) & 0x2000) {
                (*(s32 *)(temp_v0)) = (s32) ((*(s32 *)(temp_v0)) | 0x2000);
            }
            (*(s16 *)((s8 *)(temp_v0) + (0x1AA))) = arg1;
            (*(s32 *)((s8 *)(temp_v0) + (0x28))) = arg2;
            {
                s32 t2c = (*(s32 *)((s8 *)(arg0) + (0x2C)));
                (*(s32 *)((s8 *)(temp_v0) + (0x30))) = arg3;
                (*(s32 *)((s8 *)(temp_v0) + (0x2C))) = t2c;
            }
            (*(u8 *)((s8 *)(temp_s0) + (2))) = (u8) ((*(u8 *)((s8 *)(temp_s0) + (2))) + 1);
            return temp_v0;
        }
        return NULL;
    }
    return NULL;
}

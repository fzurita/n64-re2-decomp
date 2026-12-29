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

typedef struct { s32 f0; u8 pad[0x174]; } Entry178;
extern s32 func_80033604();
extern s32 ovl17_80165ec8();
extern s32 ovl17_8016703c();
void ovl17_80166314(void *arg0, s32 arg1, s32 arg2) {
    s32 temp_s0;
    s32 temp_s0_2;
    s32 var_s3;
    u32 var_s1;
    Entry178 *p;

    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        if ((*(u8 *)((s8 *)(arg0) + (0x2C0))) == 0) {
            var_s3 = 4;
            if ((*(s16 *)((s8 *)(arg0) + (0x1A8))) != 0) {
                var_s3 = 5;
            }
            ovl17_8016703c(arg0, 0, var_s3);
            var_s1 = 0;
            do {
                temp_s0 = (func_80033604() & 0xF) + 3;
                p = *(Entry178 **)((s8 *)(arg0) + (0x234));
                p += temp_s0;
                if ((p->f0 & 0x4B) == 1) {
                    temp_s0_2 = temp_s0 & 0xFF;
                    ovl17_8016703c(arg0, temp_s0_2, var_s3 & 0xFF);
                    ovl17_8016703c(arg0, temp_s0_2, 5);
                }
                var_s1 += 1;
            } while (var_s1 < 3U);
        }
    }
    ovl17_80165ec8(arg0, arg1, arg2);
}

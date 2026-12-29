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
extern s32 ovl17_801647c8();
extern s32 ovl17_8016703c();
void ovl17_8016534c(void *arg0, s32 arg1, s32 arg2) {
    s32 temp_a1;
    u32 var_s0;
    Entry178 *p;

    var_s0 = 0;
    do {
        temp_a1 = (func_80033604() & 0xF) + 3;
        p = *(Entry178 **)((s8 *)(arg0) + (0x234));
        p += temp_a1;
        if ((p->f0 & 0x4B) == 1) {
            ovl17_8016703c(arg0, temp_a1, 5);
        }
        var_s0 += 1;
    } while (var_s0 < 5U);
    (*(s8 *)((s8 *)(arg0) + (5))) = 2;
    ovl17_801647c8(arg0, arg1, arg2);
}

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

extern s32 func_80033604();
extern s32 ovl12_80164d5c();
extern s32 ovl12_80166980();
void ovl12_8016579c(void *arg0, s32 arg1, s32 arg2) {
    u32 var_s0;
    u8 temp_v0;

    temp_v0 = 4 - ((*(u8 *)((s8 *)(arg0) + (0x26E))) / 3);
    (*(u8 *)((s8 *)(arg0) + (0x2BB))) = temp_v0;
    var_s0 = 0;
    if (temp_v0) {
        do {
            var_s0 += 1;
            ovl12_80166980(arg0, func_80033604() & 0xF, 8);
        } while (var_s0 < (u8) (*(u8 *)((s8 *)(arg0) + (0x2BB))));
    }
    (*(s8 *)((s8 *)(arg0) + (5))) = 1;
    (*(u8 *)((s8 *)(arg0) + (0x26F))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x26F))) | 0x80);
    ovl12_80164d5c(arg0, arg1, arg2);
}

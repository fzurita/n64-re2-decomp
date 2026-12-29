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

extern s32 func_80052bd0();
extern s32 func_80052c6c();
extern s32 func_80089d54();
extern s32 ovl12_80163060();
void ovl12_80162f98(void *arg0, s32 arg1, s32 arg2) {
    s32 temp_v0;
    void *temp_s0;

    temp_s0 = (unsigned char *)(arg0) + 0x2B4;
    temp_v0 = ovl12_80163060();
    if (temp_v0 > 0) {
        func_80052bd0(5, 0);
        func_80052c6c(5, 0xC8, 0);
        return;
    }
    if (temp_v0 < 0) {
        if ((*(u8 *)((s8 *)(temp_s0) + (6))) == 2) {
            (*(s8 *)((s8 *)(arg0) + (5))) = 7;
            (*(s16 *)((s8 *)(arg0) + (6))) = 0;
            return;
        }
        (*(s16 *)((s8 *)(arg0) + (6))) = 0x200;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x15000F00;
        func_80089d54(arg0, arg1, arg2, 0x100);
        (*(s8 *)((s8 *)(temp_s0) + (0xA))) = 0;
        (*(u16 *)((s8 *)(temp_s0) + (2))) = (u16) ((*(u16 *)((s8 *)(temp_s0) + (2))) + 0x14);
    }
}

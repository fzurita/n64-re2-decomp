typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef short s16;
typedef unsigned int u32; typedef int s32; typedef unsigned long long u64; typedef long long s64;
#ifndef NULL
#define NULL ((void *)0)
#endif

extern s32 func_80032dbc();
extern s32 func_80032e74();
void func_8007ef94(void *arg0) {
    if (func_80032e74(arg0, (*(s16 *)((s8 *)(arg0) + (0x2B4))), (*(s16 *)((s8 *)(arg0) + (0x2B6))), 0x50) == 0) {
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x01010000;
        return;
    }
    func_80032dbc(arg0, (*(s16 *)((s8 *)(arg0) + (0x2B4))), (*(s16 *)((s8 *)(arg0) + (0x2B6))), 0xA0);
}

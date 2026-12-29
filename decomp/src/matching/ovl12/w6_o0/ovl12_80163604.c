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
extern s32 func_80089d54();
extern s32 ovl12_801664d8();
extern u8 ovl12_D_80166c88[];
void ovl12_80163604(void *arg0, s32 arg1, s32 arg2) {
    u16 temp_v0;

    if ((*(u8 *)((s8 *)(arg0) + (7))) == 0) {
        s32 idx;
        s32 r;
        (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
        idx = func_80033604();
        r = ovl12_D_80166c88[idx & 7];
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x1F00;
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = r;
    }
    temp_v0 = (*(u16 *)((s8 *)(arg0) + (0x1F4))) - 1;
    (*(u16 *)((s8 *)(arg0) + (0x1F4))) = temp_v0;
    if ((temp_v0 << 0x10) == 0) {
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x01000F00;
        (*(s8 *)((s8 *)(arg0) + (5))) = 1;
        (*(s16 *)((s8 *)(arg0) + (6))) = 0;
    }
    func_80089d54(arg0, arg1, arg2, 0x80);
    ovl12_801664d8(arg0);
}

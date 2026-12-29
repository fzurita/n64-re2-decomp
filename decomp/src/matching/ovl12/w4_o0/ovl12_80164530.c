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

extern s32 func_80032b5c();
extern s32 func_80033604();
extern s32 func_80089d54();
extern s32 ovl12_80166590();
extern u8 ovl12_D_80166c88[];
void ovl12_80164530(void *arg0, s32 arg1, s32 arg2) {
    u16 temp_v0;
    u16 temp_v1_2;
    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (7)));
    switch (temp_v1) {
    case 0:
        (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
        (*(s16 *)((s8 *)(arg0) + (0x1E0))) = 0xF0;
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = ovl12_D_80166c88[func_80033604() & 7];
        {
            s32 r = func_80033604();
            s16 v = -0x7F;
            if (r & 1) {
                v = 0x7F;
            }
            (*(s16 *)((s8 *)(arg0) + (0x1F6))) = v;
        }
        if (func_80033604() & 1) {
            (*(u16 *)((s8 *)(arg0) + (0x1F6))) = (u16) -(s32) (*(u16 *)((s8 *)(arg0) + (0x1F6)));
        }
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x02000F00;

    case 1:
        (*(u16 *)((s8 *)(arg0) + (0x66))) += (*(u16 *)((s8 *)(arg0) + (0x1F6)));
        temp_v1_2 = (*(u16 *)((s8 *)(arg0) + (0x1F4))) - 1;
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = temp_v1_2;
        if ((temp_v1_2 << 0x10) == 0) {
            (*(u8 *)((s8 *)(arg0) + (7))) = 2U;
        }
        break;
    case 2:
        temp_v0 = ((*(u16 *)((s8 *)(arg0) + (0x66))) + (*(u16 *)((s8 *)(arg0) + (0x1F6)))) & 0xFFF;
        (*(u16 *)((s8 *)(arg0) + (0x66))) = temp_v0;
        if ((u32) (temp_v0 - 0x780) < 0x101U) {
            if ((0x1B68 >> (func_80033604() & 0xF)) & 1) {
                (*(s8 *)((s8 *)(arg0) + (5))) = 0xF;
                (*(s16 *)((s8 *)(arg0) + (6))) = 1;
            } else {
                (*(u8 *)((s8 *)(arg0) + (7))) = 3U;
                (*(u16 *)((s8 *)(arg0) + (0x1F6))) = 0U;
            }
        }
        break;
    case 3:
        if ((*(s32 *)((s8 *)(arg0) + (0x1AC))) & 1) {
            (*(s16 *)((s8 *)(arg0) + (6))) = 0;
        }
        break;
    }
    func_80032b5c(arg0, 0);
    ovl12_80166590(arg0, (s16) (*(u16 *)((s8 *)(arg0) + (0x1F6))));
    func_80089d54(arg0, arg1, arg2, 0x100);
}

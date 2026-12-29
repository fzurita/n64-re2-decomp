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

extern s32 func_80036b84();
extern s32 func_80037780();
extern f32 func_80077d18();
extern s32 D_800e9028;
void ovl21_80163280(void *arg0) {
    u16 sp10[3];
    u8 temp_v1;
    void *temp_s1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    temp_s1 = (*(s32 **)((s8 *)(arg0) + (0x234)));
    switch (temp_v1) {
    case 0:
        func_80077d18(2, arg0);
        sp10[0] = (*(u16 *)((s8 *)(arg0) + (0x2A)));
        sp10[1] = (*(u16 *)((s8 *)(arg0) + (0x2E)));
        sp10[2] = (*(u16 *)((s8 *)(arg0) + (0x32)));
        (*(s32 *)((s8 *)(temp_s1) + (0x2F0))) = 1;
        (*(s32 *)((s8 *)(temp_s1) + (0x468))) = 1;
        func_80037780(0x100C00, 0, &D_800e9028, sp10);
        (*(u8 *)((s8 *)(arg0) + (6))) += 1;
    case 1:
        (*(s8 *)((s8 *)(arg0) + (0x1E9))) = 0;
        func_80036b84(arg0, 4, 0, 0);
        return;
    }
}

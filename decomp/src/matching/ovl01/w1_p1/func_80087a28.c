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

extern s32 func_800068d0();
extern s32 func_800082d0();
extern s32 func_8000cb60();
extern s32 D_80129e90;
extern s32 D_80129e94;
extern u8 D_8012a034[];
extern s32 D_8013a2f0;
extern s32 D_8013a340;
void func_80087a28(void *arg0) {
    s32 temp_a0;
    s32 temp_a2;

    func_800068d0(&D_8013a2f0, &D_80129e90, &D_8013a340);
    temp_a2 = (*(s32 *)(arg0));
    *(*(s32 **)((s8 *)(arg0) + (4))) = func_800082d0(&D_8013a2f0, (s32 *)((unsigned char *)&D_80129e94 + (temp_a2 * 0x68)), temp_a2);
    if (*(*(s32 **)((s8 *)(arg0) + (4))) == 0) {
        D_8012a034[*(s32 *)(arg0)] = 2;
    } else {
        D_8012a034[*(s32 *)(arg0)] = 0;
    }
    temp_a0 = (*(s32 *)((s8 *)(arg0) + (8)));
    if (temp_a0 != 0) {
        func_8000cb60(temp_a0, 0, 0);
    }
}

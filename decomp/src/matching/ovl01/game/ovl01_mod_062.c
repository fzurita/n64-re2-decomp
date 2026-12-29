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

extern s32 func_80029298();
extern void func_80029390();
extern s32 func_800296e8();
extern s32 func_8002a4f8();
extern s32 func_8002ad5c();
extern s32 func_8002d260();
extern s32 func_8002d330();
extern s32 func_8002d918();
extern s32 func_8002e4fc();
extern s32 func_8002e6fc();
extern void func_8002e808();
void func_8002da50(void *arg0) {
    void *temp_s1;

    temp_s1 = (*(s32 **)((s8 *)(arg0) + (0x164)));
    func_8002d330();
    func_8002d918(arg0);
    (*(s32 *)((s8 *)(temp_s1) + (0xC))) = 0;
    (*(s32 *)((s8 *)(temp_s1) + (0x18))) = 0;
    (*(s32 *)((s8 *)(temp_s1) + (0x20))) = 0;
    if ((*(s32 *)((s8 *)(arg0) + (0x118))) == (*(s32 *)((s8 *)(arg0) + (0x20)))) {
        (*(s32 *)((s8 *)(temp_s1) + (0x14))) = 0;
        (*(s32 *)((s8 *)(temp_s1) + (0x1C))) = 1;
    } else {
        (*(s32 *)((s8 *)((*(s32 **)(arg0))) + (0x14))) = 0x28;
        (*(s32 (**)(void *))((*(s32 **)(arg0))))(arg0);
    }
    (*(s32 *)((s8 *)(temp_s1) + (0x10))) = func_8002d260(arg0);
    if ((*(s32 *)((s8 *)(arg0) + (0x44))) != 0) {
        if ((*(s32 *)((s8 *)(arg0) + (0x40))) != 0) {
            (*(s32 *)((s8 *)((*(s32 **)(arg0))) + (0x14))) = 0x27;
            (*(s32 (**)(void *))((*(s32 **)(arg0))))(arg0);
        }
        (*(s32 *)((s8 *)(arg0) + (0x48))) = 0;
        (*(s32 *)((s8 *)((*(s32 **)(arg0))) + (0x14))) = 0x28;
        (*(s32 (**)(void *))((*(s32 **)(arg0))))(arg0);
    }
    if ((*(s32 *)((s8 *)(arg0) + (0x40))) == 0) {
        if ((*(s32 *)((s8 *)(temp_s1) + (0x10))) != 0) {
            func_8002e4fc(arg0);
        } else {
            func_80029390(arg0);
            func_8002e808(arg0);
        }
        func_8002e6fc(arg0, (*(s32 *)((s8 *)(temp_s1) + (0x20))));
    }
    func_800296e8(arg0);
    if ((*(s32 *)((s8 *)(arg0) + (0xE4))) != 0) {
        (*(s32 *)((s8 *)((*(s32 **)(arg0))) + (0x14))) = 1;
        (*(s32 (**)(void *))((*(s32 **)(arg0))))(arg0);
    } else {
        func_8002a4f8(arg0);
    }
    func_80029298(arg0, (*(s32 *)((s8 *)(temp_s1) + (0x14))) == 1);
    func_8002ad5c(arg0, 0);
    (*(s32 (**)(void *))((s8 *)((*(s32 **)((s8 *)(arg0) + (4)))) + (0x18)))(arg0);
}

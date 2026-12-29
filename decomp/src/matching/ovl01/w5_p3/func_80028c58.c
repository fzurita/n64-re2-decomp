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

extern void func_80028350(void *);

s32 func_80028c58(void *arg0) {
    s32 state;

    state = *(s32 *)((s8 *)arg0 + 0x10);
    if (state == 0xCB || state == 0xCC) {
        if (*(u32 *)((s8 *)arg0 + 0x78) < *(u32 *)((s8 *)arg0 + 0x60)) {
            *(s32 *)((s8 *)(*(s32 **)arg0) + 0x14) = 0x3B;
            (*(void (**)())(*(s32 **)arg0))();
        }
        (*(void (**)(void *))((s8 *)(*(s32 **)((s8 *)arg0 + 0x164)) + 4))(arg0);
        *(s32 *)((s8 *)arg0 + 0x10) = 0xCD;
    } else if (state != 0xCD) {
        *(s32 *)((s8 *)(*(s32 **)arg0) + 0x14) = 0xE;
        *(s32 *)((s8 *)(*(s32 **)arg0) + 0x18) = *(s32 *)((s8 *)arg0 + 0x10);
        (*(void (**)(void *))(*(s32 **)arg0))(arg0);
    }
    if (*(s32 *)((s8 *)(*(s32 **)((s8 *)arg0 + 0x164)) + 0xC) == 0) {
        switch ((*(s32 (**)(void *))((s8 *)(*(s32 **)((s8 *)arg0 + 0x174)) + 4))(arg0)) {
        case 0:
            *(s32 *)((s8 *)(*(s32 **)arg0) + 0x14) = 0x1D;
            (*(void (**)(void *))(*(s32 **)arg0))(arg0);
            break;
        case 1:
            break;
        case 2:
            return 0;
        }
    }
    (*(void (**)(void *))((s8 *)(*(s32 **)((s8 *)arg0 + 0x14)) + 0x18))(arg0);
    func_80028350(arg0);
    return 1;
}

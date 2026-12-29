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

extern s32 ovl12_801666f8(void *, s32);

typedef struct {
    u8 pad[0x19A5C];
    s32 f19A5C;
} GlobalC76B0;

typedef struct {
    u8 pad0[0x2BA];
    u8 f2BA;
    u8 pad2BB[0xD];
    u8 f2C8;
} Obj_ovl12_801668fc;

extern GlobalC76B0 D_800c76b0;

u8 ovl12_801668fc(Obj_ovl12_801668fc *arg0) {
    if (arg0->f2C8 != 0) {
        return 0;
    }
    do {
        if (ovl12_801666f8(arg0, 0) != 0) {
            return arg0->f2BA;
        }
        if ((D_800c76b0.f19A5C & 0x10000000) && ovl12_801666f8(arg0, 1) != 0) {
            return arg0->f2BA;
        }
    } while (0);
    return 0;
}

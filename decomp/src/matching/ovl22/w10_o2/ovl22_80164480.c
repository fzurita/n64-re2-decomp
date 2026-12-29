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

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;

typedef struct {
    u8 pad0[0x19AA8];
    s32 unk_19AA8;
    s32 pad1;
    s32 unk_19AB0;
} GlobalC76B0;

extern s32 func_80032dbc();
extern s32 func_80036c68();
extern s32 func_80037780();
extern s32 func_80052bd0();
extern s32 func_80052c6c();
extern s32 func_80052d10();
extern s32 func_80077d18();
extern s32 ovl22_80161e10();
extern s32 ovl22_80162114();
extern s32 ovl22_8016227c();
extern GlobalC76B0 D_800c76b0;
extern s32 D_800e9028;

void ovl22_80164480(void *arg0) {
    SVECTOR sp18;
    SVECTOR sp20;
    void *s1;

    s1 = *(void **)((s8 *)arg0 + 0x234);
    switch (*(u8 *)((s8 *)arg0 + 6)) {
    case 0:
        *(u8 *)((s8 *)arg0 + 6) = 1;
        *(u8 *)((s8 *)arg0 + 0x2C7) = 0xC8;
        *(s16 *)((s8 *)arg0 + 0x1F4) = 0;
    case 1:
        *(u8 *)((s8 *)arg0 + 6) += func_80036c68(arg0, 3, 0xF, 0);
        func_80032dbc(arg0, D_800c76b0.unk_19AA8, D_800c76b0.unk_19AB0, 0x18);
        sp18.vx = *(s16 *)((s8 *)arg0 + 0x2B8);
        sp18.vz = *(s16 *)((s8 *)arg0 + 0x2BA);
        if (ovl22_80161e10(arg0, 0xC, 0x15, 0x19, 0x2EE) != 0) {
            func_80077d18(2, arg0);
            func_80052bd0(3, 0);
            func_80052c6c(8, 0xDC, 0);
            func_80052d10(4, 0xDC, 0x28, 8);
            ovl22_8016227c(arg0, &sp18, 0xC);
            sp20.vx = *(s16 *)((s8 *)s1 + 0x11EE);
            sp20.vy = *(s16 *)((s8 *)s1 + 0x11F2);
            sp20.vz = *(s16 *)((s8 *)s1 + 0x11F6);
            func_80037780(0x2400, 0, &D_800e9028, &sp20);
            ovl22_80162114(0x1E);
        }
        break;
    case 2:
        *(s32 *)((s8 *)arg0 + 4) = 0x01010000;
        break;
    }
}

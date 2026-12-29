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

extern s32 func_80032dbc();
extern s32 func_80036c68();
extern s32 func_80037780();
extern s32 func_80052bd0();
extern s32 func_80052c6c();
extern s32 func_80052d10();
extern s32 func_80077d18();
extern s32 ovl22_80161f0c();
extern s32 ovl22_80162114();
extern s32 ovl22_8016227c();
extern s32 D_800e1130;
extern s32 D_800e9028;

void ovl22_80163cd0(void *arg0) {
    SVECTOR sp18;
    SVECTOR sp20;
    void *s1;
    u8 *s2;

    s2 = (u8 *)&D_800e1130;
    s1 = *(void **)((s8 *)arg0 + 0x234);
    switch (*(u8 *)((s8 *)arg0 + 6)) {
    case 0:
        *(s16 *)((s8 *)arg0 + 0x1F4) = 0;
        *(u8 *)((s8 *)arg0 + 6) += 1;
    case 1:
        if (func_80036c68(arg0, 6, 3, 0) != 0) {
            *(s8 *)((s8 *)arg0 + 0x2C6) = 0x23;
            *(s32 *)((s8 *)arg0 + 4) = 0x01010000;
        }
        func_80032dbc(arg0, *(s32 *)(s2 + 0x28), *(s32 *)(s2 + 0x30), 8);
        sp18.vx = *(s16 *)((s8 *)arg0 + 0x2B8);
        sp18.vz = *(s16 *)((s8 *)arg0 + 0x2BA);
        if (ovl22_80161f0c(arg0, 0xC, 5, 0xE, 0x258, *(u16 *)(s2 + 0x136) * 2) != 0) {
            func_80077d18(2, arg0);
            func_80052bd0(3, 0);
            func_80052c6c(5, 0xDC, 0);
            func_80052d10(4, 0xDC, 0x28, 5);
            ovl22_8016227c(arg0, &sp18, 0xC);
            sp20.vx = *(s16 *)((s8 *)s1 + 0x11EE);
            sp20.vy = *(s16 *)((s8 *)s1 + 0x11F2);
            sp20.vz = *(s16 *)((s8 *)s1 + 0x11F6);
            if (sp20.vy < *(s16 *)((s8 *)arg0 + 0x25E) - 0xBB8) {
                sp20.vy = *(s16 *)((s8 *)arg0 + 0x25E) - 0xBB8;
            }
            func_80037780(0x2400, 0, &D_800e9028, &sp20);
            ovl22_80162114(0x14);
        }
        *(s16 *)((s8 *)arg0 + 0x1E4) = 0x64;
        break;
    }
}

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
    s16 x, y, w, h;
} RECT;

typedef struct {
    u8 pad0[0x19A5C];
    u32 f19A5C;
} S_800c76b0;

extern void func_80047b74(void *, RECT *, void *);
extern S_800c76b0 D_800c76b0;
extern s32 D_8012f54c;

void func_8008ca0c(u32 arg0, u32 arg1, u8 *arg2) {
    RECT r;

    if (D_800c76b0.f19A5C & 0x8000) {
        r.w = 40;
        r.h = 30;
        r.x = (arg0 % 3) * 40;
        r.y = (arg0 / 3) * 30;
        func_80047b74(&D_8012f54c, &r, arg2);
        if (arg1 - 14 < 6) {
            r.x = ((arg0 + 1) % 3) * 40;
            r.y = ((arg0 + 1) / 3) * 30;
            func_80047b74(&D_8012f54c, &r, arg2);
            func_80047b74(&D_8012f54c, &r, arg2 + 0x19320);
        }
    }
}

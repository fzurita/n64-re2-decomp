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
    u8 pad0[0x19A5C];
    u32 f19A5C;
} S_800c76b0;

typedef struct {
    s16 x, y, w, h;
} RECT;

extern void func_80047cc8(void *, RECT *, u32, u32);
extern S_800c76b0 D_800c76b0;
extern s32 D_8012f530;

void func_8008cb48(u32 arg0, u32 arg1) {
    RECT r;

    if (D_800c76b0.f19A5C & 0x8000) {
        r.w = 40;
        r.h = 30;
        r.x = (arg0 % 3U) * 40;
        r.y = (arg0 / 3U) * 30;
        func_80047cc8(&D_8012f530, &r, ((arg1 % 3U) * 40) & 0xFFF8, ((arg1 / 3U) * 30) & 0xFFFE);
    }
}

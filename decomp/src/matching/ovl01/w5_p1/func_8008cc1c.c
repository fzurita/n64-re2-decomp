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
    u8 pad[0x19A5C];
    s32 f19a5c;
} G800c76b0;

typedef struct {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} Rect8cc1c;

extern void func_80047cc8(void *, Rect8cc1c *, u32, u32);
extern G800c76b0 D_800c76b0;
extern s32 D_8012f530;

void func_8008cc1c(u32 arg0) {
    Rect8cc1c r;
    if (D_800c76b0.f19a5c & 0x8000) {
        r.x = 0x50;
        r.y = 0;
        r.w = 0x28;
        r.h = 0x1E;
        {
            u32 x = ((arg0 % 3) * 0x28) & 0xFFF8;
            u32 y = ((arg0 / 3) * 0x1E) & 0xFFFE;
            func_80047cc8(&D_8012f530, &r, x, y);
        }
    }
}

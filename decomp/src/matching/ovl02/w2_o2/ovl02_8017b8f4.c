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
    u8 *buf;
    s32 f4;
    u8 *cur;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
} Stream;
extern s32 ovl02_8017b50c();
extern Stream *ovl02_D_80186c94;
u8 ovl02_8017b8f4(void) {
    while (ovl02_D_80186c94->cur >= ovl02_D_80186c94->buf + 0x800) {
        ovl02_8017b50c(ovl02_D_80186c94->f4, ovl02_D_80186c94, 0x800);
        ovl02_D_80186c94->cur -= 0x800;
        ovl02_D_80186c94->f18 -= 0x800;
    }
    return *ovl02_D_80186c94->cur++;
}

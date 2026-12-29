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

extern s32 ovl02_8017fa90();
extern s32 ovl02_8017fcf0();
void ovl02_8017ff78(s32 arg0) {
    ovl02_8017fa90();
    ovl02_8017fa90(arg0 + 0x10);
    ovl02_8017fa90(arg0 + 0x20);
    ovl02_8017fa90(arg0 + 0x30);
    ovl02_8017fa90(arg0 + 0x40);
    ovl02_8017fa90(arg0 + 0x50);
    ovl02_8017fa90(arg0 + 0x60);
    ovl02_8017fa90(arg0 + 0x70);
    ovl02_8017fcf0(arg0);
    ovl02_8017fcf0(arg0 + 2);
    ovl02_8017fcf0(arg0 + 4);
    ovl02_8017fcf0(arg0 + 6);
    ovl02_8017fcf0(arg0 + 8);
    ovl02_8017fcf0(arg0 + 0xA);
    ovl02_8017fcf0(arg0 + 0xC);
    ovl02_8017fcf0(arg0 + 0xE);
}

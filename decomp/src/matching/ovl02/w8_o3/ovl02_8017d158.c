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

extern void ovl02_8017d214();
extern u32 ovl02_8017befc();
extern void ovl02_8017d25c();
extern void ovl02_8017d404();
extern void ovl02_8017d460();

s32 ovl02_8017d158(void) {
    u32 code;

    for (;;) {
        ovl02_8017d214();
        code = ovl02_8017befc();
        switch (code) {
        case 0x1B3:
            ovl02_8017d25c();
            break;
        case 0x1B8:
            ovl02_8017d404();
            break;
        case 0x100:
            ovl02_8017d460();
            return 1;
        case 0x1B7:
            return 0;
        default:
            break;
        }
    }
}

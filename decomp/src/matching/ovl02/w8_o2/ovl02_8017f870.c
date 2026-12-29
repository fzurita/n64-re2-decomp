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
    s8 val;
    s8 len;
} VLCtab;

extern s32 ovl02_8017bbb0(s32);
extern void ovl02_8017bbe8(s32);
extern VLCtab ovl02_D_80184d7c[];
extern VLCtab ovl02_D_80184d9c[];
extern s32 ovl02_D_80185780;

s32 ovl02_8017f870(void) {
    s32 code;
    s32 val;

    val = 0;
    while ((code = ovl02_8017bbb0(11)) < 24) {
        if (code != 15) {
            if (code == 8) {
                val += 33;
            } else {
                ovl02_D_80185780 = 1;
                return 1;
            }
        }
        ovl02_8017bbe8(11);
    }

    if (code >= 1024) {
        ovl02_8017bbe8(1);
        return val + 1;
    }

    if (code >= 128) {
        code >>= 6;
        ovl02_8017bbe8(ovl02_D_80184d7c[code].len);
        return val + ovl02_D_80184d7c[code].val;
    } else {
        code -= 24;
        ovl02_8017bbe8(ovl02_D_80184d9c[code].len);
        return val + ovl02_D_80184d9c[code].val;
    }
}

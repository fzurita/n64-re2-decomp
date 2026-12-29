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

extern s32 ovl02_8017bbb0();
extern void ovl02_8017bbe8();
extern s32 ovl02_8017bec8();
extern VLCtab ovl02_D_80184e6c[];
extern VLCtab ovl02_D_80184eac[];

s32 ovl02_8017f94c(void) {
    s32 code, size, dct_diff;

    code = ovl02_8017bbb0(5);
    if (code < 0x1F) {
        size = ovl02_D_80184e6c[code].val;
        ovl02_8017bbe8(ovl02_D_80184e6c[code].len);
    } else {
        code = ovl02_8017bbb0(9) - 0x1F0;
        size = ovl02_D_80184eac[code].val;
        ovl02_8017bbe8(ovl02_D_80184eac[code].len);
    }
    if (size == 0) {
        dct_diff = 0;
    } else {
        dct_diff = ovl02_8017bec8(size);
        if (!((dct_diff >> (size - 1)) & 1)) {
            dct_diff += 1;
            dct_diff -= (1 << size);
        }
    }
    return dct_diff;
}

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

u16 func_80062b80(u32 arg0) {
    s32 var_v0;
    s32 var_v1;
    s32 res;

    var_v1 = 0;
    if (arg0 <= 0x1FFFFU) {
        var_v0 = (arg0 >> 6) & 0x7FF;
    } else {
        var_v1 = 1;
        if (arg0 <= 0x2FFFFU) {
            var_v0 = (arg0 >> 5) & 0x7FF;
        } else {
            var_v1 = 2;
            if (arg0 <= 0x37FFFU) {
                var_v0 = (arg0 >> 4) & 0x7FF;
            } else {
                var_v1 = 3;
                if (arg0 <= 0x3BFFFU) {
                    var_v0 = (arg0 >> 3) & 0x7FF;
                } else {
                    var_v1 = 4;
                    if (arg0 <= 0x3DFFFU) {
                        var_v0 = (arg0 >> 2) & 0x7FF;
                    } else {
                        var_v1 = 5;
                        if (arg0 <= 0x3EFFFU) {
                            var_v0 = (arg0 >> 1) & 0x7FF;
                        } else {
                            var_v1 = 6;
                            if (arg0 > 0x3F7FFU) {
                                var_v1 = 7;
                            }
                            var_v0 = arg0 & 0x7FF;
                        }
                    }
                }
            }
        }
    }
    var_v1 <<= 0xD;
    res = (var_v0 << 2) | var_v1;
    if ((arg0 << 1) & 1U) {
        res = (s32)arg0;
    }
    return res;
}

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
    u32 tag : 3;
    u32 key : 29;
} Entry;

extern Entry D_800ea290[];
u32 func_80031a20(u32 arg0) {
    s32 var_a0;
    s32 var_a1;
    s32 mid;

    var_a0 = -1;
    var_a1 = 0x1D9;
    do {
        mid = (var_a1 + var_a0) / 2;
        if (D_800ea290[mid].key >= arg0) {
            var_a1 = mid;
        } else {
            var_a0 = mid;
        }
    } while ((var_a1 - var_a0) >= 2);
    return (arg0 == D_800ea290[var_a1].key) ? D_800ea290[var_a1].tag : 5;
}

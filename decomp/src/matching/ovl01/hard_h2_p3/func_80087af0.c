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
    s32 f0;
    s32 f4;
    u32 f8;
    u32 fC;
    s32 f10;
    void *f14;
} S_sub;

typedef struct {
    s32 f0;
    S_sub *f4;
} S_arg0;

typedef struct {
    u8 raw[0x68];
} S_68;

extern void func_80007f50(S_68 *, s32, u32);
extern void func_80008110(S_68 *, s32, u32);
extern void func_8000cb60(void *, s32, s32);
extern void func_8000cec0(void *, u64, u64, void *, void *);
extern S_68 D_80129e94[];
extern u8 D_8012a034[];
extern s32 D_8013a230;
extern s32 D_8013a320;

void func_80087af0(S_arg0 *arg0) {
    S_sub *s = arg0->f4;
    s32 idx = s->f0;
    u32 delay;
    s32 z;

    if (D_8012a034[idx] == 3) {
        if (s->f10 & 1) {
            if (s->fC >= 151U || s->f10 == 1) {
                delay = s->fC;
                func_80007f50(&D_80129e94[idx], idx, delay);
            } else {
                delay = 0;
            }
        } else {
            if (s->f8 >= 151U) {
                delay = s->f8;
                func_80008110(&D_80129e94[idx], idx, delay);
            } else {
                delay = 0;
            }
        }
        if (--s->f10 == 0) {
            D_8012a034[s->f0] = 2;
            if (s->f14 != NULL) {
                z = 0; if (((u32)s << 1) & 1U) { z = (s32)s; } if (((u32)arg0 << 1) & 1U) { func_8000cb60(s->f14, 1, z); return; } func_8000cb60(s->f14, z, z);
            }
        } else {
            if (delay != 0) {
                func_8000cec0(&D_8013a320, delay, 0, &D_8013a230, arg0);
            } else {
                func_80087af0(arg0);
            }
        }
        if (((u32)arg0 << 1) & 1U) {
            func_8000cb60(arg0, delay, 0);
        }
    }
}

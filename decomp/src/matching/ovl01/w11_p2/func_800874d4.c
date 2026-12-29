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
    u8 pad0[0x5C];
    u16 f5C;
    u16 f5E;
} Arg4_874d4;

extern u32 func_80004cfc(u32, u32, s32, void *);
extern s32 func_80085164(u32);
extern s32 D_800b9dcc;
extern s32 D_800eb290;
extern u16 D_801275c0[];

u32 func_800874d4(u32 arg0, u32 *arg1, s32 **arg2, s32 arg3, Arg4_874d4 *arg4) {
    u32 cur;
    u16 *p;
    u32 *out1;
    s32 *out2;
    u16 cnt1;
    u16 cnt2;
    s32 i, j, k;

    cur = (arg0 + 3) & ~3;
    if (arg3 < 0) {
        *arg1 = 0;
        *arg2 = NULL;
        return cur;
    }
    p = &D_801275c0[arg3];
    cnt1 = *p++;
    cnt2 = *p++;
    if (arg4 != NULL) {
        arg4->f5C = cnt1;
        arg4->f5E = cnt2;
    }
    if (cnt1 == 0) {
        *arg1 = 0;
        *arg2 = NULL;
        return cur;
    }
    out1 = (u32 *)cur;
    *arg1 = cur;
    cur += cnt1 * cnt2 * 4;
    out2 = (s32 *)cur;
    *arg2 = out2;
    cur += cnt1 * cnt2 * 4;
    j = 0;
    while (1) {
        if (j >= cnt2) {
            break;
        }
        i = 0;
        while (1) {
            u16 id;
            if (i >= cnt1) {
                break;
            }
            id = *p;
            if (id == 0x1835) {
                D_800eb290 = i;
            }
            if (j > 0) {
                k = 0;
                while (1) {
                    s32 stride;
                    if (k >= j) {
                        break;
                    }
                    stride = cnt1 * (k + 1);
                    if (id == *(p - stride)) {
                        s32 neg = -stride;
                        *out1 = out1[neg];
                        *out2 = out2[neg];
                        goto next;
                    }
                    k++;
                }
            }
            cur = (cur + 7) & ~7;
            *out1 = cur;
            cur += func_80004cfc(*p, cur, 1, &D_800b9dcc);
            *out2 = func_80085164(*out1);
        next:
            p++;
            out1++;
            out2++;
            i++;
        }
        j++;
    }
    return (cur + 7) & ~7;
}

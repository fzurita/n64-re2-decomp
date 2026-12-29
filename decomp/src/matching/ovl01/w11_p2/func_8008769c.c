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
} Arg4_8769c;

extern u32 func_80004cfc(u32, u32, s32, void *);
extern s32 func_80085164(u32);
extern s32 func_8008522c(u32, u32);
extern u32 func_800874d4(u32, u32 *, s32 **, s32, Arg4_8769c *);
extern s32 D_800b9dcc;
extern u16 D_801275c0[];

u32 func_8008769c(u32 arg0, u32 *arg1, s32 **arg2, s32 arg3, Arg4_8769c *arg4) {
    u32 cur;
    u16 *p;
    u16 *p2;
    u32 *out1;
    s32 *out2;
    u16 cnt;
    u16 typ;
    s32 i;

    cur = (arg0 + 3) & ~3;
    if (arg3 < 0) {
        *arg1 = 0;
        *arg2 = NULL;
        return cur;
    }
    p = &D_801275c0[arg3];
    cnt = *p++;
    typ = *p++;
    if (typ != 2) {
        return func_800874d4(cur, arg1, arg2, arg3, arg4);
    }
    if (arg4 != NULL) {
        arg4->f5C = cnt;
        arg4->f5E = typ;
    }
    if (cnt == 0) {
        *arg1 = 0;
        *arg2 = NULL;
        return cur;
    }
    out1 = (u32 *)cur;
    *arg1 = cur;
    cur += cnt * 4;
    out2 = (s32 *)cur;
    *arg2 = out2;
    cur += cnt * 4;
    p2 = p + cnt;
    i = 0;
    while (1) {
        if (i >= cnt) {
            break;
        }
        if (*p == *p2) {
            cur = (cur + 7) & ~7;
            *out1 = cur;
            cur += func_80004cfc(*p, cur, 1, &D_800b9dcc);
            *out2 = func_80085164(*out1);
        } else {
            u32 second;
            cur = (cur + 7) & ~7;
            *out1 = cur;
            cur += func_80004cfc(*p, cur, 1, &D_800b9dcc);
            cur = (cur + 7) & ~7;
            second = cur;
            cur += func_80004cfc(*p2, cur, 1, &D_800b9dcc);
            *out2 = func_8008522c(*out1, second);
        }
        p++;
        p2++;
        out1++;
        out2++;
        i++;
    }
    return (cur + 7) & ~7;
}

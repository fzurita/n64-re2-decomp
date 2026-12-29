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
    u8 f00;
    u8 f01;
    s8 f02;
    u8 f03;
    s8 f04[4];
    u8 pad08[0x14];
    u8 *f1C;
    u8 pad20[0x120];
    u8 **f140;
    u8 pad144[0x30];
} ScriptCtx;

typedef struct {
    ScriptCtx ctx[14];
    u8 pad1458[4];
    u32 f145C;
    u8 pad1460[4];
    u8 f1464;
} Global113AD0;

extern u32 D_800c52dc;
extern s32 (*D_80113898[])(ScriptCtx *);
extern Global113AD0 D_80113ad0;

void func_8009b880(void) {
    u32 i;

    D_80113ad0.f1464 = 1;
    D_80113ad0.f145C = D_800c52dc + 0x3B800;
    for (i = 10; i < 14U; i++) {
        ScriptCtx *p = &D_80113ad0.ctx[i];
        if (p->f01 != 0) {
            s32 ret;
        again:
            ret = D_80113898[*p->f1C](p);
            if (ret == 1) {
                goto again;
            }
            if (ret == 2) {
                continue;
            }
            if (p->f04[p->f02] >= 0) {
                p->f1C = *--p->f140;
                p->f04[p->f02]--;
                goto again;
            }
        }
    }
}

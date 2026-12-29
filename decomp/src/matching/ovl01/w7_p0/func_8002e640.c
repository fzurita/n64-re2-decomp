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
    u8 pad0[0xC];
    s32 fC;
    u32 f10;
} Sub170;
typedef struct {
    s32 f0;
    void (*fn)(void *, s32, s32, s32, s32, u32 *, u32);
} Sub180;
typedef struct {
    s32 f0;
    void (*fn)(void *, s32, s32, u32);
} Sub188;
typedef struct {
    u8 pad0[0x170];
    Sub170 *f170;
    u8 pad174[0xC];
    Sub180 *f180;
    u8 pad184[4];
    Sub188 *f188;
} Ctx_2e640;
void func_8002e640(Ctx_2e640 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, u32 *arg5, u32 arg6) {
    Sub170 *s = arg0->f170;
    u32 cnt;
    u32 done;
    cnt = arg6 - *arg5;
    if (cnt > s->f10) {
        cnt = s->f10;
    }
    done = 0;
    arg0->f180->fn(arg0, arg1, arg2, arg3, s->fC, &done, cnt);
    arg0->f188->fn(arg0, s->fC, arg4 + *arg5 * 4, done);
    *arg5 += done;
}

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
    u8 pad00[2];
    s16 f02;
    u8 pad04[0x15];
    s8 f19;
} Sub;

typedef struct {
    u8 pad00[6];
    u8 f06;
    u8 f07;
    u8 pad08[0x1E0];
    s32 f1E8;
    u8 pad1EC[0x0A];
    s16 f1F6;
    u8 pad1F8[0x0E];
    s8 f206;
    s8 f207;
    u8 pad208[0x54];
    u8 f25C;
    u8 pad25D[0x57];
    Sub sub;
} Work;

typedef struct {
    u8 pad00[0x19AA8];
    s32 f19AA8;
    s32 pad;
    s32 f19AB0;
} GState;

extern s32 func_80032e74(Work *, s32, s32, s32);
extern void func_800334c8(Work *, s32, s32, s32);
extern s32 func_80033604(void);
extern void func_80089d54(Work *, s32, s32, s32);
extern GState D_800c76b0;

void ovl30_80163308(Work *arg0, s32 arg1, s32 arg2) {
    Sub *s;

    arg0->f06 = 1;
    s = &arg0->sub;
    if (arg0->f07 == 0) {
        if (func_80032e74(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 1) >= 0) {
            s->f02 = 0;
        } else {
            s->f02 = 1;
        }
        arg0->f1F6 = (1 << (func_80033604() & 0xF)) & 0x5A0;
    }
    arg0->f1E8 = ((s->f02 + 7) << 24) + 0xF00;
    func_800334c8(arg0, arg1, arg2, 0);
    func_80089d54(arg0, arg1, arg2, 0x100);
    arg0->f206 = 0;
    arg0->f207 = 0;
    arg0->f25C |= 1;
    s->f19 = 0;
}

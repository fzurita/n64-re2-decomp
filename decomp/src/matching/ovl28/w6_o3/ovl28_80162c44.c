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
    u8 pad[0x18290];
    s32 f18290;
} S_800c76b0;

extern s32 func_80032b5c();
extern s32 func_80032dbc();
extern s32 func_80032e74();
extern s32 func_800334c8();
extern s32 func_80033604(void);
extern f32 func_80077d18();
extern s32 func_80083d2c();
extern s32 func_80089d54();
extern S_800c76b0 D_800c76b0;
void ovl28_80162c44(void *arg0, s32 arg1, s32 arg2) {
    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {
    case 0:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x01001F00;
        if ((*(u16 *)((s8 *)(arg0) + (0x2B8))) & 1) {
            (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x0C001F00;
        }
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
    case 1:
        func_80032dbc(arg0, (*(s16 *)((s8 *)(arg0) + (0x260))), (*(s16 *)((s8 *)(arg0) + (0x262))), 0x10);
        if (func_80032e74(arg0, (*(s16 *)((s8 *)(arg0) + (0x260))), (*(s16 *)((s8 *)(arg0) + (0x262))), 0x338) != 0) {
            func_80032dbc(arg0, (*(s16 *)((s8 *)(arg0) + (0x260))), (*(s16 *)((s8 *)(arg0) + (0x262))), 0x20);
        }
        func_800334c8(arg0, arg1, arg2, 0);
        if ((u8) (*(u8 *)((s8 *)(arg0) + (0x1EA))) >= 0x10U) {
            (*(s16 *)((s8 *)(arg0) + (0x1E0))) >>= 1;
        }
        if (func_80083d2c((unsigned char *)(arg0) + 0x28, D_800c76b0.f18290) == 0) {
            (*(u16 *)((s8 *)(arg0) + (0x1E0))) += 0x28;
        }
        if ((func_80089d54(arg0, arg1, arg2, 0x80) != 0) && !(func_80033604() & 3)) {
            func_80077d18(7, arg0);
        }
        func_80032b5c(arg0, 0);
        return;
    }
}

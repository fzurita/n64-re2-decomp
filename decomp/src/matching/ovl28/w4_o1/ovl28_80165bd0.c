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
    u8 pad0[0x120];
    s16 *f120;
    u8 pad124[0x54];
} Part178;

extern s32 func_80032b5c();
extern s32 func_800334c8();
extern s32 func_80066288();
extern s32 func_80089d54();
extern s8 ovl28_D_80168fe8[];

void ovl28_80165bd0(void *arg0, s32 arg1, s32 arg2) {
    s32 temp_s0;
    s32 temp_s1;
    u8 temp_v1;
    Part178 *p;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {
    case 0:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x01001F00;
        (*(s16 *)((s8 *)(arg0) + (0x1F4))) = 0x3C;
        (*(s8 *)((s8 *)(arg0) + (0x25C))) = 0;
        if ((*(u16 *)((s8 *)(arg0) + (0x270))) & 1) {
            (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        }
        break;
    case 1:
        func_800334c8(arg0, arg1, arg2, 0);
        func_80089d54(arg0, arg1, arg2, 0x80);
        func_80032b5c(arg0, 0);
        if ((*(u16 *)((s8 *)(arg0) + (0x270))) & 2) {
            (*(u8 *)((s8 *)(arg0) + (6))) = 2U;
        }
        break;
    case 2:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x1F00;
        (*(u8 *)((s8 *)(arg0) + (6))) = 3U;

    case 3:
        temp_s0 = (*(s32 *)((s8 *)(arg0) + (0x22C)));
        temp_s1 = (*(s32 *)((s8 *)(arg0) + (0x230)));
        func_800334c8(arg0, temp_s0, temp_s1, 0);
        func_80089d54(arg0, temp_s0, temp_s1, 0x80);
        func_80032b5c(arg0, 0);
        if ((*(u16 *)((s8 *)(arg0) + (0x270))) & 4) {
            (*(u8 *)((s8 *)(arg0) + (6))) = 4U;
        }
        break;
    case 4:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x01001F00;
        (*(s16 *)((s8 *)(arg0) + (0x1F4))) = 0x3C;
        (*(u8 *)((s8 *)(arg0) + (6))) = 5U;

    case 5:
        func_800334c8(arg0, arg1, arg2, 0);
        func_80089d54(arg0, arg1, arg2, 0x80);
        func_80032b5c(arg0, 0);
        break;
    }
    p = (*(Part178 **)((u8 *)arg0 + 0x234)) + 1;
    p->f120[6] = 0x1000 - ovl28_D_80168fe8[*(s8 *)((u8 *)arg0 + 0x2BA)] * 5;
    func_80066288(arg0, p);
    p = (*(Part178 **)((u8 *)arg0 + 0x234)) + 2;
    p->f120[6] = 0x1000 - ovl28_D_80168fe8[*(s8 *)((u8 *)arg0 + 0x2BA)] * 5;
    func_80066288(arg0, p);
}

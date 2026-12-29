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
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;

extern s32 func_80033604(void);
extern s32 func_80077d18();
extern s32 func_80089d54();
extern void ovl13_80165c58();

void ovl13_80163740(void *arg0, s32 arg1, s32 arg2) {
    SVECTOR sp10;
    s32 tmp;

    switch (*(u8 *)((s8 *)arg0 + 6)) {
    case 0:
        func_80077d18(3, arg0);
        *(s32 *)((s8 *)arg0 + 0x1E8) = 0x09000700;
        *(s16 *)((s8 *)arg0 + 0x1E2) = 0;
        *(s16 *)((s8 *)arg0 + 0x1E0) = 0;
        *(s16 *)((s8 *)arg0 + 0x2C0) = 0;
        *(s8 *)((s8 *)arg0 + 0x2B9) = 0;
        *(u8 *)((s8 *)arg0 + 6) = 1;
    case 1:
        if (func_80089d54(arg0, arg1, arg2, 0x200) != 0) {
            *(u8 *)((s8 *)arg0 + 6) = 2;
        }
    case 2:
        *(s16 *)((s8 *)arg0 + 0x2C0) += 0x14;
        *(s32 *)((s8 *)arg0 + 0x2C) += *(s16 *)((s8 *)arg0 + 0x2C0);
        sp10.vx = *(s16 *)((s8 *)arg0 + 0x2A);
        sp10.vy = *(s16 *)((s8 *)arg0 + 0x2E);
        sp10.vz = *(s16 *)((s8 *)arg0 + 0x32);
        tmp = *(s16 *)((s8 *)arg0 + 0x25E) - 0xFA;
        if (tmp < *(s32 *)((s8 *)arg0 + 0x2C)) {
            func_80077d18(5, arg0);
            *(s32 *)((s8 *)arg0 + 0x2C) = tmp;
            *(s32 *)((s8 *)arg0 + 0x1E8) = 0x0B000700;
            *(u8 *)((s8 *)arg0 + 0x2B5) = func_80033604() & 0xF;
            *(s16 *)((s8 *)arg0 + 0x68) = 0;
            *(u8 *)((s8 *)arg0 + 6) = 3;
        }
        break;
    case 3:
        if (--(*(u8 *)((s8 *)arg0 + 0x2B5)) == 0xFF) {
            *(u8 *)((s8 *)arg0 + 6) = 4;
        }
        func_80089d54(arg0, arg1, arg2, 0x200);
        *(u8 *)((s8 *)arg0 + 0x1E9) -= 1;
        break;
    case 4:
        if (func_80089d54(arg0, arg1, arg2, 0x200) != 0) {
            ovl13_80165c58(arg0, 1, 9);
        }
        break;
    }
}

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
    u16 x;
    u16 y;
    u16 w;
    u16 h;
} Rect;

typedef struct {
    u8 pad[0x199B8];
    Rect *f199B8;
} S_800c76b0;

typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec3;

typedef struct {
    u8 pad0[6];
    u8 f6;
    u8 pad7[0x119];
    Vec3 f120;
    u8 pad12C[0x80];
    u32 f1AC;
    u8 pad1B0[0x30];
    u16 f1E0;
    u8 pad1E2[6];
    s32 f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    u8 pad1F6[0x6A];
    s16 f260;
    s16 f262;
} Work;

extern void func_80032b5c(void *, s32);
extern void func_80032dbc(void *, s32, s32, s32);
extern s32 func_80032e74(void *, s32, s32, s32);
extern void func_800334c8(void *, s32, s32, s32);
extern void func_800667d4(void *, s32, s32, s32);
extern void func_80077d18(s32, void *);
extern void func_80089d54(void *, s32, s32, s32);
extern S_800c76b0 D_800c76b0;
extern s16 ovl31_D_8016c31a;
extern s16 ovl31_D_8016c31c;
extern s16 ovl31_D_8016c31e;

void ovl31_801630d4(Work *arg0, s32 arg1, s32 arg2) {
    Vec3 pos;
    Rect *r;

    switch (arg0->f6) {
    case 0:
        arg0->f1E8 = 0x02001F00;
        arg0->f6 = 1;
        arg0->f1F4 = 0;
        ovl31_D_8016c31e = 0;
        func_80077d18(0, arg0);
    case 1:
        if (ovl31_D_8016c31e != 0) {
            ovl31_D_8016c31e--;
            func_80032dbc(arg0, ovl31_D_8016c31a, ovl31_D_8016c31c, -16);
        } else {
            func_80032dbc(arg0, arg0->f260, arg0->f262, 16);
            if (func_80032e74(arg0, arg0->f260, arg0->f262, 0x338) != 0) {
                func_80032dbc(arg0, arg0->f260, arg0->f262, 32);
            }
        }
        func_800334c8(arg0, arg1, arg2, 0);
        arg0->f1E0 += 10;
        if (arg0->f1AC & 1) {
            if (++arg0->f1F4 >= 91) {
                pos.x = arg0->f120.x;
                pos.y = arg0->f120.y;
                pos.z = arg0->f120.z;
                func_800667d4(&pos, 0x6A4, 1, 0x500);
                r = D_800c76b0.f199B8;
                if (r != NULL) {
                    ovl31_D_8016c31e = 8;
                    ovl31_D_8016c31a = r->x + (r->w >> 1);
                    ovl31_D_8016c31c = r->y + (r->h >> 1);
                }
            }
        } else {
            arg0->f1F4 = 0;
        }
        func_80089d54(arg0, arg1, arg2, 0x80);
        func_80032b5c(arg0, 0);
        break;
    }
}

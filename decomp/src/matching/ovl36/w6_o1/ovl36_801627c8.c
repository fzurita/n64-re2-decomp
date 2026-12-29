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
    u8 pad0[5];
    u8 f5;
    s16 f6;
    s16 f8;
} Sub2B4;

typedef struct {
    u8 pad0[0x1E0];
    u16 f1E0;
    u16 pad1E2;
    u16 f1E4;
} SpawnedObj;

typedef struct {
    u8 pad0[6];
    u8 f6;
    u8 f7;
    u8 pad8[0x1EC];
    s16 f1F4;
    u8 pad1F6[0xBE];
    Sub2B4 sub;
} Obj_ovl36_801627c8;

extern s32 func_80033604(void);
extern SpawnedObj *ovl36_80162f34(void *, s32, s32, s32);
extern u8 ovl36_D_80163074[];

void ovl36_801627c8(Obj_ovl36_801627c8 *arg0) {
    Sub2B4 *sub = &arg0->sub;

    if (arg0->f7 == 0) {
        while (--sub->f5 != 0xFF) {
            s32 x = sub->f6 + (((func_80033604() & 0xF) - 7) * 0x10);
            s32 z = sub->f8 + (((func_80033604() & 0xF) - 7) * 0x10);
            SpawnedObj *o = ovl36_80162f34(arg0, 0x6001, x, z);
            if (o == NULL) {
                break;
            }
            o->f1E0 = sub->f6;
            o->f1E4 = sub->f8;
            if ((arg0->f1F4 = ovl36_D_80163074[func_80033604() & 7]) != 0) {
                arg0->f7 = 1;
                return;
            }
        }
        arg0->f7 = 0;
        arg0->f6++;
        return;
    }
    if (--arg0->f1F4 == 0) {
        arg0->f7 = 0;
    }
}

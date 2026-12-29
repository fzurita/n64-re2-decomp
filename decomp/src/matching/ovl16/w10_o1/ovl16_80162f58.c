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
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
} SVec8;

typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec3;

typedef struct {
    u8 pad[0x199B8];
    void *f199B8;
} S_800c76b0;

typedef struct {
    u8 pad0[0x28];
    Vec3 pos;
    u8 pad34[0x32];
    s16 f66;
    u8 pad68[8];
    s32 f70;
    u8 pad74[0x12E];
    u8 f1A2;
    u8 pad1A3[0x129];
    u8 f2CC;
} Work;

extern void func_800667d4(void *, s32, s32, s32);
extern u16 func_8006a42c(void *, void *);
extern void func_8008383c(s32, s32, SVec8 *, SVec8 *);
extern S_800c76b0 D_800c76b0;
extern SVec8 ovl16_D_80166fe8;

s32 ovl16_80162f58(Work *arg0, s16 arg1, s32 arg2) {
    SVec8 vec = ovl16_D_80166fe8;
    Vec3 pos;
    void *hit;

    func_8008383c(arg0->f66, arg0->f70, &vec, &vec);
    pos.x = arg0->pos.x + vec.x;
    pos.z = arg0->pos.z + vec.z;
    func_800667d4(&pos, 400, 1 << arg0->f1A2, 0x400);
    hit = D_800c76b0.f199B8;
    if (hit != NULL) {
        if (arg0->f2CC == 0) {
            s32 ang = ((func_8006a42c(&arg0->pos, hit) << 10) + 0x800) & 0xFFF;
            s32 diff = (arg0->f66 & 0xFFF) - ang;
            s32 adiff = diff;
            if (diff < 0) {
                adiff = -diff;
            }
            if (adiff > 0x800) {
                diff -= 0x1000;
            }
            if (diff != 0) {
                arg0->f2CC = arg1;
            } else {
                arg0->f2CC = -arg1;
            }
            if (arg2 != 0) {
                arg0->f2CC = -arg0->f2CC;
            }
        }
        arg0->f66 += (s8)arg0->f2CC;
        return 1;
    }
    arg0->f2CC = 0;
    return 0;
}

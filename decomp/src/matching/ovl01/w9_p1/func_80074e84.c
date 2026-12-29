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
    s32 vx;
    s32 vy;
    s32 vz;
} VECTOR;

typedef struct {
    u8 pad0[9];
    u8 f9;
    s16 fA;
} Entry12;

typedef struct {
    u8 pad0[0x34];
    void *f34;
} RoomObj;

typedef struct {
    u8 pad0[0x1827C];
    RoomObj *f1827C;
} S_800c76b0;

extern s32 func_80083e14(VECTOR *, void *);
extern S_800c76b0 D_800c76b0;

u8 func_80074e84(s32 arg0, s32 arg1, s32 arg2) {
    VECTOR v;
    u8 *p = D_800c76b0.f1827C->f34;
    s32 cnt = *(s16 *)p;

    p += 2;
    p += cnt * 12;
    v.vx = arg0;
    v.vz = arg1;
    while (--cnt != -1) {
        s32 val;
        p -= 12;
        val = ((Entry12 *)p)->fA;
        if (!(val & 0x80) && arg2 == (val & 0x7F)) {
            if (func_80083e14(&v, p) != 0) {
                return ((Entry12 *)p)->f9;
            }
        }
    }
    return 29;
}

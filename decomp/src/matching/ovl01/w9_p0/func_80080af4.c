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
    u8 pad0[0x28];
    s32 f28;
    u8 pad2c[4];
    s32 f30;
} Obj80af4;

extern s32 func_80032e74(void *, s32, s32, s32);
extern s32 D_800e1130;
extern Obj80af4 *D_8011b54c[3];
extern u16 D_8011b560[3];

s32 func_80080af4(s32 *arg0, u32 arg1) {
    u32 flags = 0;
    u32 count = 0;
    s32 i = 3;
    u32 hits;
    u32 idx;
    void *player = &D_800e1130;

    do {
        s32 next = i - 1;
        if (D_8011b54c[next] != NULL) {
            count++;
        }
        i = next;
    } while (i != 0);
    hits = 0;
    idx = 0;
    for (i = count - 1; i != -1; i--) {
        Obj80af4 *o = D_8011b54c[idx];
        if (D_8011b560[idx] < arg1) {
            if (func_80032e74(arg0, o->f28, o->f30, 0x400) == 0) {
                flags |= 0x10000;
            } else {
                flags |= 0x20000;
            }
            hits++;
        }
        if (func_80032e74(player, o->f28, o->f30, 0x400) == 0) {
            flags |= 1;
        } else {
            flags |= 2;
        }
        idx++;
    }
    if (count == 0) {
        return 0;
    }
    if (flags & 0xFFFF0000) {
        if (hits >= 2U) {
            return (flags >> 15) + 3;
        }
        return (flags >> 15) - 1;
    }
    if (count >= 2U) {
        return flags * 2 + 4;
    }
    return flags * 2;
}

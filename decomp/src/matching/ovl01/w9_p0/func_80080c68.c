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
} Obj80c68;

extern s32 func_80032e74(void *, s32, s32, s32);
extern Obj80c68 *D_8011b54c[3];
extern u16 D_8011b560[3];

Obj80c68 *func_80080c68(void *arg0) {
    u32 min0 = 0x7FFFFFFF;
    u32 min1 = 0x7FFFFFFF;
    Obj80c68 *best0 = NULL;
    Obj80c68 *best1 = NULL;
    s32 cnt;
    s32 idx = 0;

    for (cnt = 2; cnt != -1; cnt--) {
        Obj80c68 *o = D_8011b54c[idx];
        if (o == NULL) {
            break;
        }
        if (func_80032e74(arg0, o->f28, o->f30, 0x400) == 0) {
            if (D_8011b560[idx] < min0) {
                best0 = o;
            }
        } else {
            if (D_8011b560[idx] < min1) {
                best1 = o;
            }
        }
        idx++;
    }

    if (best0 != NULL) {
        return best0;
    }
    return best1;
}

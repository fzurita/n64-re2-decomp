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
    u32 cap;
    u32 *buf;
    u32 head;
    u32 tail;
} RingBuf;

extern s32 func_8004d030();
extern s32 D_8010b6d0;
extern RingBuf **ovl02_D_80185498;

u32 ovl02_80180c10(void) {
    RingBuf *rb;
    u32 t1, t0, a3, v0, a1, a0;
    s32 idx;
    u16 *v1;
    u32 mask;

    func_8004d030(D_8010b6d0);
    rb = *ovl02_D_80185498;
    t1 = rb->tail;
    t0 = rb->head;
    mask = 0x1000;
    for (a3 = 0; ; a3++) {
        s32 flag;
        if (t1 == t0) {
            v0 = 0;
        } else if (t0 < t1) {
            v0 = t1 - t0;
        } else {
            v0 = rb->cap - (t0 - t1);
        }
        v1 = NULL;
        if (v0 >= a3) {
            a1 = rb->tail;
            a0 = a3 + 1;
            if (a1 < a0) {
                idx = rb->cap - (a0 - a1);
            } else {
                idx = a1 - a0;
            }
            v1 = (u16 *)&rb->buf[idx];
        }
        if (v1 != NULL) {
            flag = (u16)(v1[1] & mask);
        } else {
            flag = 0;
        }
        if (flag == 0) {
            break;
        }
    }
    return a3;
}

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
    u8 f0;
    u8 f1;
    u16 f2;
} Evt4;

typedef struct {
    u16 f0;
    u8 f2;
    u8 f3;
    u16 f4;
} Src6;

typedef struct {
    Evt4 evt;
    u16 pad1[4];
    Evt4 e;
    u16 pad2[4];
    u16 tmp;
    u16 pad3[2];
} Frame4d030;

typedef struct {
    u32 cap;
    Evt4 *buf;
    u32 head;
    u32 tail;
} Ring;

typedef struct {
    Ring *ring;
} RingWrap;

extern void func_8004d184(u16 *);
extern RingWrap *D_8010b6c0[4];
extern Src6 D_80113460[4];

void func_8004d030(void) {
    s32 i = 0;

    while (1) {
        Frame4d030 st;
        Ring *r;
        RingWrap *w;
        if (i >= 4) {
            break;
        }
        w = D_8010b6c0[i];
        func_8004d184(&st.evt.f2);
        st.evt.f0 = D_80113460[i].f2;
        st.evt.f1 = D_80113460[i].f3;
        st.tmp = D_80113460[i].f0;
        st.evt.f2 = st.tmp;
        r = w->ring;
        st.e = st.evt;
        {
            u32 next = (r->tail + 1) % r->cap;
            if (next == r->head) {
                r->head = (next + 1) % r->cap;
            }
            r->buf[r->tail] = st.e;
            r->tail = next;
        }
        i++;
    }
}

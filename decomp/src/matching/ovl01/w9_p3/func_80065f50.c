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
    u8 pad6[10];
} S_vtx;

typedef struct {
    S_vtx *vtx;
    u8 pad4[12];
} S_part;

typedef struct {
    s32 count;
    S_part *parts;
    s32 pad8;
    u32 *table;
} S_c8;

typedef struct {
    u8 pad0[0xC8];
    S_c8 *fC8;
} S_arg0;

void func_80065f50(S_arg0 *arg0, s16 *arg1) {
    S_vtx *buf[10];
    S_c8 *c8 = arg0->fC8;
    u16 *q;
    u32 *p;
    s32 i;
    S_vtx **dst;
    S_part *parts;

    if (c8->table == NULL) {
        return;
    }
    q = (u16 *)c8->table;
    p = (u32 *)q;
    parts = c8->parts;
    i = 0;
    if (c8->count > 0) {
        dst = buf;
        do {
            *dst++ = parts++->vtx;
            i++;
        } while (i < c8->count);
    }
    for (; i < 10; i++) {
        buf[i] = NULL;
    }
    i = *p++;
    q = (u16 *)((u8 *)q + (i * 4 + 4));
    do {
        s32 x = *arg1++;
        s32 y = *arg1++;
        s32 z = *arg1++;
        u32 n = *(u16 *)p;
        p++;
        while (1) {
            u32 tmp = n & 0xFFFF;
            n--;
            if (tmp == 0) {
                break;
            }
            {
                u16 i0 = *q++;
                u16 i1 = *q++;
                S_vtx *v = &buf[i0][i1];
                v->x = x;
                v->y = y;
                v->z = z;
            }
        }
    } while (--i != 0);
}

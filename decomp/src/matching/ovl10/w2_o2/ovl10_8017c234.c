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

typedef struct { s16 a, b; } Elem19;
typedef struct { s32 hdr; Elem19 arr[4]; } Table19;
typedef struct { u8 pad[0x18290]; Table19 *ptr; } Global19;
extern Global19 D_800c76b0;
extern Table19 ovl10_D_8017e740;
void ovl10_8017c234(void) {
    Table19 *p;
    s16 i;

    p = &ovl10_D_8017e740;
    for (i = 0; i < 4; i++) {
        p->arr[i].a = 0;
        p->arr[i].b = 0;
    }
    D_800c76b0.ptr = p;
}

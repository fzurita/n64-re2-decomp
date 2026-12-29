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
    u8 pad[0x38];
} Elem38;

extern Elem38 D_80113488[][3];

void *func_8006b330(s32 arg0, s32 arg1) {
    return &D_80113488[arg0][arg1];
}

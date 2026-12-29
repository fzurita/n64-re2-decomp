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
    u8 pad[0x7800];
    void *ptr;
} Unk8456c;
extern Unk8456c D_8011c924;
void func_8008456c(void) {
    D_8011c924.ptr = &D_8011c924;
}

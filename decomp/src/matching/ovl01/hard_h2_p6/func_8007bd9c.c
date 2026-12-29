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

typedef struct {
    u8 pad[5];
    u8 unk5;
} Obj_8007bd9c;

extern void (*D_8011af80[])(Obj_8007bd9c *);
extern void (*D_8011afb8[])(Obj_8007bd9c *, s32, s32);

void func_8007bd9c(Obj_8007bd9c *arg0, s32 arg1, s32 arg2) {
    D_8011af80[arg0->unk5](arg0);
    D_8011afb8[arg0->unk5](arg0, arg1, arg2);
}

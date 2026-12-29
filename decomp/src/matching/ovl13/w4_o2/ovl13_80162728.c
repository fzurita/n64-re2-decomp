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

extern s32 func_80033604();
extern void ovl13_80165c68();
void ovl13_80162728(void *arg0) {
    u8 temp_v0;
    switch (*(u8 *)((s8 *)(arg0) + (6))) {
    case 0:
        (*(u8 *)((s8 *)(arg0) + (0x2B5))) = (u8) (func_80033604() & 7);
    case 1:
        temp_v0 = (*(u8 *)((s8 *)(arg0) + (0x2B5))) - 1;
        (*(u8 *)((s8 *)(arg0) + (0x2B5))) = temp_v0;
        if (temp_v0 == 0xFF) {
            if ((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0x40) {
                ovl13_80165c68(arg0, 3);
            } else {
                ovl13_80165c68(arg0, 2);
            }
        }
        break;
    }
}

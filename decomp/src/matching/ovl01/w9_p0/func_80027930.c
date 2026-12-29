/* @rodata_f32 0x3f000000=D_800b6aa8 */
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
    u16 x;
    u16 y;
} Pt16;

extern f32 func_80006be0(f32);
extern f32 func_8000d050(f32);
extern void func_80082200(void *, s32, s32);

void func_80027930(s16 *arg0, Pt16 *arg1, f32 arg2) {
    f32 pt[2];
    s32 i;
    s16 *out;

    func_80082200(pt, 0, sizeof(pt));
    out = arg0 + 2;
    i = 0;
    while (1) {
        u16 sx;
        u16 sy;
        f32 y;
        f32 x;
        f32 c;
        if (i >= 4) {
            break;
        }
        sx = arg1->x;
        sy = arg1->y;
        pt[0] = (f32)(sx - 160);
        pt[1] = (f32)(sy - 120);
        c = func_80006be0(arg2);
        y = pt[0];
        y *= c;
        x = y - pt[1] * func_8000d050(arg2);
        c = func_8000d050(arg2);
        y = pt[0];
        y *= c;
        y = y + pt[1] * func_80006be0(arg2);
        if (x > 0.0f) {
            x += 0.5f;
        }
        if (y > 0.0f) {
            y += 0.5f;
        }
        out[0] = (s32)x + 160;
        out[1] = (s32)y + 120;
        out += 4;
        arg1++;
        i++;
    }
}

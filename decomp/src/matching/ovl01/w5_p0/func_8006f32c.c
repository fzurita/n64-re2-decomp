typedef unsigned char u8;
typedef signed char s8;
typedef short s16;
typedef int s32;
#ifndef NULL
#define NULL ((void *)0)
#endif
typedef struct { s16 x; s16 y; s16 z; } Vec3s;
typedef struct { u8 f0; u8 f1; u8 pad2[0xA]; Vec3s fC; u8 pad12[2]; Vec3s f14; } Obj6f32c;
typedef struct { u8 pad0[0x184B0]; Obj6f32c *f184B0[256]; } S_800c76b0;
typedef struct { u8 f0; s8 f1; u8 f2; u8 f3; s16 x; s16 y; s16 z; } Cmd6f32c;
typedef struct { u8 pad[0x1C]; Cmd6f32c *f1C; } Arg6f32c;
extern S_800c76b0 D_800c76b0;
s32 func_8006f32c(Arg6f32c *arg0) {
    Cmd6f32c *p = arg0->f1C;
    s32 x = p->f1;
    Obj6f32c *obj = D_800c76b0.f184B0[x];
    if (obj != NULL) {
        u8 flag;
        s32 y, z;
        obj->f0 = p->f2;
        x = obj->f1;
        flag = x & 0x80;
        obj->f1 = p->f3 | flag;
        if (flag != 0) {
            obj = (Obj6f32c *)&obj->f14;
            do { x = p->x; } while (0);
        } else {
            obj = (Obj6f32c *)&obj->fC;
            do { x = p->x; } while (0);
        }
        y = p->y;
        z = p->z;
        ((Vec3s *)obj)->x = x;
        ((Vec3s *)obj)->y = y;
        ((Vec3s *)obj)->z = z;
    }
    arg0->f1C = p + 1;
    return 1;
}

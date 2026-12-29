typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef short s16;
typedef unsigned int u32; typedef int s32;
typedef struct { u8 p0[0x2A]; s16 x; u8 p2[6]; s16 z; u8 p3[0x32]; u16 rot_y; } Work;
extern s32 func_80032d14(s32, s32, s32, s32); extern Work D_800e1130;
s16 ovl23_80162544(Work *arg0) { s16 d; s16 r; d = (func_80032d14(arg0->x, arg0->z, D_800e1130.x, D_800e1130.z) - arg0->rot_y) & 0xFFF; r = d; if (d > 0x800) r = d | 0xF000; { s32 t; do { t = (s16)r; } while (0); return t; } }

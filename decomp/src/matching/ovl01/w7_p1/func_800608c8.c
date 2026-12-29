typedef short s16;
typedef int s32;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

extern s32 func_80040bb4(s32);
extern s32 func_80060958(s32, s32);

void func_800608c8(Vec3s *arg0, Vec3s *arg1) {
    s16 r1;
    s16 r2;

    r1 = func_80060958(arg0->x, arg0->z);
    r2 = (func_80060958(func_80040bb4(arg0->x * arg0->x + arg0->z * arg0->z), -arg0->y) - 0x400) & 0xFFF;
    arg1->x = 0;
    arg1->y = r1;
    arg1->z = r2;
}

typedef short s16;
typedef int s32;
typedef struct { s16 m[3][3]; s16 pad; s32 t[3]; } MATRIX;
extern s32 func_800408c0(s32);
extern s32 func_80040968(s32);
void func_80041588(s32 arg0, MATRIX *arg1) {
    s32 c, s, a;
    c = func_800408c0(arg0);
    s = func_80040968(arg0);
    a = arg1->m[0][0];
    arg1->m[0][0] = (a * c - arg1->m[1][0] * s) >> 12;
    arg1->m[1][0] = (a * s + arg1->m[1][0] * c) >> 12;
    a = arg1->m[0][1];
    arg1->m[0][1] = (a * c - arg1->m[1][1] * s) >> 12;
    arg1->m[1][1] = (a * s + arg1->m[1][1] * c) >> 12;
    a = arg1->m[0][2];
    arg1->m[0][2] = (a * c - arg1->m[1][2] * s) >> 12;
    arg1->m[1][2] = (a * s + arg1->m[1][2] * c) >> 12;
}
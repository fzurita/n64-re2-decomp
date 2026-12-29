typedef unsigned char u8;
typedef int s32;

typedef struct {
    u8 pad0[5];
    u8 f05;
    u8 pad6[2];
    u8 f08;
} Obj7ad70;

extern s32 (*D_8011aae0[][8])(Obj7ad70 *, s32, s32);

s32 func_8007ad70(Obj7ad70 *arg0, s32 arg1, s32 arg2) {
    return D_8011aae0[arg0->f08 - 0x40][arg0->f05](arg0, arg1, arg2);
}

typedef int s32;

extern void func_8000c9e0(void *, s32, s32);
extern s32 ovl04_D_80181f94;
extern s32 ovl04_D_80180ad8;

s32 ovl04_8017ff0c(void) {
    s32 ret;

    func_8000c9e0(&ovl04_D_80181f94, 0, 1);
    switch (ovl04_D_80180ad8) {
    case 0:
        ret = 0;
        break;
    case 2:
        ret = 2;
        break;
    case 1:
    case 3:
    case 4:
    case 10:
    case 11:
        ret = 3;
        break;
    }
    return ret;
}

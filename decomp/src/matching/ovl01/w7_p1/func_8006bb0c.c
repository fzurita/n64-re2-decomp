typedef int s32;

extern s32 func_8000c9e0(void *, s32 *, s32);
extern volatile s32 D_801127dc;
extern volatile s32 D_80112a1c;
extern s32 D_80139f50;

s32 func_8006bb0c(s32 arg0) {
    s32 sp10;
    s32 var_s0;

    if (arg0 == 1) {
        return 0;
    }
    if (arg0 < 0) {
        return D_80112a1c;
    }
    var_s0 = arg0;
    if (var_s0 == 0) {
        var_s0 = 1;
        D_801127dc = D_80112a1c;
    }
    do {
        func_8000c9e0(&D_80139f50, &sp10, 1);
    } while (sp10 < (var_s0 + D_801127dc));
    D_801127dc = D_80112a1c;
}

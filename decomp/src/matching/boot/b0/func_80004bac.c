#include "types.h"

extern s32 D_80012884;
extern void (*D_8001288c[])(void);

void func_80004bac(void) {
    D_8001288c[D_80012884]();
}

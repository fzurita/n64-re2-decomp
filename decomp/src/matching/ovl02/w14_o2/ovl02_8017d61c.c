#include "common.h"

extern void ovl02_8017d214(void);
extern u32 ovl02_8017bbb0(s32);
extern void ovl02_8017bd8c(void);
extern u32 ovl02_8017bec8(s32);
extern void ovl02_8017d744(void);
extern void ovl02_8017d81c(void);
extern void ovl02_8017d880(void);
extern void ovl02_8017d9e4(void);
extern void ovl02_8017da9c(void);
extern void ovl02_8017db54(void);
extern void ovl02_8017dca4(void);
extern void ovl02_8017dd70(void);

void ovl02_8017d61c(void) {
    u32 code;
    s32 ext_ID;

    ovl02_8017d214();
    while ((code = ovl02_8017bbb0(32)) == 0x1B5 || code == 0x1B2) {
        if (code == 0x1B5) {
            ovl02_8017bd8c();
            ext_ID = ovl02_8017bec8(4);
            switch (ext_ID) {
            case 1:
                ovl02_8017d744();
                break;
            case 2:
                ovl02_8017d81c();
                break;
            case 3:
                ovl02_8017d880();
                break;
            case 5:
                ovl02_8017d9e4();
                break;
            case 7:
                ovl02_8017da9c();
                break;
            case 8:
                ovl02_8017db54();
                break;
            case 9:
                ovl02_8017dca4();
                break;
            case 10:
                ovl02_8017dd70();
                break;
            default:
                break;
            }
        } else {
            ovl02_8017bd8c();
        }
        ovl02_8017d214();
    }
}

typedef unsigned char u8;
typedef signed char s8;
typedef short s16;
typedef int s32;

typedef struct {
    s32 f0;
    s32 f4[4];
    s32 f14[4];
    s32 f24;
    s8 f28;
    u8 pad29[0x13];
} Slot78fc0;

extern void func_800a1fc8(s32);
extern u8 func_800a21a8(s32);
extern Slot78fc0 D_8011a37c[];

void func_80078fc0(s16 arg0) {
    s32 i;

    if (D_8011a37c[arg0].f28 != 0) {
        i = 0;
        if (D_8011a37c[arg0].f28 == -1) {
            for (; i < 4; i++) {
                if (D_8011a37c[arg0].f14[i] == 0) {
                    break;
                }
                if (func_800a21a8(D_8011a37c[arg0].f4[i]) != 0) {
                    func_800a1fc8(D_8011a37c[arg0].f4[i]);
                }
            }
        }
        D_8011a37c[arg0].f28 = -2;
    }
}

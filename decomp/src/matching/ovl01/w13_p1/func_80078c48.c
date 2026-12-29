typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    s32 f00;
    s32 f04[4];
    s32 f14[4];
    s8 f24[4];
    s8 state;
    u8 pad29;
    u16 f2A;
    u16 f2C[4];
    u8 pad34[8];
} S_78c48;

extern void func_80079260(s16);
extern void func_800a1f40(s32);
extern void func_800a1f84(s32);
extern void func_800a1fc8(s32);
extern u8 func_800a21a8(s32);
extern s32 func_800a8bc8(u16, u16, s32, s32);

extern S_78c48 D_8011a37c[];

void func_80078c48(s16 arg0, u8 arg1, s32 arg2, s16 arg3) {
    s32 i;

    if (D_8011a37c[arg0].state == 0) {
        return;
    }

    if (D_8011a37c[arg0].state > 0) {
        for (i = 0; i < 4; i++) {
            if (D_8011a37c[arg0].f14[i] == 0) {
                break;
            }
            if (D_8011a37c[arg0].f04[i] != -1) {
                if (func_800a21a8(D_8011a37c[arg0].f04[i])) {
                    func_800a1f40(D_8011a37c[arg0].f04[i]);
                }
            }
            D_8011a37c[arg0].f04[i] = func_800a8bc8(D_8011a37c[arg0].f2A, D_8011a37c[arg0].f2C[i], D_8011a37c[arg0].f14[i], 0);
            D_8011a37c[arg0].state = -2;
            if (arg3 != 0) {
                D_8011a37c[arg0].f24[i] = 0;
            } else {
                D_8011a37c[arg0].f24[i] = 0x7F;
            }
        }
        func_80079260(arg0);
    }

    i = 0;
    if (arg1 == 0) {
        for (; i < 4; i++) {
            if (D_8011a37c[arg0].f14[i] == 0) {
                break;
            }
            if (D_8011a37c[arg0].state == -2 && func_800a21a8(D_8011a37c[arg0].f04[i])) {
                func_800a1f84(D_8011a37c[arg0].f04[i]);
            }
        }
        D_8011a37c[arg0].state = -1;
    } else if (arg1 == 1) {
        for (; i < 4; i++) {
            if (D_8011a37c[arg0].f14[i] == 0) {
                break;
            }
            if (D_8011a37c[arg0].state == -1 && func_800a21a8(D_8011a37c[arg0].f04[i])) {
                func_800a1fc8(D_8011a37c[arg0].f04[i]);
            }
        }
        D_8011a37c[arg0].state = -2;
    }
}

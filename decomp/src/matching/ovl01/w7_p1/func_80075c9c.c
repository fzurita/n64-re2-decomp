typedef unsigned char u8;
typedef signed char s8;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    u8 f0;
    u8 f1;
    s8 f2;
    u8 pad[5];
} Ent75c9c;

extern void func_800755c0(void);
extern void func_80078b40(s32);
extern void func_80078b5c(s32);
extern void func_800790a4(s32);
extern s16 func_80079418(s32, s32);
extern void func_800b202c(s32, s32, s32);
extern s32 D_80119e78;
extern s8 D_80119ea8[];
extern Ent75c9c D_80119ee4[];
extern u8 D_8011a28e;
extern s32 D_8011a290;

void func_80075c9c(void) {
    u32 i;

    func_800b202c(0x7F, 0, 0xFF);
    D_8011a290 = 0;
    D_80119e78 = 0;
    D_8011a28e = 0;
    for (i = 0; i < 3; i++) {
        if (D_80119ee4[i].f0 != 0) {
            if (func_80079418(D_80119ee4[i].f2, 0) != 0) {
                func_800790a4(D_80119ee4[i].f2);
            }
            D_80119ee4[i].f0 = 0;
        }
        if (D_80119ee4[i].f2 >= 0) {
            func_80078b5c(D_80119ee4[i].f2);
            D_80119ee4[i].f2 = -1;
        }
    }
    func_80078b40(0);
    for (i = 0; i < 8; i++) {
        if (D_80119ea8[i] >= 0) {
            D_80119ea8[i] = -1;
        }
    }
    func_800755c0();
}

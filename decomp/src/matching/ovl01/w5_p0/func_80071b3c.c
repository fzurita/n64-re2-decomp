typedef unsigned char u8;
typedef int s32;
typedef struct { u8 pad[0x1C]; u8 *f1C; } Arg;
s32 func_80071b3c(Arg *arg0) {
    s32 sp[3];
    sp[0] = 140; sp[1] = 605; sp[2] = 0;
    sp[0] = 145; sp[1] = 500; sp[2] = -25;
    sp[0] = 145; sp[1] = 265; sp[2] = -50;
    arg0->f1C++;
    return 1;
}

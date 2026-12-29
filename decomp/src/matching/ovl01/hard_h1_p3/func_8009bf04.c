typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef unsigned long long u64;
typedef long long s64;
typedef float f32;
typedef double f64;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    u16 type;
    u8 pri;
    u8 status;
    void *retQueue;
    void *dramAddr;
    u32 devAddr;
    u32 size;
    void *piHandle;
} OSIoMesg;

extern void func_80006650(void *, s32);
extern s32 func_80006f60(void *, OSIoMesg *, s32);
extern void func_80007320(void *, s32);
extern s32 func_8000c9e0(void *, void *, s32);
extern s32 func_8000cd40(s32);
extern void func_8009c1e0(void *);
extern s32 D_80132140;
extern s32 D_80132158;
extern s32 D_8013215c;

s32 func_8009bf04(s32 *arg0) {
    OSIoMesg io;

    func_8009c1e0(&D_8013215c);

    {
        s32 saved = func_8000cd40(1);
        func_80007320(arg0, 0x8000);
        func_8000cd40(saved);
    }

    io.pri = 0;
    io.retQueue = &D_80132140;
    io.dramAddr = arg0;
    io.devAddr = 0x08000000;
    io.size = 0x8000;
    func_80006f60(&D_8013215c, &io, 0);
    func_8000c9e0(&D_80132140, &D_80132158, 1);

    if (*arg0 != 0x42494F32) {
        func_80006650(arg0, 0x8000);
        *arg0 = 0x42494F32;

        {
            s32 saved = func_8000cd40(1);
            func_80007320(arg0, 0x8000);
            func_8000cd40(saved);
        }

        io.pri = 0;
        io.retQueue = &D_80132140;
        io.dramAddr = arg0;
        io.devAddr = 0x08000000;
        io.size = 0x8000;
        func_80006f60(&D_8013215c, &io, 1);
        func_8000c9e0(&D_80132140, &D_80132158, 1);

        func_80006650(arg0, 0x8000);

        {
            s32 saved = func_8000cd40(1);
            func_80007320(arg0, 0x8000);
            func_8000cd40(saved);
        }

        io.pri = 0;
        io.retQueue = &D_80132140;
        io.dramAddr = arg0;
        io.devAddr = 0x08000000;
        io.size = 0x8000;
        func_80006f60(&D_8013215c, &io, 0);
        func_8000c9e0(&D_80132140, &D_80132158, 1);

        if (*arg0 != 0x42494F32) {
            return -2;
        }
        return 1;
    }
    return 0;
}

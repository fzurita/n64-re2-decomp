#ifndef _MY_SIZE_T
#define _MY_SIZE_T
typedef unsigned int size_t;
#endif

#ifndef _JPEG_STDIO_H
#define _JPEG_STDIO_H
typedef struct _FILE FILE;
extern FILE *stderr;
extern int fprintf(FILE *, const char *, ...);
extern int sprintf(char *, const char *, ...);
extern size_t fread(void *, size_t, size_t, FILE *);
extern size_t fwrite(const void *, size_t, size_t, FILE *);
extern int fflush(FILE *);
extern int ferror(FILE *);
#ifndef NULL
#define NULL ((void *)0)
#endif
#endif

#ifndef _MY_SIZE_T
#define _MY_SIZE_T
typedef unsigned int size_t;
#endif

#ifndef _JPEG_STDLIB_H
#define _JPEG_STDLIB_H
extern void *malloc(size_t);
extern void free(void *);
extern void exit(int);
extern char *getenv(const char *);
#define EXIT_FAILURE 1
#endif

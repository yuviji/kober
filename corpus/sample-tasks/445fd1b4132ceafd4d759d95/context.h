typedef struct s1
{
  void *f2;
  struct s1 *f4;
} t1;
typedef unsigned long size_t;
typedef struct s2
{
  t1 *f3;
  void **f6;
  char *f5;
  int f7;
  size_t f8;
  t1 *f1;
} *t2;
void *calloc(size_t, size_t);
typedef unsigned int uint32_t;
t2 fn_5d034677d5(int, void *);

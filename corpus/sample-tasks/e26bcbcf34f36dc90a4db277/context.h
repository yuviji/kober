typedef struct s1
{
  void *f0;
  struct s1 *f1;
} t1;
typedef unsigned long size_t;
typedef struct s2
{
  t1 *f2;
  void **f3;
  char *f4;
  int f5;
  size_t f6;
  t1 *f7;
} *t2;
void *calloc(size_t, size_t);
typedef unsigned int uint32_t;
t2 fn_5d034677d5(int, void *);

typedef unsigned long size_t;
typedef int int32_t;
typedef int32_t t1;
typedef t1 t2[10];
typedef unsigned int uint32_t;
typedef unsigned long uint64_t;
typedef struct s1 t3;
struct s1
{
  size_t f0;
  unsigned int f1;
  unsigned int f2;
  void (*f3)(const t3 **, const void *, size_t);
  void (*f4)(const t3 * const *, void *, void *, void *, size_t);
  void (*f5)(const t3 * const *, void *, void *, void *, size_t);
  void (*f6)(const t3 * const *, void *, void *, size_t);
  void (*f7)(const t3 * const *, void *, const void *, size_t);
};
typedef struct 
{
  const t3 *f8;
  uint32_t f9[60];
  unsigned int f10;
} t4;
typedef struct 
{
  const t3 *f8;
  uint32_t f9[60];
  unsigned int f10;
} t5;
typedef struct 
{
  const t3 *f8;
  uint32_t f9[60];
  unsigned int f10;
} t6;
typedef struct 
{
  const t3 *f8;
  uint64_t f9[30];
  unsigned int f10;
} t7;
typedef struct 
{
  const t3 *f8;
  union 
  {
    unsigned char f11[16 * 15];
  } f9;
  unsigned int f10;
} t8;
typedef struct 
{
  const t3 *f8;
  union 
  {
    unsigned char f11[16 * 15];
  } f9;
  unsigned int f10;
} t9;
typedef union 
{
  const t3 *f8;
  t4 f12;
  t5 f13;
  t6 f14;
  t7 f15;
  t8 f16;
  t9 f17;
} t10;
typedef struct s2 t11;
struct s2
{
  size_t f0;
  int (*f18)(const t11 * const *, size_t);
  unsigned char *(*f5)(const t11 **, int, unsigned int, void *, size_t *);
};
typedef struct s3 t12;
struct s3
{
  size_t f0;
  void (*f19)(const t12 * const *, size_t *, size_t *);
  unsigned char *(*f4)(const t12 **, int, unsigned int, void *, size_t *);
};
typedef struct s4 t13;
struct s4
{
  t11 f20;
  void (*f3)(const t13 **, const t3 *, const void *, size_t, const void *, size_t);
};
typedef struct s5 t14;
struct s5
{
  t12 f20;
  void (*f3)(const t14 **, const t3 *, const void *, size_t, const void *, size_t);
};
typedef struct 
{
  union 
  {
    const void *f25;
    const t13 *f26;
    const t14 *f27;
  } f8;
  uint64_t f21;
  union 
  {
    const t3 *f8;
    t10 f28;
  } f22;
  unsigned char f23[4];
  size_t f24;
} t15;
void fn_5247234026(t2, t2, int);

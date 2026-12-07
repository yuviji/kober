typedef struct s2 t11;
typedef struct s5 t15;
typedef unsigned int uint32_t;
typedef unsigned long uint64_t;
typedef unsigned long size_t;
typedef struct s1 t9;
struct s5
{
  size_t f12;
  unsigned char *(*f18)(const t15 **, int, unsigned int, void *, size_t *);
  void (*f14)(const t15 * const *, size_t *, size_t *);
};
struct s2
{
  unsigned char *(*f6)(const t11 **, int, unsigned int, void *, size_t *);
  int (*f19)(const t11 * const *, size_t);
  size_t f12;
};
typedef struct s4 t7;
typedef struct s3 t13;
struct s3
{
  void (*f7)(const t13 * const *, void *, void *, size_t);
  unsigned int f16;
  void (*f18)(const t13 * const *, void *, void *, void *, size_t);
  unsigned int f2;
  void (*f21)(const t13 **, const void *, size_t);
  void (*f6)(const t13 * const *, void *, void *, void *, size_t);
  size_t f12;
  void (*f13)(const t13 * const *, void *, const void *, size_t);
};
struct s1
{
  void (*f21)(const t9 **, const t13 *, const void *, size_t, const void *, size_t);
  t11 f22;
};
typedef struct 
{
  const t13 *f23;
  uint32_t f15[60];
  unsigned int f5;
} t1;
typedef struct 
{
  const t13 *f23;
  union 
  {
    unsigned char f17[16 * 15];
  } f15;
  unsigned int f5;
} t4;
typedef struct 
{
  const t13 *f23;
  uint32_t f15[60];
  unsigned int f5;
} t10;
typedef struct 
{
  const t13 *f23;
  union 
  {
    unsigned char f17[16 * 15];
  } f15;
  unsigned int f5;
} t5;
typedef int int32_t;
struct s4
{
  t15 f22;
  void (*f21)(const t7 **, const t13 *, const void *, size_t, const void *, size_t);
};
typedef struct 
{
  const t13 *f23;
  uint64_t f15[30];
  unsigned int f5;
} t12;
typedef struct 
{
  const t13 *f23;
  uint32_t f15[60];
  unsigned int f5;
} t14;
typedef int32_t t2;
typedef union 
{
  const t13 *f23;
  t1 f10;
  t10 f26;
  t14 f11;
  t12 f28;
  t4 f1;
  t5 f20;
} t6;
typedef struct 
{
  union 
  {
    const void *f4;
    const t9 *f24;
    const t7 *f3;
  } f23;
  uint64_t f9;
  union 
  {
    const t13 *f23;
    t6 f25;
  } f29;
  unsigned char f27[4];
  size_t f8;
} t8;
typedef t2 t3[10];
static void fn_5247234026_2(const t8 ***, size_t ***, size_t **, size_t ***);
void fn_5247234026(t3, t3, int);

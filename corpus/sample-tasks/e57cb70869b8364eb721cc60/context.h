typedef unsigned long size_t;
typedef unsigned int uint32_t;
typedef unsigned long uint64_t;
typedef struct s1 t1;
struct s1
{
  size_t f0;
  unsigned int f1;
  unsigned int f2;
  void (*f3)(const t1 **, const void *, size_t);
  void (*f4)(const t1 * const *, void *, void *, void *, size_t);
  void (*f5)(const t1 * const *, void *, void *, void *, size_t);
  void (*f6)(const t1 * const *, void *, void *, size_t);
  void (*f7)(const t1 * const *, void *, const void *, size_t);
};
typedef struct 
{
  const t1 *f8;
  uint32_t f9[60];
  unsigned int f10;
} t2;
typedef struct 
{
  const t1 *f8;
  uint32_t f9[60];
  unsigned int f10;
} t3;
typedef struct 
{
  const t1 *f8;
  uint32_t f9[60];
  unsigned int f10;
} t4;
typedef struct 
{
  const t1 *f8;
  uint64_t f9[30];
  unsigned int f10;
} t5;
typedef struct 
{
  const t1 *f8;
  union 
  {
    unsigned char f11[16 * 15];
  } f9;
  unsigned int f10;
} t6;
typedef struct 
{
  const t1 *f8;
  union 
  {
    unsigned char f11[16 * 15];
  } f9;
  unsigned int f10;
} t7;
typedef union 
{
  const t1 *f8;
  t2 f12;
  t3 f13;
  t4 f14;
  t5 f15;
  t6 f16;
  t7 f17;
} t8;
typedef struct s2 t9;
struct s2
{
  size_t f0;
  int (*f18)(const t9 * const *, size_t);
  unsigned char *(*f5)(const t9 **, int, unsigned int, void *, size_t *);
};
typedef struct s3 t10;
struct s3
{
  size_t f0;
  void (*f19)(const t10 * const *, size_t *, size_t *);
  unsigned char *(*f4)(const t10 **, int, unsigned int, void *, size_t *);
};
typedef struct s4 t11;
struct s4
{
  t9 f20;
  void (*f3)(const t11 **, const t1 *, const void *, size_t, const void *, size_t);
};
typedef struct s5 t12;
struct s5
{
  t10 f20;
  void (*f3)(const t12 **, const t1 *, const void *, size_t, const void *, size_t);
};
typedef struct 
{
  union 
  {
    const void *f25;
    const t11 *f26;
    const t12 *f27;
  } f8;
  uint64_t f21;
  union 
  {
    const t1 *f8;
    t8 f28;
  } f22;
  unsigned char f23[4];
  size_t f24;
} t13;
typedef unsigned char uint8_t;
typedef struct 
{
  uint64_t f29[8];
  uint64_t f30[16];
  uint64_t f31[2];
  size_t f32;
} t14;
typedef struct 
{
  uint8_t f33[128];
  t14 f34;
} t15;
void fn_9da89cedfb_1(t14 *);
void fn_9da89cedfb_2(t14 *, const uint8_t *, size_t);
void fn_9da89cedfb_3(uint8_t [64], const uint8_t *, size_t);
typedef uint8_t t16;
void fn_9da89cedfb(const t13 *, size_t *, size_t *);

static unsigned int fn_a3aea75feb_1(unsigned int);
typedef unsigned long size_t;
typedef unsigned int uint32_t;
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
void fn_a3aea75feb_2(const t2 *, void *, void *, size_t);
void fn_a3aea75feb_3(const t2 *, void *, const void *, size_t);
void *memcpy(void * restrict, const void * restrict, size_t);
typedef unsigned long uint64_t;
typedef uint32_t (*t3)(const void *, const void *, uint32_t, void *, size_t);
typedef void (*t4)(const void *, const void *, void *, size_t, const void *, size_t, void *, t3, int);
typedef struct s2 t5;
struct s2
{
  size_t f0;
  int (*f11)(const t5 * const *, size_t);
  unsigned char *(*f5)(const t5 **, int, unsigned int, void *, size_t *);
};
typedef struct s3 t6;
struct s3
{
  size_t f0;
  void (*f12)(const t6 * const *, size_t *, size_t *);
  unsigned char *(*f4)(const t6 **, int, unsigned int, void *, size_t *);
};
typedef struct s4 t7;
struct s4
{
  t5 f13;
  void (*f3)(const t7 **, t3, t4, const void *, const void *);
};
typedef struct s5 t8;
struct s5
{
  t6 f13;
  void (*f3)(const t8 **, t3, t4, const void *, const void *);
};
typedef struct 
{
  union 
  {
    const void *f19;
    const t7 *f20;
    const t8 *f21;
  } f8;
  uint64_t f14;
  unsigned char f15[32];
  unsigned char f16[12];
  t3 f17;
  t4 f18;
} t9;
static void fn_a3aea75feb_4(void *, unsigned int);
static void fn_a3aea75feb_5(void *, uint32_t);
static void fn_a3aea75feb_6(void *, uint64_t);
unsigned int fn_a3aea75feb(unsigned int);

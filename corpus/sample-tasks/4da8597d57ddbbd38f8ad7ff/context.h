typedef unsigned long size_t;
void *memcpy(void * restrict, const void * restrict, size_t);
typedef unsigned int uint32_t;
typedef unsigned long uint64_t;
typedef uint32_t (*t1)(const void *, const void *, uint32_t, void *, size_t);
typedef void (*t2)(const void *, const void *, void *, size_t, const void *, size_t, void *, t1, int);
typedef struct s1 t3;
struct s1
{
  size_t f0;
  int (*f1)(const t3 * const *, size_t);
  unsigned char *(*f2)(const t3 **, int, unsigned int, void *, size_t *);
};
typedef struct s2 t4;
struct s2
{
  size_t f0;
  void (*f3)(const t4 * const *, size_t *, size_t *);
  unsigned char *(*f4)(const t4 **, int, unsigned int, void *, size_t *);
};
typedef struct s3 t5;
struct s3
{
  t3 f5;
  void (*f6)(const t5 **, t1, t2, const void *, const void *);
};
typedef struct s4 t6;
struct s4
{
  t4 f5;
  void (*f6)(const t6 **, t1, t2, const void *, const void *);
};
typedef struct 
{
  union 
  {
    const void *f13;
    const t5 *f14;
    const t6 *f15;
  } f7;
  uint64_t f8;
  unsigned char f9[32];
  unsigned char f10[12];
  t1 f11;
  t2 f12;
} t7;
static void fn_87ce22e045_1(void *, unsigned int);
static void fn_87ce22e045_2(void *, uint32_t);
static void fn_87ce22e045_3(void *, uint64_t);
static void fn_87ce22e045_4(t7 *, int, unsigned int, void *, size_t, void *, int);
typedef unsigned int wint_t;
int fn_87ce22e045_5(wint_t);
int iswspace(wint_t);
unsigned char *fn_87ce22e045(t7 *, long, unsigned int, void *, size_t *);

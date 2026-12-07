typedef unsigned long size_t;
typedef struct s2
{
  struct s2 *f11;
  void *f16;
} t1;
typedef unsigned long uint64_t;
typedef enum 
{
  E1,
  E2,
  E3,
  E4
} t2;
typedef unsigned long wctype_t;
typedef unsigned char uint8_t;
typedef wctype_t t3;
typedef struct s3
{
  char *f29;
  t1 *f2;
  int f19;
  size_t f22;
  void **f28;
  t1 *f3;
} *t7;
typedef double double_t;
void *fn_b5f3f8f87a_1(t7, int, void *, int, size_t);
typedef struct 
{
  int f13;
  int f20;
  int f10;
  int *f26;
  int f27;
  t3 f12;
  t3 *f21;
  int f4;
} t6;
typedef struct 
{
  t2 f5;
  void *f24;
  int f30;
  int f8;
  int f7;
  int f14;
  t6 *f17;
  t6 *f6;
} t5;
typedef struct 
{
  t5 *f18;
  int f23;
  int f1;
  unsigned int f9 : 1;
} t4;
struct s1
{
  uint8_t f31[128];
  uint64_t f25;
  uint64_t f15[8];
};
static void fn_b5f3f8f87a_5(struct s1 *, const uint8_t *);
void fn_b5f3f8f87a(struct s1 *);

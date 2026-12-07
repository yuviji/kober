typedef unsigned long size_t;
void *memset(void *, int, size_t);
typedef unsigned int uint32_t;
typedef unsigned long uint64_t;
typedef struct s1 t1;
struct s1
{
  size_t f0;
  unsigned int f1;
  unsigned int f2;
  void (*f3)(const t1 **, const void *, size_t);
  uint32_t (*f4)(const t1 * const *, const void *, uint32_t, void *, size_t);
};
typedef struct 
{
  const t1 *f5;
  uint32_t f6[60];
  unsigned int f7;
} t2;
typedef struct 
{
  const t1 *f5;
  uint32_t f6[60];
  unsigned int f7;
} t3;
typedef struct 
{
  const t1 *f5;
  uint32_t f6[60];
  unsigned int f7;
} t4;
typedef struct 
{
  const t1 *f5;
  uint64_t f6[30];
  unsigned int f7;
} t5;
typedef struct 
{
  const t1 *f5;
  union 
  {
    unsigned char f8[16 * 15];
  } f6;
  unsigned int f7;
} t6;
typedef struct 
{
  const t1 *f5;
  union 
  {
    unsigned char f8[16 * 15];
  } f6;
  unsigned int f7;
} t7;
typedef union 
{
  const t1 *f5;
  t2 f9;
  t3 f10;
  t4 f11;
  t5 f12;
  t6 f13;
  t7 f14;
} t8;
typedef struct s2 t9;
struct s2
{
  size_t f0;
  void (*f3)(const t9 **, const void *, const void *, size_t);
  void (*f15)(const t9 **, void *, size_t);
  void (*f16)(const t9 **, const void *, size_t);
};
typedef struct 
{
  const t9 *f5;
  t8 f17;
  uint32_t f18;
} t10;
extern const t9 d_2beaae1000_1;
void fn_2beaae1000_1(t10 *, void *, size_t);
void fn_2beaae1000_2(t10 *, const void *, size_t);
int fn_2beaae1000_3(long double);
static unsigned int fn_2beaae1000_4(float);
static unsigned long long fn_2beaae1000_5(double);
int fn_2beaae1000_6(long double);
void fn_2beaae1000(t10 *, const t1 *, const void *, unsigned long);
const t9 d_2beaae1000_1 = {sizeof(t10), (void (*)(const t9 **, const void *, const void *, size_t)) (&fn_2beaae1000), (void (*)(const t9 **, void *, size_t)) (&fn_2beaae1000_1), (void (*)(const t9 **, const void *, size_t)) (&fn_2beaae1000_2)};

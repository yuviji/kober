typedef struct s1 t1;
typedef unsigned long uint64_t;
typedef unsigned long size_t;
typedef struct s2 t9;
struct s2
{
  size_t f3;
  void (*f4)(const t9 **, const void *, const void *, size_t);
  void (*f15)(const t9 **, void *, size_t);
  void (*f16)(const t9 **, const void *, size_t);
};
typedef unsigned int uint32_t;
struct s1
{
  unsigned int f0;
  uint32_t (*f1)(const t1 * const *, const void *, uint32_t, void *, size_t);
  unsigned int f2;
  size_t f3;
  void (*f4)(const t1 **, const void *, size_t);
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
  uint64_t f6[30];
  unsigned int f7;
} t5;
extern const t9 d_2beaae1000_1;
typedef struct 
{
  const t1 *f5;
  uint32_t f6[60];
  unsigned int f7;
} t4;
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
  uint32_t f6[60];
  unsigned int f7;
} t3;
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
typedef struct 
{
  const t9 *f5;
  t8 f17;
  uint32_t f18;
} t10;
void fn_2beaae1000(t10 *, const t1 *, const void *, unsigned long);
void fn_2beaae1000_1(t10 *, void *, size_t);
void fn_2beaae1000_2(t10 *, const void *, size_t);

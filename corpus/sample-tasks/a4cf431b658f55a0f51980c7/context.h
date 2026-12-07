typedef struct s1 t1;
typedef unsigned long uint64_t;
typedef unsigned long size_t;
typedef struct s2 t4;
struct s2
{
  size_t f18;
  void (*f14)(const t4 **, const void *, const void *, size_t);
  void (*f2)(const t4 **, void *, size_t);
  void (*f1)(const t4 **, const void *, size_t);
};
typedef unsigned int uint32_t;
struct s1
{
  unsigned int f10;
  uint32_t (*f15)(const t1 * const *, const void *, uint32_t, void *, size_t);
  unsigned int f7;
  size_t f18;
  void (*f14)(const t1 **, const void *, size_t);
};
typedef struct 
{
  const t1 *f11;
  uint32_t f16[60];
  unsigned int f19;
} t6;
typedef struct 
{
  const t1 *f11;
  uint64_t f16[30];
  unsigned int f19;
} t7;
extern const t4 d_2beaae1000_1;
typedef struct 
{
  const t1 *f11;
  uint32_t f16[60];
  unsigned int f19;
} t5;
typedef struct 
{
  const t1 *f11;
  union 
  {
    unsigned char f5[16 * 15];
  } f16;
  unsigned int f19;
} t8;
typedef struct 
{
  const t1 *f11;
  uint32_t f16[60];
  unsigned int f19;
} t10;
typedef struct 
{
  const t1 *f11;
  union 
  {
    unsigned char f5[16 * 15];
  } f16;
  unsigned int f19;
} t9;
typedef union 
{
  const t1 *f11;
  t6 f3;
  t10 f12;
  t5 f13;
  t7 f6;
  t8 f8;
  t9 f20;
} t2;
typedef struct 
{
  const t4 *f11;
  t2 f4;
  uint32_t f17;
} t3;
void fn_2beaae1000(t3 *, const t1 *, const void *, unsigned long);
void fn_2beaae1000_2(t3 *, void *, size_t);
void fn_2beaae1000_5(t3 *, const void *, size_t);

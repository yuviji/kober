typedef struct s3
{
  unsigned int f28;
  unsigned int f62;
} mbstate_t;
typedef int wchar_t;
typedef unsigned int t3;
typedef struct 
{
  unsigned char f39;
  unsigned char f29;
  unsigned short f52;
} t4;
typedef enum 
{
  E28 = 16180,
  E6,
  E13,
  E7,
  E24,
  E17,
  E18,
  E27,
  E26,
  E15,
  E9,
  E29,
  E16,
  E1,
  E14,
  E11,
  E32,
  E22,
  E19,
  E10,
  E4,
  E12,
  E8,
  E31,
  E21,
  E5,
  E2,
  E25,
  E23,
  E20,
  E30,
  E3
} t9;
struct s2;
typedef void *t1;
typedef void (*t12)(t1, t1);
double sqrt(double);
typedef unsigned char t13;
typedef unsigned int uint32_t;
typedef float float_t;
typedef unsigned long t5;
typedef t1 (*t7)(t1, t3, t3);
typedef t13 t10;
typedef struct s4
{
  t10 *f43;
  t10 *f23;
  int f31;
  int f35;
  int f32;
  int f2;
  t3 f47;
  int f50;
  t10 *f44;
  t3 f56;
  t5 f6;
  t3 f51;
  t3 f33;
} t6;
typedef struct s5
{
  t5 f55;
  t12 f40;
  t3 f67;
  t10 *f42;
  char *f8;
  struct s2 *f1;
  int f11;
  t5 f63;
  t5 f58;
  t5 f65;
  t7 f24;
  t1 f15;
  t3 f27;
  t10 *f3;
} t2;
typedef t6 *t11;
typedef unsigned long size_t;
size_t mbsrtowcs(wchar_t * restrict, const char ** restrict, size_t, mbstate_t * restrict);
size_t fn_b7d3d6c36f(wchar_t * restrict, const char ** restrict, size_t, size_t, mbstate_t * restrict);
size_t mbrtowc(wchar_t * restrict, const char * restrict, size_t, mbstate_t * restrict);
typedef t2 *t8;
struct s1
{
  const t4 *f14;
  int f60;
  unsigned int f12;
  int f7;
  unsigned int f57;
  int f17;
  unsigned long f64;
  unsigned int f44;
  unsigned int f25;
  unsigned int f34;
  int f4;
  unsigned long f19;
  unsigned short f22[320];
  unsigned int f54;
  t11 f59;
  unsigned int f45;
  unsigned int f36;
  t4 *f21;
  unsigned int f66;
  unsigned int f18;
  unsigned char *f16;
  unsigned long f5;
  int f46;
  unsigned int f38;
  unsigned short f49[288];
  const t4 *f26;
  t9 f61;
  int f10;
  unsigned int f37;
  unsigned int f13;
  t8 f48;
  unsigned int f41;
  unsigned int f29;
  t4 f9[852 + 592];
  unsigned int f20;
};

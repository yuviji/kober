typedef struct s1
{
  unsigned int f0;
  unsigned int f1;
} mbstate_t;
typedef int wchar_t;
typedef unsigned int t2;
typedef struct 
{
  unsigned char f29;
  unsigned char f30;
  unsigned short f31;
} t12;
typedef enum 
{
  E16 = 16180,
  E14,
  E30,
  E26,
  E12,
  E13,
  E25,
  E4,
  E15,
  E8,
  E7,
  E31,
  E32,
  E27,
  E6,
  E5,
  E29,
  E20,
  E3,
  E21,
  E17,
  E18,
  E9,
  E10,
  E23,
  E22,
  E2,
  E19,
  E11,
  E1,
  E24,
  E28
} t13;
struct internal_state;
typedef void *t5;
typedef void (*t7)(t5, t5);
double sqrt(double);
typedef unsigned char t1;
typedef unsigned int uint32_t;
typedef float float_t;
typedef unsigned long t3;
typedef t5 (*t6)(t5, t2, t2);
typedef t1 t4;
typedef struct s3
{
  t4 *f16;
  t4 *f17;
  int f18;
  int f19;
  int f20;
  int f21;
  t2 f22;
  int f23;
  t4 *f24;
  t2 f25;
  t3 f26;
  t2 f27;
  t2 f28;
} t10;
typedef struct s2
{
  t3 f2;
  t7 f3;
  t2 f4;
  t4 *f5;
  char *f6;
  struct internal_state *f7;
  int f8;
  t3 f9;
  t3 f10;
  t3 f11;
  t6 f12;
  t5 f13;
  t2 f14;
  t4 *f15;
} t8;
typedef t10 *t11;
typedef unsigned long size_t;
size_t mbsrtowcs(wchar_t * restrict, const char ** restrict, size_t, mbstate_t * restrict);
size_t fn_b7d3d6c36f(wchar_t * restrict, const char ** restrict, size_t, size_t, mbstate_t * restrict);
size_t mbrtowc(wchar_t * restrict, const char * restrict, size_t, mbstate_t * restrict);
typedef t8 *t9;
struct s4
{
  const t12 *f32;
  int f33;
  unsigned int f34;
  int f35;
  unsigned int f36;
  int f37;
  unsigned long f38;
  unsigned int f24;
  unsigned int f39;
  unsigned int f40;
  int f41;
  unsigned long f42;
  unsigned short f43[320];
  unsigned int f44;
  t11 f45;
  unsigned int f46;
  unsigned int f47;
  t12 *f48;
  unsigned int f49;
  unsigned int f50;
  unsigned char *f51;
  unsigned long f52;
  int f53;
  unsigned int f54;
  unsigned short f55[288];
  const t12 *f56;
  t13 f57;
  int f58;
  unsigned int f59;
  unsigned int f60;
  t9 f61;
  unsigned int f62;
  unsigned int f30;
  t12 f63[852 + 592];
  unsigned int f64;
};

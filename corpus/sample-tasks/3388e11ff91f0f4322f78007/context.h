typedef unsigned short uint16_t;
typedef unsigned long uint64_t;
union s1
{
  long double f0;
  struct 
  {
    uint64_t f2;
    uint16_t f3;
  } f1;
};
static const long double d_b68a7118fb_1 = 1 / 1.0842021724855044340e-19L;
typedef unsigned short t1;
typedef unsigned long size_t;
typedef struct s2
{
  unsigned int f4;
  unsigned int f5;
} mbstate_t;
typedef int wchar_t;
size_t mbrtowc(wchar_t * restrict, const char * restrict, size_t, mbstate_t * restrict);
long double fn_b68a7118fb(long double);

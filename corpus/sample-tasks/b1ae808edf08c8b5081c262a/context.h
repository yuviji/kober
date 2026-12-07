typedef double double_t;
static const double d_4e990ba009_1 = 1.66666666666666657415e-01;
static const double d_4e990ba009_2 = -3.25565818622400915405e-01;
static const double d_4e990ba009_3 = 2.01212532134862925881e-01;
static const double d_4e990ba009_4 = -4.00555345006794114027e-02;
static const double d_4e990ba009_5 = 7.91534994289814532176e-04;
static const double d_4e990ba009_6 = 3.47933107596021167570e-05;
static const double d_4e990ba009_7 = -2.40339491173441421878e+00;
static const double d_4e990ba009_8 = 2.02094576023350569471e+00;
static const double d_4e990ba009_9 = -6.88283971605453293030e-01;
static const double d_4e990ba009_10 = 7.70381505559019352791e-02;
typedef unsigned long size_t;
void *memcpy(void * restrict, const void * restrict, size_t);
typedef unsigned int uint32_t;
typedef struct s1 t1;
struct s1
{
  size_t f0;
  unsigned int f1;
  unsigned int f2;
  void (*f3)(const t1 **, const void *, size_t);
  void (*f4)(const t1 * const *, void *, void *, size_t);
};
typedef struct 
{
  const t1 *f5;
  uint32_t f6[96];
  unsigned int f7;
} t2;
void fn_4e990ba009_1(unsigned int, const uint32_t *, void *);
double fn_4e990ba009(double);

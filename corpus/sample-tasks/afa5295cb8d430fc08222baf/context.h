typedef unsigned int uint32_t;
typedef float float_t;
static const float d_311974d673_1[6] = {0.0000000000e+00, -7.0312500000e-02, -8.0816707611e+00, -2.5706311035e+02, -2.4852163086e+03, -5.2530439453e+03};
static const float d_311974d673_2[5] = {1.1653436279e+02, 3.8337448730e+03, 4.0597855469e+04, 1.1675296875e+05, 4.7627726562e+04};
static const float d_311974d673_3[6] = {-1.1412546255e-11, -7.0312492549e-02, -4.1596107483e+00, -6.7674766541e+01, -3.3123129272e+02, -3.4643338013e+02};
static const float d_311974d673_4[5] = {6.0753936768e+01, 1.0512523193e+03, 5.9789707031e+03, 9.6254453125e+03, 2.4060581055e+03};
static const float d_311974d673_5[6] = {-2.5470459075e-09, -7.0311963558e-02, -2.4090321064e+00, -2.1965976715e+01, -5.8079170227e+01, -3.1447946548e+01};
static const float d_311974d673_6[5] = {3.5856033325e+01, 3.6151397705e+02, 1.1936077881e+03, 1.1279968262e+03, 1.7358093262e+02};
static const float d_311974d673_7[6] = {-8.8753431271e-08, -7.0303097367e-02, -1.4507384300e+00, -7.6356959343e+00, -1.1193166733e+01, -3.2336456776e+00};
static const float d_311974d673_8[5] = {2.2220300674e+01, 1.3620678711e+02, 2.7047027588e+02, 1.5387539673e+02, 1.4657617569e+01};
typedef unsigned long size_t;
void *memcpy(void * restrict, const void * restrict, size_t);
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
void fn_311974d673_1(unsigned int, const uint32_t *, void *);
typedef unsigned long uint64_t;
typedef struct s2 t3;
struct s2
{
  size_t f0;
  uint32_t f8;
  void (*f3)(const t3 **);
  void (*f9)(const t3 **, const void *, size_t);
  void (*f10)(const t3 * const *, void *);
  uint64_t (*f11)(const t3 * const *, void *);
  void (*f12)(const t3 **, const void *, uint64_t);
};
typedef struct s3 t4;
struct s3
{
  size_t f0;
  void (*f3)(const t4 **, const void *, const void *, size_t);
  void (*f13)(const t4 **, void *, size_t);
  void (*f9)(const t4 **, const void *, size_t);
};
typedef struct 
{
  unsigned char *f14;
  size_t f15;
  unsigned char *f16;
  size_t f17;
} t5;
uint32_t fn_311974d673_2(unsigned char *, size_t, const t5 *);
size_t fn_311974d673_3(const t4 **, const t3 *, const void *, size_t, const t5 *, void *, size_t, const void *, size_t);
float fn_311974d673(float);

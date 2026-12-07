typedef unsigned long size_t;
char *getenv(const char *);
char *strdup(const char *);
typedef long off_t;
typedef unsigned int t1;
typedef unsigned int t2;
char *fn_bb49bf16d1_1(char *, size_t);
typedef long time_t;
typedef unsigned int t3;
typedef unsigned long t4;
typedef unsigned long t5;
typedef unsigned long t6;
typedef long t7;
typedef long t8;
struct s1
{
  time_t f0;
  int : (8 * ((sizeof(time_t)) - (sizeof(long)))) * (1234 == 4321);
  long f1;
  int : (8 * ((sizeof(time_t)) - (sizeof(long)))) * (1234 != 4321);
};
struct s2
{
  t6 f2;
  t5 f3;
  t4 f4;
  t3 f5;
  t1 f6;
  t2 f7;
  unsigned int f8;
  t6 f9;
  off_t f10;
  t7 f11;
  t8 f12;
  struct s1 f13;
  struct s1 f14;
  struct s1 f15;
  long f16[3];
};
int fn_bb49bf16d1_2(const char * restrict, struct s2 * restrict);
typedef int t9;
struct s3
{
  unsigned short f17;
  unsigned short f18;
  unsigned short f19;
  unsigned short f20;
};
typedef unsigned char t10;
typedef unsigned int t11;
typedef unsigned int t12;
struct s4
{
  t12 f21;
  t12 f22;
  t12 f23;
  t12 f24;
  t10 f25;
  t10 f26[32];
  t11 f27;
  t11 f28;
};
int fn_bb49bf16d1_3(int *, int *, char *, const struct s4 *, const struct s3 *);
int fn_bb49bf16d1_4(int);
typedef long ssize_t;
int fn_bb49bf16d1_5(int [2], int);
int fn_bb49bf16d1_6(int);
ssize_t fn_bb49bf16d1_7(int, void *, size_t);
ssize_t fn_bb49bf16d1_8(int, const void *, size_t);
t9 fn_bb49bf16d1_9(void);
_Noreturn void fn_bb49bf16d1_10(int);
int *fn_bb49bf16d1_11(void);
t9 fn_bb49bf16d1_12(t9, int *, int);
typedef struct s5
{
  unsigned long f29[128 / (sizeof(long))];
} t13;
int fn_bb49bf16d1_13(t13 *);
int fn_bb49bf16d1_14(int, const t13 * restrict, t13 * restrict);
int fn_bb49bf16d1_15(int, int *);
unsigned long strtoul(const char * restrict, char ** restrict, int);
typedef unsigned char uint8_t;
struct s6
{
  uint8_t f30[6];
};
char *fn_bb49bf16d1(void);

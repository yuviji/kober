typedef unsigned long size_t;
void *memcpy(void * restrict, const void * restrict, size_t);
void *memset(void *, int, size_t);
size_t strnlen(const char *, size_t);
typedef long time_t;
typedef int t1;
struct s1
{
  time_t f0;
  int : (8 * ((sizeof(time_t)) - (sizeof(long)))) * (1234 == 4321);
  long f1;
  int : (8 * ((sizeof(time_t)) - (sizeof(long)))) * (1234 != 4321);
};
int fn_4b1820dddb_1(t1, struct s1 *);
typedef unsigned char uint8_t;
typedef uint8_t t2;
int isdigit(int);
typedef unsigned int uint32_t;
typedef uint32_t t3;
struct s2
{
  t3 f2;
};
unsigned long strtoul(const char * restrict, char ** restrict, int);
int fn_4b1820dddb(int, const char *, int, int, const unsigned char *, int, const unsigned char *, unsigned char *, unsigned int);

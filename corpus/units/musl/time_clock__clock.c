typedef long time_t;
typedef int clockid_t;
typedef long clock_t;
struct timespec
{
  time_t tv_sec;
  int : (8 * ((sizeof(time_t)) - (sizeof(long)))) * (1234 == 4321);
  long tv_nsec;
  int : (8 * ((sizeof(time_t)) - (sizeof(long)))) * (1234 != 4321);
};
int __clock_gettime(clockid_t, struct timespec *);
clock_t clock()
{
  struct timespec ts;
  if (__clock_gettime(2, &ts))
    return -1;
  if ((ts.tv_sec > (0x7fffffffffffffffL / 1000000)) || ((ts.tv_nsec / 1000) > (0x7fffffffffffffffL - (1000000 * ts.tv_sec))))
    return -1;
  return (ts.tv_sec * 1000000) + (ts.tv_nsec / 1000);
}


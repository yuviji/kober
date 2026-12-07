typedef long time_t;
typedef int clockid_t;
struct timespec
{
  time_t tv_sec;
  int : (8 * ((sizeof(time_t)) - (sizeof(long)))) * (1234 == 4321);
  long tv_nsec;
  int : (8 * ((sizeof(time_t)) - (sizeof(long)))) * (1234 != 4321);
};
int __clock_gettime(clockid_t, struct timespec *);
int timespec_get(struct timespec *ts, int base)
{
  if (base != 1)
    return 0;
  int ret = __clock_gettime(0, ts);
  return (ret < 0) ? (0) : (base);
}


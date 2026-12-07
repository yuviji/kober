typedef long time_t;
struct tm
{
  int tm_sec;
  int tm_min;
  int tm_hour;
  int tm_mday;
  int tm_mon;
  int tm_year;
  int tm_wday;
  int tm_yday;
  int tm_isdst;
  long __tm_gmtoff;
  const char *__tm_zone;
};
int __secs_to_tm(long long, struct tm *);
void __secs_to_zone(long long, int, int *, long *, long *, const char **);
int *___errno_location(void);
struct tm *__localtime_r(const time_t * restrict t, struct tm * restrict tm)
{
  if (((*t) < (((-1) - 0x7fffffff) * 31622400LL)) || ((*t) > (0x7fffffff * 31622400LL)))
  {
    *___errno_location() = 75;
    return 0;
  }
  __secs_to_zone(*t, 0, &tm->tm_isdst, &tm->__tm_gmtoff, 0, &tm->__tm_zone);
  if (__secs_to_tm(((long long) (*t)) + tm->__tm_gmtoff, tm) < 0)
  {
    *___errno_location() = 75;
    return 0;
  }
  return tm;
}


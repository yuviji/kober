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
extern const char __utc[];
int *___errno_location(void);
struct tm *__gmtime_r(const time_t * restrict t, struct tm * restrict tm)
{
  if (__secs_to_tm(*t, tm) < 0)
  {
    *___errno_location() = 75;
    return 0;
  }
  tm->tm_isdst = 0;
  tm->__tm_gmtoff = 0;
  tm->__tm_zone = __utc;
  return tm;
}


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
  long tm_gmtoff;
  const char *tm_zone;
};
long long __tm_to_secs(const struct tm *);
int __secs_to_tm(long long, struct tm *);
extern const char __utc[];
int *___errno_location(void);
time_t timegm(struct tm *tm)
{
  struct tm new;
  long long t = __tm_to_secs(tm);
  if (__secs_to_tm(t, &new) < 0)
  {
    *___errno_location() = 75;
    return -1;
  }
  *tm = new;
  tm->tm_isdst = 0;
  tm->tm_gmtoff = 0;
  tm->tm_zone = __utc;
  return t;
}


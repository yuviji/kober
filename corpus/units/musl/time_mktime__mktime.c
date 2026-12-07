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
long long __tm_to_secs(const struct tm *);
int __secs_to_tm(long long, struct tm *);
void __secs_to_zone(long long, int, int *, long *, long *, const char **);
int *___errno_location(void);
time_t mktime(struct tm *tm)
{
  struct tm new;
  long opp;
  long long t = __tm_to_secs(tm);
  __secs_to_zone(t, 1, &new.tm_isdst, &new.__tm_gmtoff, &opp, &new.__tm_zone);
  if ((tm->tm_isdst >= 0) && (new.tm_isdst != tm->tm_isdst))
    t -= opp - new.__tm_gmtoff;
  t -= new.__tm_gmtoff;
  if (((time_t) t) != t)
    goto error;
  __secs_to_zone(t, 0, &new.tm_isdst, &new.__tm_gmtoff, &opp, &new.__tm_zone);
  if (__secs_to_tm(t + new.__tm_gmtoff, &new) < 0)
    goto error;
  *tm = new;
  return t;
  error:
  *___errno_location() = 75;

  return -1;
}


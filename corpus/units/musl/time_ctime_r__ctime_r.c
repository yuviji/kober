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
struct tm *localtime_r(const time_t * restrict, struct tm * restrict);
char *asctime_r(const struct tm * restrict, char * restrict);
char *ctime_r(const time_t *t, char *buf)
{
  struct tm tm;
  struct tm *tm_p = localtime_r(t, &tm);
  return (tm_p) ? (asctime_r(tm_p, buf)) : (0);
}


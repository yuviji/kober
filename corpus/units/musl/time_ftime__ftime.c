typedef long time_t;
struct timeb
{
  time_t time;
  unsigned short millitm;
  short timezone;
  short dstflag;
};
typedef int clockid_t;
struct timespec
{
  time_t tv_sec;
  int : (8 * ((sizeof(time_t)) - (sizeof(long)))) * (1234 == 4321);
  long tv_nsec;
  int : (8 * ((sizeof(time_t)) - (sizeof(long)))) * (1234 != 4321);
};
int clock_gettime(clockid_t, struct timespec *);
int ftime(struct timeb *tp)
{
  struct timespec ts;
  clock_gettime(0, &ts);
  tp->time = ts.tv_sec;
  tp->millitm = ts.tv_nsec / 1000000;
  tp->timezone = (tp->dstflag = 0);
  return 0;
}


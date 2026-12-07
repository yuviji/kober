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
char *strptime(const char * restrict, const char * restrict, struct tm * restrict);
extern int getdate_err;
int pthread_setcancelstate(int, int *);
int *___errno_location(void);
typedef struct _IO_FILE FILE;
FILE *fopen(const char * restrict, const char * restrict);
int fclose(FILE *);
int ferror(FILE *);
char *fgets(char * restrict, int, FILE * restrict);
char *getenv(const char *);
int getdate_err;
struct tm *getdate(const char *s)
{
  static struct tm tmbuf;
  struct tm *ret = 0;
  char *datemsk = getenv("DATEMSK");
  FILE *f = 0;
  char fmt[100];
  char *p;
  int cs;
  pthread_setcancelstate(0, &cs);
  if (!datemsk)
  {
    getdate_err = 1;
    goto out;
  }
  f = fopen(datemsk, "rbe");
  if (!f)
  {
    if ((*___errno_location()) == 12)
      getdate_err = 6;
    else
      getdate_err = 2;
    goto out;
  }
  while (fgets(fmt, sizeof(fmt), f))
  {
    p = strptime(s, fmt, &tmbuf);
    if (p && (!(*p)))
    {
      ret = &tmbuf;
      goto out;
    }
  }

  if (ferror(f))
    getdate_err = 5;
  else
    getdate_err = 7;
  out:
  if (f)
    fclose(f);

  pthread_setcancelstate(cs, 0);
  return ret;
}


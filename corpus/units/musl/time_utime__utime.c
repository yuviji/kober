typedef long time_t;
struct utimbuf
{
  time_t actime;
  time_t modtime;
};
struct timespec
{
  time_t tv_sec;
  int : (8 * ((sizeof(time_t)) - (sizeof(long)))) * (1234 == 4321);
  long tv_nsec;
  int : (8 * ((sizeof(time_t)) - (sizeof(long)))) * (1234 != 4321);
};
int utimensat(int, const char *, const struct timespec [2], int);
int utime(const char *path, const struct utimbuf *times)
{
  return utimensat(-100, path, (times) ? ((struct timespec [2]){{.tv_sec = times->actime}, {.tv_sec = times->modtime}}) : (0), 0);
}


typedef unsigned long size_t;
int __ptsname_r(int, char *, size_t);
int *___errno_location(void);
char *ptsname(int fd)
{
  static char buf[(9 + ((sizeof(int)) * 3)) + 1];
  int err = __ptsname_r(fd, buf, sizeof(buf));
  if (err)
  {
    *___errno_location() = err;
    return 0;
  }
  return buf;
}


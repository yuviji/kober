typedef unsigned long size_t;
void *memcpy(void * restrict, const void * restrict, size_t);
size_t strlen(const char *);
char *strerror(int);
int strerror_r(int err, char *buf, size_t buflen)
{
  char *msg = strerror(err);
  size_t l = strlen(msg);
  if (l >= buflen)
  {
    if (buflen)
    {
      memcpy(buf, msg, buflen - 1);
      buf[buflen - 1] = 0;
    }
    return 34;
  }
  memcpy(buf, msg, l + 1);
  return 0;
}


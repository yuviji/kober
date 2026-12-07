typedef unsigned long size_t;
typedef long ssize_t;
ssize_t getrandom(void *, size_t, unsigned int);
int pthread_setcancelstate(int, int *);
int *___errno_location(void);
int getentropy(void *buffer, size_t len)
{
  int cs;
  int ret = 0;
  char *pos = buffer;
  if (len > 256)
  {
    *___errno_location() = 5;
    return -1;
  }
  pthread_setcancelstate(1, &cs);
  while (len)
  {
    ret = getrandom(pos, len, 0);
    if (ret < 0)
    {
      if ((*___errno_location()) == 4)
        continue;
      else
        break;
    }
    pos += ret;
    len -= ret;
    ret = 0;
  }

  pthread_setcancelstate(cs, 0);
  return ret;
}


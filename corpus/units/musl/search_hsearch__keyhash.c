typedef unsigned long size_t;
size_t keyhash(char *k)
{
  unsigned char *p = (void *) k;
  size_t h = 0;
  while (*p)
    h = (31 * h) + (*(p++));

  return h;
}


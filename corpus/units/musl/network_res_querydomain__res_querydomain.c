typedef unsigned long size_t;
int res_query(const char *, int, int, unsigned char *, int);
void *memcpy(void * restrict, const void * restrict, size_t);
size_t strnlen(const char *, size_t);
int res_querydomain(const char *name, const char *domain, int class, int type, unsigned char *dest, int len)
{
  char tmp[255];
  size_t nl = strnlen(name, 255);
  size_t dl = strnlen(domain, 255);
  if (((nl + dl) + 1) > 254)
    return -1;
  memcpy(tmp, name, nl);
  tmp[nl] = '.';
  memcpy((tmp + nl) + 1, domain, dl + 1);
  return res_query(tmp, class, type, dest, len);
}


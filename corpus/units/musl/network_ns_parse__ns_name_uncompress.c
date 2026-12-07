int *___errno_location(void);
typedef unsigned long size_t;
int dn_expand(const unsigned char *, const unsigned char *, const unsigned char *, char *, int);
int ns_name_uncompress(const unsigned char *msg, const unsigned char *eom, const unsigned char *src, char *dst, size_t dstsiz)
{
  int r;
  r = dn_expand(msg, eom, src, dst, dstsiz);
  if (r < 0)
    *___errno_location() = 90;
  return r;
}


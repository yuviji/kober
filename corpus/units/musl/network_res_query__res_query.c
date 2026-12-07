int __res_mkquery(int, const char *, int, int, const unsigned char *, int, const unsigned char *, unsigned char *, int);
int __res_send(const unsigned char *, int, unsigned char *, int);
int *__h_errno_location(void);
int res_query(const char *name, int class, int type, unsigned char *dest, int len)
{
  unsigned char q[280];
  int ql = __res_mkquery(0, name, class, type, 0, 0, 0, q, sizeof(q));
  if (ql < 0)
    return ql;
  int r = __res_send(q, ql, dest, len);
  if (r < 12)
  {
    *__h_errno_location() = 2;
    return -1;
  }
  if ((dest[3] & 15) == 3)
  {
    *__h_errno_location() = 1;
    return -1;
  }
  if ((((dest[3] & 15) == 0) && (!dest[6])) && (!dest[7]))
  {
    *__h_errno_location() = 4;
    return -1;
  }
  return r;
}


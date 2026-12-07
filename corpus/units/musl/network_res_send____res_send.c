typedef unsigned long size_t;
int __res_msend(int, const unsigned char * const *, const int *, unsigned char * const *, int *, int);
void *memcpy(void * restrict, const void * restrict, size_t);
int __res_send(const unsigned char *msg, int msglen, unsigned char *answer, int anslen)
{
  int r;
  if (anslen < 512)
  {
    unsigned char buf[512];
    r = __res_send(msg, msglen, buf, sizeof(buf));
    if (r >= 0)
      memcpy(answer, buf, (r < anslen) ? (r) : (anslen));
    return r;
  }
  r = __res_msend(1, &msg, &msglen, &answer, &anslen, anslen);
  return ((r < 0) || (!anslen)) ? (-1) : (anslen);
}


typedef unsigned long size_t;
void bufswap(void *b1, void *b2, size_t len)
{
  size_t u;
  unsigned char *buf1;
  unsigned char *buf2;
  buf1 = b1;
  buf2 = b2;
  for (u = 0; u < len; u++)
  {
    unsigned int w;
    w = buf1[u];
    buf1[u] = buf2[u];
    buf2[u] = w;
  }

}


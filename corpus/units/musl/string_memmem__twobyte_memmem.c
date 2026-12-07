typedef unsigned long size_t;
typedef unsigned short uint16_t;
char *twobyte_memmem(const unsigned char *h, size_t k, const unsigned char *n)
{
  uint16_t nw = (n[0] << 8) | n[1];
  uint16_t hw = (h[0] << 8) | h[1];
  for (h += 2, k -= 2; k; k--, hw = (hw << 8) | (*(h++)))
    if (hw == nw)
    return ((char *) h) - 2;

  return (hw == nw) ? (((char *) h) - 2) : (0);
}


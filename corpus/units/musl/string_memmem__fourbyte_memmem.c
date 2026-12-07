typedef unsigned long size_t;
typedef unsigned int uint32_t;
char *fourbyte_memmem(const unsigned char *h, size_t k, const unsigned char *n)
{
  uint32_t nw = (((((uint32_t) n[0]) << 24) | (n[1] << 16)) | (n[2] << 8)) | n[3];
  uint32_t hw = (((((uint32_t) h[0]) << 24) | (h[1] << 16)) | (h[2] << 8)) | h[3];
  for (h += 4, k -= 4; k; k--, hw = (hw << 8) | (*(h++)))
    if (hw == nw)
    return ((char *) h) - 4;

  return (hw == nw) ? (((char *) h) - 4) : (0);
}


typedef unsigned int uint32_t;
char *threebyte_strstr(const unsigned char *h, const unsigned char *n)
{
  uint32_t nw = ((((uint32_t) n[0]) << 24) | (n[1] << 16)) | (n[2] << 8);
  uint32_t hw = ((((uint32_t) h[0]) << 24) | (h[1] << 16)) | (h[2] << 8);
  for (h += 2; (*h) && (hw != nw); hw = (hw | (*(++h))) << 8)
    ;

  return (*h) ? (((char *) h) - 2) : (0);
}


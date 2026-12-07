typedef unsigned short uint16_t;
char *twobyte_strstr(const unsigned char *h, const unsigned char *n)
{
  uint16_t nw = (n[0] << 8) | n[1];
  uint16_t hw = (h[0] << 8) | h[1];
  for (h++; (*h) && (hw != nw); hw = (hw << 8) | (*(++h)))
    ;

  return (*h) ? (((char *) h) - 1) : (0);
}


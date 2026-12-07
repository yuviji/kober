unsigned long strtoul(const char * restrict, char ** restrict, int);
typedef unsigned char uint8_t;
struct ether_addr
{
  uint8_t ether_addr_octet[6];
};
struct ether_addr *ether_aton_r(const char *x, struct ether_addr *p_a)
{
  struct ether_addr a;
  char *y;
  for (int ii = 0; ii < 6; ii++)
  {
    unsigned long n;
    if (ii != 0)
    {
      if (x[0] != ':')
        return 0;
      else
        x++;
    }
    n = strtoul(x, &y, 16);
    x = y;
    if (n > 0xFF)
      return 0;
    a.ether_addr_octet[ii] = n;
  }

  if (x[0] != 0)
    return 0;
  *p_a = a;
  return p_a;
}


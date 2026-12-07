typedef unsigned char uint8_t;
struct ether_addr
{
  uint8_t ether_addr_octet[6];
};
int sprintf(char * restrict, const char * restrict, ...);
char *ether_ntoa_r(const struct ether_addr *p_a, char *x)
{
  char *y;
  y = x;
  for (int ii = 0; ii < 6; ii++)
  {
    x += sprintf(x, (ii == 0) ? ("%.2X") : (":%.2X"), p_a->ether_addr_octet[ii]);
  }

  return y;
}


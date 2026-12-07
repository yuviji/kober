typedef unsigned int uint32_t;
typedef uint32_t in_addr_t;
struct in_addr
{
  in_addr_t s_addr;
};
struct in_addr inet_makeaddr(in_addr_t n, in_addr_t h)
{
  if (n < 256)
    h |= n << 24;
  else
    if (n < 65536)
    h |= n << 16;
  else
    h |= n << 8;
  return (struct in_addr){h};
}


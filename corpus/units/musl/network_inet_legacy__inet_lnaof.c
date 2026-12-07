typedef unsigned int uint32_t;
typedef uint32_t in_addr_t;
struct in_addr
{
  in_addr_t s_addr;
};
in_addr_t inet_lnaof(struct in_addr in)
{
  uint32_t h = in.s_addr;
  if ((h >> 24) < 128)
    return h & 0xffffff;
  if ((h >> 24) < 192)
    return h & 0xffff;
  return h & 0xff;
}


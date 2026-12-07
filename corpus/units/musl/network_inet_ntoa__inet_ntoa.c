typedef unsigned int uint32_t;
typedef unsigned long size_t;
typedef uint32_t in_addr_t;
struct in_addr
{
  in_addr_t s_addr;
};
int snprintf(char * restrict, size_t, const char * restrict, ...);
char *inet_ntoa(struct in_addr in)
{
  static char buf[16];
  unsigned char *a = (void *) (&in);
  snprintf(buf, sizeof(buf), "%d.%d.%d.%d", a[0], a[1], a[2], a[3]);
  return buf;
}


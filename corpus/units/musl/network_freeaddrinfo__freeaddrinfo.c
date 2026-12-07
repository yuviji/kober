typedef unsigned long size_t;
void free(void *);
typedef unsigned char uint8_t;
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;
typedef unsigned int socklen_t;
typedef unsigned short sa_family_t;
struct sockaddr
{
  sa_family_t sa_family;
  char sa_data[14];
};
typedef uint16_t in_port_t;
typedef uint32_t in_addr_t;
struct in_addr
{
  in_addr_t s_addr;
};
struct sockaddr_in
{
  sa_family_t sin_family;
  in_port_t sin_port;
  struct in_addr sin_addr;
  uint8_t sin_zero[8];
};
struct in6_addr
{
  union 
  {
    uint8_t __s6_addr[16];
    uint16_t __s6_addr16[8];
    uint32_t __s6_addr32[4];
  } __in6_union;
};
struct sockaddr_in6
{
  sa_family_t sin6_family;
  in_port_t sin6_port;
  uint32_t sin6_flowinfo;
  struct in6_addr sin6_addr;
  uint32_t sin6_scope_id;
};
struct addrinfo
{
  int ai_flags;
  int ai_family;
  int ai_socktype;
  int ai_protocol;
  socklen_t ai_addrlen;
  struct sockaddr *ai_addr;
  char *ai_canonname;
  struct addrinfo *ai_next;
};
struct aibuf
{
  struct addrinfo ai;
  union sa
  {
    struct sockaddr_in sin;
    struct sockaddr_in6 sin6;
  } sa;
  volatile int lock[1];
  short slot;
  short ref;
};
void __lock(volatile int *);
void __unlock(volatile int *);
void freeaddrinfo(struct addrinfo *p)
{
  size_t cnt;
  for (cnt = 1; p->ai_next; cnt++, p = p->ai_next)
    ;

  struct aibuf *b = (void *) (((char *) p) - __builtin_offsetof(struct aibuf, ai));
  b -= b->slot;
  __lock(b->lock);
  if (!(b->ref -= cnt))
    free(b);
  else
    __unlock(b->lock);
}


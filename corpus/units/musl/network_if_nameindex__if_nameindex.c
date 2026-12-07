struct if_nameindex
{
  unsigned int if_index;
  char *if_name;
};
typedef unsigned long size_t;
int *___errno_location(void);
void *malloc(size_t);
void *realloc(void *, size_t);
void free(void *);
void *memcpy(void * restrict, const void * restrict, size_t);
void *memset(void *, int, size_t);
int memcmp(const void *, const void *, size_t);
char *index(const char *, int);
void *memcpy(void * restrict, const void * restrict, size_t);
int memcmp(const void *, const void *, size_t);
void *memset(void *, int, size_t);
void free(void *);
int pthread_setcancelstate(int, int *);
typedef unsigned char uint8_t;
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;
struct nlmsghdr
{
  uint32_t nlmsg_len;
  uint16_t nlmsg_type;
  uint16_t nlmsg_flags;
  uint32_t nlmsg_seq;
  uint32_t nlmsg_pid;
};
struct rtattr
{
  unsigned short rta_len;
  unsigned short rta_type;
};
struct ifinfomsg
{
  unsigned char ifi_family;
  unsigned char __ifi_pad;
  unsigned short ifi_type;
  int ifi_index;
  unsigned int ifi_flags;
  unsigned int ifi_change;
};
struct ifaddrmsg
{
  uint8_t ifa_family;
  uint8_t ifa_prefixlen;
  uint8_t ifa_flags;
  uint8_t ifa_scope;
  uint32_t ifa_index;
};
int __rtnetlink_enumerate(int link_af, int addr_af, int (*cb)(void *ctx, struct nlmsghdr *h), void *ctx);
struct ifnamemap
{
  unsigned int hash_next;
  unsigned int index;
  unsigned char namelen;
  char name[16];
};
struct ifnameindexctx
{
  unsigned int num;
  unsigned int allocated;
  unsigned int str_bytes;
  struct ifnamemap *list;
  unsigned int hash[64];
};
static int netlink_msg_to_nameindex(void *pctx, struct nlmsghdr *h)
{
  struct ifnameindexctx *ctx = pctx;
  struct ifnamemap *map;
  struct rtattr *rta;
  unsigned int i;
  int index;
  int type;
  int namelen;
  int bucket;
  if (h->nlmsg_type == 16)
  {
    struct ifinfomsg *ifi = (void *) (((char *) h) + (sizeof(struct nlmsghdr)));
    index = ifi->ifi_index;
    type = 3;
    rta = (void *) ((((char *) h) + (sizeof(struct nlmsghdr))) + (((sizeof(*ifi)) + 3) & (~3)));
  }
  else
  {
    struct ifaddrmsg *ifa = (void *) (((char *) h) + (sizeof(struct nlmsghdr)));
    index = ifa->ifa_index;
    type = 3;
    rta = (void *) ((((char *) h) + (sizeof(struct nlmsghdr))) + (((sizeof(*ifa)) + 3) & (~3)));
  }
  for (; (((char *) (((char *) h) + h->nlmsg_len)) - ((char *) rta)) >= (sizeof(struct rtattr)); rta = (struct rtattr *) (((char *) rta) + ((rta->rta_len + 3) & (~3))))
  {
    if (rta->rta_type != type)
      continue;
    namelen = (rta->rta_len - (sizeof(struct rtattr))) - 1;
    if (namelen > 16)
      return 0;
    bucket = index % 64;
    i = ctx->hash[bucket];
    while (i)
    {
      map = &ctx->list[i - 1];
      if (((map->index == index) && (map->namelen == namelen)) && (memcmp(map->name, (void *) (((char *) rta) + (sizeof(struct rtattr))), namelen) == 0))
        return 0;
      i = map->hash_next;
    }

    if (ctx->num >= ctx->allocated)
    {
      size_t a = (ctx->allocated) ? ((ctx->allocated * 2) + 1) : (8);
      if (a > (0xffffffffffffffffu / (sizeof(*map))))
        return -1;
      map = realloc(ctx->list, a * (sizeof(*map)));
      if (!map)
        return -1;
      ctx->list = map;
      ctx->allocated = a;
    }
    map = &ctx->list[ctx->num];
    map->index = index;
    map->namelen = namelen;
    memcpy(map->name, (void *) (((char *) rta) + (sizeof(struct rtattr))), namelen);
    ctx->str_bytes += namelen + 1;
    ctx->num++;
    map->hash_next = ctx->hash[bucket];
    ctx->hash[bucket] = ctx->num;
    return 0;
  }

  return 0;
}

struct if_nameindex *if_nameindex()
{
  struct ifnameindexctx _ctx;
  struct ifnameindexctx *ctx = &_ctx;
  struct if_nameindex *ifs = 0;
  struct if_nameindex *d;
  struct ifnamemap *s;
  char *p;
  int i;
  int cs;
  pthread_setcancelstate(1, &cs);
  memset(ctx, 0, sizeof(*ctx));
  if (__rtnetlink_enumerate(0, 2, netlink_msg_to_nameindex, ctx) < 0)
    goto err;
  ifs = malloc((sizeof(struct if_nameindex [ctx->num + 1])) + ctx->str_bytes);
  if (!ifs)
    goto err;
  p = (char *) ((ifs + ctx->num) + 1);
  for (i = ctx->num, d = ifs, s = ctx->list; i; i--, s++, d++)
  {
    d->if_index = s->index;
    d->if_name = p;
    memcpy(p, s->name, s->namelen);
    p += s->namelen;
    *(p++) = 0;
  }

  d->if_index = 0;
  d->if_name = 0;
  err:
  pthread_setcancelstate(cs, 0);

  free(ctx->list);
  *___errno_location() = 105;
  return ifs;
}


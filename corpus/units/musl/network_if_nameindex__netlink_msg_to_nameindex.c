typedef unsigned long size_t;
void *realloc(void *, size_t);
void *memcpy(void * restrict, const void * restrict, size_t);
int memcmp(const void *, const void *, size_t);
char *index(const char *, int);
void *memcpy(void * restrict, const void * restrict, size_t);
int memcmp(const void *, const void *, size_t);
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
int netlink_msg_to_nameindex(void *pctx, struct nlmsghdr *h)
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


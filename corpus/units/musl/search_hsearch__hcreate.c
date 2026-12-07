typedef unsigned long size_t;
void *calloc(size_t, size_t);
void free(void *);
typedef struct entry
{
  char *key;
  void *data;
} ENTRY;
struct hsearch_data
{
  struct __tab *__tab;
  unsigned int __unused1;
  unsigned int __unused2;
};
struct __tab
{
  ENTRY *entries;
  size_t mask;
  size_t used;
};
static struct hsearch_data htab;
static int __hcreate_r(size_t, struct hsearch_data *);
static size_t keyhash(char *k)
{
  unsigned char *p = (void *) k;
  size_t h = 0;
  while (*p)
    h = (31 * h) + (*(p++));

  return h;
}

static int resize(size_t nel, struct hsearch_data *htab)
{
  size_t newsize;
  size_t i;
  size_t j;
  size_t oldsize = htab->__tab->mask + 1;
  ENTRY *e;
  ENTRY *newe;
  ENTRY *oldtab = htab->__tab->entries;
  if (nel > ((((size_t) (-1)) / 2) + 1))
    nel = (((size_t) (-1)) / 2) + 1;
  for (newsize = 8; newsize < nel; newsize *= 2)
    ;

  htab->__tab->entries = calloc(newsize, sizeof(*htab->__tab->entries));
  if (!htab->__tab->entries)
  {
    htab->__tab->entries = oldtab;
    return 0;
  }
  htab->__tab->mask = newsize - 1;
  if (!oldtab)
    return 1;
  for (e = oldtab; e < (oldtab + oldsize); e++)
    if (e->key)
  {
    for (i = keyhash(e->key), j = 1;; i += j++)
    {
      newe = htab->__tab->entries + (i & htab->__tab->mask);
      if (!newe->key)
        break;
    }

    *newe = *e;
  }

  free(oldtab);
  return 1;
}

int hcreate(size_t nel)
{
  return __hcreate_r(nel, &htab);
}

static int __hcreate_r(size_t nel, struct hsearch_data *htab)
{
  int r;
  htab->__tab = calloc(1, sizeof(*htab->__tab));
  if (!htab->__tab)
    return 0;
  r = resize(nel, htab);
  if (r == 0)
  {
    free(htab->__tab);
    htab->__tab = 0;
  }
  return r;
}


typedef unsigned long size_t;
void *calloc(size_t, size_t);
void free(void *);
int strcmp(const char *, const char *);
typedef enum 
{
  FIND,
  ENTER
} ACTION;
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

static ENTRY *lookup(char *key, size_t hash, struct hsearch_data *htab)
{
  size_t i;
  size_t j;
  ENTRY *e;
  for (i = hash, j = 1;; i += j++)
  {
    e = htab->__tab->entries + (i & htab->__tab->mask);
    if ((!e->key) || (strcmp(e->key, key) == 0))
      break;
  }

  return e;
}

int __hsearch_r(ENTRY item, ACTION action, ENTRY **retval, struct hsearch_data *htab)
{
  size_t hash = keyhash(item.key);
  ENTRY *e = lookup(item.key, hash, htab);
  if (e->key)
  {
    *retval = e;
    return 1;
  }
  if (action == FIND)
  {
    *retval = 0;
    return 0;
  }
  *e = item;
  if ((++htab->__tab->used) > (htab->__tab->mask - (htab->__tab->mask / 4)))
  {
    if (!resize(2 * htab->__tab->used, htab))
    {
      htab->__tab->used--;
      e->key = 0;
      *retval = 0;
      return 0;
    }
    e = lookup(item.key, hash, htab);
  }
  *retval = e;
  return 1;
}


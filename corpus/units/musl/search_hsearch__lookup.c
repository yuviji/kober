typedef unsigned long size_t;
int strcmp(const char *, const char *);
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
ENTRY *lookup(char *key, size_t hash, struct hsearch_data *htab)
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


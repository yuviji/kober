typedef unsigned long size_t;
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
void __hdestroy_r(struct hsearch_data *htab)
{
  if (htab->__tab)
    free(htab->__tab->entries);
  free(htab->__tab);
  htab->__tab = 0;
}


typedef unsigned long size_t;
void *malloc(size_t);
struct node
{
  const void *key;
  void *a[2];
  int h;
};
int __tsearch_balance(void **);
void *tsearch(const void *key, void **rootp, int (*cmp)(const void *, const void *))
{
  if (!rootp)
    return 0;
  void **a[(((sizeof(void *)) * 8) * 3) / 2];
  struct node *n = *rootp;
  struct node *r;
  int i = 0;
  a[i++] = rootp;
  for (;;)
  {
    if (!n)
      break;
    int c = cmp(key, n->key);
    if (!c)
      return n;
    a[i++] = &n->a[c > 0];
    n = n->a[c > 0];
  }

  r = malloc(sizeof(*r));
  if (!r)
    return 0;
  r->key = key;
  r->a[0] = (r->a[1] = 0);
  r->h = 1;
  *a[--i] = r;
  while (i && __tsearch_balance(a[--i]))
    ;

  return r;
}


struct node
{
  const void *key;
  void *a[2];
  int h;
};
inline static int height(struct node *n)
{
  return (n) ? (n->h) : (0);
}

int rot(void **p, struct node *x, int dir)
{
  struct node *y = x->a[dir];
  struct node *z = y->a[!dir];
  int hx = x->h;
  int hz = height(z);
  if (hz > height(y->a[dir]))
  {
    x->a[dir] = z->a[!dir];
    y->a[!dir] = z->a[dir];
    z->a[!dir] = x;
    z->a[dir] = y;
    x->h = hz;
    y->h = hz;
    z->h = hz + 1;
  }
  else
  {
    x->a[dir] = z;
    y->a[!dir] = x;
    x->h = hz + 1;
    y->h = hz + 2;
    z = y;
  }
  *p = z;
  return z->h - hx;
}


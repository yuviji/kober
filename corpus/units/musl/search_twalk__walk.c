typedef enum 
{
  preorder,
  postorder,
  endorder,
  leaf
} VISIT;
struct node
{
  const void *key;
  void *a[2];
  int h;
};
void walk(const struct node *r, void (*action)(const void *, VISIT, int), int d)
{
  if (!r)
    return;
  if (r->h == 1)
    action(r, leaf, d);
  else
  {
    action(r, preorder, d);
    walk(r->a[0], action, d + 1);
    action(r, postorder, d);
    walk(r->a[1], action, d + 1);
    action(r, endorder, d);
  }
}


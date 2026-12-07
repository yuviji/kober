typedef unsigned long size_t;
void *memcpy(void * restrict, const void * restrict, size_t);
void *malloc(size_t);
struct match
{
  struct match *next;
  char name[];
};
int append(struct match **tail, const char *name, size_t len, int mark)
{
  struct match *new = malloc(((sizeof(struct match)) + len) + 2);
  if (!new)
    return -1;
  (*tail)->next = new;
  new->next = (void *) 0;
  memcpy(new->name, name, len + 1);
  if ((mark && len) && (name[len - 1] != '/'))
  {
    new->name[len] = '/';
    new->name[len + 1] = 0;
  }
  *tail = new;
  return 0;
}


typedef unsigned long size_t;
void *malloc(size_t);
void free(void *);
typedef struct tre_stack_rec tre_stack_t;
union tre_stack_item
{
  void *voidptr_value;
  int int_value;
};
struct tre_stack_rec
{
  int size;
  int max_size;
  int increment;
  int ptr;
  union tre_stack_item *stack;
};
tre_stack_t *tre_stack_new(int size, int max_size, int increment)
{
  tre_stack_t *s;
  s = malloc(sizeof(*s));
  if (s != ((void *) 0))
  {
    s->stack = malloc((sizeof(*s->stack)) * size);
    if (s->stack == ((void *) 0))
    {
      free(s);
      return (void *) 0;
    }
    s->size = size;
    s->max_size = max_size;
    s->increment = increment;
    s->ptr = 0;
  }
  return s;
}


typedef unsigned long size_t;
void *realloc(void *, size_t);
typedef int reg_errcode_t;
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
static reg_errcode_t tre_stack_push(tre_stack_t *s, union tre_stack_item value)
{
  if (s->ptr < s->size)
  {
    s->stack[s->ptr] = value;
    s->ptr++;
  }
  else
  {
    if (s->size >= s->max_size)
    {
      return 12;
    }
    else
    {
      union tre_stack_item *new_buffer;
      int new_size;
      new_size = s->size + s->increment;
      if (new_size > s->max_size)
        new_size = s->max_size;
      new_buffer = realloc(s->stack, (sizeof(*new_buffer)) * new_size);
      if (new_buffer == ((void *) 0))
      {
        return 12;
      }
      (void) 0;
      s->size = new_size;
      s->stack = new_buffer;
      tre_stack_push(s, value);
    }
  }
  return 0;
}

reg_errcode_t tre_stack_push_int(tre_stack_t *s, int value)
{
  union tre_stack_item item;
  item.int_value = value;
  return tre_stack_push(s, item);
}


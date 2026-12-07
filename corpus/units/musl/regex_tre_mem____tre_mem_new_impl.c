typedef unsigned long size_t;
void *calloc(size_t, size_t);
void *memset(void *, int, size_t);
typedef struct tre_list
{
  void *data;
  struct tre_list *next;
} tre_list_t;
typedef struct tre_mem_struct
{
  tre_list_t *blocks;
  tre_list_t *current;
  char *ptr;
  size_t n;
  int failed;
  void **provided;
} *tre_mem_t;
tre_mem_t __tre_mem_new_impl(int provided, void *provided_block)
{
  tre_mem_t mem;
  if (provided)
  {
    mem = provided_block;
    memset(mem, 0, sizeof(*mem));
  }
  else
    mem = calloc(1, sizeof(*mem));
  if (mem == ((void *) 0))
    return (void *) 0;
  return mem;
}


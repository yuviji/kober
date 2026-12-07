typedef unsigned long size_t;
void *malloc(size_t);
void free(void *);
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
void *__tre_mem_alloc_impl(tre_mem_t mem, int provided, void *provided_block, int zero, size_t size)
{
  void *ptr;
  if (mem->failed)
  {
    return (void *) 0;
  }
  if (mem->n < size)
  {
    tre_list_t *l;
    if (provided)
    {
      if (provided_block == ((void *) 0))
      {
        mem->failed = 1;
        return (void *) 0;
      }
      mem->ptr = provided_block;
      mem->n = 1024;
    }
    else
    {
      int block_size;
      if ((size * 8) > 1024)
        block_size = size * 8;
      else
        block_size = 1024;
      l = malloc(sizeof(*l));
      if (l == ((void *) 0))
      {
        mem->failed = 1;
        return (void *) 0;
      }
      l->data = malloc(block_size);
      if (l->data == ((void *) 0))
      {
        free(l);
        mem->failed = 1;
        return (void *) 0;
      }
      l->next = (void *) 0;
      if (mem->current != ((void *) 0))
        mem->current->next = l;
      if (mem->blocks == ((void *) 0))
        mem->blocks = l;
      mem->current = l;
      mem->ptr = l->data;
      mem->n = block_size;
    }
  }
  size += ((((long) mem->ptr) + size) % (sizeof(long))) ? ((sizeof(long)) - ((((long) mem->ptr) + size) % (sizeof(long)))) : (0);
  ptr = mem->ptr;
  mem->ptr += size;
  mem->n -= size;
  if (zero)
    memset(ptr, 0, size);
  return ptr;
}


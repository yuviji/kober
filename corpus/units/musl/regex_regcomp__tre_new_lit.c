typedef unsigned long size_t;
void *realloc(void *, size_t);
typedef unsigned long wctype_t;
typedef wctype_t tre_ctype_t;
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
void *__tre_mem_alloc_impl(tre_mem_t mem, int provided, void *provided_block, int zero, size_t size);
typedef struct 
{
  long code_min;
  long code_max;
  int position;
  tre_ctype_t class;
  tre_ctype_t *neg_classes;
} tre_literal_t;
struct literals
{
  tre_mem_t mem;
  tre_literal_t **a;
  int len;
  int cap;
};
tre_literal_t *tre_new_lit(struct literals *p)
{
  tre_literal_t **a;
  if (p->len >= p->cap)
  {
    if (p->cap >= (1 << 15))
      return 0;
    p->cap *= 2;
    a = realloc(p->a, p->cap * (sizeof(*p->a)));
    if (!a)
      return 0;
    p->a = a;
  }
  a = p->a + (p->len++);
  *a = __tre_mem_alloc_impl(p->mem, 0, (void *) 0, 1, sizeof(*(*a)));
  return *a;
}


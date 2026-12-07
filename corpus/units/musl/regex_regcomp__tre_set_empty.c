typedef unsigned long size_t;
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
  int position;
  int code_min;
  int code_max;
  int *tags;
  int assertions;
  tre_ctype_t class;
  tre_ctype_t *neg_classes;
  int backref;
} tre_pos_and_tags_t;
tre_pos_and_tags_t *tre_set_empty(tre_mem_t mem)
{
  tre_pos_and_tags_t *new_set;
  new_set = __tre_mem_alloc_impl(mem, 0, (void *) 0, 1, sizeof(*new_set));
  if (new_set == ((void *) 0))
    return (void *) 0;
  new_set[0].position = -1;
  new_set[0].code_min = -1;
  new_set[0].code_max = -1;
  return new_set;
}


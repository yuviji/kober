typedef unsigned long size_t;
void free(void *);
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
void __tre_mem_destroy(tre_mem_t mem)
{
  tre_list_t *tmp;
  tre_list_t *l = mem->blocks;
  while (l != ((void *) 0))
  {
    free(l->data);
    tmp = l->next;
    free(l);
    l = tmp;
  }

  free(mem);
}


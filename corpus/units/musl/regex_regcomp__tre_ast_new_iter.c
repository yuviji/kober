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
typedef enum 
{
  LITERAL,
  CATENATION,
  ITERATION,
  UNION
} tre_ast_type_t;
typedef struct 
{
  tre_ast_type_t type;
  void *obj;
  int nullable;
  int submatch_id;
  int num_submatches;
  int num_tags;
  tre_pos_and_tags_t *firstpos;
  tre_pos_and_tags_t *lastpos;
} tre_ast_node_t;
typedef struct 
{
  tre_ast_node_t *arg;
  int min;
  int max;
  unsigned int minimal : 1;
} tre_iteration_t;
static tre_ast_node_t *tre_ast_new_node(tre_mem_t mem, int type, void *obj)
{
  tre_ast_node_t *node = __tre_mem_alloc_impl(mem, 0, (void *) 0, 1, sizeof(*node));
  if ((!node) || (!obj))
    return 0;
  node->obj = obj;
  node->type = type;
  node->nullable = -1;
  node->submatch_id = -1;
  return node;
}

tre_ast_node_t *tre_ast_new_iter(tre_mem_t mem, tre_ast_node_t *arg, int min, int max, int minimal)
{
  tre_ast_node_t *node;
  tre_iteration_t *iter;
  iter = __tre_mem_alloc_impl(mem, 0, (void *) 0, 1, sizeof(*iter));
  node = tre_ast_new_node(mem, ITERATION, iter);
  if (!node)
    return 0;
  iter->arg = arg;
  iter->min = min;
  iter->max = max;
  iter->minimal = minimal;
  node->num_submatches = arg->num_submatches;
  return node;
}


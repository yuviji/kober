typedef unsigned long size_t;
typedef unsigned long wctype_t;
typedef int reg_errcode_t;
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
  long code_min;
  long code_max;
  int position;
  tre_ctype_t class;
  tre_ctype_t *neg_classes;
} tre_literal_t;
typedef struct 
{
  tre_ast_node_t *left;
  tre_ast_node_t *right;
} tre_catenation_t;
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

static tre_ast_node_t *tre_ast_new_literal(tre_mem_t mem, int code_min, int code_max, int position)
{
  tre_ast_node_t *node;
  tre_literal_t *lit;
  lit = __tre_mem_alloc_impl(mem, 0, (void *) 0, 1, sizeof(*lit));
  node = tre_ast_new_node(mem, LITERAL, lit);
  if (!node)
    return 0;
  lit->code_min = code_min;
  lit->code_max = code_max;
  lit->position = position;
  return node;
}

static tre_ast_node_t *tre_ast_new_catenation(tre_mem_t mem, tre_ast_node_t *left, tre_ast_node_t *right)
{
  tre_ast_node_t *node;
  tre_catenation_t *cat;
  if (!left)
    return right;
  cat = __tre_mem_alloc_impl(mem, 0, (void *) 0, 1, sizeof(*cat));
  node = tre_ast_new_node(mem, CATENATION, cat);
  if (!node)
    return 0;
  cat->left = left;
  cat->right = right;
  node->num_submatches = left->num_submatches + right->num_submatches;
  return node;
}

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
typedef struct 
{
  tre_mem_t mem;
  tre_stack_t *stack;
  tre_ast_node_t *n;
  const char *s;
  const char *start;
  int submatch_id;
  int position;
  int max_backref;
  int cflags;
} tre_parse_ctx_t;
reg_errcode_t marksub(tre_parse_ctx_t *ctx, tre_ast_node_t *node, int subid)
{
  if (node->submatch_id >= 0)
  {
    tre_ast_node_t *n = tre_ast_new_literal(ctx->mem, -1, -1, -1);
    if (!n)
      return 12;
    n = tre_ast_new_catenation(ctx->mem, n, node);
    if (!n)
      return 12;
    n->num_submatches = node->num_submatches;
    node = n;
  }
  node->submatch_id = subid;
  node->num_submatches++;
  ctx->n = node;
  return 0;
}


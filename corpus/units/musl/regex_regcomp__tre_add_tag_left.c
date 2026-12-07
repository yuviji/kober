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

reg_errcode_t tre_add_tag_left(tre_mem_t mem, tre_ast_node_t *node, int tag_id)
{
  tre_catenation_t *c;
  c = __tre_mem_alloc_impl(mem, 0, (void *) 0, 0, sizeof(*c));
  if (c == ((void *) 0))
    return 12;
  c->left = tre_ast_new_literal(mem, -3, tag_id, -1);
  if (c->left == ((void *) 0))
    return 12;
  c->right = __tre_mem_alloc_impl(mem, 0, (void *) 0, 0, sizeof(tre_ast_node_t));
  if (c->right == ((void *) 0))
    return 12;
  c->right->obj = node->obj;
  c->right->type = node->type;
  c->right->nullable = -1;
  c->right->submatch_id = -1;
  c->right->firstpos = (void *) 0;
  c->right->lastpos = (void *) 0;
  c->right->num_tags = 0;
  c->right->num_submatches = 0;
  node->obj = c;
  node->type = CATENATION;
  return 0;
}


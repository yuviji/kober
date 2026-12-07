typedef unsigned long size_t;
void *realloc(void *, size_t);
typedef unsigned long wctype_t;
typedef int reg_errcode_t;
typedef wctype_t tre_ctype_t;
typedef enum 
{
  TRE_TAG_MINIMIZE = 0,
  TRE_TAG_MAXIMIZE = 1
} tre_tag_direction_t;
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
typedef struct 
{
  tre_ast_node_t *arg;
  int min;
  int max;
  unsigned int minimal : 1;
} tre_iteration_t;
typedef struct 
{
  tre_ast_node_t *left;
  tre_ast_node_t *right;
} tre_union_t;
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

static tre_ast_node_t *tre_ast_new_iter(tre_mem_t mem, tre_ast_node_t *arg, int min, int max, int minimal)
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

static tre_ast_node_t *tre_ast_new_union(tre_mem_t mem, tre_ast_node_t *left, tre_ast_node_t *right)
{
  tre_ast_node_t *node;
  tre_union_t *un;
  if (!left)
    return right;
  un = __tre_mem_alloc_impl(mem, 0, (void *) 0, 1, sizeof(*un));
  node = tre_ast_new_node(mem, UNION, un);
  if ((!node) || (!right))
    return 0;
  un->left = left;
  un->right = right;
  node->num_submatches = left->num_submatches + right->num_submatches;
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
static int tre_stack_num_objects(tre_stack_t *s);
static reg_errcode_t tre_stack_push_voidptr(tre_stack_t *s, void *value);
static reg_errcode_t tre_stack_push_int(tre_stack_t *s, int value);
static void *tre_stack_pop_voidptr(tre_stack_t *s);
static int tre_stack_pop_int(tre_stack_t *s);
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
static int tre_stack_num_objects(tre_stack_t *s)
{
  return s->ptr;
}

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

static reg_errcode_t tre_stack_push_int(tre_stack_t *s, int value)
{
  union tre_stack_item item;
  item.int_value = value;
  return tre_stack_push(s, item);
}

static reg_errcode_t tre_stack_push_voidptr(tre_stack_t *s, void *value)
{
  union tre_stack_item item;
  item.voidptr_value = value;
  return tre_stack_push(s, item);
}

static int tre_stack_pop_int(tre_stack_t *s)
{
  return s->stack[--s->ptr].int_value;
}

static void *tre_stack_pop_voidptr(tre_stack_t *s)
{
  return s->stack[--s->ptr].voidptr_value;
}

typedef enum 
{
  COPY_RECURSE,
  COPY_SET_RESULT_PTR
} tre_copyast_symbol_t;
static reg_errcode_t tre_copy_ast(tre_mem_t mem, tre_stack_t *stack, tre_ast_node_t *ast, int flags, int *pos_add, tre_tag_direction_t *tag_directions, tre_ast_node_t **copy, int *max_pos)
{
  reg_errcode_t status = 0;
  int bottom = tre_stack_num_objects(stack);
  int num_copied = 0;
  int first_tag = 1;
  tre_ast_node_t **result = copy;
  tre_copyast_symbol_t symbol;
  do
  {
    status = tre_stack_push_voidptr(stack, ast);
  }
  while (0);
  do
  {
    status = tre_stack_push_int(stack, COPY_RECURSE);
  }
  while (0);
  while ((status == 0) && (tre_stack_num_objects(stack) > bottom))
  {
    tre_ast_node_t *node;
    if (status != 0)
      break;
    symbol = (tre_copyast_symbol_t) tre_stack_pop_int(stack);
    switch (symbol)
    {
      case COPY_SET_RESULT_PTR:
        result = tre_stack_pop_voidptr(stack);
        break;

      case COPY_RECURSE:
        node = tre_stack_pop_voidptr(stack);
        switch (node->type)
      {
        case LITERAL:
        {
          tre_literal_t *lit = node->obj;
          int pos = lit->position;
          int min = lit->code_min;
          int max = lit->code_max;
          if ((!(lit->code_min < 0)) || (lit->code_min == (-4)))
          {
            pos += *pos_add;
            num_copied++;
          }
          else
            if ((lit->code_min == (-3)) && (flags & 1))
          {
            min = -1;
            max = (pos = -1);
          }
          else
            if (((lit->code_min == (-3)) && (flags & 2)) && first_tag)
          {
            tag_directions[max] = TRE_TAG_MAXIMIZE;
            first_tag = 0;
          }
          *result = tre_ast_new_literal(mem, min, max, pos);
          if ((*result) == ((void *) 0))
            status = 12;
          else
          {
            tre_literal_t *p = (*result)->obj;
            p->class = lit->class;
            p->neg_classes = lit->neg_classes;
          }
          if (pos > (*max_pos))
            *max_pos = pos;
          break;
        }

        case UNION:
        {
          tre_union_t *uni = node->obj;
          tre_union_t *tmp;
          *result = tre_ast_new_union(mem, uni->left, uni->right);
          if ((*result) == ((void *) 0))
          {
            status = 12;
            break;
          }
          tmp = (*result)->obj;
          result = &tmp->left;
          {
            status = tre_stack_push_voidptr(stack, uni->right);
            if (status != 0)
              break;
          }
          ;
          {
            status = tre_stack_push_int(stack, COPY_RECURSE);
            if (status != 0)
              break;
          }
          ;
          {
            status = tre_stack_push_voidptr(stack, &tmp->right);
            if (status != 0)
              break;
          }
          ;
          {
            status = tre_stack_push_int(stack, COPY_SET_RESULT_PTR);
            if (status != 0)
              break;
          }
          ;
          {
            status = tre_stack_push_voidptr(stack, uni->left);
            if (status != 0)
              break;
          }
          ;
          {
            status = tre_stack_push_int(stack, COPY_RECURSE);
            if (status != 0)
              break;
          }
          ;
          break;
        }

        case CATENATION:
        {
          tre_catenation_t *cat = node->obj;
          tre_catenation_t *tmp;
          *result = tre_ast_new_catenation(mem, cat->left, cat->right);
          if ((*result) == ((void *) 0))
          {
            status = 12;
            break;
          }
          tmp = (*result)->obj;
          tmp->left = (void *) 0;
          tmp->right = (void *) 0;
          result = &tmp->left;
          {
            status = tre_stack_push_voidptr(stack, cat->right);
            if (status != 0)
              break;
          }
          ;
          {
            status = tre_stack_push_int(stack, COPY_RECURSE);
            if (status != 0)
              break;
          }
          ;
          {
            status = tre_stack_push_voidptr(stack, &tmp->right);
            if (status != 0)
              break;
          }
          ;
          {
            status = tre_stack_push_int(stack, COPY_SET_RESULT_PTR);
            if (status != 0)
              break;
          }
          ;
          {
            status = tre_stack_push_voidptr(stack, cat->left);
            if (status != 0)
              break;
          }
          ;
          {
            status = tre_stack_push_int(stack, COPY_RECURSE);
            if (status != 0)
              break;
          }
          ;
          break;
        }

        case ITERATION:
        {
          tre_iteration_t *iter = node->obj;
          {
            status = tre_stack_push_voidptr(stack, iter->arg);
            if (status != 0)
              break;
          }
          ;
          {
            status = tre_stack_push_int(stack, COPY_RECURSE);
            if (status != 0)
              break;
          }
          ;
          *result = tre_ast_new_iter(mem, iter->arg, iter->min, iter->max, iter->minimal);
          if ((*result) == ((void *) 0))
          {
            status = 12;
            break;
          }
          iter = (*result)->obj;
          result = &iter->arg;
          break;
        }

        default:
          (void) 0;
          break;

      }

        break;

    }

  }

  *pos_add += num_copied;
  return status;
}

typedef enum 
{
  EXPAND_RECURSE,
  EXPAND_AFTER_ITER
} tre_expand_ast_symbol_t;
reg_errcode_t tre_expand_ast(tre_mem_t mem, tre_stack_t *stack, tre_ast_node_t *ast, int *position, tre_tag_direction_t *tag_directions)
{
  reg_errcode_t status = 0;
  int bottom = tre_stack_num_objects(stack);
  int pos_add = 0;
  int pos_add_total = 0;
  int max_pos = 0;
  int iter_depth = 0;
  {
    reg_errcode_t _status;
    _status = tre_stack_push_voidptr(stack, ast);
    if (_status != 0)
      return _status;
  }
  ;
  {
    reg_errcode_t _status;
    _status = tre_stack_push_int(stack, EXPAND_RECURSE);
    if (_status != 0)
      return _status;
  }
  ;
  while ((status == 0) && (tre_stack_num_objects(stack) > bottom))
  {
    tre_ast_node_t *node;
    tre_expand_ast_symbol_t symbol;
    if (status != 0)
      break;
    symbol = (tre_expand_ast_symbol_t) tre_stack_pop_int(stack);
    node = tre_stack_pop_voidptr(stack);
    switch (symbol)
    {
      case EXPAND_RECURSE:
        switch (node->type)
      {
        case LITERAL:
        {
          tre_literal_t *lit = node->obj;
          if ((!(lit->code_min < 0)) || (lit->code_min == (-4)))
          {
            lit->position += pos_add;
            if (lit->position > max_pos)
              max_pos = lit->position;
          }
          break;
        }

        case UNION:
        {
          tre_union_t *uni = node->obj;
          {
            status = tre_stack_push_voidptr(stack, uni->right);
            if (status != 0)
              break;
          }
          ;
          {
            status = tre_stack_push_int(stack, EXPAND_RECURSE);
            if (status != 0)
              break;
          }
          ;
          {
            status = tre_stack_push_voidptr(stack, uni->left);
            if (status != 0)
              break;
          }
          ;
          {
            status = tre_stack_push_int(stack, EXPAND_RECURSE);
            if (status != 0)
              break;
          }
          ;
          break;
        }

        case CATENATION:
        {
          tre_catenation_t *cat = node->obj;
          {
            status = tre_stack_push_voidptr(stack, cat->right);
            if (status != 0)
              break;
          }
          ;
          {
            status = tre_stack_push_int(stack, EXPAND_RECURSE);
            if (status != 0)
              break;
          }
          ;
          {
            status = tre_stack_push_voidptr(stack, cat->left);
            if (status != 0)
              break;
          }
          ;
          {
            status = tre_stack_push_int(stack, EXPAND_RECURSE);
            if (status != 0)
              break;
          }
          ;
          break;
        }

        case ITERATION:
        {
          tre_iteration_t *iter = node->obj;
          {
            status = tre_stack_push_int(stack, pos_add);
            if (status != 0)
              break;
          }
          ;
          {
            status = tre_stack_push_voidptr(stack, node);
            if (status != 0)
              break;
          }
          ;
          {
            status = tre_stack_push_int(stack, EXPAND_AFTER_ITER);
            if (status != 0)
              break;
          }
          ;
          {
            status = tre_stack_push_voidptr(stack, iter->arg);
            if (status != 0)
              break;
          }
          ;
          {
            status = tre_stack_push_int(stack, EXPAND_RECURSE);
            if (status != 0)
              break;
          }
          ;
          if ((iter->min > 1) || (iter->max > 1))
            pos_add = 0;
          iter_depth++;
          break;
        }

        default:
          (void) 0;
          break;

      }

        break;

      case EXPAND_AFTER_ITER:
      {
        tre_iteration_t *iter = node->obj;
        int pos_add_last;
        pos_add = tre_stack_pop_int(stack);
        pos_add_last = pos_add;
        if ((iter->min > 1) || (iter->max > 1))
        {
          tre_ast_node_t *seq1 = (void *) 0;
          tre_ast_node_t *seq2 = (void *) 0;
          int j;
          int pos_add_save = pos_add;
          for (j = 0; j < iter->min; j++)
          {
            tre_ast_node_t *copy;
            int flags = ((j + 1) < iter->min) ? (1) : (2);
            pos_add_save = pos_add;
            status = tre_copy_ast(mem, stack, iter->arg, flags, &pos_add, tag_directions, &copy, &max_pos);
            if (status != 0)
              return status;
            if (seq1 != ((void *) 0))
              seq1 = tre_ast_new_catenation(mem, seq1, copy);
            else
              seq1 = copy;
            if (seq1 == ((void *) 0))
              return 12;
          }

          if (iter->max == (-1))
          {
            pos_add_save = pos_add;
            status = tre_copy_ast(mem, stack, iter->arg, 0, &pos_add, (void *) 0, &seq2, &max_pos);
            if (status != 0)
              return status;
            seq2 = tre_ast_new_iter(mem, seq2, 0, -1, 0);
            if (seq2 == ((void *) 0))
              return 12;
          }
          else
          {
            for (j = iter->min; j < iter->max; j++)
            {
              tre_ast_node_t *tmp;
              tre_ast_node_t *copy;
              pos_add_save = pos_add;
              status = tre_copy_ast(mem, stack, iter->arg, 0, &pos_add, (void *) 0, &copy, &max_pos);
              if (status != 0)
                return status;
              if (seq2 != ((void *) 0))
                seq2 = tre_ast_new_catenation(mem, copy, seq2);
              else
                seq2 = copy;
              if (seq2 == ((void *) 0))
                return 12;
              tmp = tre_ast_new_literal(mem, -1, -1, -1);
              if (tmp == ((void *) 0))
                return 12;
              seq2 = tre_ast_new_union(mem, tmp, seq2);
              if (seq2 == ((void *) 0))
                return 12;
            }

          }
          pos_add = pos_add_save;
          if (seq1 == ((void *) 0))
            seq1 = seq2;
          else
            if (seq2 != ((void *) 0))
            seq1 = tre_ast_new_catenation(mem, seq1, seq2);
          if (seq1 == ((void *) 0))
            return 12;
          node->obj = seq1->obj;
          node->type = seq1->type;
        }
        iter_depth--;
        pos_add_total += pos_add - pos_add_last;
        if (iter_depth == 0)
          pos_add = pos_add_total;
        break;
      }

      default:
        (void) 0;
        break;

    }

  }

  *position += pos_add_total;
  if (max_pos > (*position))
    *position = max_pos;
  return status;
}


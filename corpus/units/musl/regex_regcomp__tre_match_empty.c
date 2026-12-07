typedef unsigned long size_t;
void *realloc(void *, size_t);
typedef unsigned long wctype_t;
typedef int reg_errcode_t;
typedef wctype_t tre_ctype_t;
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
typedef struct tre_stack_rec tre_stack_t;
static int tre_stack_num_objects(tre_stack_t *s);
static reg_errcode_t tre_stack_push_voidptr(tre_stack_t *s, void *value);
static void *tre_stack_pop_voidptr(tre_stack_t *s);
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

static reg_errcode_t tre_stack_push_voidptr(tre_stack_t *s, void *value)
{
  union tre_stack_item item;
  item.voidptr_value = value;
  return tre_stack_push(s, item);
}

static void *tre_stack_pop_voidptr(tre_stack_t *s)
{
  return s->stack[--s->ptr].voidptr_value;
}

reg_errcode_t tre_match_empty(tre_stack_t *stack, tre_ast_node_t *node, int *tags, int *assertions, int *num_tags_seen)
{
  tre_literal_t *lit;
  tre_union_t *uni;
  tre_catenation_t *cat;
  tre_iteration_t *iter;
  int i;
  int bottom = tre_stack_num_objects(stack);
  reg_errcode_t status = 0;
  if (num_tags_seen)
    *num_tags_seen = 0;
  status = tre_stack_push_voidptr(stack, node);
  while ((status == 0) && (tre_stack_num_objects(stack) > bottom))
  {
    node = tre_stack_pop_voidptr(stack);
    switch (node->type)
    {
      case LITERAL:
        lit = (tre_literal_t *) node->obj;
        switch (lit->code_min)
      {
        case -3:
          if (lit->code_max >= 0)
        {
          if (tags != ((void *) 0))
          {
            for (i = 0; tags[i] >= 0; i++)
              if (tags[i] == lit->code_max)
              break;

            if (tags[i] < 0)
            {
              tags[i] = lit->code_max;
              tags[i + 1] = -1;
            }
          }
          if (num_tags_seen)
            (*num_tags_seen)++;
        }
          break;

        case -2:
          (void) 0;
          if (assertions != ((void *) 0))
          *assertions |= lit->code_max;
          break;

        case -1:
          break;

        default:
          (void) 0;
          break;

      }

        break;

      case UNION:
        uni = (tre_union_t *) node->obj;
        if (uni->left->nullable)
      {
        status = tre_stack_push_voidptr(stack, uni->left);
        if (status != 0)
          break;
      }
      else
        if (uni->right->nullable)
      {
        status = tre_stack_push_voidptr(stack, uni->right);
        if (status != 0)
          break;
      }
      else
        (void) 0;
        break;

      case CATENATION:
        cat = (tre_catenation_t *) node->obj;
        (void) 0;
        (void) 0;
      {
        status = tre_stack_push_voidptr(stack, cat->left);
        if (status != 0)
          break;
      }
        ;
      {
        status = tre_stack_push_voidptr(stack, cat->right);
        if (status != 0)
          break;
      }
        ;
        break;

      case ITERATION:
        iter = (tre_iteration_t *) node->obj;
        if (iter->arg->nullable)
      {
        status = tre_stack_push_voidptr(stack, iter->arg);
        if (status != 0)
          break;
      }
        ;
        break;

      default:
        (void) 0;
        break;

    }

  }

  return status;
}


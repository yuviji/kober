typedef unsigned long size_t;
void *malloc(size_t);
void *realloc(void *, size_t);
void free(void *);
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

static tre_pos_and_tags_t *tre_set_empty(tre_mem_t mem)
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

static tre_pos_and_tags_t *tre_set_one(tre_mem_t mem, int position, int code_min, int code_max, tre_ctype_t class, tre_ctype_t *neg_classes, int backref)
{
  tre_pos_and_tags_t *new_set;
  new_set = __tre_mem_alloc_impl(mem, 0, (void *) 0, 1, (sizeof(*new_set)) * 2);
  if (new_set == ((void *) 0))
    return (void *) 0;
  new_set[0].position = position;
  new_set[0].code_min = code_min;
  new_set[0].code_max = code_max;
  new_set[0].class = class;
  new_set[0].neg_classes = neg_classes;
  new_set[0].backref = backref;
  new_set[1].position = -1;
  new_set[1].code_min = -1;
  new_set[1].code_max = -1;
  return new_set;
}

static tre_pos_and_tags_t *tre_set_union(tre_mem_t mem, tre_pos_and_tags_t *set1, tre_pos_and_tags_t *set2, int *tags, int assertions)
{
  int s1;
  int s2;
  int i;
  int j;
  tre_pos_and_tags_t *new_set;
  int *new_tags;
  int num_tags;
  for (num_tags = 0; (tags != ((void *) 0)) && (tags[num_tags] >= 0); num_tags++)
    ;

  for (s1 = 0; set1[s1].position >= 0; s1++)
    ;

  for (s2 = 0; set2[s2].position >= 0; s2++)
    ;

  new_set = __tre_mem_alloc_impl(mem, 0, (void *) 0, 1, (sizeof(*new_set)) * ((s1 + s2) + 1));
  if (!new_set)
    return (void *) 0;
  for (s1 = 0; set1[s1].position >= 0; s1++)
  {
    new_set[s1].position = set1[s1].position;
    new_set[s1].code_min = set1[s1].code_min;
    new_set[s1].code_max = set1[s1].code_max;
    new_set[s1].assertions = set1[s1].assertions | assertions;
    new_set[s1].class = set1[s1].class;
    new_set[s1].neg_classes = set1[s1].neg_classes;
    new_set[s1].backref = set1[s1].backref;
    if ((set1[s1].tags == ((void *) 0)) && (tags == ((void *) 0)))
      new_set[s1].tags = (void *) 0;
    else
    {
      for (i = 0; (set1[s1].tags != ((void *) 0)) && (set1[s1].tags[i] >= 0); i++)
        ;

      new_tags = __tre_mem_alloc_impl(mem, 0, (void *) 0, 0, (sizeof(*new_tags)) * ((i + num_tags) + 1));
      if (new_tags == ((void *) 0))
        return (void *) 0;
      for (j = 0; j < i; j++)
        new_tags[j] = set1[s1].tags[j];

      for (i = 0; i < num_tags; i++)
        new_tags[j + i] = tags[i];

      new_tags[j + i] = -1;
      new_set[s1].tags = new_tags;
    }
  }

  for (s2 = 0; set2[s2].position >= 0; s2++)
  {
    new_set[s1 + s2].position = set2[s2].position;
    new_set[s1 + s2].code_min = set2[s2].code_min;
    new_set[s1 + s2].code_max = set2[s2].code_max;
    new_set[s1 + s2].assertions = set2[s2].assertions;
    new_set[s1 + s2].class = set2[s2].class;
    new_set[s1 + s2].neg_classes = set2[s2].neg_classes;
    new_set[s1 + s2].backref = set2[s2].backref;
    if (set2[s2].tags == ((void *) 0))
      new_set[s1 + s2].tags = (void *) 0;
    else
    {
      for (i = 0; set2[s2].tags[i] >= 0; i++)
        ;

      new_tags = __tre_mem_alloc_impl(mem, 0, (void *) 0, 0, (sizeof(*new_tags)) * (i + 1));
      if (new_tags == ((void *) 0))
        return (void *) 0;
      for (j = 0; j < i; j++)
        new_tags[j] = set2[s2].tags[j];

      new_tags[j] = -1;
      new_set[s1 + s2].tags = new_tags;
    }
  }

  new_set[s1 + s2].position = -1;
  return new_set;
}

static reg_errcode_t tre_match_empty(tre_stack_t *stack, tre_ast_node_t *node, int *tags, int *assertions, int *num_tags_seen)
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

typedef enum 
{
  NFL_RECURSE,
  NFL_POST_UNION,
  NFL_POST_CATENATION,
  NFL_POST_ITERATION
} tre_nfl_stack_symbol_t;
reg_errcode_t tre_compute_nfl(tre_mem_t mem, tre_stack_t *stack, tre_ast_node_t *tree)
{
  int bottom = tre_stack_num_objects(stack);
  {
    reg_errcode_t _status;
    _status = tre_stack_push_voidptr(stack, tree);
    if (_status != 0)
      return _status;
  }
  ;
  {
    reg_errcode_t _status;
    _status = tre_stack_push_int(stack, NFL_RECURSE);
    if (_status != 0)
      return _status;
  }
  ;
  while (tre_stack_num_objects(stack) > bottom)
  {
    tre_nfl_stack_symbol_t symbol;
    tre_ast_node_t *node;
    symbol = (tre_nfl_stack_symbol_t) tre_stack_pop_int(stack);
    node = tre_stack_pop_voidptr(stack);
    switch (symbol)
    {
      case NFL_RECURSE:
        switch (node->type)
      {
        case LITERAL:
        {
          tre_literal_t *lit = (tre_literal_t *) node->obj;
          if (lit->code_min == (-4))
          {
            node->nullable = 0;
            node->firstpos = tre_set_one(mem, lit->position, 0, 0x10ffff, 0, (void *) 0, -1);
            if (!node->firstpos)
              return 12;
            node->lastpos = tre_set_one(mem, lit->position, 0, 0x10ffff, 0, (void *) 0, (int) lit->code_max);
            if (!node->lastpos)
              return 12;
          }
          else
            if (lit->code_min < 0)
          {
            node->nullable = 1;
            node->firstpos = tre_set_empty(mem);
            if (!node->firstpos)
              return 12;
            node->lastpos = tre_set_empty(mem);
            if (!node->lastpos)
              return 12;
          }
          else
          {
            node->nullable = 0;
            node->firstpos = tre_set_one(mem, lit->position, (int) lit->code_min, (int) lit->code_max, 0, (void *) 0, -1);
            if (!node->firstpos)
              return 12;
            node->lastpos = tre_set_one(mem, lit->position, (int) lit->code_min, (int) lit->code_max, lit->class, lit->neg_classes, -1);
            if (!node->lastpos)
              return 12;
          }
          break;
        }

        case UNION:
        {
          reg_errcode_t _status;
          _status = tre_stack_push_voidptr(stack, node);
          if (_status != 0)
            return _status;
        }
          ;
        {
          reg_errcode_t _status;
          _status = tre_stack_push_int(stack, NFL_POST_UNION);
          if (_status != 0)
            return _status;
        }
          ;
        {
          reg_errcode_t _status;
          _status = tre_stack_push_voidptr(stack, ((tre_union_t *) node->obj)->right);
          if (_status != 0)
            return _status;
        }
          ;
        {
          reg_errcode_t _status;
          _status = tre_stack_push_int(stack, NFL_RECURSE);
          if (_status != 0)
            return _status;
        }
          ;
        {
          reg_errcode_t _status;
          _status = tre_stack_push_voidptr(stack, ((tre_union_t *) node->obj)->left);
          if (_status != 0)
            return _status;
        }
          ;
        {
          reg_errcode_t _status;
          _status = tre_stack_push_int(stack, NFL_RECURSE);
          if (_status != 0)
            return _status;
        }
          ;
          break;

        case CATENATION:
        {
          reg_errcode_t _status;
          _status = tre_stack_push_voidptr(stack, node);
          if (_status != 0)
            return _status;
        }
          ;
        {
          reg_errcode_t _status;
          _status = tre_stack_push_int(stack, NFL_POST_CATENATION);
          if (_status != 0)
            return _status;
        }
          ;
        {
          reg_errcode_t _status;
          _status = tre_stack_push_voidptr(stack, ((tre_catenation_t *) node->obj)->right);
          if (_status != 0)
            return _status;
        }
          ;
        {
          reg_errcode_t _status;
          _status = tre_stack_push_int(stack, NFL_RECURSE);
          if (_status != 0)
            return _status;
        }
          ;
        {
          reg_errcode_t _status;
          _status = tre_stack_push_voidptr(stack, ((tre_catenation_t *) node->obj)->left);
          if (_status != 0)
            return _status;
        }
          ;
        {
          reg_errcode_t _status;
          _status = tre_stack_push_int(stack, NFL_RECURSE);
          if (_status != 0)
            return _status;
        }
          ;
          break;

        case ITERATION:
        {
          reg_errcode_t _status;
          _status = tre_stack_push_voidptr(stack, node);
          if (_status != 0)
            return _status;
        }
          ;
        {
          reg_errcode_t _status;
          _status = tre_stack_push_int(stack, NFL_POST_ITERATION);
          if (_status != 0)
            return _status;
        }
          ;
        {
          reg_errcode_t _status;
          _status = tre_stack_push_voidptr(stack, ((tre_iteration_t *) node->obj)->arg);
          if (_status != 0)
            return _status;
        }
          ;
        {
          reg_errcode_t _status;
          _status = tre_stack_push_int(stack, NFL_RECURSE);
          if (_status != 0)
            return _status;
        }
          ;
          break;

      }

        break;

      case NFL_POST_UNION:
      {
        tre_union_t *uni = (tre_union_t *) node->obj;
        node->nullable = uni->left->nullable || uni->right->nullable;
        node->firstpos = tre_set_union(mem, uni->left->firstpos, uni->right->firstpos, (void *) 0, 0);
        if (!node->firstpos)
          return 12;
        node->lastpos = tre_set_union(mem, uni->left->lastpos, uni->right->lastpos, (void *) 0, 0);
        if (!node->lastpos)
          return 12;
        break;
      }

      case NFL_POST_ITERATION:
      {
        tre_iteration_t *iter = (tre_iteration_t *) node->obj;
        if ((iter->min == 0) || iter->arg->nullable)
          node->nullable = 1;
        else
          node->nullable = 0;
        node->firstpos = iter->arg->firstpos;
        node->lastpos = iter->arg->lastpos;
        break;
      }

      case NFL_POST_CATENATION:
      {
        int num_tags;
        int *tags;
        int assertions;
        reg_errcode_t status;
        tre_catenation_t *cat = node->obj;
        node->nullable = cat->left->nullable && cat->right->nullable;
        if (cat->left->nullable)
        {
          status = tre_match_empty(stack, cat->left, (void *) 0, (void *) 0, &num_tags);
          if (status != 0)
            return status;
          tags = malloc((sizeof(*tags)) * (num_tags + 1));
          if (!tags)
            return 12;
          tags[0] = -1;
          assertions = 0;
          status = tre_match_empty(stack, cat->left, tags, &assertions, (void *) 0);
          if (status != 0)
          {
            free(tags);
            return status;
          }
          node->firstpos = tre_set_union(mem, cat->right->firstpos, cat->left->firstpos, tags, assertions);
          free(tags);
          if (!node->firstpos)
            return 12;
        }
        else
        {
          node->firstpos = cat->left->firstpos;
        }
        if (cat->right->nullable)
        {
          status = tre_match_empty(stack, cat->right, (void *) 0, (void *) 0, &num_tags);
          if (status != 0)
            return status;
          tags = malloc((sizeof(int)) * (num_tags + 1));
          if (!tags)
            return 12;
          tags[0] = -1;
          assertions = 0;
          status = tre_match_empty(stack, cat->right, tags, &assertions, (void *) 0);
          if (status != 0)
          {
            free(tags);
            return status;
          }
          node->lastpos = tre_set_union(mem, cat->left->lastpos, cat->right->lastpos, tags, assertions);
          free(tags);
          if (!node->lastpos)
            return 12;
        }
        else
        {
          node->lastpos = cat->right->lastpos;
        }
        break;
      }

      default:
        (void) 0;
        break;

    }

  }

  return 0;
}


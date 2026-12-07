typedef unsigned long size_t;
void *malloc(size_t);
void *realloc(void *, size_t);
void free(void *);
typedef unsigned int wint_t;
typedef unsigned long wctype_t;
typedef int reg_errcode_t;
typedef wint_t tre_cint_t;
typedef wctype_t tre_ctype_t;
typedef struct tnfa_transition tre_tnfa_transition_t;
struct tnfa_transition
{
  tre_cint_t code_min;
  tre_cint_t code_max;
  tre_tnfa_transition_t *state;
  int state_id;
  int *tags;
  int assertions;
  union 
  {
    tre_ctype_t class;
    int backref;
  } u;
  tre_ctype_t *neg_classes;
};
typedef enum 
{
  TRE_TAG_MINIMIZE = 0,
  TRE_TAG_MAXIMIZE = 1
} tre_tag_direction_t;
struct tre_submatch_data
{
  int so_tag;
  int eo_tag;
  int *parents;
};
typedef struct tre_submatch_data tre_submatch_data_t;
typedef struct tnfa tre_tnfa_t;
struct tnfa
{
  tre_tnfa_transition_t *transitions;
  unsigned int num_transitions;
  tre_tnfa_transition_t *initial;
  tre_tnfa_transition_t *final;
  tre_submatch_data_t *submatch_data;
  char *firstpos_chars;
  int first_char;
  unsigned int num_submatches;
  tre_tag_direction_t *tag_directions;
  int *minimal_tags;
  int num_tags;
  int num_minimals;
  int end_tag;
  int num_states;
  int cflags;
  int have_backrefs;
  int have_approx;
};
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

static reg_errcode_t tre_add_tag_left(tre_mem_t mem, tre_ast_node_t *node, int tag_id)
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

static reg_errcode_t tre_add_tag_right(tre_mem_t mem, tre_ast_node_t *node, int tag_id)
{
  tre_catenation_t *c;
  c = __tre_mem_alloc_impl(mem, 0, (void *) 0, 0, sizeof(*c));
  if (c == ((void *) 0))
    return 12;
  c->right = tre_ast_new_literal(mem, -3, tag_id, -1);
  if (c->right == ((void *) 0))
    return 12;
  c->left = __tre_mem_alloc_impl(mem, 0, (void *) 0, 0, sizeof(tre_ast_node_t));
  if (c->left == ((void *) 0))
    return 12;
  c->left->obj = node->obj;
  c->left->type = node->type;
  c->left->nullable = -1;
  c->left->submatch_id = -1;
  c->left->firstpos = (void *) 0;
  c->left->lastpos = (void *) 0;
  c->left->num_tags = 0;
  c->left->num_submatches = 0;
  node->obj = c;
  node->type = CATENATION;
  return 0;
}

typedef enum 
{
  ADDTAGS_RECURSE,
  ADDTAGS_AFTER_ITERATION,
  ADDTAGS_AFTER_UNION_LEFT,
  ADDTAGS_AFTER_UNION_RIGHT,
  ADDTAGS_AFTER_CAT_LEFT,
  ADDTAGS_AFTER_CAT_RIGHT,
  ADDTAGS_SET_SUBMATCH_END
} tre_addtags_symbol_t;
typedef struct 
{
  int tag;
  int next_tag;
} tre_tag_states_t;
static void tre_purge_regset(int *regset, tre_tnfa_t *tnfa, int tag)
{
  int i;
  for (i = 0; regset[i] >= 0; i++)
  {
    int id = regset[i] / 2;
    int start = !(regset[i] % 2);
    if (start)
      tnfa->submatch_data[id].so_tag = tag;
    else
      tnfa->submatch_data[id].eo_tag = tag;
  }

  regset[0] = -1;
}

reg_errcode_t tre_add_tags(tre_mem_t mem, tre_stack_t *stack, tre_ast_node_t *tree, tre_tnfa_t *tnfa)
{
  reg_errcode_t status = 0;
  tre_addtags_symbol_t symbol;
  tre_ast_node_t *node = tree;
  int bottom = tre_stack_num_objects(stack);
  int first_pass = (mem == ((void *) 0)) || (tnfa == ((void *) 0));
  int *regset;
  int *orig_regset;
  int num_tags = 0;
  int num_minimals = 0;
  int tag = 0;
  int next_tag = 1;
  int *parents;
  int minimal_tag = -1;
  tre_tag_states_t *saved_states;
  tre_tag_direction_t direction = TRE_TAG_MINIMIZE;
  if (!first_pass)
  {
    tnfa->end_tag = 0;
    tnfa->minimal_tags[0] = -1;
  }
  regset = malloc((sizeof(*regset)) * ((tnfa->num_submatches + 1) * 2));
  if (regset == ((void *) 0))
    return 12;
  regset[0] = -1;
  orig_regset = regset;
  parents = malloc((sizeof(*parents)) * (tnfa->num_submatches + 1));
  if (parents == ((void *) 0))
  {
    free(regset);
    return 12;
  }
  parents[0] = -1;
  saved_states = malloc((sizeof(*saved_states)) * (tnfa->num_submatches + 1));
  if (saved_states == ((void *) 0))
  {
    free(regset);
    free(parents);
    return 12;
  }
  else
  {
    unsigned int i;
    for (i = 0; i <= tnfa->num_submatches; i++)
      saved_states[i].tag = -1;

  }
  do
  {
    status = tre_stack_push_voidptr(stack, node);
  }
  while (0);
  do
  {
    status = tre_stack_push_int(stack, ADDTAGS_RECURSE);
  }
  while (0);
  while (tre_stack_num_objects(stack) > bottom)
  {
    if (status != 0)
      break;
    symbol = (tre_addtags_symbol_t) tre_stack_pop_int(stack);
    switch (symbol)
    {
      case ADDTAGS_SET_SUBMATCH_END:
      {
        int id = tre_stack_pop_int(stack);
        int i;
        for (i = 0; regset[i] >= 0; i++)
          ;

        regset[i] = (id * 2) + 1;
        regset[i + 1] = -1;
        for (i = 0; parents[i] >= 0; i++)
          ;

        parents[i - 1] = -1;
        break;
      }

      case ADDTAGS_RECURSE:
        node = tre_stack_pop_voidptr(stack);
        if (node->submatch_id >= 0)
      {
        int id = node->submatch_id;
        int i;
        for (i = 0; regset[i] >= 0; i++)
          ;

        regset[i] = id * 2;
        regset[i + 1] = -1;
        if (!first_pass)
        {
          for (i = 0; parents[i] >= 0; i++)
            ;

          tnfa->submatch_data[id].parents = (void *) 0;
          if (i > 0)
          {
            int *p = malloc((sizeof(*p)) * (i + 1));
            if (p == ((void *) 0))
            {
              status = 12;
              break;
            }
            (void) 0;
            tnfa->submatch_data[id].parents = p;
            for (i = 0; parents[i] >= 0; i++)
              p[i] = parents[i];

            p[i] = -1;
          }
        }
        {
          status = tre_stack_push_int(stack, node->submatch_id);
          if (status != 0)
            break;
        }
        ;
        {
          status = tre_stack_push_int(stack, ADDTAGS_SET_SUBMATCH_END);
          if (status != 0)
            break;
        }
        ;
      }
        switch (node->type)
      {
        case LITERAL:
        {
          tre_literal_t *lit = node->obj;
          if ((!(lit->code_min < 0)) || (lit->code_min == (-4)))
          {
            int i;
            if (regset[0] >= 0)
            {
              if (!first_pass)
              {
                status = tre_add_tag_left(mem, node, tag);
                tnfa->tag_directions[tag] = direction;
                if (minimal_tag >= 0)
                {
                  for (i = 0; tnfa->minimal_tags[i] >= 0; i++)
                    ;

                  tnfa->minimal_tags[i] = tag;
                  tnfa->minimal_tags[i + 1] = minimal_tag;
                  tnfa->minimal_tags[i + 2] = -1;
                  minimal_tag = -1;
                  num_minimals++;
                }
                tre_purge_regset(regset, tnfa, tag);
              }
              else
              {
                node->num_tags = 1;
              }
              regset[0] = -1;
              tag = next_tag;
              num_tags++;
              next_tag++;
            }
          }
          else
          {
            (void) 0;
          }
          break;
        }

        case CATENATION:
        {
          tre_catenation_t *cat = node->obj;
          tre_ast_node_t *left = cat->left;
          tre_ast_node_t *right = cat->right;
          int reserved_tag = -1;
          {
            status = tre_stack_push_voidptr(stack, node);
            if (status != 0)
              break;
          }
          ;
          {
            status = tre_stack_push_int(stack, ADDTAGS_AFTER_CAT_RIGHT);
            if (status != 0)
              break;
          }
          ;
          {
            status = tre_stack_push_voidptr(stack, right);
            if (status != 0)
              break;
          }
          ;
          {
            status = tre_stack_push_int(stack, ADDTAGS_RECURSE);
            if (status != 0)
              break;
          }
          ;
          {
            status = tre_stack_push_int(stack, next_tag + left->num_tags);
            if (status != 0)
              break;
          }
          ;
          if ((left->num_tags > 0) && (right->num_tags > 0))
          {
            reserved_tag = next_tag;
            next_tag++;
          }
          {
            status = tre_stack_push_int(stack, reserved_tag);
            if (status != 0)
              break;
          }
          ;
          {
            status = tre_stack_push_int(stack, ADDTAGS_AFTER_CAT_LEFT);
            if (status != 0)
              break;
          }
          ;
          {
            status = tre_stack_push_voidptr(stack, left);
            if (status != 0)
              break;
          }
          ;
          {
            status = tre_stack_push_int(stack, ADDTAGS_RECURSE);
            if (status != 0)
              break;
          }
          ;
        }
          break;

        case ITERATION:
        {
          tre_iteration_t *iter = node->obj;
          if (first_pass)
          {
            {
              status = tre_stack_push_int(stack, (regset[0] >= 0) || iter->minimal);
              if (status != 0)
                break;
            }
            ;
          }
          else
          {
            {
              status = tre_stack_push_int(stack, tag);
              if (status != 0)
                break;
            }
            ;
            {
              status = tre_stack_push_int(stack, iter->minimal);
              if (status != 0)
                break;
            }
            ;
          }
          {
            status = tre_stack_push_voidptr(stack, node);
            if (status != 0)
              break;
          }
          ;
          {
            status = tre_stack_push_int(stack, ADDTAGS_AFTER_ITERATION);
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
            status = tre_stack_push_int(stack, ADDTAGS_RECURSE);
            if (status != 0)
              break;
          }
          ;
          if ((regset[0] >= 0) || iter->minimal)
          {
            if (!first_pass)
            {
              int i;
              status = tre_add_tag_left(mem, node, tag);
              if (iter->minimal)
                tnfa->tag_directions[tag] = TRE_TAG_MAXIMIZE;
              else
                tnfa->tag_directions[tag] = direction;
              if (minimal_tag >= 0)
              {
                for (i = 0; tnfa->minimal_tags[i] >= 0; i++)
                  ;

                tnfa->minimal_tags[i] = tag;
                tnfa->minimal_tags[i + 1] = minimal_tag;
                tnfa->minimal_tags[i + 2] = -1;
                minimal_tag = -1;
                num_minimals++;
              }
              tre_purge_regset(regset, tnfa, tag);
            }
            regset[0] = -1;
            tag = next_tag;
            num_tags++;
            next_tag++;
          }
          direction = TRE_TAG_MINIMIZE;
        }
          break;

        case UNION:
        {
          tre_union_t *uni = node->obj;
          tre_ast_node_t *left = uni->left;
          tre_ast_node_t *right = uni->right;
          int left_tag;
          int right_tag;
          if (regset[0] >= 0)
          {
            left_tag = next_tag;
            right_tag = next_tag + 1;
          }
          else
          {
            left_tag = tag;
            right_tag = next_tag;
          }
          {
            status = tre_stack_push_int(stack, right_tag);
            if (status != 0)
              break;
          }
          ;
          {
            status = tre_stack_push_int(stack, left_tag);
            if (status != 0)
              break;
          }
          ;
          {
            status = tre_stack_push_voidptr(stack, regset);
            if (status != 0)
              break;
          }
          ;
          {
            status = tre_stack_push_int(stack, regset[0] >= 0);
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
            status = tre_stack_push_voidptr(stack, right);
            if (status != 0)
              break;
          }
          ;
          {
            status = tre_stack_push_voidptr(stack, left);
            if (status != 0)
              break;
          }
          ;
          {
            status = tre_stack_push_int(stack, ADDTAGS_AFTER_UNION_RIGHT);
            if (status != 0)
              break;
          }
          ;
          {
            status = tre_stack_push_voidptr(stack, right);
            if (status != 0)
              break;
          }
          ;
          {
            status = tre_stack_push_int(stack, ADDTAGS_RECURSE);
            if (status != 0)
              break;
          }
          ;
          {
            status = tre_stack_push_int(stack, ADDTAGS_AFTER_UNION_LEFT);
            if (status != 0)
              break;
          }
          ;
          {
            status = tre_stack_push_voidptr(stack, left);
            if (status != 0)
              break;
          }
          ;
          {
            status = tre_stack_push_int(stack, ADDTAGS_RECURSE);
            if (status != 0)
              break;
          }
          ;
          if (regset[0] >= 0)
          {
            if (!first_pass)
            {
              int i;
              status = tre_add_tag_left(mem, node, tag);
              tnfa->tag_directions[tag] = direction;
              if (minimal_tag >= 0)
              {
                for (i = 0; tnfa->minimal_tags[i] >= 0; i++)
                  ;

                tnfa->minimal_tags[i] = tag;
                tnfa->minimal_tags[i + 1] = minimal_tag;
                tnfa->minimal_tags[i + 2] = -1;
                minimal_tag = -1;
                num_minimals++;
              }
              tre_purge_regset(regset, tnfa, tag);
            }
            regset[0] = -1;
            tag = next_tag;
            num_tags++;
            next_tag++;
          }
          if (node->num_submatches > 0)
          {
            next_tag++;
            tag = next_tag;
            next_tag++;
          }
          break;
        }

      }

        if (node->submatch_id >= 0)
      {
        int i;
        for (i = 0; parents[i] >= 0; i++)
          ;

        parents[i] = node->submatch_id;
        parents[i + 1] = -1;
      }
        break;

      case ADDTAGS_AFTER_ITERATION:
      {
        int minimal = 0;
        int enter_tag;
        node = tre_stack_pop_voidptr(stack);
        if (first_pass)
        {
          node->num_tags = ((tre_iteration_t *) node->obj)->arg->num_tags + tre_stack_pop_int(stack);
          minimal_tag = -1;
        }
        else
        {
          minimal = tre_stack_pop_int(stack);
          enter_tag = tre_stack_pop_int(stack);
          if (minimal)
            minimal_tag = enter_tag;
        }
        if (!first_pass)
        {
          if (minimal)
            direction = TRE_TAG_MINIMIZE;
          else
            direction = TRE_TAG_MAXIMIZE;
        }
        break;
      }

      case ADDTAGS_AFTER_CAT_LEFT:
      {
        int new_tag = tre_stack_pop_int(stack);
        next_tag = tre_stack_pop_int(stack);
        if (new_tag >= 0)
        {
          tag = new_tag;
        }
        break;
      }

      case ADDTAGS_AFTER_CAT_RIGHT:
        node = tre_stack_pop_voidptr(stack);
        if (first_pass)
        node->num_tags = ((tre_catenation_t *) node->obj)->left->num_tags + ((tre_catenation_t *) node->obj)->right->num_tags;
        break;

      case ADDTAGS_AFTER_UNION_LEFT:
        while ((*regset) >= 0)
        regset++;

        break;

      case ADDTAGS_AFTER_UNION_RIGHT:
      {
        int added_tags;
        int tag_left;
        int tag_right;
        tre_ast_node_t *left = tre_stack_pop_voidptr(stack);
        tre_ast_node_t *right = tre_stack_pop_voidptr(stack);
        node = tre_stack_pop_voidptr(stack);
        added_tags = tre_stack_pop_int(stack);
        if (first_pass)
        {
          node->num_tags = ((((tre_union_t *) node->obj)->left->num_tags + ((tre_union_t *) node->obj)->right->num_tags) + added_tags) + ((node->num_submatches > 0) ? (2) : (0));
        }
        regset = tre_stack_pop_voidptr(stack);
        tag_left = tre_stack_pop_int(stack);
        tag_right = tre_stack_pop_int(stack);
        if (node->num_submatches > 0)
        {
          if (!first_pass)
          {
            status = tre_add_tag_right(mem, left, tag_left);
            tnfa->tag_directions[tag_left] = TRE_TAG_MAXIMIZE;
            if (status == 0)
              status = tre_add_tag_right(mem, right, tag_right);
            tnfa->tag_directions[tag_right] = TRE_TAG_MAXIMIZE;
          }
          num_tags += 2;
        }
        direction = TRE_TAG_MAXIMIZE;
        break;
      }

      default:
        (void) 0;
        break;

    }

  }

  if (!first_pass)
    tre_purge_regset(regset, tnfa, tag);
  if ((!first_pass) && (minimal_tag >= 0))
  {
    int i;
    for (i = 0; tnfa->minimal_tags[i] >= 0; i++)
      ;

    tnfa->minimal_tags[i] = tag;
    tnfa->minimal_tags[i + 1] = minimal_tag;
    tnfa->minimal_tags[i + 2] = -1;
    minimal_tag = -1;
    num_minimals++;
  }
  (void) 0;
  tnfa->end_tag = num_tags;
  tnfa->num_tags = num_tags;
  tnfa->num_minimals = num_minimals;
  free(orig_regset);
  free(parents);
  free(saved_states);
  return status;
}


typedef unsigned long size_t;
void *memcpy(void * restrict, const void * restrict, size_t);
typedef int wchar_t;
void *malloc(size_t);
void *realloc(void *, size_t);
void free(void *);
void qsort(void *, size_t, size_t, int (*)(const void *, const void *));
int mbtowc(wchar_t * restrict, const char * restrict, size_t);
int isdigit(int);
typedef unsigned int wint_t;
typedef unsigned long wctype_t;
int iswlower(wint_t);
int iswupper(wint_t);
wint_t towlower(wint_t);
wint_t towupper(wint_t);
wctype_t wctype(const char *);
int iswlower(wint_t);
int iswupper(wint_t);
wint_t towlower(wint_t);
wint_t towupper(wint_t);
wctype_t wctype(const char *);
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
static const struct 
{
  char c;
  const char *expansion;
} tre_macros[] = {{'t', "\t"}, {'n', "\n"}, {'r', "\r"}, {'f', "\f"}, {'a', "\a"}, {'e', "\033"}, {'w', "[[:alnum:]_]"}, {'W', "[^[:alnum:]_]"}, {'s', "[[:space:]]"}, {'S', "[^[:space:]]"}, {'d', "[[:digit:]]"}, {'D', "[^[:digit:]]"}, {0, 0}};
static const char *tre_expand_macro(const char *s)
{
  int i;
  for (i = 0; tre_macros[i].c && (tre_macros[i].c != (*s)); i++)
    ;

  return tre_macros[i].expansion;
}

static int tre_compare_lit(const void *a, const void *b)
{
  const tre_literal_t * const *la = a;
  const tre_literal_t * const *lb = b;
  return la[0]->code_min - lb[0]->code_min;
}

struct literals
{
  tre_mem_t mem;
  tre_literal_t **a;
  int len;
  int cap;
};
static tre_literal_t *tre_new_lit(struct literals *p)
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

static int add_icase_literals(struct literals *ls, int min, int max)
{
  tre_literal_t *lit;
  int b;
  int e;
  int c;
  for (c = min; c <= max;)
  {
    if (iswlower(c))
    {
      b = (e = towupper(c));
      for (c++, e++; c <= max; c++, e++)
        if (towupper(c) != e)
        break;

    }
    else
      if (iswupper(c))
    {
      b = (e = towlower(c));
      for (c++, e++; c <= max; c++, e++)
        if (towlower(c) != e)
        break;

    }
    else
    {
      c++;
      continue;
    }
    lit = tre_new_lit(ls);
    if (!lit)
      return -1;
    lit->code_min = b;
    lit->code_max = e - 1;
    lit->position = -1;
  }

  return 0;
}

struct neg
{
  int negate;
  int len;
  tre_ctype_t a[64];
};
static reg_errcode_t parse_bracket_terms(tre_parse_ctx_t *ctx, const char *s, struct literals *ls, struct neg *neg)
{
  const char *start = s;
  tre_ctype_t class;
  int min;
  int max;
  wchar_t wc;
  int len;
  for (;;)
  {
    class = 0;
    len = mbtowc(&wc, s, -1);
    if (len <= 0)
      return (*s) ? (2) : (7);
    if (((*s) == ']') && (s != start))
    {
      ctx->s = s + 1;
      return 0;
    }
    if (((((*s) == '-') && (s != start)) && (s[1] != ']')) && ((s[1] != '-') || (s[2] == ']')))
      return 11;
    if (((*s) == '[') && ((s[1] == '.') || (s[1] == '=')))
      return 3;
    if (((*s) == '[') && (s[1] == ':'))
    {
      char tmp[14 + 1];
      s += 2;
      for (len = 0; (len < 14) && s[len]; len++)
      {
        if (s[len] == ':')
        {
          memcpy(tmp, s, len);
          tmp[len] = 0;
          class = wctype(tmp);
          break;
        }
      }

      if ((!class) || (s[len + 1] != ']'))
        return 4;
      min = 0;
      max = 0x10ffff;
      s += len + 2;
    }
    else
    {
      min = (max = wc);
      s += len;
      if (((*s) == '-') && (s[1] != ']'))
      {
        s++;
        len = mbtowc(&wc, s, -1);
        max = wc;
        if ((len <= 0) || (min > max))
          return 11;
        s += len;
      }
    }
    if (class && neg->negate)
    {
      if (neg->len >= 64)
        return 12;
      neg->a[neg->len++] = class;
    }
    else
    {
      tre_literal_t *lit = tre_new_lit(ls);
      if (!lit)
        return 12;
      lit->code_min = min;
      lit->code_max = max;
      lit->class = class;
      lit->position = -1;
      if ((ctx->cflags & 2) && (!class))
        if (add_icase_literals(ls, min, max))
        return 12;
    }
  }

}

static reg_errcode_t parse_bracket(tre_parse_ctx_t *ctx, const char *s)
{
  int i;
  int max;
  int min;
  int negmax;
  int negmin;
  tre_ast_node_t *node = 0;
  tre_ast_node_t *n;
  tre_ctype_t *nc = 0;
  tre_literal_t *lit;
  struct literals ls;
  struct neg neg;
  reg_errcode_t err;
  ls.mem = ctx->mem;
  ls.len = 0;
  ls.cap = 32;
  ls.a = malloc(ls.cap * (sizeof(*ls.a)));
  if (!ls.a)
    return 12;
  neg.len = 0;
  neg.negate = (*s) == '^';
  if (neg.negate)
    s++;
  err = parse_bracket_terms(ctx, s, &ls, &neg);
  if (err != 0)
    goto parse_bracket_done;
  if (neg.negate)
  {
    if (ctx->cflags & 4)
    {
      lit = tre_new_lit(&ls);
      if (!lit)
      {
        err = 12;
        goto parse_bracket_done;
      }
      lit->code_min = '\n';
      lit->code_max = '\n';
      lit->position = -1;
    }
    qsort(ls.a, ls.len, sizeof(*ls.a), tre_compare_lit);
    lit = tre_new_lit(&ls);
    if (!lit)
    {
      err = 12;
      goto parse_bracket_done;
    }
    lit->code_min = 0x10ffff + 1;
    lit->code_max = 0x10ffff + 1;
    lit->position = -1;
    if (neg.len)
    {
      nc = __tre_mem_alloc_impl(ctx->mem, 0, (void *) 0, 0, (neg.len + 1) * (sizeof(*neg.a)));
      if (!nc)
      {
        err = 12;
        goto parse_bracket_done;
      }
      memcpy(nc, neg.a, neg.len * (sizeof(*neg.a)));
      nc[neg.len] = 0;
    }
  }
  negmax = (negmin = 0);
  for (i = 0; i < ls.len; i++)
  {
    lit = ls.a[i];
    min = lit->code_min;
    max = lit->code_max;
    if (neg.negate)
    {
      if (min <= negmin)
      {
        negmin = ((max + 1) >= negmin) ? (max + 1) : (negmin);
        continue;
      }
      negmax = min - 1;
      lit->code_min = negmin;
      lit->code_max = negmax;
      negmin = max + 1;
    }
    lit->position = ctx->position;
    lit->neg_classes = nc;
    n = tre_ast_new_node(ctx->mem, LITERAL, lit);
    node = tre_ast_new_union(ctx->mem, node, n);
    if (!node)
    {
      err = 12;
      break;
    }
  }

  parse_bracket_done:
  free(ls.a);

  ctx->position++;
  ctx->n = node;
  return err;
}

static const char *parse_dup_count(const char *s, int *n)
{
  *n = -1;
  if (!((0) ? (isdigit(*s)) : ((((unsigned int) (*s)) - '0') < 10)))
    return s;
  *n = 0;
  for (;;)
  {
    *n = (10 * (*n)) + ((*s) - '0');
    s++;
    if ((!((0) ? (isdigit(*s)) : ((((unsigned int) (*s)) - '0') < 10))) || ((*n) > 255))
      break;
  }

  return s;
}

static const char *parse_dup(const char *s, int ere, int *pmin, int *pmax)
{
  int min;
  int max;
  s = parse_dup_count(s, &min);
  if ((*s) == ',')
    s = parse_dup_count(s + 1, &max);
  else
    max = min;
  if (((((((max < min) && (max >= 0)) || (max > 255)) || (min > 255)) || (min < 0)) || ((!ere) && ((*(s++)) != '\\'))) || ((*(s++)) != '}'))
    return 0;
  *pmin = min;
  *pmax = max;
  return s;
}

static int hexval(unsigned int c)
{
  if ((c - '0') < 10)
    return c - '0';
  c |= 32;
  if ((c - 'a') < 6)
    return (c - 'a') + 10;
  return -1;
}

static reg_errcode_t marksub(tre_parse_ctx_t *ctx, tre_ast_node_t *node, int subid)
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

static reg_errcode_t parse_atom(tre_parse_ctx_t *ctx, const char *s)
{
  int len;
  int ere = ctx->cflags & 1;
  const char *p;
  tre_ast_node_t *node;
  wchar_t wc;
  switch (*s)
  {
    case '[':
      return parse_bracket(ctx, s + 1);

    case '\\':
      p = tre_expand_macro(s + 1);
      if (p)
    {
      reg_errcode_t err = parse_atom(ctx, p);
      ctx->s = s + 2;
      return err;
    }
      switch (*(++s))
    {
      case 0:
        return 5;

      case 'b':
        node = tre_ast_new_literal(ctx->mem, -2, 64, -1);
        break;

      case 'B':
        node = tre_ast_new_literal(ctx->mem, -2, 128, -1);
        break;

      case '<':
        node = tre_ast_new_literal(ctx->mem, -2, 16, -1);
        break;

      case '>':
        node = tre_ast_new_literal(ctx->mem, -2, 32, -1);
        break;

      case 'x':
        s++;
        int i;
        int v = 0;
        int c;
        len = 2;
        if ((*s) == '{')
      {
        len = 8;
        s++;
      }
        for (i = 0; (i < len) && (v < 0x110000); i++)
      {
        c = hexval(s[i]);
        if (c < 0)
          break;
        v = (16 * v) + c;
      }

        s += i;
        if (len == 8)
      {
        if ((*s) != '}')
          return 9;
        s++;
      }
        node = tre_ast_new_literal(ctx->mem, v, v, ctx->position++);
        s--;
        break;

      case '{':

      case '+':

      case '?':
        if (!ere)
        return 13;

      case '|':
        if (!ere)
      {
        node = tre_ast_new_literal(ctx->mem, -1, -1, -1);
        s--;
        goto end;
      }

      default:
        if ((!ere) && ((((unsigned int) (*s)) - '1') < 9))
      {
        int val = (*s) - '0';
        node = tre_ast_new_literal(ctx->mem, -4, val, ctx->position++);
        ctx->max_backref = (val >= ctx->max_backref) ? (val) : (ctx->max_backref);
      }
      else
      {
        goto parse_literal;
      }

    }

      s++;
      break;

    case '.':
      if (ctx->cflags & 4)
    {
      tre_ast_node_t *tmp1;
      tre_ast_node_t *tmp2;
      tmp1 = tre_ast_new_literal(ctx->mem, 0, '\n' - 1, ctx->position++);
      tmp2 = tre_ast_new_literal(ctx->mem, '\n' + 1, 0x10ffff, ctx->position++);
      if (tmp1 && tmp2)
        node = tre_ast_new_union(ctx->mem, tmp1, tmp2);
      else
        node = 0;
    }
    else
    {
      node = tre_ast_new_literal(ctx->mem, 0, 0x10ffff, ctx->position++);
    }
      s++;
      break;

    case '^':
      if ((!ere) && (s != ctx->start))
      goto parse_literal;
      node = tre_ast_new_literal(ctx->mem, -2, 1, -1);
      s++;
      break;

    case '$':
      if (((!ere) && s[1]) && ((s[1] != '\\') || ((s[2] != ')') && (s[2] != '|'))))
      goto parse_literal;
      node = tre_ast_new_literal(ctx->mem, -2, 2, -1);
      s++;
      break;

    case '*':

    case '{':

    case '+':

    case '?':
      if (ere)
      return 13;

    case '|':
      if (!ere)
      goto parse_literal;

    case 0:
      node = tre_ast_new_literal(ctx->mem, -1, -1, -1);
      break;

    default:
      parse_literal:
    len = mbtowc(&wc, s, -1);

      if (len < 0)
      return 2;
      if ((ctx->cflags & 2) && (iswupper(wc) || iswlower(wc)))
    {
      tre_ast_node_t *tmp1;
      tre_ast_node_t *tmp2;
      tmp1 = tre_ast_new_literal(ctx->mem, towupper(wc), towupper(wc), ctx->position);
      tmp2 = tre_ast_new_literal(ctx->mem, towlower(wc), towlower(wc), ctx->position);
      if (tmp1 && tmp2)
        node = tre_ast_new_union(ctx->mem, tmp1, tmp2);
      else
        node = 0;
    }
    else
    {
      node = tre_ast_new_literal(ctx->mem, wc, wc, ctx->position);
    }
      ctx->position++;
      s += len;
      break;

  }

  end:
  if (!node)
    return 12;

  ctx->n = node;
  ctx->s = s;
  return 0;
}

reg_errcode_t tre_parse(tre_parse_ctx_t *ctx)
{
  tre_ast_node_t *nbranch = 0;
  tre_ast_node_t *nunion = 0;
  int ere = ctx->cflags & 1;
  const char *s = ctx->start;
  int subid = 0;
  int depth = 0;
  reg_errcode_t err;
  tre_stack_t *stack = ctx->stack;
  do
  {
    if ((err = tre_stack_push_int(stack, subid++)) != 0)
      return err;
  }
  while (0);
  for (;;)
  {
    if ((((!ere) && ((*s) == '\\')) && (s[1] == '(')) || (ere && ((*s) == '(')))
    {
      do
      {
        if ((err = tre_stack_push_voidptr(stack, nunion)) != 0)
          return err;
      }
      while (0);
      do
      {
        if ((err = tre_stack_push_voidptr(stack, nbranch)) != 0)
          return err;
      }
      while (0);
      do
      {
        if ((err = tre_stack_push_int(stack, subid++)) != 0)
          return err;
      }
      while (0);
      s++;
      if (!ere)
        s++;
      depth++;
      nbranch = (nunion = 0);
      ctx->start = s;
      continue;
    }
    if ((((!ere) && ((*s) == '\\')) && (s[1] == ')')) || ((ere && ((*s) == ')')) && depth))
    {
      ctx->n = tre_ast_new_literal(ctx->mem, -1, -1, -1);
      if (!ctx->n)
        return 12;
    }
    else
    {
      err = parse_atom(ctx, s);
      if (err != 0)
        return err;
      s = ctx->s;
    }
    parse_iter:
    for (;;)
    {
      int min;
      int max;
      if (((*s) != '\\') && ((*s) != '*'))
      {
        if (!ere)
          break;
        if ((((*s) != '+') && ((*s) != '?')) && ((*s) != '{'))
          break;
      }
      if (((*s) == '\\') && ere)
        break;
      if (((((*s) == '\\') && (s[1] != '+')) && (s[1] != '?')) && (s[1] != '{'))
        break;
      if ((*s) == '\\')
        s++;
      if (((!ere) && (s == (ctx->start + 1))) && (s[-1] == '^'))
        break;
      if ((*s) == '{')
      {
        s = parse_dup(s + 1, ere, &min, &max);
        if (!s)
          return 10;
      }
      else
      {
        min = 0;
        max = -1;
        if ((*s) == '+')
          min = 1;
        if ((*s) == '?')
          max = 1;
        s++;
      }
      if (max == 0)
        ctx->n = tre_ast_new_literal(ctx->mem, -1, -1, -1);
      else
        ctx->n = tre_ast_new_iter(ctx->mem, ctx->n, min, max, 0);
      if (!ctx->n)
        return 12;
    }


    nbranch = tre_ast_new_catenation(ctx->mem, nbranch, ctx->n);
    if (((((ere && ((*s) == '|')) || ((ere && ((*s) == ')')) && depth)) || (((!ere) && ((*s) == '\\')) && (s[1] == ')'))) || (((!ere) && ((*s) == '\\')) && (s[1] == '|'))) || (!(*s)))
    {
      int c = *s;
      nunion = tre_ast_new_union(ctx->mem, nunion, nbranch);
      nbranch = 0;
      if ((c == '\\') && (s[1] == '|'))
      {
        s += 2;
        ctx->start = s;
      }
      else
        if (c == '|')
      {
        s++;
        ctx->start = s;
      }
      else
      {
        if (c == '\\')
        {
          if (!depth)
            return 8;
          s += 2;
        }
        else
          if (c == ')')
          s++;
        depth--;
        err = marksub(ctx, nunion, tre_stack_pop_int(stack));
        if (err != 0)
          return err;
        if ((!c) && (depth < 0))
        {
          ctx->submatch_id = subid;
          return 0;
        }
        if ((!c) || (depth < 0))
          return 8;
        nbranch = tre_stack_pop_voidptr(stack);
        nunion = tre_stack_pop_voidptr(stack);
        goto parse_iter;
      }
    }
  }

}


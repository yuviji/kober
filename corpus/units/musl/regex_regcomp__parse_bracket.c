typedef unsigned long size_t;
void *memcpy(void * restrict, const void * restrict, size_t);
typedef int wchar_t;
void *malloc(size_t);
void *realloc(void *, size_t);
void free(void *);
void qsort(void *, size_t, size_t, int (*)(const void *, const void *));
int mbtowc(wchar_t * restrict, const char * restrict, size_t);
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

reg_errcode_t parse_bracket(tre_parse_ctx_t *ctx, const char *s)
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


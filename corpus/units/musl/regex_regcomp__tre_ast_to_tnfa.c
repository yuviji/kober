typedef unsigned long size_t;
void *malloc(size_t);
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
static reg_errcode_t tre_make_trans(tre_pos_and_tags_t *p1, tre_pos_and_tags_t *p2, tre_tnfa_transition_t *transitions, int *counts, int *offs)
{
  tre_pos_and_tags_t *orig_p2 = p2;
  tre_tnfa_transition_t *trans;
  int i;
  int j;
  int k;
  int l;
  int dup;
  int prev_p2_pos;
  if (transitions != ((void *) 0))
    while (p1->position >= 0)
  {
    p2 = orig_p2;
    prev_p2_pos = -1;
    while (p2->position >= 0)
    {
      if (p2->position == prev_p2_pos)
      {
        p2++;
        continue;
      }
      prev_p2_pos = p2->position;
      trans = transitions + offs[p1->position];
      while (trans->state != ((void *) 0))
      {
        trans++;
      }

      if (trans->state == ((void *) 0))
        (trans + 1)->state = (void *) 0;
      trans->code_min = p1->code_min;
      trans->code_max = p1->code_max;
      trans->state = transitions + offs[p2->position];
      trans->state_id = p2->position;
      trans->assertions = ((p1->assertions | p2->assertions) | ((p1->class) ? (4) : (0))) | ((p1->neg_classes != ((void *) 0)) ? (8) : (0));
      if (p1->backref >= 0)
      {
        (void) 0;
        (void) 0;
        trans->u.backref = p1->backref;
        trans->assertions |= 256;
      }
      else
        trans->u.class = p1->class;
      if (p1->neg_classes != ((void *) 0))
      {
        for (i = 0; p1->neg_classes[i] != ((tre_ctype_t) 0); i++)
          ;

        trans->neg_classes = malloc((sizeof(*trans->neg_classes)) * (i + 1));
        if (trans->neg_classes == ((void *) 0))
          return 12;
        for (i = 0; p1->neg_classes[i] != ((tre_ctype_t) 0); i++)
          trans->neg_classes[i] = p1->neg_classes[i];

        trans->neg_classes[i] = (tre_ctype_t) 0;
      }
      else
        trans->neg_classes = (void *) 0;
      i = 0;
      if (p1->tags != ((void *) 0))
        while (p1->tags[i] >= 0)
        i++;

      j = 0;
      if (p2->tags != ((void *) 0))
        while (p2->tags[j] >= 0)
        j++;

      if (trans->tags != ((void *) 0))
        free(trans->tags);
      trans->tags = (void *) 0;
      if ((i + j) > 0)
      {
        trans->tags = malloc((sizeof(*trans->tags)) * ((i + j) + 1));
        if (!trans->tags)
          return 12;
        i = 0;
        if (p1->tags != ((void *) 0))
          while (p1->tags[i] >= 0)
        {
          trans->tags[i] = p1->tags[i];
          i++;
        }

        l = i;
        j = 0;
        if (p2->tags != ((void *) 0))
          while (p2->tags[j] >= 0)
        {
          dup = 0;
          for (k = 0; k < i; k++)
            if (trans->tags[k] == p2->tags[j])
          {
            dup = 1;
            break;
          }

          if (!dup)
            trans->tags[l++] = p2->tags[j];
          j++;
        }

        trans->tags[l] = -1;
      }
      p2++;
    }

    p1++;
  }

  else
    while (p1->position >= 0)
  {
    p2 = orig_p2;
    while (p2->position >= 0)
    {
      counts[p1->position]++;
      p2++;
    }

    p1++;
  }

  return 0;
}

reg_errcode_t tre_ast_to_tnfa(tre_ast_node_t *node, tre_tnfa_transition_t *transitions, int *counts, int *offs)
{
  tre_union_t *uni;
  tre_catenation_t *cat;
  tre_iteration_t *iter;
  reg_errcode_t errcode = 0;
  switch (node->type)
  {
    case LITERAL:
      break;

    case UNION:
      uni = (tre_union_t *) node->obj;
      errcode = tre_ast_to_tnfa(uni->left, transitions, counts, offs);
      if (errcode != 0)
      return errcode;
      errcode = tre_ast_to_tnfa(uni->right, transitions, counts, offs);
      break;

    case CATENATION:
      cat = (tre_catenation_t *) node->obj;
      errcode = tre_make_trans(cat->left->lastpos, cat->right->firstpos, transitions, counts, offs);
      if (errcode != 0)
      return errcode;
      errcode = tre_ast_to_tnfa(cat->left, transitions, counts, offs);
      if (errcode != 0)
      return errcode;
      errcode = tre_ast_to_tnfa(cat->right, transitions, counts, offs);
      break;

    case ITERATION:
      iter = (tre_iteration_t *) node->obj;
      (void) 0;
      if (iter->max == (-1))
    {
      (void) 0;
      errcode = tre_make_trans(iter->arg->lastpos, iter->arg->firstpos, transitions, counts, offs);
      if (errcode != 0)
        return errcode;
    }
      errcode = tre_ast_to_tnfa(iter->arg, transitions, counts, offs);
      break;

  }

  return errcode;
}


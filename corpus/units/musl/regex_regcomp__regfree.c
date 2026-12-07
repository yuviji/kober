typedef unsigned long size_t;
void free(void *);
typedef struct re_pattern_buffer
{
  size_t re_nsub;
  void *__opaque;
  void *__padding[4];
  size_t __nsub2;
  char __padding2;
} regex_t;
typedef unsigned int wint_t;
typedef unsigned long wctype_t;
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
void regfree(regex_t *preg)
{
  tre_tnfa_t *tnfa;
  unsigned int i;
  tre_tnfa_transition_t *trans;
  tnfa = (void *) preg->__opaque;
  if (!tnfa)
    return;
  for (i = 0; i < tnfa->num_transitions; i++)
    if (tnfa->transitions[i].state)
  {
    if (tnfa->transitions[i].tags)
      free(tnfa->transitions[i].tags);
    if (tnfa->transitions[i].neg_classes)
      free(tnfa->transitions[i].neg_classes);
  }

  if (tnfa->transitions)
    free(tnfa->transitions);
  if (tnfa->initial)
  {
    for (trans = tnfa->initial; trans->state; trans++)
    {
      if (trans->tags)
        free(trans->tags);
    }

    free(tnfa->initial);
  }
  if (tnfa->submatch_data)
  {
    for (i = 0; i < tnfa->num_submatches; i++)
      if (tnfa->submatch_data[i].parents)
      free(tnfa->submatch_data[i].parents);

    free(tnfa->submatch_data);
  }
  if (tnfa->tag_directions)
    free(tnfa->tag_directions);
  if (tnfa->firstpos_chars)
    free(tnfa->firstpos_chars);
  if (tnfa->minimal_tags)
    free(tnfa->minimal_tags);
  free(tnfa);
}


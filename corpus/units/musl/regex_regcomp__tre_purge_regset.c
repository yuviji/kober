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
void tre_purge_regset(int *regset, tre_tnfa_t *tnfa, int tag)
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


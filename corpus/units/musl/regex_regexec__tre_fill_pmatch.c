typedef unsigned long size_t;
typedef unsigned int wint_t;
typedef unsigned long wctype_t;
typedef long regoff_t;
typedef struct 
{
  regoff_t rm_so;
  regoff_t rm_eo;
} regmatch_t;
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
void tre_fill_pmatch(size_t nmatch, regmatch_t pmatch[], int cflags, const tre_tnfa_t *tnfa, regoff_t *tags, regoff_t match_eo)
{
  tre_submatch_data_t *submatch_data;
  unsigned int i;
  unsigned int j;
  int *parents;
  i = 0;
  if ((match_eo >= 0) && (!(cflags & 8)))
  {
    submatch_data = tnfa->submatch_data;
    while ((i < tnfa->num_submatches) && (i < nmatch))
    {
      if (submatch_data[i].so_tag == tnfa->end_tag)
        pmatch[i].rm_so = match_eo;
      else
        pmatch[i].rm_so = tags[submatch_data[i].so_tag];
      if (submatch_data[i].eo_tag == tnfa->end_tag)
        pmatch[i].rm_eo = match_eo;
      else
        pmatch[i].rm_eo = tags[submatch_data[i].eo_tag];
      if ((pmatch[i].rm_so == (-1)) || (pmatch[i].rm_eo == (-1)))
        pmatch[i].rm_so = (pmatch[i].rm_eo = -1);
      i++;
    }

    i = 0;
    while ((i < tnfa->num_submatches) && (i < nmatch))
    {
      if (pmatch[i].rm_eo == (-1))
        (void) 0;
      (void) 0;
      parents = submatch_data[i].parents;
      if (parents != ((void *) 0))
        for (j = 0; parents[j] >= 0; j++)
      {
        if ((pmatch[i].rm_so < pmatch[parents[j]].rm_so) || (pmatch[i].rm_eo > pmatch[parents[j]].rm_eo))
          pmatch[i].rm_so = (pmatch[i].rm_eo = -1);
      }

      i++;
    }

  }
  while (i < nmatch)
  {
    pmatch[i].rm_so = -1;
    pmatch[i].rm_eo = -1;
    i++;
  }

}


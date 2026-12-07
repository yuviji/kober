typedef int wchar_t;
typedef unsigned long size_t;
void *calloc(size_t, size_t);
void free(void *);
int mbtowc(wchar_t * restrict, const char * restrict, size_t);
typedef unsigned int wint_t;
typedef unsigned long wctype_t;
int iswalnum(wint_t);
int iswctype(wint_t, wctype_t);
wint_t towlower(wint_t);
wint_t towupper(wint_t);
int iswalnum(wint_t);
int iswctype(wint_t, wctype_t);
wint_t towlower(wint_t);
wint_t towupper(wint_t);
typedef long regoff_t;
typedef int reg_errcode_t;
typedef wchar_t tre_char_t;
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
static int tre_tag_order(int num_tags, tre_tag_direction_t *tag_directions, regoff_t *t1, regoff_t *t2)
{
  int i;
  for (i = 0; i < num_tags; i++)
  {
    if (tag_directions[i] == TRE_TAG_MINIMIZE)
    {
      if (t1[i] < t2[i])
        return 1;
      if (t1[i] > t2[i])
        return 0;
    }
    else
    {
      if (t1[i] > t2[i])
        return 1;
      if (t1[i] < t2[i])
        return 0;
    }
  }

  return 0;
}

static int tre_neg_char_classes_match(tre_ctype_t *classes, tre_cint_t wc, int icase)
{
  while ((*classes) != ((tre_ctype_t) 0))
    if (((!icase) && iswctype(wc, *classes)) || (icase && (iswctype(towupper(wc), *classes) || iswctype(towlower(wc), *classes))))
    return 1;
  else
    classes++;

  return 0;
}

typedef struct 
{
  tre_tnfa_transition_t *state;
  regoff_t *tags;
} tre_tnfa_reach_t;
typedef struct 
{
  regoff_t pos;
  regoff_t **tags;
} tre_reach_pos_t;
reg_errcode_t tre_tnfa_run_parallel(const tre_tnfa_t *tnfa, const void *string, regoff_t *match_tags, int eflags, regoff_t *match_end_ofs)
{
  tre_char_t prev_c = 0;
  tre_char_t next_c = 0;
  const char *str_byte = string;
  regoff_t pos = -1;
  regoff_t pos_add_next = 1;
  int reg_notbol = eflags & 1;
  int reg_noteol = eflags & 2;
  int reg_newline = tnfa->cflags & 4;
  reg_errcode_t ret;
  char *buf;
  tre_tnfa_transition_t *trans_i;
  tre_tnfa_reach_t *reach;
  tre_tnfa_reach_t *reach_next;
  tre_tnfa_reach_t *reach_i;
  tre_tnfa_reach_t *reach_next_i;
  tre_reach_pos_t *reach_pos;
  int *tag_i;
  int num_tags;
  int i;
  regoff_t match_eo = -1;
  int new_match = 0;
  regoff_t *tmp_tags = (void *) 0;
  regoff_t *tmp_iptr;
  if (!match_tags)
    num_tags = 0;
  else
    num_tags = tnfa->num_tags;
  {
    size_t tbytes;
    size_t rbytes;
    size_t pbytes;
    size_t xbytes;
    size_t total_bytes;
    char *tmp_buf;
    if (num_tags > (0xffffffffffffffffu / ((8 * (sizeof(regoff_t))) * tnfa->num_states)))
      return 12;
    if ((tnfa->num_states + 1) > (0xffffffffffffffffu / (8 * (sizeof(*reach_next)))))
      return 12;
    if (tnfa->num_states > (0xffffffffffffffffu / (8 * (sizeof(*reach_pos)))))
      return 12;
    tbytes = (sizeof(*tmp_tags)) * num_tags;
    rbytes = (sizeof(*reach_next)) * (tnfa->num_states + 1);
    pbytes = (sizeof(*reach_pos)) * tnfa->num_states;
    xbytes = (sizeof(regoff_t)) * num_tags;
    total_bytes = (((((sizeof(long)) - 1) * 4) + ((rbytes + (xbytes * tnfa->num_states)) * 2)) + tbytes) + pbytes;
    buf = calloc(total_bytes, 1);
    if (buf == ((void *) 0))
      return 12;
    tmp_tags = (void *) buf;
    tmp_buf = buf + tbytes;
    tmp_buf += (((long) tmp_buf) % (sizeof(long))) ? ((sizeof(long)) - (((long) tmp_buf) % (sizeof(long)))) : (0);
    reach_next = (void *) tmp_buf;
    tmp_buf += rbytes;
    tmp_buf += (((long) tmp_buf) % (sizeof(long))) ? ((sizeof(long)) - (((long) tmp_buf) % (sizeof(long)))) : (0);
    reach = (void *) tmp_buf;
    tmp_buf += rbytes;
    tmp_buf += (((long) tmp_buf) % (sizeof(long))) ? ((sizeof(long)) - (((long) tmp_buf) % (sizeof(long)))) : (0);
    reach_pos = (void *) tmp_buf;
    tmp_buf += pbytes;
    tmp_buf += (((long) tmp_buf) % (sizeof(long))) ? ((sizeof(long)) - (((long) tmp_buf) % (sizeof(long)))) : (0);
    for (i = 0; i < tnfa->num_states; i++)
    {
      reach[i].tags = (void *) tmp_buf;
      tmp_buf += xbytes;
      reach_next[i].tags = (void *) tmp_buf;
      tmp_buf += xbytes;
    }

  }
  for (i = 0; i < tnfa->num_states; i++)
    reach_pos[i].pos = -1;

  do
  {
    prev_c = next_c;
    pos += pos_add_next;
    if ((pos_add_next = mbtowc(&next_c, str_byte, 4)) <= 0)
    {
      if (pos_add_next < 0)
      {
        ret = 1;
        goto error_exit;
      }
      else
        pos_add_next++;
    }
    str_byte += pos_add_next;
  }
  while (0);
  pos = 0;
  reach_next_i = reach_next;
  while (1)
  {
    if (match_eo < 0)
    {
      trans_i = tnfa->initial;
      while (trans_i->state != ((void *) 0))
      {
        if (reach_pos[trans_i->state_id].pos < pos)
        {
          if (trans_i->assertions && ((((((((trans_i->assertions & 1) && ((pos > 0) || reg_notbol)) && ((prev_c != L'\n') || (!reg_newline))) || (((trans_i->assertions & 2) && ((next_c != L'\0') || reg_noteol)) && ((next_c != L'\n') || (!reg_newline)))) || ((trans_i->assertions & 16) && (((prev_c == L'_') || iswalnum(prev_c)) || (!((next_c == L'_') || iswalnum(next_c)))))) || ((trans_i->assertions & 32) && ((!((prev_c == L'_') || iswalnum(prev_c))) || ((next_c == L'_') || iswalnum(next_c))))) || ((trans_i->assertions & 64) && (((pos != 0) && (next_c != L'\0')) && (((prev_c == L'_') || iswalnum(prev_c)) == ((next_c == L'_') || iswalnum(next_c)))))) || ((trans_i->assertions & 128) && (((pos == 0) || (next_c == L'\0')) || (((prev_c == L'_') || iswalnum(prev_c)) != ((next_c == L'_') || iswalnum(next_c)))))))
          {
            trans_i++;
            continue;
          }
          reach_next_i->state = trans_i->state;
          for (i = 0; i < num_tags; i++)
            reach_next_i->tags[i] = -1;

          tag_i = trans_i->tags;
          if (tag_i)
            while ((*tag_i) >= 0)
          {
            if ((*tag_i) < num_tags)
              reach_next_i->tags[*tag_i] = pos;
            tag_i++;
          }

          if (reach_next_i->state == tnfa->final)
          {
            match_eo = pos;
            new_match = 1;
            for (i = 0; i < num_tags; i++)
              match_tags[i] = reach_next_i->tags[i];

          }
          reach_pos[trans_i->state_id].pos = pos;
          reach_pos[trans_i->state_id].tags = &reach_next_i->tags;
          reach_next_i++;
        }
        trans_i++;
      }

      reach_next_i->state = (void *) 0;
    }
    else
    {
      if ((num_tags == 0) || (reach_next_i == reach_next))
        break;
    }
    if (!next_c)
      break;
    do
    {
      prev_c = next_c;
      pos += pos_add_next;
      if ((pos_add_next = mbtowc(&next_c, str_byte, 4)) <= 0)
      {
        if (pos_add_next < 0)
        {
          ret = 1;
          goto error_exit;
        }
        else
          pos_add_next++;
      }
      str_byte += pos_add_next;
    }
    while (0);
    reach_i = reach;
    reach = reach_next;
    reach_next = reach_i;
    if (tnfa->num_minimals && new_match)
    {
      new_match = 0;
      reach_next_i = reach_next;
      for (reach_i = reach; reach_i->state; reach_i++)
      {
        int skip = 0;
        for (i = 0; tnfa->minimal_tags[i] >= 0; i += 2)
        {
          int end = tnfa->minimal_tags[i];
          int start = tnfa->minimal_tags[i + 1];
          if (end >= num_tags)
          {
            skip = 1;
            break;
          }
          else
            if ((reach_i->tags[start] == match_tags[start]) && (reach_i->tags[end] < match_tags[end]))
          {
            skip = 1;
            break;
          }
        }

        if (!skip)
        {
          reach_next_i->state = reach_i->state;
          tmp_iptr = reach_next_i->tags;
          reach_next_i->tags = reach_i->tags;
          reach_i->tags = tmp_iptr;
          reach_next_i++;
        }
      }

      reach_next_i->state = (void *) 0;
      reach_i = reach;
      reach = reach_next;
      reach_next = reach_i;
    }
    reach_next_i = reach_next;
    for (reach_i = reach; reach_i->state; reach_i++)
    {
      for (trans_i = reach_i->state; trans_i->state; trans_i++)
      {
        if ((trans_i->code_min <= ((tre_cint_t) prev_c)) && (trans_i->code_max >= ((tre_cint_t) prev_c)))
        {
          if (trans_i->assertions && (((((((((trans_i->assertions & 1) && ((pos > 0) || reg_notbol)) && ((prev_c != L'\n') || (!reg_newline))) || (((trans_i->assertions & 2) && ((next_c != L'\0') || reg_noteol)) && ((next_c != L'\n') || (!reg_newline)))) || ((trans_i->assertions & 16) && (((prev_c == L'_') || iswalnum(prev_c)) || (!((next_c == L'_') || iswalnum(next_c)))))) || ((trans_i->assertions & 32) && ((!((prev_c == L'_') || iswalnum(prev_c))) || ((next_c == L'_') || iswalnum(next_c))))) || ((trans_i->assertions & 64) && (((pos != 0) && (next_c != L'\0')) && (((prev_c == L'_') || iswalnum(prev_c)) == ((next_c == L'_') || iswalnum(next_c)))))) || ((trans_i->assertions & 128) && (((pos == 0) || (next_c == L'\0')) || (((prev_c == L'_') || iswalnum(prev_c)) != ((next_c == L'_') || iswalnum(next_c)))))) || (((((trans_i->assertions & 4) && (!(tnfa->cflags & 2))) && (!iswctype((tre_cint_t) prev_c, trans_i->u.class))) || ((((trans_i->assertions & 4) && (tnfa->cflags & 2)) && (!iswctype(towlower((tre_cint_t) prev_c), trans_i->u.class))) && (!iswctype(towupper((tre_cint_t) prev_c), trans_i->u.class)))) || ((trans_i->assertions & 8) && tre_neg_char_classes_match(trans_i->neg_classes, (tre_cint_t) prev_c, tnfa->cflags & 2)))))
          {
            continue;
          }
          for (i = 0; i < num_tags; i++)
            tmp_tags[i] = reach_i->tags[i];

          tag_i = trans_i->tags;
          if (tag_i != ((void *) 0))
            while ((*tag_i) >= 0)
          {
            if ((*tag_i) < num_tags)
              tmp_tags[*tag_i] = pos;
            tag_i++;
          }

          if (reach_pos[trans_i->state_id].pos < pos)
          {
            reach_next_i->state = trans_i->state;
            tmp_iptr = reach_next_i->tags;
            reach_next_i->tags = tmp_tags;
            tmp_tags = tmp_iptr;
            reach_pos[trans_i->state_id].pos = pos;
            reach_pos[trans_i->state_id].tags = &reach_next_i->tags;
            if ((reach_next_i->state == tnfa->final) && ((match_eo == (-1)) || ((num_tags > 0) && (reach_next_i->tags[0] <= match_tags[0]))))
            {
              match_eo = pos;
              new_match = 1;
              for (i = 0; i < num_tags; i++)
                match_tags[i] = reach_next_i->tags[i];

            }
            reach_next_i++;
          }
          else
          {
            (void) 0;
            if (tre_tag_order(num_tags, tnfa->tag_directions, tmp_tags, *reach_pos[trans_i->state_id].tags))
            {
              tmp_iptr = *reach_pos[trans_i->state_id].tags;
              *reach_pos[trans_i->state_id].tags = tmp_tags;
              if (trans_i->state == tnfa->final)
              {
                match_eo = pos;
                new_match = 1;
                for (i = 0; i < num_tags; i++)
                  match_tags[i] = tmp_tags[i];

              }
              tmp_tags = tmp_iptr;
            }
          }
        }
      }

    }

    reach_next_i->state = (void *) 0;
  }

  *match_end_ofs = match_eo;
  ret = (match_eo >= 0) ? (0) : (1);
  error_exit:
  free(buf);

  return ret;
}


typedef int wchar_t;
typedef unsigned long size_t;
void *malloc(size_t);
void *calloc(size_t, size_t);
void free(void *);
int mbtowc(wchar_t * restrict, const char * restrict, size_t);
int strncmp(const char *, const char *, size_t);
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
typedef struct re_pattern_buffer
{
  size_t re_nsub;
  void *__opaque;
  void *__padding[4];
  size_t __nsub2;
  char __padding2;
} regex_t;
typedef struct 
{
  regoff_t rm_so;
  regoff_t rm_eo;
} regmatch_t;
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
tre_mem_t __tre_mem_new_impl(int provided, void *provided_block);
void *__tre_mem_alloc_impl(tre_mem_t mem, int provided, void *provided_block, int zero, size_t size);
void __tre_mem_destroy(tre_mem_t mem);
static void tre_fill_pmatch(size_t nmatch, regmatch_t pmatch[], int cflags, const tre_tnfa_t *tnfa, regoff_t *tags, regoff_t match_eo);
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
static reg_errcode_t tre_tnfa_run_parallel(const tre_tnfa_t *tnfa, const void *string, regoff_t *match_tags, int eflags, regoff_t *match_end_ofs)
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

typedef struct 
{
  regoff_t pos;
  const char *str_byte;
  tre_tnfa_transition_t *state;
  int state_id;
  int next_c;
  regoff_t *tags;
} tre_backtrack_item_t;
typedef struct tre_backtrack_struct
{
  tre_backtrack_item_t item;
  struct tre_backtrack_struct *prev;
  struct tre_backtrack_struct *next;
} *tre_backtrack_t;
static reg_errcode_t tre_tnfa_run_backtrack(const tre_tnfa_t *tnfa, const void *string, regoff_t *match_tags, int eflags, regoff_t *match_end_ofs)
{
  tre_char_t prev_c = 0;
  tre_char_t next_c = 0;
  const char *str_byte = string;
  regoff_t pos = 0;
  regoff_t pos_add_next = 1;
  int reg_notbol = eflags & 1;
  int reg_noteol = eflags & 2;
  int reg_newline = tnfa->cflags & 4;
  int next_c_start;
  const char *str_byte_start;
  regoff_t pos_start = -1;
  regoff_t match_eo = -1;
  int *next_tags;
  regoff_t *tags = (void *) 0;
  tre_tnfa_transition_t *state;
  int *states_seen = (void *) 0;
  tre_mem_t mem = __tre_mem_new_impl(0, (void *) 0);
  tre_backtrack_t stack;
  tre_tnfa_transition_t *trans_i;
  regmatch_t *pmatch = (void *) 0;
  int ret;
  if (!mem)
    return 12;
  stack = __tre_mem_alloc_impl(mem, 0, (void *) 0, 0, sizeof(*stack));
  if (!stack)
  {
    ret = 12;
    goto error_exit;
  }
  stack->prev = (void *) 0;
  stack->next = (void *) 0;
  if (tnfa->num_tags)
  {
    tags = malloc((sizeof(*tags)) * tnfa->num_tags);
    if (!tags)
    {
      ret = 12;
      goto error_exit;
    }
  }
  if (tnfa->num_submatches)
  {
    pmatch = malloc((sizeof(*pmatch)) * tnfa->num_submatches);
    if (!pmatch)
    {
      ret = 12;
      goto error_exit;
    }
  }
  if (tnfa->num_states)
  {
    states_seen = malloc((sizeof(*states_seen)) * tnfa->num_states);
    if (!states_seen)
    {
      ret = 12;
      goto error_exit;
    }
  }
  retry:
  {
    int i;
    for (i = 0; i < tnfa->num_tags; i++)
    {
      tags[i] = -1;
      if (match_tags)
        match_tags[i] = -1;
    }

    for (i = 0; i < tnfa->num_states; i++)
      states_seen[i] = 0;

  }

  state = (void *) 0;
  pos = pos_start;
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
  pos_start = pos;
  next_c_start = next_c;
  str_byte_start = str_byte;
  next_tags = (void *) 0;
  for (trans_i = tnfa->initial; trans_i->state; trans_i++)
  {
    if (trans_i->assertions && ((((((((trans_i->assertions & 1) && ((pos > 0) || reg_notbol)) && ((prev_c != L'\n') || (!reg_newline))) || (((trans_i->assertions & 2) && ((next_c != L'\0') || reg_noteol)) && ((next_c != L'\n') || (!reg_newline)))) || ((trans_i->assertions & 16) && (((prev_c == L'_') || iswalnum(prev_c)) || (!((next_c == L'_') || iswalnum(next_c)))))) || ((trans_i->assertions & 32) && ((!((prev_c == L'_') || iswalnum(prev_c))) || ((next_c == L'_') || iswalnum(next_c))))) || ((trans_i->assertions & 64) && (((pos != 0) && (next_c != L'\0')) && (((prev_c == L'_') || iswalnum(prev_c)) == ((next_c == L'_') || iswalnum(next_c)))))) || ((trans_i->assertions & 128) && (((pos == 0) || (next_c == L'\0')) || (((prev_c == L'_') || iswalnum(prev_c)) != ((next_c == L'_') || iswalnum(next_c)))))))
    {
      continue;
    }
    if (state == ((void *) 0))
    {
      state = trans_i->state;
      next_tags = trans_i->tags;
    }
    else
    {
      do
      {
        int i;
        if (!stack->next)
        {
          tre_backtrack_t s;
          s = __tre_mem_alloc_impl(mem, 0, (void *) 0, 0, sizeof(*s));
          if (!s)
          {
            __tre_mem_destroy(mem);
            if (tags)
              free(tags);
            if (pmatch)
              free(pmatch);
            if (states_seen)
              free(states_seen);
            return 12;
          }
          s->prev = stack;
          s->next = (void *) 0;
          s->item.tags = __tre_mem_alloc_impl(mem, 0, (void *) 0, 0, (sizeof(*tags)) * tnfa->num_tags);
          if (!s->item.tags)
          {
            __tre_mem_destroy(mem);
            if (tags)
              free(tags);
            if (pmatch)
              free(pmatch);
            if (states_seen)
              free(states_seen);
            return 12;
          }
          stack->next = s;
          stack = s;
        }
        else
          stack = stack->next;
        stack->item.pos = pos;
        stack->item.str_byte = str_byte;
        stack->item.state = trans_i->state;
        stack->item.state_id = trans_i->state_id;
        stack->item.next_c = next_c;
        for (i = 0; i < tnfa->num_tags; i++)
          stack->item.tags[i] = tags[i];

        ;
      }
      while (0);
      {
        int *tmp = trans_i->tags;
        if (tmp)
          while ((*tmp) >= 0)
          stack->item.tags[*(tmp++)] = pos;

      }
    }
  }

  if (next_tags)
    for (; (*next_tags) >= 0; next_tags++)
    tags[*next_tags] = pos;

  if (state == ((void *) 0))
    goto backtrack;
  while (1)
  {
    tre_tnfa_transition_t *next_state;
    int empty_br_match;
    if (state == tnfa->final)
    {
      if ((match_eo < pos) || (((match_eo == pos) && match_tags) && tre_tag_order(tnfa->num_tags, tnfa->tag_directions, tags, match_tags)))
      {
        int i;
        match_eo = pos;
        if (match_tags)
          for (i = 0; i < tnfa->num_tags; i++)
          match_tags[i] = tags[i];

      }
      goto backtrack;
    }
    empty_br_match = 0;
    trans_i = state;
    if (trans_i->state && (trans_i->assertions & 256))
    {
      regoff_t so;
      regoff_t eo;
      int bt = trans_i->u.backref;
      regoff_t bt_len;
      int result;
      tre_fill_pmatch(bt + 1, pmatch, tnfa->cflags & (~8), tnfa, tags, pos);
      so = pmatch[bt].rm_so;
      eo = pmatch[bt].rm_eo;
      bt_len = eo - so;
      result = strncmp(((const char *) string) + so, str_byte - 1, (size_t) bt_len);
      if (result == 0)
      {
        if (bt_len == 0)
          empty_br_match = 1;
        if (empty_br_match && states_seen[trans_i->state_id])
        {
          goto backtrack;
        }
        states_seen[trans_i->state_id] = empty_br_match;
        str_byte += bt_len - 1;
        pos += bt_len - 1;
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
      }
      else
      {
        goto backtrack;
      }
    }
    else
    {
      if (next_c == L'\0')
        goto backtrack;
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
    }
    next_state = (void *) 0;
    for (trans_i = state; trans_i->state; trans_i++)
    {
      if ((trans_i->code_min <= ((tre_cint_t) prev_c)) && (trans_i->code_max >= ((tre_cint_t) prev_c)))
      {
        if (trans_i->assertions && (((((((((trans_i->assertions & 1) && ((pos > 0) || reg_notbol)) && ((prev_c != L'\n') || (!reg_newline))) || (((trans_i->assertions & 2) && ((next_c != L'\0') || reg_noteol)) && ((next_c != L'\n') || (!reg_newline)))) || ((trans_i->assertions & 16) && (((prev_c == L'_') || iswalnum(prev_c)) || (!((next_c == L'_') || iswalnum(next_c)))))) || ((trans_i->assertions & 32) && ((!((prev_c == L'_') || iswalnum(prev_c))) || ((next_c == L'_') || iswalnum(next_c))))) || ((trans_i->assertions & 64) && (((pos != 0) && (next_c != L'\0')) && (((prev_c == L'_') || iswalnum(prev_c)) == ((next_c == L'_') || iswalnum(next_c)))))) || ((trans_i->assertions & 128) && (((pos == 0) || (next_c == L'\0')) || (((prev_c == L'_') || iswalnum(prev_c)) != ((next_c == L'_') || iswalnum(next_c)))))) || (((((trans_i->assertions & 4) && (!(tnfa->cflags & 2))) && (!iswctype((tre_cint_t) prev_c, trans_i->u.class))) || ((((trans_i->assertions & 4) && (tnfa->cflags & 2)) && (!iswctype(towlower((tre_cint_t) prev_c), trans_i->u.class))) && (!iswctype(towupper((tre_cint_t) prev_c), trans_i->u.class)))) || ((trans_i->assertions & 8) && tre_neg_char_classes_match(trans_i->neg_classes, (tre_cint_t) prev_c, tnfa->cflags & 2)))))
        {
          continue;
        }
        if (next_state == ((void *) 0))
        {
          next_state = trans_i->state;
          next_tags = trans_i->tags;
        }
        else
        {
          do
          {
            int i;
            if (!stack->next)
            {
              tre_backtrack_t s;
              s = __tre_mem_alloc_impl(mem, 0, (void *) 0, 0, sizeof(*s));
              if (!s)
              {
                __tre_mem_destroy(mem);
                if (tags)
                  free(tags);
                if (pmatch)
                  free(pmatch);
                if (states_seen)
                  free(states_seen);
                return 12;
              }
              s->prev = stack;
              s->next = (void *) 0;
              s->item.tags = __tre_mem_alloc_impl(mem, 0, (void *) 0, 0, (sizeof(*tags)) * tnfa->num_tags);
              if (!s->item.tags)
              {
                __tre_mem_destroy(mem);
                if (tags)
                  free(tags);
                if (pmatch)
                  free(pmatch);
                if (states_seen)
                  free(states_seen);
                return 12;
              }
              stack->next = s;
              stack = s;
            }
            else
              stack = stack->next;
            stack->item.pos = pos;
            stack->item.str_byte = str_byte;
            stack->item.state = trans_i->state;
            stack->item.state_id = trans_i->state_id;
            stack->item.next_c = next_c;
            for (i = 0; i < tnfa->num_tags; i++)
              stack->item.tags[i] = tags[i];

            ;
          }
          while (0);
          {
            int *tmp;
            for (tmp = trans_i->tags; tmp && ((*tmp) >= 0); tmp++)
              stack->item.tags[*tmp] = pos;

          }
        }
      }
    }

    if (next_state != ((void *) 0))
    {
      state = next_state;
      if (next_tags)
        while ((*next_tags) >= 0)
        tags[*(next_tags++)] = pos;

    }
    else
    {
      backtrack:
      if (stack->prev)
      {
        if (stack->item.state->assertions & 256)
        {
          states_seen[stack->item.state_id] = 0;
        }
        do
        {
          int i;
          (void) 0;
          pos = stack->item.pos;
          str_byte = stack->item.str_byte;
          state = stack->item.state;
          next_c = stack->item.next_c;
          for (i = 0; i < tnfa->num_tags; i++)
            tags[i] = stack->item.tags[i];

          ;
          stack = stack->prev;
        }
        while (0);
      }
      else
        if (match_eo < 0)
      {
        if (next_c == L'\0')
        {
          break;
        }
        next_c = next_c_start;
        str_byte = str_byte_start;
        goto retry;
      }
      else
      {
        break;
      }

    }
  }

  ret = (match_eo >= 0) ? (0) : (1);
  *match_end_ofs = match_eo;
  error_exit:
  __tre_mem_destroy(mem);

  if (tags)
    free(tags);
  if (pmatch)
    free(pmatch);
  if (states_seen)
    free(states_seen);
  return ret;
}

static void tre_fill_pmatch(size_t nmatch, regmatch_t pmatch[], int cflags, const tre_tnfa_t *tnfa, regoff_t *tags, regoff_t match_eo)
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

int regexec(const regex_t * restrict preg, const char * restrict string, size_t nmatch, regmatch_t pmatch[restrict ], int eflags)
{
  tre_tnfa_t *tnfa = (void *) preg->__opaque;
  reg_errcode_t status;
  regoff_t *tags = (void *) 0;
  regoff_t eo;
  if (tnfa->cflags & 8)
    nmatch = 0;
  if ((tnfa->num_tags > 0) && (nmatch > 0))
  {
    tags = malloc((sizeof(*tags)) * tnfa->num_tags);
    if (tags == ((void *) 0))
      return 12;
  }
  if (tnfa->have_backrefs)
  {
    status = tre_tnfa_run_backtrack(tnfa, string, tags, eflags, &eo);
  }
  else
  {
    status = tre_tnfa_run_parallel(tnfa, string, tags, eflags, &eo);
  }
  if (status == 0)
    tre_fill_pmatch(nmatch, pmatch, tnfa->cflags, tnfa, tags, eo);
  if (tags)
    free(tags);
  return status;
}


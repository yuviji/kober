typedef unsigned long size_t;
typedef unsigned long wctype_t;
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
tre_pos_and_tags_t *tre_set_union(tre_mem_t mem, tre_pos_and_tags_t *set1, tre_pos_and_tags_t *set2, int *tags, int assertions)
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


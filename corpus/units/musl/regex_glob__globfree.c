typedef unsigned long size_t;
typedef struct 
{
  size_t gl_pathc;
  char **gl_pathv;
  size_t gl_offs;
  int __dummy1;
  void *__dummy2[5];
} glob_t;
void free(void *);
struct match
{
  struct match *next;
  char name[];
};
void globfree(glob_t *g)
{
  size_t i;
  for (i = 0; i < g->gl_pathc; i++)
    free(g->gl_pathv[g->gl_offs + i] - __builtin_offsetof(struct match, name));

  free(g->gl_pathv);
  g->gl_pathc = 0;
  g->gl_pathv = (void *) 0;
}


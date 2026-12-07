void free(void *);
struct match
{
  struct match *next;
  char name[];
};
void freelist(struct match *head)
{
  struct match *match;
  struct match *next;
  for (match = head->next; match; match = next)
  {
    next = match->next;
    free(match);
  }

}


typedef unsigned long size_t;
typedef unsigned int gid_t;
int getgrouplist(const char *, gid_t, gid_t *, int *);
int setgroups(size_t, const gid_t *);
int initgroups(const char *user, gid_t gid)
{
  gid_t groups[32];
  int count = 32;
  if (getgrouplist(user, gid, groups, &count) < 0)
    return -1;
  return setgroups(count, groups);
}


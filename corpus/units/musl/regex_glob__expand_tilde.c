typedef unsigned long size_t;
typedef unsigned int uid_t;
typedef unsigned int gid_t;
char *__strchrnul(const char *, int);
char *getenv(const char *);
uid_t getuid(void);
struct passwd
{
  char *pw_name;
  char *pw_passwd;
  uid_t pw_uid;
  gid_t pw_gid;
  char *pw_gecos;
  char *pw_dir;
  char *pw_shell;
};
int getpwuid_r(uid_t, struct passwd *, char *, size_t, struct passwd **);
int getpwnam_r(const char *, struct passwd *, char *, size_t, struct passwd **);
int expand_tilde(char **pat, char *buf, size_t *pos)
{
  char *p = (*pat) + 1;
  size_t i = 0;
  char delim;
  char *name_end = __strchrnul(p, '/');
  if (delim = *name_end)
    *(name_end++) = 0;
  *pat = name_end;
  char *home = (*p) ? ((void *) 0) : (getenv("HOME"));
  if (!home)
  {
    struct passwd pw;
    struct passwd *res;
    switch ((*p) ? (getpwnam_r(p, &pw, buf, 4096, &res)) : (getpwuid_r(getuid(), &pw, buf, 4096, &res)))
    {
      case 12:
        return 1;

      case 0:
        if (!res)
        default:
        return 3;


    }

    home = pw.pw_dir;
  }
  while ((i < (4096 - 2)) && (*home))
    buf[i++] = *(home++);

  if (*home)
    return 3;
  if (buf[i] = delim)
    buf[++i] = 0;
  *pos = i;
  return 0;
}


typedef unsigned long size_t;
typedef struct 
{
  size_t gl_pathc;
  char **gl_pathv;
  size_t gl_offs;
  int __dummy1;
  void *__dummy2[5];
} glob_t;
int fnmatch(const char *, const char *, int);
typedef long time_t;
typedef unsigned int mode_t;
typedef unsigned long nlink_t;
typedef long off_t;
typedef unsigned long ino_t;
typedef unsigned long dev_t;
typedef long blksize_t;
typedef long blkcnt_t;
struct timespec
{
  time_t tv_sec;
  int : (8 * ((sizeof(time_t)) - (sizeof(long)))) * (1234 == 4321);
  long tv_nsec;
  int : (8 * ((sizeof(time_t)) - (sizeof(long)))) * (1234 != 4321);
};
typedef unsigned int uid_t;
typedef unsigned int gid_t;
struct stat
{
  dev_t st_dev;
  ino_t st_ino;
  nlink_t st_nlink;
  mode_t st_mode;
  uid_t st_uid;
  gid_t st_gid;
  unsigned int __pad0;
  dev_t st_rdev;
  off_t st_size;
  blksize_t st_blksize;
  blkcnt_t st_blocks;
  struct timespec st_atim;
  struct timespec st_mtim;
  struct timespec st_ctim;
  long __unused[3];
};
int stat(const char * restrict, struct stat * restrict);
int lstat(const char * restrict, struct stat * restrict);
struct dirent
{
  ino_t d_ino;
  off_t d_off;
  unsigned short d_reclen;
  unsigned char d_type;
  char d_name[256];
};
typedef struct __dirstream DIR;
int closedir(DIR *);
DIR *opendir(const char *);
struct dirent *readdir(DIR *);
void *memcpy(void * restrict, const void * restrict, size_t);
int strcmp(const char *, const char *);
char *strchr(const char *, int);
size_t strlen(const char *);
char *strdup(const char *);
char *__strchrnul(const char *, int);
void *malloc(size_t);
void *realloc(void *, size_t);
void free(void *);
char *getenv(const char *);
void qsort(void *, size_t, size_t, int (*)(const void *, const void *));
int *___errno_location(void);
typedef long ptrdiff_t;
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
struct match
{
  struct match *next;
  char name[];
};
static int append(struct match **tail, const char *name, size_t len, int mark)
{
  struct match *new = malloc(((sizeof(struct match)) + len) + 2);
  if (!new)
    return -1;
  (*tail)->next = new;
  new->next = (void *) 0;
  memcpy(new->name, name, len + 1);
  if ((mark && len) && (name[len - 1] != '/'))
  {
    new->name[len] = '/';
    new->name[len + 1] = 0;
  }
  *tail = new;
  return 0;
}

static int do_glob(char *buf, size_t pos, int type, char *pat, int flags, int (*errfunc)(const char *path, int err), struct match **tail)
{
  if ((!type) && (!(flags & 0x02)))
    type = 8;
  if ((*pat) && (type != 4))
    type = 0;
  while (((pos + 1) < 4096) && ((*pat) == '/'))
    buf[pos++] = *(pat++);

  ptrdiff_t i = 0;
  ptrdiff_t j = 0;
  int in_bracket = 0;
  int overflow = 0;
  for (; ((pat[i] != '*') && (pat[i] != '?')) && ((!in_bracket) || (pat[i] != ']')); i++)
  {
    if (!pat[i])
    {
      if (overflow)
        return 0;
      pat += i;
      pos += j;
      i = (j = 0);
      break;
    }
    else
      if (pat[i] == '[')
    {
      in_bracket = 1;
    }
    else
      if ((pat[i] == '\\') && (!(flags & 0x40)))
    {
      if (in_bracket && (pat[i + 1] == ']'))
        break;
      if (!pat[i + 1])
        return 0;
      i++;
    }
    if (pat[i] == '/')
    {
      if (overflow)
        return 0;
      in_bracket = 0;
      pat += i + 1;
      i = -1;
      pos += j + 1;
      j = -1;
    }
    if ((pos + (j + 1)) < 4096)
    {
      buf[pos + (j++)] = pat[i];
    }
    else
      if (in_bracket)
    {
      overflow = 1;
    }
    else
    {
      return 0;
    }
    type = 0;
  }

  buf[pos] = 0;
  if (!(*pat))
  {
    struct stat st;
    if (((flags & 0x02) && ((!type) || (type == 10))) && (!stat(buf, &st)))
    {
      if ((st.st_mode & 0170000) == 0040000)
        type = 4;
      else
        type = 8;
    }
    if ((!type) && lstat(buf, &st))
    {
      if (((*___errno_location()) != 2) && (errfunc(buf, *___errno_location()) || (flags & 0x01)))
        return 2;
      return 0;
    }
    if (append(tail, buf, pos, (flags & 0x02) && (type == 4)))
      return 1;
    return 0;
  }
  char *p2 = strchr(pat, '/');
  char saved_sep = '/';
  if (p2 && (!(flags & 0x40)))
  {
    char *p;
    for (p = p2; (p > pat) && (p[-1] == '\\'); p--)
      ;

    if ((p2 - p) % 2)
    {
      p2--;
      saved_sep = '\\';
    }
  }
  DIR *dir = opendir((pos) ? (buf) : ("."));
  if (!dir)
  {
    if (errfunc(buf, *___errno_location()) || (flags & 0x01))
      return 2;
    return 0;
  }
  int old_errno = *___errno_location();
  struct dirent *de;
  while (*___errno_location() = 0, de = readdir(dir))
  {
    if (((p2 && de->d_type) && (de->d_type != 4)) && (de->d_type != 10))
      continue;
    size_t l = strlen(de->d_name);
    if (l >= (4096 - pos))
      continue;
    if (p2)
      *p2 = 0;
    int fnm_flags = ((flags & 0x40) ? (0x2) : (0)) | ((!(flags & 0x80)) ? (0x4) : (0));
    if (fnmatch(pat, de->d_name, fnm_flags))
      continue;
    if ((((p2 && (flags & 0x80)) && (de->d_name[0] == '.')) && ((!de->d_name[1]) || ((de->d_name[1] == '.') && (!de->d_name[2])))) && fnmatch(pat, de->d_name, fnm_flags | 0x4))
      continue;
    memcpy(buf + pos, de->d_name, l + 1);
    if (p2)
      *p2 = saved_sep;
    int r = do_glob(buf, pos + l, de->d_type, (p2) ? (p2) : (""), flags, errfunc, tail);
    if (r)
    {
      closedir(dir);
      return r;
    }
  }

  int readerr = *___errno_location();
  if (p2)
    *p2 = saved_sep;
  closedir(dir);
  if (readerr && (errfunc(buf, *___errno_location()) || (flags & 0x01)))
    return 2;
  *___errno_location() = old_errno;
  return 0;
}

static int ignore_err(const char *path, int err)
{
  return 0;
}

static void freelist(struct match *head)
{
  struct match *match;
  struct match *next;
  for (match = head->next; match; match = next)
  {
    next = match->next;
    free(match);
  }

}

static int sort(const void *a, const void *b)
{
  return strcmp(*((const char **) a), *((const char **) b));
}

static int expand_tilde(char **pat, char *buf, size_t *pos)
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

int glob(const char * restrict pat, int flags, int (*errfunc)(const char *path, int err), glob_t * restrict g)
{
  struct match head = {.next = (void *) 0};
  struct match *tail = &head;
  size_t cnt;
  size_t i;
  size_t offs = (flags & 0x08) ? (g->gl_offs) : (0);
  int error = 0;
  char buf[4096];
  if (!errfunc)
    errfunc = ignore_err;
  if (!(flags & 0x20))
  {
    g->gl_offs = offs;
    g->gl_pathc = 0;
    g->gl_pathv = (void *) 0;
  }
  if (*pat)
  {
    char *p = strdup(pat);
    if (!p)
      return 1;
    buf[0] = 0;
    size_t pos = 0;
    char *s = p;
    if ((flags & (0x1000 | 0x4000)) && ((*p) == '~'))
      error = expand_tilde(&s, buf, &pos);
    if (!error)
      error = do_glob(buf, pos, 0, s, flags, errfunc, &tail);
    free(p);
  }
  if (error == 1)
  {
    freelist(&head);
    return error;
  }
  for (cnt = 0, tail = head.next; tail; tail = tail->next, cnt++)
    ;

  if (!cnt)
  {
    if (flags & 0x10)
    {
      tail = &head;
      if (append(&tail, pat, strlen(pat), 0))
        return 1;
      cnt++;
    }
    else
      if (!error)
      return 3;
  }
  if (flags & 0x20)
  {
    char **pathv = realloc(g->gl_pathv, (((offs + g->gl_pathc) + cnt) + 1) * (sizeof(char *)));
    if (!pathv)
    {
      freelist(&head);
      return 1;
    }
    g->gl_pathv = pathv;
    offs += g->gl_pathc;
  }
  else
  {
    g->gl_pathv = malloc(((offs + cnt) + 1) * (sizeof(char *)));
    if (!g->gl_pathv)
    {
      freelist(&head);
      return 1;
    }
    for (i = 0; i < offs; i++)
      g->gl_pathv[i] = (void *) 0;

  }
  for (i = 0, tail = head.next; i < cnt; tail = tail->next, i++)
    g->gl_pathv[offs + i] = tail->name;

  g->gl_pathv[offs + i] = (void *) 0;
  g->gl_pathc += cnt;
  if (!(flags & 0x04))
    qsort(g->gl_pathv + offs, cnt, sizeof(char *), sort);
  return error;
}


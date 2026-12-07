typedef unsigned long size_t;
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
char *strchr(const char *, int);
size_t strlen(const char *);
void *malloc(size_t);
int *___errno_location(void);
typedef long ptrdiff_t;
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

int do_glob(char *buf, size_t pos, int type, char *pat, int flags, int (*errfunc)(const char *path, int err), struct match **tail)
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


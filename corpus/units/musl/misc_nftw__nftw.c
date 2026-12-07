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
struct FTW
{
  int base;
  int level;
};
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
DIR *fdopendir(int);
struct dirent *readdir(DIR *);
int open(const char *, int, ...);
int *___errno_location(void);
typedef unsigned long size_t;
int close(int);
void *memcpy(void * restrict, const void * restrict, size_t);
char *strcpy(char * restrict, const char * restrict);
size_t strlen(const char *);
int pthread_setcancelstate(int, int *);
struct history
{
  struct history *chain;
  dev_t dev;
  ino_t ino;
  int level;
  int base;
};
static int do_nftw(char *path, int (*fn)(const char *, const struct stat *, int, struct FTW *), int fd_limit, int flags, struct history *h)
{
  size_t l = strlen(path);
  size_t j = (l && (path[l - 1] == '/')) ? (l - 1) : (l);
  struct stat st;
  struct history new;
  int type;
  int r;
  int dfd;
  int err;
  struct FTW lev;
  st.st_dev = (st.st_ino = 0);
  if ((flags & 1) ? (lstat(path, &st)) : (stat(path, &st) < 0))
  {
    if (((!(flags & 1)) && ((*___errno_location()) == 2)) && (!lstat(path, &st)))
      type = 7;
    else
      if ((*___errno_location()) != 13)
      return -1;
    else
      type = 4;
  }
  else
    if ((st.st_mode & 0170000) == 0040000)
  {
    if (flags & 8)
      type = 6;
    else
      type = 2;
  }
  else
    if ((st.st_mode & 0170000) == 0120000)
  {
    if (flags & 1)
      type = 5;
    else
      type = 7;
  }
  else
  {
    type = 1;
  }
  if ((((flags & 2) && h) && (type != 4)) && (st.st_dev != h->dev))
    return 0;
  new.chain = h;
  new.dev = st.st_dev;
  new.ino = st.st_ino;
  new.level = (h) ? (h->level + 1) : (0);
  new.base = j + 1;
  lev.level = new.level;
  if (h)
  {
    lev.base = h->base;
  }
  else
  {
    size_t k;
    for (k = j; k && (path[k] == '/'); k--)
      ;

    for (; k && (path[k - 1] != '/'); k--)
      ;

    lev.base = k;
  }
  if ((type == 2) || (type == 6))
  {
    dfd = open(path, 00);
    err = *___errno_location();
    if ((dfd < 0) && (err == 13))
      type = 3;
    if (!fd_limit)
      close(dfd);
  }
  if ((!(flags & 8)) && (r = fn(path, &st, type, &lev)))
    return r;
  for (; h; h = h->chain)
    if ((h->dev == st.st_dev) && (h->ino == st.st_ino))
    return 0;

  if (((type == 2) || (type == 6)) && fd_limit)
  {
    if (dfd < 0)
    {
      *___errno_location() = err;
      return -1;
    }
    DIR *d = fdopendir(dfd);
    if (d)
    {
      struct dirent *de;
      while (de = readdir(d))
      {
        if ((de->d_name[0] == '.') && ((!de->d_name[1]) || ((de->d_name[1] == '.') && (!de->d_name[2]))))
          continue;
        if (strlen(de->d_name) >= (4096 - l))
        {
          *___errno_location() = 36;
          closedir(d);
          return -1;
        }
        path[j] = '/';
        strcpy((path + j) + 1, de->d_name);
        if (r = do_nftw(path, fn, fd_limit - 1, flags, &new))
        {
          closedir(d);
          return r;
        }
      }

      closedir(d);
    }
    else
    {
      close(dfd);
      return -1;
    }
  }
  path[l] = 0;
  if ((flags & 8) && (r = fn(path, &st, type, &lev)))
    return r;
  return 0;
}

int nftw(const char *path, int (*fn)(const char *, const struct stat *, int, struct FTW *), int fd_limit, int flags)
{
  int r;
  int cs;
  size_t l;
  char pathbuf[4096 + 1];
  if (fd_limit <= 0)
    return 0;
  l = strlen(path);
  if (l > 4096)
  {
    *___errno_location() = 36;
    return -1;
  }
  memcpy(pathbuf, path, l + 1);
  pthread_setcancelstate(1, &cs);
  r = do_nftw(pathbuf, fn, fd_limit, flags, (void *) 0);
  pthread_setcancelstate(cs, 0);
  return r;
}


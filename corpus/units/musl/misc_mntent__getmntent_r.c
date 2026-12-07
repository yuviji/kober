typedef unsigned long size_t;
typedef long ssize_t;
typedef struct _IO_FILE FILE;
int feof(FILE *);
int ferror(FILE *);
char *fgets(char * restrict, int, FILE * restrict);
int fscanf(FILE * restrict, const char * restrict, ...);
int sscanf(const char * restrict, const char * restrict, ...);
ssize_t getline(char ** restrict, size_t * restrict, FILE * restrict);
char *strchr(const char *, int);
size_t strlen(const char *);
struct mntent
{
  char *mnt_fsname;
  char *mnt_dir;
  char *mnt_type;
  char *mnt_opts;
  int mnt_freq;
  int mnt_passno;
};
int *___errno_location(void);
static char *internal_buf;
static size_t internal_bufsize;
static char *unescape_ent(char *beg)
{
  char *dest = beg;
  const char *src = beg;
  while (*src)
  {
    const char *val;
    unsigned char cval = 0;
    if ((*src) != '\\')
    {
      *(dest++) = *(src++);
      continue;
    }
    if (src[1] == '\\')
    {
      ++src;
      *(dest++) = *(src++);
      continue;
    }
    val = src + 1;
    for (int i = 0; i < 3; ++i)
    {
      if (((*val) >= '0') && ((*val) <= '7'))
      {
        cval <<= 3;
        cval += (*(val++)) - '0';
      }
      else
      {
        break;
      }
    }

    if (cval)
    {
      *(dest++) = cval;
      src = val;
    }
    else
    {
      *(dest++) = *(src++);
    }
  }

  *dest = 0;
  return beg;
}

struct mntent *getmntent_r(FILE *f, struct mntent *mnt, char *linebuf, int buflen)
{
  int n[8];
  int use_internal = linebuf == ((char *) (&internal_buf));
  size_t len;
  size_t i;
  mnt->mnt_freq = 0;
  mnt->mnt_passno = 0;
  do
  {
    if (use_internal)
    {
      getline(&internal_buf, &internal_bufsize, f);
      linebuf = internal_buf;
    }
    else
    {
      fgets(linebuf, buflen, f);
    }
    if (feof(f) || ferror(f))
      return 0;
    if (!strchr(linebuf, '\n'))
    {
      fscanf(f, "%*[^\n]%*[\n]");
      *___errno_location() = 34;
      return 0;
    }
    len = strlen(linebuf);
    if (len > 0x7fffffff)
      continue;
    for (i = 0; i < ((sizeof(n)) / (sizeof(*n))); i++)
      n[i] = len;

    sscanf(linebuf, " %n%*[^ \t]%n %n%*[^ \t]%n %n%*[^ \t]%n %n%*[^ \t]%n %d %d", n, n + 1, n + 2, n + 3, n + 4, n + 5, n + 6, n + 7, &mnt->mnt_freq, &mnt->mnt_passno);
  }
  while ((linebuf[n[0]] == '#') || (n[1] == len));
  linebuf[n[1]] = 0;
  linebuf[n[3]] = 0;
  linebuf[n[5]] = 0;
  linebuf[n[7]] = 0;
  mnt->mnt_fsname = unescape_ent(linebuf + n[0]);
  mnt->mnt_dir = unescape_ent(linebuf + n[2]);
  mnt->mnt_type = unescape_ent(linebuf + n[4]);
  mnt->mnt_opts = unescape_ent(linebuf + n[6]);
  return mnt;
}


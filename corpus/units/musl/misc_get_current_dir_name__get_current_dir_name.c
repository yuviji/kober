typedef unsigned long size_t;
char *getenv(const char *);
char *strdup(const char *);
typedef long off_t;
typedef unsigned int uid_t;
typedef unsigned int gid_t;
char *getcwd(char *, size_t);
typedef long time_t;
typedef unsigned int mode_t;
typedef unsigned long nlink_t;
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
char *get_current_dir_name(void)
{
  struct stat a;
  struct stat b;
  char *res = getenv("PWD");
  if (((((res && (*res)) && (!stat(res, &a))) && (!stat(".", &b))) && (a.st_dev == b.st_dev)) && (a.st_ino == b.st_ino))
    return strdup(res);
  return getcwd(0, 0);
}


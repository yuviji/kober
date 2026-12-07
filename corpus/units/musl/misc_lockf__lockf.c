typedef long off_t;
typedef int pid_t;
pid_t getpid(void);
struct flock
{
  short l_type;
  short l_whence;
  off_t l_start;
  off_t l_len;
  pid_t l_pid;
};
int fcntl(int, int, ...);
int *___errno_location(void);
int lockf(int fd, int op, off_t size)
{
  struct flock l = {.l_type = 1, .l_whence = 1, .l_len = size};
  switch (op)
  {
    case 3:
      l.l_type = 0;
      if (fcntl(fd, 5, &l) < 0)
      return -1;
      if ((l.l_type == 2) || (l.l_pid == getpid()))
      return 0;
      *___errno_location() = 13;
      return -1;

    case 0:
      l.l_type = 2;

    case 2:
      return fcntl(fd, 6, &l);

    case 1:
      return fcntl(fd, 7, &l);

  }

  *___errno_location() = 22;
  return -1;
}


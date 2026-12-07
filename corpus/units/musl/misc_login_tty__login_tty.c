typedef int pid_t;
int ioctl(int, int, ...);
int close(int);
int dup2(int, int);
pid_t setsid(void);
int login_tty(int fd)
{
  setsid();
  if (ioctl(fd, 0x540E, (char *) 0))
    return -1;
  dup2(fd, 0);
  dup2(fd, 1);
  dup2(fd, 2);
  if (fd > 2)
    close(fd);
  return 0;
}


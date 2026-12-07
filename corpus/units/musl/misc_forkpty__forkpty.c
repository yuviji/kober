typedef int pid_t;
struct winsize
{
  unsigned short ws_row;
  unsigned short ws_col;
  unsigned short ws_xpixel;
  unsigned short ws_ypixel;
};
typedef unsigned char cc_t;
typedef unsigned int speed_t;
typedef unsigned int tcflag_t;
struct termios
{
  tcflag_t c_iflag;
  tcflag_t c_oflag;
  tcflag_t c_cflag;
  tcflag_t c_lflag;
  cc_t c_line;
  cc_t c_cc[32];
  speed_t __c_ispeed;
  speed_t __c_ospeed;
};
int openpty(int *, int *, char *, const struct termios *, const struct winsize *);
int login_tty(int);
typedef unsigned long size_t;
typedef long ssize_t;
int pipe2(int [2], int);
int close(int);
ssize_t read(int, void *, size_t);
ssize_t write(int, const void *, size_t);
pid_t fork(void);
_Noreturn void _exit(int);
int *___errno_location(void);
pid_t waitpid(pid_t, int *, int);
typedef struct __sigset_t
{
  unsigned long __bits[128 / (sizeof(long))];
} sigset_t;
int sigfillset(sigset_t *);
int pthread_sigmask(int, const sigset_t * restrict, sigset_t * restrict);
int pthread_setcancelstate(int, int *);
int forkpty(int *pm, char *name, const struct termios *tio, const struct winsize *ws)
{
  int m;
  int s;
  int ec = 0;
  int p[2];
  int cs;
  pid_t pid = -1;
  sigset_t set;
  sigset_t oldset;
  if (openpty(&m, &s, name, tio, ws) < 0)
    return -1;
  sigfillset(&set);
  pthread_sigmask(0, &set, &oldset);
  pthread_setcancelstate(1, &cs);
  if (pipe2(p, 02000000))
  {
    close(s);
    goto out;
  }
  pid = fork();
  if (!pid)
  {
    close(m);
    close(p[0]);
    if (login_tty(s))
    {
      write(p[1], &(*___errno_location()), sizeof(*___errno_location()));
      _exit(127);
    }
    close(p[1]);
    pthread_setcancelstate(cs, 0);
    pthread_sigmask(2, &oldset, 0);
    return 0;
  }
  close(s);
  close(p[1]);
  if (read(p[0], &ec, sizeof(ec)) > 0)
  {
    int status;
    waitpid(pid, &status, 0);
    pid = -1;
    *___errno_location() = ec;
  }
  close(p[0]);
  out:
  if (pid > 0)
    *pm = m;
  else
    close(m);

  pthread_setcancelstate(cs, 0);
  pthread_sigmask(2, &oldset, 0);
  return pid;
}


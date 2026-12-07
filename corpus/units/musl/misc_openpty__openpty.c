typedef unsigned long size_t;
int open(const char *, int, ...);
int close(int);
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
int tcsetattr(int, int, const struct termios *);
int ioctl(int, int, ...);
int snprintf(char * restrict, size_t, const char * restrict, ...);
int pthread_setcancelstate(int, int *);
int openpty(int *pm, int *ps, char *name, const struct termios *tio, const struct winsize *ws)
{
  int m;
  int s;
  int n = 0;
  int cs;
  char buf[20];
  m = open("/dev/ptmx", 02 | 0400);
  if (m < 0)
    return -1;
  pthread_setcancelstate(1, &cs);
  if (ioctl(m, 0x40045431, &n) || ioctl(m, 0x80045430, &n))
    goto fail;
  if (!name)
    name = buf;
  snprintf(name, sizeof(buf), "/dev/pts/%d", n);
  if ((s = open(name, 02 | 0400)) < 0)
    goto fail;
  if (tio)
    tcsetattr(s, 0, tio);
  if (ws)
    ioctl(s, 0x5414, ws);
  *pm = m;
  *ps = s;
  pthread_setcancelstate(cs, 0);
  return 0;
  fail:
  close(m);

  pthread_setcancelstate(cs, 0);
  return -1;
}


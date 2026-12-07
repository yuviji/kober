int open(const char *, int, ...);
typedef unsigned long size_t;
int close(int);
int dprintf(int, const char * restrict, ...);
char *strchr(const char *, int);
char *getenv(const char *);
int pthread_setcancelstate(int, int *);
static int _strcolcmp(const char *lstr, const char *bstr)
{
  size_t i = 0;
  while ((lstr[i] && bstr[i]) && (bstr[i] == lstr[i]))
    i++;

  if (lstr[i] || (bstr[i] && (bstr[i] != ':')))
    return 1;
  return 0;
}

int fmtmsg(long classification, const char *label, int severity, const char *text, const char *action, const char *tag)
{
  int ret = 0;
  int i;
  int consolefd;
  int verb = 0;
  char *errstring = 0;
  char *cmsg = getenv("MSGVERB");
  char * const msgs[] = {"label", "severity", "text", "action", "tag", (void *) 0};
  int cs;
  pthread_setcancelstate(1, &cs);
  if (severity == 1)
    errstring = "HALT: ";
  else
    if (severity == 2)
    errstring = "ERROR: ";
  else
    if (severity == 3)
    errstring = "WARNING: ";
  else
    if (severity == 4)
    errstring = "INFO: ";
  if (classification & 512)
  {
    consolefd = open("/dev/console", 01);
    if (consolefd < 0)
    {
      ret = 4;
    }
    else
    {
      if (dprintf(consolefd, "%s%s%s%s%s%s%s%s\n", (label) ? (label) : (""), (label) ? (": ") : (""), (severity) ? (errstring) : (""), (text) ? (text) : (""), (action) ? ("\nTO FIX: ") : (""), (action) ? (action) : (""), (action) ? (" ") : (""), (tag) ? (tag) : ("")) < 1)
        ret = 4;
      close(consolefd);
    }
  }
  if (classification & 256)
  {
    while (cmsg && cmsg[0])
    {
      for (i = 0; msgs[i]; i++)
      {
        if (!_strcolcmp(msgs[i], cmsg))
          break;
      }

      if (msgs[i] == ((void *) 0))
      {
        verb = 0xFF;
        break;
      }
      else
      {
        verb |= 1 << i;
        cmsg = strchr(cmsg, ':');
        if (cmsg)
          cmsg++;
      }
    }

    if (!verb)
      verb = 0xFF;
    if (dprintf(2, "%s%s%s%s%s%s%s%s\n", ((verb & 1) && label) ? (label) : (""), ((verb & 1) && label) ? (": ") : (""), ((verb & 2) && severity) ? (errstring) : (""), ((verb & 4) && text) ? (text) : (""), ((verb & 8) && action) ? ("\nTO FIX: ") : (""), ((verb & 8) && action) ? (action) : (""), ((verb & 8) && action) ? (" ") : (""), ((verb & 16) && tag) ? (tag) : ("")) < 1)
      ret |= 1;
  }
  if ((ret & (4 | 1)) == (4 | 1))
    ret = -1;
  pthread_setcancelstate(cs, 0);
  return ret;
}


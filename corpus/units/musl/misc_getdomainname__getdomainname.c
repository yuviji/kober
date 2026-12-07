typedef unsigned long size_t;
struct utsname
{
  char sysname[65];
  char nodename[65];
  char release[65];
  char version[65];
  char machine[65];
  char domainname[65];
};
int uname(struct utsname *);
char *strcpy(char * restrict, const char * restrict);
size_t strlen(const char *);
int *___errno_location(void);
int getdomainname(char *name, size_t len)
{
  struct utsname temp;
  uname(&temp);
  if ((!len) || (strlen(temp.domainname) >= len))
  {
    *___errno_location() = 22;
    return -1;
  }
  strcpy(name, temp.domainname);
  return 0;
}


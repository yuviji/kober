typedef unsigned long size_t;
char *strcpy(char * restrict, const char * restrict);
size_t strlen(const char *);
char *strcat(char * restrict dest, const char * restrict src)
{
  strcpy(dest + strlen(dest), src);
  return dest;
}


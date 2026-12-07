int *___errno_location(void);
typedef unsigned long size_t;
struct __locale_map;
struct __locale_struct
{
  const struct __locale_map *cat[6];
};
struct tls_module
{
  struct tls_module *next;
  void *image;
  size_t len;
  size_t size;
  size_t align;
  size_t offset;
};
struct __libc
{
  char can_do_threads;
  char threaded;
  char secure;
  volatile signed char need_locks;
  int threads_minus_1;
  size_t *auxv;
  struct tls_module *tls_head;
  size_t tls_size;
  size_t tls_align;
  size_t tls_cnt;
  size_t page_size;
  struct __locale_struct global_locale;
};
extern struct __libc __libc;
unsigned long __getauxval(unsigned long item)
{
  size_t *auxv = __libc.auxv;
  if (item == 23)
    return __libc.secure;
  for (; *auxv; auxv += 2)
    if ((*auxv) == item)
    return auxv[1];

  *___errno_location() = 2;
  return 0;
}


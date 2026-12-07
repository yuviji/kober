typedef struct s1 t1;
typedef unsigned int uint32_t;
typedef unsigned long size_t;
typedef uint32_t (*t2)(uint32_t *, const unsigned char *, size_t, const uint32_t *, uint32_t, uint32_t *, size_t);
struct s1
{
  size_t f4;
  void (*f1)(const t1 **, const void *, size_t);
  void (*f2)(const t1 **, const void *, const void *, size_t);
  void (*f3)(const t1 **, void *, size_t);
};
int memcmp(const void *, const void *, size_t);
uint32_t fn_3c9eec96f3_2(uint32_t);
uint32_t fn_3c9eec96f3(const t1 **, const uint32_t *, int, uint32_t *, size_t, t2);
void fn_3c9eec96f3_1(void *, size_t, const uint32_t *);

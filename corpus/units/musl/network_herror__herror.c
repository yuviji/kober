typedef struct _IO_FILE FILE;
int fprintf(FILE * restrict, const char * restrict, ...);
extern FILE __stderr_FILE;
int *__h_errno_location(void);
const char *hstrerror(int);
void herror(const char *msg)
{
  fprintf(&__stderr_FILE, "%s%s%s\n", (msg) ? (msg) : (""), (msg) ? (": ") : (""), hstrerror(*__h_errno_location()));
}


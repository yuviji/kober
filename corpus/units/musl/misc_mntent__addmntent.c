typedef struct _IO_FILE FILE;
int fseek(FILE *, long, int);
int fprintf(FILE * restrict, const char * restrict, ...);
struct mntent
{
  char *mnt_fsname;
  char *mnt_dir;
  char *mnt_type;
  char *mnt_opts;
  int mnt_freq;
  int mnt_passno;
};
int addmntent(FILE *f, const struct mntent *mnt)
{
  if (fseek(f, 0, 2))
    return 1;
  return fprintf(f, "%s\t%s\t%s\t%s\t%d\t%d\n", mnt->mnt_fsname, mnt->mnt_dir, mnt->mnt_type, mnt->mnt_opts, mnt->mnt_freq, mnt->mnt_passno) < 0;
}


int ioctl(int, int, ...);
int sockatmark(int s)
{
  int ret;
  if (ioctl(s, 0x8905, &ret) < 0)
    return -1;
  return ret;
}


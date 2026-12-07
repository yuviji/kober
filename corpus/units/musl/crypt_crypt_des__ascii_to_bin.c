typedef unsigned int uint32_t;
uint32_t ascii_to_bin(int ch)
{
  int sch = (ch < 0x80) ? (ch) : (-(0x100 - ch));
  int retval;
  retval = sch - '.';
  if (sch >= 'A')
  {
    retval = sch - ('A' - 12);
    if (sch >= 'a')
      retval = sch - ('a' - 38);
  }
  retval &= 0x3f;
  return retval;
}


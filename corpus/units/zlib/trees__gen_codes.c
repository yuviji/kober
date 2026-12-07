typedef unsigned short ush;
typedef ush ushf;
typedef struct ct_data_s
{
  union 
  {
    ush freq;
    ush code;
  } fc;
  union 
  {
    ush dad;
    ush len;
  } dl;
} ct_data;
static unsigned int bi_reverse(unsigned int code, int len)
{
  register unsigned int res = 0;
  do
  {
    res |= code & 1;
    code >>= 1, res <<= 1;
  }
  while ((--len) > 0);
  return res >> 1;
}

void gen_codes(ct_data *tree, int max_code, ushf *bl_count)
{
  ush next_code[15 + 1];
  unsigned int code = 0;
  int bits;
  int n;
  for (bits = 1; bits <= 15; bits++)
  {
    code = (code + bl_count[bits - 1]) << 1;
    next_code[bits] = (ush) code;
  }

  ;
  ;
  for (n = 0; n <= max_code; n++)
  {
    int len = tree[n].dl.len;
    if (len == 0)
      continue;
    tree[n].fc.code = (ush) bi_reverse(next_code[len]++, len);
    ;
  }

}


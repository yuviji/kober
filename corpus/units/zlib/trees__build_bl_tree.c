typedef unsigned char Byte;
typedef unsigned int uInt;
typedef unsigned long uLong;
typedef Byte Bytef;
typedef int intf;
typedef void *voidpf;
typedef voidpf (*alloc_func)(voidpf opaque, uInt items, uInt size);
typedef void (*free_func)(voidpf opaque, voidpf address);
struct internal_state;
typedef struct z_stream_s
{
  Bytef *next_in;
  uInt avail_in;
  uLong total_in;
  Bytef *next_out;
  uInt avail_out;
  uLong total_out;
  char *msg;
  struct internal_state *state;
  alloc_func zalloc;
  free_func zfree;
  voidpf opaque;
  int data_type;
  uLong adler;
  uLong reserved;
} z_stream;
typedef z_stream *z_streamp;
typedef struct gz_header_s
{
  int text;
  uLong time;
  int xflags;
  int os;
  Bytef *extra;
  uInt extra_len;
  uInt extra_max;
  Bytef *name;
  uInt name_max;
  Bytef *comment;
  uInt comm_max;
  int hcrc;
  int done;
} gz_header;
typedef gz_header *gz_headerp;
typedef unsigned char uch;
typedef uch uchf;
typedef unsigned short ush;
typedef ush ushf;
typedef unsigned long ulg;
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
typedef struct static_tree_desc_s static_tree_desc;
typedef struct tree_desc_s
{
  ct_data *dyn_tree;
  int max_code;
  const static_tree_desc *stat_desc;
} tree_desc;
typedef ush Pos;
typedef Pos Posf;
typedef unsigned int IPos;
typedef struct internal_state
{
  z_streamp strm;
  int status;
  Bytef *pending_buf;
  ulg pending_buf_size;
  Bytef *pending_out;
  ulg pending;
  int wrap;
  gz_headerp gzhead;
  ulg gzindex;
  Byte method;
  int last_flush;
  uInt w_size;
  uInt w_bits;
  uInt w_mask;
  Bytef *window;
  ulg window_size;
  Posf *prev;
  Posf *head;
  uInt ins_h;
  uInt hash_size;
  uInt hash_bits;
  uInt hash_mask;
  uInt hash_shift;
  long block_start;
  uInt match_length;
  IPos prev_match;
  int match_available;
  uInt strstart;
  uInt match_start;
  uInt lookahead;
  uInt prev_length;
  uInt max_chain_length;
  uInt max_lazy_match;
  int level;
  int strategy;
  uInt good_match;
  int nice_match;
  struct ct_data_s dyn_ltree[(2 * ((256 + 1) + 29)) + 1];
  struct ct_data_s dyn_dtree[(2 * 30) + 1];
  struct ct_data_s bl_tree[(2 * 19) + 1];
  struct tree_desc_s l_desc;
  struct tree_desc_s d_desc;
  struct tree_desc_s bl_desc;
  ush bl_count[15 + 1];
  int heap[(2 * ((256 + 1) + 29)) + 1];
  int heap_len;
  int heap_max;
  uch depth[(2 * ((256 + 1) + 29)) + 1];
  uchf *sym_buf;
  uInt lit_bufsize;
  uInt sym_next;
  uInt sym_end;
  ulg opt_len;
  ulg static_len;
  uInt matches;
  uInt insert;
  ush bi_buf;
  int bi_valid;
  ulg high_water;
} deflate_state;
static const uch bl_order[19] = {16, 17, 18, 0, 8, 7, 9, 6, 10, 5, 11, 4, 12, 3, 13, 2, 14, 1, 15};
struct static_tree_desc_s
{
  const ct_data *static_tree;
  const intf *extra_bits;
  int extra_base;
  int elems;
  int max_length;
};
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

static void gen_codes(ct_data *tree, int max_code, ushf *bl_count)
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

static void pqdownheap(deflate_state *s, ct_data *tree, int k)
{
  int v = s->heap[k];
  int j = k << 1;
  while (j <= s->heap_len)
  {
    if ((j < s->heap_len) && ((tree[s->heap[j + 1]].fc.freq < tree[s->heap[j]].fc.freq) || ((tree[s->heap[j + 1]].fc.freq == tree[s->heap[j]].fc.freq) && (s->depth[s->heap[j + 1]] <= s->depth[s->heap[j]]))))
    {
      j++;
    }
    if ((tree[v].fc.freq < tree[s->heap[j]].fc.freq) || ((tree[v].fc.freq == tree[s->heap[j]].fc.freq) && (s->depth[v] <= s->depth[s->heap[j]])))
      break;
    s->heap[k] = s->heap[j];
    k = j;
    j <<= 1;
  }

  s->heap[k] = v;
}

static void gen_bitlen(deflate_state *s, tree_desc *desc)
{
  ct_data *tree = desc->dyn_tree;
  int max_code = desc->max_code;
  const ct_data *stree = desc->stat_desc->static_tree;
  const intf *extra = desc->stat_desc->extra_bits;
  int base = desc->stat_desc->extra_base;
  int max_length = desc->stat_desc->max_length;
  int h;
  int n;
  int m;
  int bits;
  int xbits;
  ush f;
  int overflow = 0;
  for (bits = 0; bits <= 15; bits++)
    s->bl_count[bits] = 0;

  tree[s->heap[s->heap_max]].dl.len = 0;
  for (h = s->heap_max + 1; h < ((2 * ((256 + 1) + 29)) + 1); h++)
  {
    n = s->heap[h];
    bits = tree[tree[n].dl.dad].dl.len + 1;
    if (bits > max_length)
      bits = max_length, overflow++;
    tree[n].dl.len = (ush) bits;
    if (n > max_code)
      continue;
    s->bl_count[bits]++;
    xbits = 0;
    if (n >= base)
      xbits = extra[n - base];
    f = tree[n].fc.freq;
    s->opt_len += ((ulg) f) * ((unsigned int) (bits + xbits));
    if (stree)
      s->static_len += ((ulg) f) * ((unsigned int) (stree[n].dl.len + xbits));
  }

  if (overflow == 0)
    return;
  ;
  do
  {
    bits = max_length - 1;
    while (s->bl_count[bits] == 0)
      bits--;

    s->bl_count[bits]--;
    s->bl_count[bits + 1] += 2;
    s->bl_count[max_length]--;
    overflow -= 2;
  }
  while (overflow > 0);
  for (bits = max_length; bits != 0; bits--)
  {
    n = s->bl_count[bits];
    while (n != 0)
    {
      m = s->heap[--h];
      if (m > max_code)
        continue;
      if (((unsigned int) tree[m].dl.len) != ((unsigned int) bits))
      {
        ;
        s->opt_len += (((ulg) bits) - tree[m].dl.len) * tree[m].fc.freq;
        tree[m].dl.len = (ush) bits;
      }
      n--;
    }

  }

}

static void build_tree(deflate_state *s, tree_desc *desc)
{
  ct_data *tree = desc->dyn_tree;
  const ct_data *stree = desc->stat_desc->static_tree;
  int elems = desc->stat_desc->elems;
  int n;
  int m;
  int max_code = -1;
  int node;
  s->heap_len = 0, s->heap_max = (2 * ((256 + 1) + 29)) + 1;
  for (n = 0; n < elems; n++)
  {
    if (tree[n].fc.freq != 0)
    {
      s->heap[++s->heap_len] = (max_code = n);
      s->depth[n] = 0;
    }
    else
    {
      tree[n].dl.len = 0;
    }
  }

  while (s->heap_len < 2)
  {
    node = (s->heap[++s->heap_len] = (max_code < 2) ? (++max_code) : (0));
    tree[node].fc.freq = 1;
    s->depth[node] = 0;
    s->opt_len--;
    if (stree)
      s->static_len -= stree[node].dl.len;
  }

  desc->max_code = max_code;
  for (n = s->heap_len / 2; n >= 1; n--)
    pqdownheap(s, tree, n);

  node = elems;
  do
  {
    {
      n = s->heap[1];
      s->heap[1] = s->heap[s->heap_len--];
      pqdownheap(s, tree, 1);
    }
    ;
    m = s->heap[1];
    s->heap[--s->heap_max] = n;
    s->heap[--s->heap_max] = m;
    tree[node].fc.freq = tree[n].fc.freq + tree[m].fc.freq;
    s->depth[node] = (uch) (((s->depth[n] >= s->depth[m]) ? (s->depth[n]) : (s->depth[m])) + 1);
    tree[n].dl.dad = (tree[m].dl.dad = (ush) node);
    s->heap[1] = node++;
    pqdownheap(s, tree, 1);
  }
  while (s->heap_len >= 2);
  s->heap[--s->heap_max] = s->heap[1];
  gen_bitlen(s, (tree_desc *) desc);
  gen_codes((ct_data *) tree, max_code, s->bl_count);
}

static void scan_tree(deflate_state *s, ct_data *tree, int max_code)
{
  int n;
  int prevlen = -1;
  int curlen;
  int nextlen = tree[0].dl.len;
  int count = 0;
  int max_count = 7;
  int min_count = 4;
  if (nextlen == 0)
    max_count = 138, min_count = 3;
  tree[max_code + 1].dl.len = (ush) 0xffff;
  for (n = 0; n <= max_code; n++)
  {
    curlen = nextlen;
    nextlen = tree[n + 1].dl.len;
    if (((++count) < max_count) && (curlen == nextlen))
    {
      continue;
    }
    else
      if (count < min_count)
    {
      s->bl_tree[curlen].fc.freq += count;
    }
    else
      if (curlen != 0)
    {
      if (curlen != prevlen)
        s->bl_tree[curlen].fc.freq++;
      s->bl_tree[16].fc.freq++;
    }
    else
      if (count <= 10)
    {
      s->bl_tree[17].fc.freq++;
    }
    else
    {
      s->bl_tree[18].fc.freq++;
    }
    count = 0;
    prevlen = curlen;
    if (nextlen == 0)
    {
      max_count = 138, min_count = 3;
    }
    else
      if (curlen == nextlen)
    {
      max_count = 6, min_count = 3;
    }
    else
    {
      max_count = 7, min_count = 4;
    }
  }

}

int build_bl_tree(deflate_state *s)
{
  int max_blindex;
  scan_tree(s, (ct_data *) s->dyn_ltree, s->l_desc.max_code);
  scan_tree(s, (ct_data *) s->dyn_dtree, s->d_desc.max_code);
  build_tree(s, (tree_desc *) (&s->bl_desc));
  for (max_blindex = 19 - 1; max_blindex >= 3; max_blindex--)
  {
    if (s->bl_tree[bl_order[max_blindex]].dl.len != 0)
      break;
  }

  s->opt_len += (((3 * (((ulg) max_blindex) + 1)) + 5) + 5) + 4;
  ;
  return max_blindex;
}


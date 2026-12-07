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
static void send_tree(deflate_state *s, ct_data *tree, int max_code)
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
      do
      {
        {
          int len = s->bl_tree[curlen].dl.len;
          if (s->bi_valid > (((int) 16) - len))
          {
            int val = (int) s->bl_tree[curlen].fc.code;
            s->bi_buf |= ((ush) val) << s->bi_valid;
            {
              {
                s->pending_buf[s->pending++] = (Bytef) ((uch) (s->bi_buf & 0xff));
              }
              ;
              {
                s->pending_buf[s->pending++] = (Bytef) ((uch) (((ush) s->bi_buf) >> 8));
              }
              ;
            }
            ;
            s->bi_buf = ((ush) val) >> (16 - s->bi_valid);
            s->bi_valid += len - 16;
          }
          else
          {
            s->bi_buf |= ((ush) s->bl_tree[curlen].fc.code) << s->bi_valid;
            s->bi_valid += len;
          }
        }
        ;
      }
      while ((--count) != 0);
    }
    else
      if (curlen != 0)
    {
      if (curlen != prevlen)
      {
        {
          int len = s->bl_tree[curlen].dl.len;
          if (s->bi_valid > (((int) 16) - len))
          {
            int val = (int) s->bl_tree[curlen].fc.code;
            s->bi_buf |= ((ush) val) << s->bi_valid;
            {
              {
                s->pending_buf[s->pending++] = (Bytef) ((uch) (s->bi_buf & 0xff));
              }
              ;
              {
                s->pending_buf[s->pending++] = (Bytef) ((uch) (((ush) s->bi_buf) >> 8));
              }
              ;
            }
            ;
            s->bi_buf = ((ush) val) >> (16 - s->bi_valid);
            s->bi_valid += len - 16;
          }
          else
          {
            s->bi_buf |= ((ush) s->bl_tree[curlen].fc.code) << s->bi_valid;
            s->bi_valid += len;
          }
        }
        ;
        count--;
      }
      ;
      {
        int len = s->bl_tree[16].dl.len;
        if (s->bi_valid > (((int) 16) - len))
        {
          int val = (int) s->bl_tree[16].fc.code;
          s->bi_buf |= ((ush) val) << s->bi_valid;
          {
            {
              s->pending_buf[s->pending++] = (Bytef) ((uch) (s->bi_buf & 0xff));
            }
            ;
            {
              s->pending_buf[s->pending++] = (Bytef) ((uch) (((ush) s->bi_buf) >> 8));
            }
            ;
          }
          ;
          s->bi_buf = ((ush) val) >> (16 - s->bi_valid);
          s->bi_valid += len - 16;
        }
        else
        {
          s->bi_buf |= ((ush) s->bl_tree[16].fc.code) << s->bi_valid;
          s->bi_valid += len;
        }
      }
      ;
      {
        int len = 2;
        if (s->bi_valid > (((int) 16) - len))
        {
          int val = ((int) count) - 3;
          s->bi_buf |= ((ush) val) << s->bi_valid;
          {
            {
              s->pending_buf[s->pending++] = (Bytef) ((uch) (s->bi_buf & 0xff));
            }
            ;
            {
              s->pending_buf[s->pending++] = (Bytef) ((uch) (((ush) s->bi_buf) >> 8));
            }
            ;
          }
          ;
          s->bi_buf = ((ush) val) >> (16 - s->bi_valid);
          s->bi_valid += len - 16;
        }
        else
        {
          s->bi_buf |= ((ush) (count - 3)) << s->bi_valid;
          s->bi_valid += len;
        }
      }
      ;
    }
    else
      if (count <= 10)
    {
      {
        int len = s->bl_tree[17].dl.len;
        if (s->bi_valid > (((int) 16) - len))
        {
          int val = (int) s->bl_tree[17].fc.code;
          s->bi_buf |= ((ush) val) << s->bi_valid;
          {
            {
              s->pending_buf[s->pending++] = (Bytef) ((uch) (s->bi_buf & 0xff));
            }
            ;
            {
              s->pending_buf[s->pending++] = (Bytef) ((uch) (((ush) s->bi_buf) >> 8));
            }
            ;
          }
          ;
          s->bi_buf = ((ush) val) >> (16 - s->bi_valid);
          s->bi_valid += len - 16;
        }
        else
        {
          s->bi_buf |= ((ush) s->bl_tree[17].fc.code) << s->bi_valid;
          s->bi_valid += len;
        }
      }
      ;
      {
        int len = 3;
        if (s->bi_valid > (((int) 16) - len))
        {
          int val = ((int) count) - 3;
          s->bi_buf |= ((ush) val) << s->bi_valid;
          {
            {
              s->pending_buf[s->pending++] = (Bytef) ((uch) (s->bi_buf & 0xff));
            }
            ;
            {
              s->pending_buf[s->pending++] = (Bytef) ((uch) (((ush) s->bi_buf) >> 8));
            }
            ;
          }
          ;
          s->bi_buf = ((ush) val) >> (16 - s->bi_valid);
          s->bi_valid += len - 16;
        }
        else
        {
          s->bi_buf |= ((ush) (count - 3)) << s->bi_valid;
          s->bi_valid += len;
        }
      }
      ;
    }
    else
    {
      {
        int len = s->bl_tree[18].dl.len;
        if (s->bi_valid > (((int) 16) - len))
        {
          int val = (int) s->bl_tree[18].fc.code;
          s->bi_buf |= ((ush) val) << s->bi_valid;
          {
            {
              s->pending_buf[s->pending++] = (Bytef) ((uch) (s->bi_buf & 0xff));
            }
            ;
            {
              s->pending_buf[s->pending++] = (Bytef) ((uch) (((ush) s->bi_buf) >> 8));
            }
            ;
          }
          ;
          s->bi_buf = ((ush) val) >> (16 - s->bi_valid);
          s->bi_valid += len - 16;
        }
        else
        {
          s->bi_buf |= ((ush) s->bl_tree[18].fc.code) << s->bi_valid;
          s->bi_valid += len;
        }
      }
      ;
      {
        int len = 7;
        if (s->bi_valid > (((int) 16) - len))
        {
          int val = ((int) count) - 11;
          s->bi_buf |= ((ush) val) << s->bi_valid;
          {
            {
              s->pending_buf[s->pending++] = (Bytef) ((uch) (s->bi_buf & 0xff));
            }
            ;
            {
              s->pending_buf[s->pending++] = (Bytef) ((uch) (((ush) s->bi_buf) >> 8));
            }
            ;
          }
          ;
          s->bi_buf = ((ush) val) >> (16 - s->bi_valid);
          s->bi_valid += len - 16;
        }
        else
        {
          s->bi_buf |= ((ush) (count - 11)) << s->bi_valid;
          s->bi_valid += len;
        }
      }
      ;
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

void send_all_trees(deflate_state *s, int lcodes, int dcodes, int blcodes)
{
  int rank;
  ;
  ;
  ;
  {
    int len = 5;
    if (s->bi_valid > (((int) 16) - len))
    {
      int val = ((int) lcodes) - 257;
      s->bi_buf |= ((ush) val) << s->bi_valid;
      {
        {
          s->pending_buf[s->pending++] = (Bytef) ((uch) (s->bi_buf & 0xff));
        }
        ;
        {
          s->pending_buf[s->pending++] = (Bytef) ((uch) (((ush) s->bi_buf) >> 8));
        }
        ;
      }
      ;
      s->bi_buf = ((ush) val) >> (16 - s->bi_valid);
      s->bi_valid += len - 16;
    }
    else
    {
      s->bi_buf |= ((ush) (lcodes - 257)) << s->bi_valid;
      s->bi_valid += len;
    }
  }
  ;
  {
    int len = 5;
    if (s->bi_valid > (((int) 16) - len))
    {
      int val = ((int) dcodes) - 1;
      s->bi_buf |= ((ush) val) << s->bi_valid;
      {
        {
          s->pending_buf[s->pending++] = (Bytef) ((uch) (s->bi_buf & 0xff));
        }
        ;
        {
          s->pending_buf[s->pending++] = (Bytef) ((uch) (((ush) s->bi_buf) >> 8));
        }
        ;
      }
      ;
      s->bi_buf = ((ush) val) >> (16 - s->bi_valid);
      s->bi_valid += len - 16;
    }
    else
    {
      s->bi_buf |= ((ush) (dcodes - 1)) << s->bi_valid;
      s->bi_valid += len;
    }
  }
  ;
  {
    int len = 4;
    if (s->bi_valid > (((int) 16) - len))
    {
      int val = ((int) blcodes) - 4;
      s->bi_buf |= ((ush) val) << s->bi_valid;
      {
        {
          s->pending_buf[s->pending++] = (Bytef) ((uch) (s->bi_buf & 0xff));
        }
        ;
        {
          s->pending_buf[s->pending++] = (Bytef) ((uch) (((ush) s->bi_buf) >> 8));
        }
        ;
      }
      ;
      s->bi_buf = ((ush) val) >> (16 - s->bi_valid);
      s->bi_valid += len - 16;
    }
    else
    {
      s->bi_buf |= ((ush) (blcodes - 4)) << s->bi_valid;
      s->bi_valid += len;
    }
  }
  ;
  for (rank = 0; rank < blcodes; rank++)
  {
    ;
    {
      int len = 3;
      if (s->bi_valid > (((int) 16) - len))
      {
        int val = (int) s->bl_tree[bl_order[rank]].dl.len;
        s->bi_buf |= ((ush) val) << s->bi_valid;
        {
          {
            s->pending_buf[s->pending++] = (Bytef) ((uch) (s->bi_buf & 0xff));
          }
          ;
          {
            s->pending_buf[s->pending++] = (Bytef) ((uch) (((ush) s->bi_buf) >> 8));
          }
          ;
        }
        ;
        s->bi_buf = ((ush) val) >> (16 - s->bi_valid);
        s->bi_valid += len - 16;
      }
      else
      {
        s->bi_buf |= ((ush) s->bl_tree[bl_order[rank]].dl.len) << s->bi_valid;
        s->bi_valid += len;
      }
    }
    ;
  }

  ;
  send_tree(s, (ct_data *) s->dyn_ltree, lcodes - 1);
  ;
  send_tree(s, (ct_data *) s->dyn_dtree, dcodes - 1);
  ;
}


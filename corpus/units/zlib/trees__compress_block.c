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
extern const uch _length_code[];
extern const uch _dist_code[];
static const int extra_lbits[29] = {0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 2, 2, 2, 2, 3, 3, 3, 3, 4, 4, 4, 4, 5, 5, 5, 5, 0};
static const int extra_dbits[30] = {0, 0, 0, 0, 1, 1, 2, 2, 3, 3, 4, 4, 5, 5, 6, 6, 7, 7, 8, 8, 9, 9, 10, 10, 11, 11, 12, 12, 13, 13};
const uch _dist_code[512] = {0, 1, 2, 3, 4, 4, 5, 5, 6, 6, 6, 6, 7, 7, 7, 7, 8, 8, 8, 8, 8, 8, 8, 8, 9, 9, 9, 9, 9, 9, 9, 9, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 14, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15, 0, 0, 16, 17, 18, 18, 19, 19, 20, 20, 20, 20, 21, 21, 21, 21, 22, 22, 22, 22, 22, 22, 22, 22, 23, 23, 23, 23, 23, 23, 23, 23, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 25, 25, 25, 25, 25, 25, 25, 25, 25, 25, 25, 25, 25, 25, 25, 25, 26, 26, 26, 26, 26, 26, 26, 26, 26, 26, 26, 26, 26, 26, 26, 26, 26, 26, 26, 26, 26, 26, 26, 26, 26, 26, 26, 26, 26, 26, 26, 26, 27, 27, 27, 27, 27, 27, 27, 27, 27, 27, 27, 27, 27, 27, 27, 27, 27, 27, 27, 27, 27, 27, 27, 27, 27, 27, 27, 27, 27, 27, 27, 27, 28, 28, 28, 28, 28, 28, 28, 28, 28, 28, 28, 28, 28, 28, 28, 28, 28, 28, 28, 28, 28, 28, 28, 28, 28, 28, 28, 28, 28, 28, 28, 28, 28, 28, 28, 28, 28, 28, 28, 28, 28, 28, 28, 28, 28, 28, 28, 28, 28, 28, 28, 28, 28, 28, 28, 28, 28, 28, 28, 28, 28, 28, 28, 28, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29};
const uch _length_code[(258 - 3) + 1] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 8, 9, 9, 10, 10, 11, 11, 12, 12, 12, 12, 13, 13, 13, 13, 14, 14, 14, 14, 15, 15, 15, 15, 16, 16, 16, 16, 16, 16, 16, 16, 17, 17, 17, 17, 17, 17, 17, 17, 18, 18, 18, 18, 18, 18, 18, 18, 19, 19, 19, 19, 19, 19, 19, 19, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 21, 21, 21, 21, 21, 21, 21, 21, 21, 21, 21, 21, 21, 21, 21, 21, 22, 22, 22, 22, 22, 22, 22, 22, 22, 22, 22, 22, 22, 22, 22, 22, 23, 23, 23, 23, 23, 23, 23, 23, 23, 23, 23, 23, 23, 23, 23, 23, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 25, 25, 25, 25, 25, 25, 25, 25, 25, 25, 25, 25, 25, 25, 25, 25, 25, 25, 25, 25, 25, 25, 25, 25, 25, 25, 25, 25, 25, 25, 25, 25, 26, 26, 26, 26, 26, 26, 26, 26, 26, 26, 26, 26, 26, 26, 26, 26, 26, 26, 26, 26, 26, 26, 26, 26, 26, 26, 26, 26, 26, 26, 26, 26, 27, 27, 27, 27, 27, 27, 27, 27, 27, 27, 27, 27, 27, 27, 27, 27, 27, 27, 27, 27, 27, 27, 27, 27, 27, 27, 27, 27, 27, 27, 27, 28};
static const int base_length[29] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 10, 12, 14, 16, 20, 24, 28, 32, 40, 48, 56, 64, 80, 96, 112, 128, 160, 192, 224, 0};
static const int base_dist[30] = {0, 1, 2, 3, 4, 6, 8, 12, 16, 24, 32, 48, 64, 96, 128, 192, 256, 384, 512, 768, 1024, 1536, 2048, 3072, 4096, 6144, 8192, 12288, 16384, 24576};
struct static_tree_desc_s
{
  const ct_data *static_tree;
  const intf *extra_bits;
  int extra_base;
  int elems;
  int max_length;
};
void compress_block(deflate_state *s, const ct_data *ltree, const ct_data *dtree)
{
  unsigned int dist;
  int lc;
  unsigned int sx = 0;
  unsigned int code;
  int extra;
  if (s->sym_next != 0)
    do
  {
    dist = s->sym_buf[sx++] & 0xff;
    dist += ((unsigned int) (s->sym_buf[sx++] & 0xff)) << 8;
    lc = s->sym_buf[sx++];
    if (dist == 0)
    {
      {
        int len = ltree[lc].dl.len;
        if (s->bi_valid > (((int) 16) - len))
        {
          int val = (int) ltree[lc].fc.code;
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
          s->bi_buf |= ((ush) ltree[lc].fc.code) << s->bi_valid;
          s->bi_valid += len;
        }
      }
      ;
      ;
    }
    else
    {
      code = _length_code[lc];
      {
        int len = ltree[(code + 256) + 1].dl.len;
        if (s->bi_valid > (((int) 16) - len))
        {
          int val = (int) ltree[(code + 256) + 1].fc.code;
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
          s->bi_buf |= ((ush) ltree[(code + 256) + 1].fc.code) << s->bi_valid;
          s->bi_valid += len;
        }
      }
      ;
      extra = extra_lbits[code];
      if (extra != 0)
      {
        lc -= base_length[code];
        {
          int len = extra;
          if (s->bi_valid > (((int) 16) - len))
          {
            int val = (int) lc;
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
            s->bi_buf |= ((ush) lc) << s->bi_valid;
            s->bi_valid += len;
          }
        }
        ;
      }
      dist--;
      code = (dist < 256) ? (_dist_code[dist]) : (_dist_code[256 + (dist >> 7)]);
      ;
      {
        int len = dtree[code].dl.len;
        if (s->bi_valid > (((int) 16) - len))
        {
          int val = (int) dtree[code].fc.code;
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
          s->bi_buf |= ((ush) dtree[code].fc.code) << s->bi_valid;
          s->bi_valid += len;
        }
      }
      ;
      extra = extra_dbits[code];
      if (extra != 0)
      {
        dist -= (unsigned int) base_dist[code];
        {
          int len = extra;
          if (s->bi_valid > (((int) 16) - len))
          {
            int val = (int) dist;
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
            s->bi_buf |= ((ush) dist) << s->bi_valid;
            s->bi_valid += len;
          }
        }
        ;
      }
    }
    ;
  }
  while (sx < s->sym_next);
  {
    int len = ltree[256].dl.len;
    if (s->bi_valid > (((int) 16) - len))
    {
      int val = (int) ltree[256].fc.code;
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
      s->bi_buf |= ((ush) ltree[256].fc.code) << s->bi_valid;
      s->bi_valid += len;
    }
  }
  ;
}


typedef unsigned char Byte;
typedef unsigned int uInt;
typedef unsigned long uLong;
typedef Byte Bytef;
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
uInt longest_match(deflate_state *s, IPos cur_match)
{
  unsigned int chain_length = s->max_chain_length;
  register Bytef *scan = s->window + s->strstart;
  register Bytef *match;
  register int len;
  int best_len = (int) s->prev_length;
  int nice_match = s->nice_match;
  IPos limit = (s->strstart > ((IPos) (s->w_size - ((258 + 3) + 1)))) ? (s->strstart - ((IPos) (s->w_size - ((258 + 3) + 1)))) : (0);
  Posf *prev = s->prev;
  uInt wmask = s->w_mask;
  register Bytef *strend = (s->window + s->strstart) + 258;
  register Byte scan_end1 = scan[best_len - 1];
  register Byte scan_end = scan[best_len];
  ;
  if (s->prev_length >= s->good_match)
  {
    chain_length >>= 2;
  }
  if (((uInt) nice_match) > s->lookahead)
    nice_match = (int) s->lookahead;
  ;
  do
  {
    ;
    match = s->window + cur_match;
    if ((((match[best_len] != scan_end) || (match[best_len - 1] != scan_end1)) || ((*match) != (*scan))) || ((*(++match)) != scan[1]))
      continue;
    scan += 2, match++;
    ;
    do
    {
    }
    while ((((((((((*(++scan)) == (*(++match))) && ((*(++scan)) == (*(++match)))) && ((*(++scan)) == (*(++match)))) && ((*(++scan)) == (*(++match)))) && ((*(++scan)) == (*(++match)))) && ((*(++scan)) == (*(++match)))) && ((*(++scan)) == (*(++match)))) && ((*(++scan)) == (*(++match)))) && (scan < strend));
    ;
    len = 258 - ((int) (strend - scan));
    scan = strend - 258;
    if (len > best_len)
    {
      s->match_start = cur_match;
      best_len = len;
      if (len >= nice_match)
        break;
      scan_end1 = scan[best_len - 1];
      scan_end = scan[best_len];
    }
  }
  while (((cur_match = prev[cur_match & wmask]) > limit) && ((--chain_length) != 0));
  if (((uInt) best_len) <= s->lookahead)
    return (uInt) best_len;
  return s->lookahead;
}


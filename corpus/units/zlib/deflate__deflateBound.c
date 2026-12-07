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
static int deflateStateCheck(z_streamp strm)
{
  deflate_state *s;
  if (((strm == 0) || (strm->zalloc == ((alloc_func) 0))) || (strm->zfree == ((free_func) 0)))
    return 1;
  s = strm->state;
  if (((s == 0) || (s->strm != strm)) || ((((((((s->status != 42) && (s->status != 57)) && (s->status != 69)) && (s->status != 73)) && (s->status != 91)) && (s->status != 103)) && (s->status != 113)) && (s->status != 666)))
    return 1;
  return 0;
}

uLong deflateBound(z_streamp strm, uLong sourceLen)
{
  deflate_state *s;
  uLong fixedlen;
  uLong storelen;
  uLong wraplen;
  fixedlen = (((sourceLen + (sourceLen >> 3)) + (sourceLen >> 8)) + (sourceLen >> 9)) + 4;
  storelen = (((sourceLen + (sourceLen >> 5)) + (sourceLen >> 7)) + (sourceLen >> 11)) + 7;
  if (deflateStateCheck(strm))
    return ((fixedlen > storelen) ? (fixedlen) : (storelen)) + 6;
  s = strm->state;
  switch (s->wrap)
  {
    case 0:
      wraplen = 0;
      break;

    case 1:
      wraplen = 6 + ((s->strstart) ? (4) : (0));
      break;

    case 2:
      wraplen = 18;
      if (s->gzhead != 0)
    {
      Bytef *str;
      if (s->gzhead->extra != 0)
        wraplen += 2 + s->gzhead->extra_len;
      str = s->gzhead->name;
      if (str != 0)
        do
      {
        wraplen++;
      }
      while (*(str++));
      str = s->gzhead->comment;
      if (str != 0)
        do
      {
        wraplen++;
      }
      while (*(str++));
      if (s->gzhead->hcrc)
        wraplen += 2;
    }
      break;

    default:
      wraplen = 6;

  }

  if ((s->w_bits != 15) || (s->hash_bits != (8 + 7)))
    return (((s->w_bits <= s->hash_bits) && s->level) ? (fixedlen) : (storelen)) + wraplen;
  return (((((sourceLen + (sourceLen >> 12)) + (sourceLen >> 14)) + (sourceLen >> 25)) + 13) - 6) + wraplen;
}


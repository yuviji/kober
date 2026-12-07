typedef unsigned long size_t;
typedef unsigned char Byte;
typedef unsigned int uInt;
typedef unsigned long uLong;
typedef Byte Bytef;
typedef char charf;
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
extern uLong adler32(uLong adler, const Bytef *buf, uInt len);
extern uLong crc32(uLong crc, const Bytef *buf, uInt len);
void *memcpy(void * restrict, const void * restrict, size_t);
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
void _tr_flush_bits(deflate_state *s);
void _tr_stored_block(deflate_state *s, charf *buf, ulg stored_len, int last);
typedef enum 
{
  need_more,
  block_done,
  finish_started,
  finish_done
} block_state;
static unsigned int read_buf(z_streamp strm, Bytef *buf, unsigned int size)
{
  unsigned int len = strm->avail_in;
  if (len > size)
    len = size;
  if (len == 0)
    return 0;
  strm->avail_in -= len;
  memcpy(buf, strm->next_in, len);
  if (strm->state->wrap == 1)
  {
    strm->adler = adler32(strm->adler, buf, len);
  }
  else
    if (strm->state->wrap == 2)
  {
    strm->adler = crc32(strm->adler, buf, len);
  }
  strm->next_in += len;
  strm->total_in += len;
  return len;
}

static void flush_pending(z_streamp strm)
{
  unsigned int len;
  deflate_state *s = strm->state;
  _tr_flush_bits(s);
  len = s->pending;
  if (len > strm->avail_out)
    len = strm->avail_out;
  if (len == 0)
    return;
  memcpy(strm->next_out, s->pending_out, len);
  strm->next_out += len;
  s->pending_out += len;
  strm->total_out += len;
  strm->avail_out -= len;
  s->pending -= len;
  if (s->pending == 0)
  {
    s->pending_out = s->pending_buf;
  }
}

block_state deflate_stored(deflate_state *s, int flush)
{
  unsigned int min_block = ((s->pending_buf_size - 5) > s->w_size) ? (s->w_size) : (s->pending_buf_size - 5);
  unsigned int len;
  unsigned int left;
  unsigned int have;
  unsigned int last = 0;
  unsigned int used = s->strm->avail_in;
  do
  {
    len = 65535;
    have = (s->bi_valid + 42) >> 3;
    if (s->strm->avail_out < have)
      break;
    have = s->strm->avail_out - have;
    left = s->strstart - s->block_start;
    if (len > (((ulg) left) + s->strm->avail_in))
      len = left + s->strm->avail_in;
    if (len > have)
      len = have;
    if ((len < min_block) && ((((len == 0) && (flush != 4)) || (flush == 0)) || (len != (left + s->strm->avail_in))))
      break;
    last = ((flush == 4) && (len == (left + s->strm->avail_in))) ? (1) : (0);
    _tr_stored_block(s, (char *) 0, 0L, last);
    s->pending_buf[s->pending - 4] = len;
    s->pending_buf[s->pending - 3] = len >> 8;
    s->pending_buf[s->pending - 2] = ~len;
    s->pending_buf[s->pending - 1] = (~len) >> 8;
    flush_pending(s->strm);
    if (left)
    {
      if (left > len)
        left = len;
      memcpy(s->strm->next_out, s->window + s->block_start, left);
      s->strm->next_out += left;
      s->strm->avail_out -= left;
      s->strm->total_out += left;
      s->block_start += left;
      len -= left;
    }
    if (len)
    {
      read_buf(s->strm, s->strm->next_out, len);
      s->strm->next_out += len;
      s->strm->avail_out -= len;
      s->strm->total_out += len;
    }
  }
  while (last == 0);
  used -= s->strm->avail_in;
  if (used)
  {
    if (used >= s->w_size)
    {
      s->matches = 2;
      memcpy(s->window, s->strm->next_in - s->w_size, s->w_size);
      s->strstart = s->w_size;
      s->insert = s->strstart;
    }
    else
    {
      if ((s->window_size - s->strstart) <= used)
      {
        s->strstart -= s->w_size;
        memcpy(s->window, s->window + s->w_size, s->strstart);
        if (s->matches < 2)
          s->matches++;
        if (s->insert > s->strstart)
          s->insert = s->strstart;
      }
      memcpy(s->window + s->strstart, s->strm->next_in - used, used);
      s->strstart += used;
      s->insert += (used > (s->w_size - s->insert)) ? (s->w_size - s->insert) : (used);
    }
    s->block_start = s->strstart;
  }
  if (s->high_water < s->strstart)
    s->high_water = s->strstart;
  if (last)
    return finish_done;
  if ((((flush != 0) && (flush != 4)) && (s->strm->avail_in == 0)) && (((long) s->strstart) == s->block_start))
    return block_done;
  have = s->window_size - s->strstart;
  if ((s->strm->avail_in > have) && (s->block_start >= ((long) s->w_size)))
  {
    s->block_start -= s->w_size;
    s->strstart -= s->w_size;
    memcpy(s->window, s->window + s->w_size, s->strstart);
    if (s->matches < 2)
      s->matches++;
    have += s->w_size;
    if (s->insert > s->strstart)
      s->insert = s->strstart;
  }
  if (have > s->strm->avail_in)
    have = s->strm->avail_in;
  if (have)
  {
    read_buf(s->strm, s->window + s->strstart, have);
    s->strstart += have;
    s->insert += (have > (s->w_size - s->insert)) ? (s->w_size - s->insert) : (have);
  }
  if (s->high_water < s->strstart)
    s->high_water = s->strstart;
  have = (s->bi_valid + 42) >> 3;
  have = ((s->pending_buf_size - have) > 65535) ? (65535) : (s->pending_buf_size - have);
  min_block = (have > s->w_size) ? (s->w_size) : (have);
  left = s->strstart - s->block_start;
  if ((left >= min_block) || ((((left || (flush == 4)) && (flush != 0)) && (s->strm->avail_in == 0)) && (left <= have)))
  {
    len = (left > have) ? (have) : (left);
    last = (((flush == 4) && (s->strm->avail_in == 0)) && (len == left)) ? (1) : (0);
    _tr_stored_block(s, ((charf *) s->window) + s->block_start, len, last);
    s->block_start += len;
    flush_pending(s->strm);
  }
  return (last) ? (finish_started) : (need_more);
}


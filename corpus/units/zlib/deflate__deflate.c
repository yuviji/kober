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
void *memset(void *, int, size_t);
typedef unsigned char uch;
typedef uch uchf;
typedef unsigned short ush;
typedef unsigned long ulg;
extern char * const z_errmsg[10];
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
void _tr_flush_block(deflate_state *s, charf *buf, ulg stored_len, int last);
void _tr_flush_bits(deflate_state *s);
void _tr_align(deflate_state *s);
void _tr_stored_block(deflate_state *s, charf *buf, ulg stored_len, int last);
extern const uch _length_code[];
extern const uch _dist_code[];
typedef enum 
{
  need_more,
  block_done,
  finish_started,
  finish_done
} block_state;
typedef block_state (*compress_func)(deflate_state *s, int flush);
static block_state deflate_stored(deflate_state *s, int flush);
static block_state deflate_fast(deflate_state *s, int flush);
static block_state deflate_slow(deflate_state *s, int flush);
static block_state deflate_rle(deflate_state *s, int flush);
static block_state deflate_huff(deflate_state *s, int flush);
typedef struct config_s
{
  ush good_length;
  ush max_lazy;
  ush nice_length;
  ush max_chain;
  compress_func func;
} config;
static const config configuration_table[10] = {{0, 0, 0, 0, deflate_stored}, {4, 4, 8, 4, deflate_fast}, {4, 5, 16, 8, deflate_fast}, {4, 6, 32, 32, deflate_fast}, {4, 4, 16, 16, deflate_slow}, {8, 16, 32, 32, deflate_slow}, {8, 16, 128, 128, deflate_slow}, {8, 32, 128, 256, deflate_slow}, {32, 128, 258, 1024, deflate_slow}, {32, 258, 258, 4096, deflate_slow}};
static void slide_hash(deflate_state *s)
{
  unsigned int n;
  unsigned int m;
  Posf *p;
  uInt wsize = s->w_size;
  n = s->hash_size;
  p = &s->head[n];
  do
  {
    m = *(--p);
    *p = (Pos) ((m >= wsize) ? (m - wsize) : (0));
  }
  while (--n);
  n = wsize;
  p = &s->prev[n];
  do
  {
    m = *(--p);
    *p = (Pos) ((m >= wsize) ? (m - wsize) : (0));
  }
  while (--n);
}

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

static void fill_window(deflate_state *s)
{
  unsigned int n;
  unsigned int more;
  uInt wsize = s->w_size;
  ;
  do
  {
    more = (unsigned int) ((s->window_size - ((ulg) s->lookahead)) - ((ulg) s->strstart));
    if ((sizeof(int)) <= 2)
    {
      if (((more == 0) && (s->strstart == 0)) && (s->lookahead == 0))
      {
        more = wsize;
      }
      else
        if (more == ((unsigned int) (-1)))
      {
        more--;
      }
    }
    if (s->strstart >= (wsize + (s->w_size - ((258 + 3) + 1))))
    {
      memcpy(s->window, s->window + wsize, ((unsigned int) wsize) - more);
      s->match_start -= wsize;
      s->strstart -= wsize;
      s->block_start -= (long) wsize;
      if (s->insert > s->strstart)
        s->insert = s->strstart;
      slide_hash(s);
      more += wsize;
    }
    if (s->strm->avail_in == 0)
      break;
    ;
    n = read_buf(s->strm, (s->window + s->strstart) + s->lookahead, more);
    s->lookahead += n;
    if ((s->lookahead + s->insert) >= 3)
    {
      uInt str = s->strstart - s->insert;
      s->ins_h = s->window[str];
      s->ins_h = ((s->ins_h << s->hash_shift) ^ s->window[str + 1]) & s->hash_mask;
      while (s->insert)
      {
        s->ins_h = ((s->ins_h << s->hash_shift) ^ s->window[(str + 3) - 1]) & s->hash_mask;
        s->prev[str & s->w_mask] = s->head[s->ins_h];
        s->head[s->ins_h] = (Pos) str;
        str++;
        s->insert--;
        if ((s->lookahead + s->insert) < 3)
          break;
      }

    }
  }
  while ((s->lookahead < ((258 + 3) + 1)) && (s->strm->avail_in != 0));
  if (s->high_water < s->window_size)
  {
    ulg curr = s->strstart + ((ulg) s->lookahead);
    ulg init;
    if (s->high_water < curr)
    {
      init = s->window_size - curr;
      if (init > 258)
        init = 258;
      memset(s->window + curr, 0, (unsigned int) init);
      s->high_water = curr + init;
    }
    else
      if (s->high_water < (((ulg) curr) + 258))
    {
      init = (((ulg) curr) + 258) - s->high_water;
      if (init > (s->window_size - s->high_water))
        init = s->window_size - s->high_water;
      memset(s->window + s->high_water, 0, (unsigned int) init);
      s->high_water += init;
    }
  }
  ;
}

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

static void putShortMSB(deflate_state *s, uInt b)
{
  {
    s->pending_buf[s->pending++] = (Bytef) ((Byte) (b >> 8));
  }
  ;
  {
    s->pending_buf[s->pending++] = (Bytef) ((Byte) (b & 0xff));
  }
  ;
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

int deflate(z_streamp strm, int flush)
{
  int old_flush;
  deflate_state *s;
  if ((deflateStateCheck(strm) || (flush > 5)) || (flush < 0))
  {
    return -2;
  }
  s = strm->state;
  if (((strm->next_out == 0) || ((strm->avail_in != 0) && (strm->next_in == 0))) || ((s->status == 666) && (flush != 4)))
  {
    return strm->msg = z_errmsg[(((-2) < (-6)) || ((-2) > 2)) ? (9) : (2 - (-2))], -2;
  }
  if (strm->avail_out == 0)
    return strm->msg = z_errmsg[(((-5) < (-6)) || ((-5) > 2)) ? (9) : (2 - (-5))], -5;
  old_flush = s->last_flush;
  s->last_flush = flush;
  if (s->pending != 0)
  {
    flush_pending(strm);
    if (strm->avail_out == 0)
    {
      s->last_flush = -1;
      return 0;
    }
  }
  else
    if (((strm->avail_in == 0) && (((flush * 2) - ((flush > 4) ? (9) : (0))) <= ((old_flush * 2) - ((old_flush > 4) ? (9) : (0))))) && (flush != 4))
  {
    return strm->msg = z_errmsg[(((-5) < (-6)) || ((-5) > 2)) ? (9) : (2 - (-5))], -5;
  }
  if ((s->status == 666) && (strm->avail_in != 0))
  {
    return strm->msg = z_errmsg[(((-5) < (-6)) || ((-5) > 2)) ? (9) : (2 - (-5))], -5;
  }
  if ((s->status == 42) && (s->wrap == 0))
    s->status = 113;
  if (s->status == 42)
  {
    uInt header = (8 + ((s->w_bits - 8) << 4)) << 8;
    uInt level_flags;
    if ((s->strategy >= 2) || (s->level < 2))
      level_flags = 0;
    else
      if (s->level < 6)
      level_flags = 1;
    else
      if (s->level == 6)
      level_flags = 2;
    else
      level_flags = 3;
    header |= level_flags << 6;
    if (s->strstart != 0)
      header |= 0x20;
    header += 31 - (header % 31);
    putShortMSB(s, header);
    if (s->strstart != 0)
    {
      putShortMSB(s, (uInt) (strm->adler >> 16));
      putShortMSB(s, (uInt) (strm->adler & 0xffff));
    }
    strm->adler = adler32(0L, 0, 0);
    s->status = 113;
    flush_pending(strm);
    if (s->pending != 0)
    {
      s->last_flush = -1;
      return 0;
    }
  }
  if (s->status == 57)
  {
    strm->adler = crc32(0L, 0, 0);
    {
      s->pending_buf[s->pending++] = (Bytef) 31;
    }
    ;
    {
      s->pending_buf[s->pending++] = (Bytef) 139;
    }
    ;
    {
      s->pending_buf[s->pending++] = (Bytef) 8;
    }
    ;
    if (s->gzhead == 0)
    {
      {
        s->pending_buf[s->pending++] = (Bytef) 0;
      }
      ;
      {
        s->pending_buf[s->pending++] = (Bytef) 0;
      }
      ;
      {
        s->pending_buf[s->pending++] = (Bytef) 0;
      }
      ;
      {
        s->pending_buf[s->pending++] = (Bytef) 0;
      }
      ;
      {
        s->pending_buf[s->pending++] = (Bytef) 0;
      }
      ;
      {
        s->pending_buf[s->pending++] = (Bytef) ((s->level == 9) ? (2) : (((s->strategy >= 2) || (s->level < 2)) ? (4) : (0)));
      }
      ;
      {
        s->pending_buf[s->pending++] = (Bytef) 3;
      }
      ;
      s->status = 113;
      flush_pending(strm);
      if (s->pending != 0)
      {
        s->last_flush = -1;
        return 0;
      }
    }
    else
    {
      {
        s->pending_buf[s->pending++] = (Bytef) ((((((s->gzhead->text) ? (1) : (0)) + ((s->gzhead->hcrc) ? (2) : (0))) + ((s->gzhead->extra == 0) ? (0) : (4))) + ((s->gzhead->name == 0) ? (0) : (8))) + ((s->gzhead->comment == 0) ? (0) : (16)));
      }
      ;
      {
        s->pending_buf[s->pending++] = (Bytef) ((Byte) (s->gzhead->time & 0xff));
      }
      ;
      {
        s->pending_buf[s->pending++] = (Bytef) ((Byte) ((s->gzhead->time >> 8) & 0xff));
      }
      ;
      {
        s->pending_buf[s->pending++] = (Bytef) ((Byte) ((s->gzhead->time >> 16) & 0xff));
      }
      ;
      {
        s->pending_buf[s->pending++] = (Bytef) ((Byte) ((s->gzhead->time >> 24) & 0xff));
      }
      ;
      {
        s->pending_buf[s->pending++] = (Bytef) ((s->level == 9) ? (2) : (((s->strategy >= 2) || (s->level < 2)) ? (4) : (0)));
      }
      ;
      {
        s->pending_buf[s->pending++] = (Bytef) (s->gzhead->os & 0xff);
      }
      ;
      if (s->gzhead->extra != 0)
      {
        {
          s->pending_buf[s->pending++] = (Bytef) (s->gzhead->extra_len & 0xff);
        }
        ;
        {
          s->pending_buf[s->pending++] = (Bytef) ((s->gzhead->extra_len >> 8) & 0xff);
        }
        ;
      }
      if (s->gzhead->hcrc)
        strm->adler = crc32(strm->adler, s->pending_buf, s->pending);
      s->gzindex = 0;
      s->status = 69;
    }
  }
  if (s->status == 69)
  {
    if (s->gzhead->extra != 0)
    {
      ulg beg = s->pending;
      uInt left = (s->gzhead->extra_len & 0xffff) - s->gzindex;
      while ((s->pending + left) > s->pending_buf_size)
      {
        uInt copy = s->pending_buf_size - s->pending;
        memcpy(s->pending_buf + s->pending, s->gzhead->extra + s->gzindex, copy);
        s->pending = s->pending_buf_size;
        do
        {
          if (s->gzhead->hcrc && (s->pending > beg))
            strm->adler = crc32(strm->adler, s->pending_buf + beg, s->pending - beg);
        }
        while (0);
        s->gzindex += copy;
        flush_pending(strm);
        if (s->pending != 0)
        {
          s->last_flush = -1;
          return 0;
        }
        beg = 0;
        left -= copy;
      }

      memcpy(s->pending_buf + s->pending, s->gzhead->extra + s->gzindex, left);
      s->pending += left;
      do
      {
        if (s->gzhead->hcrc && (s->pending > beg))
          strm->adler = crc32(strm->adler, s->pending_buf + beg, s->pending - beg);
      }
      while (0);
      s->gzindex = 0;
    }
    s->status = 73;
  }
  if (s->status == 73)
  {
    if (s->gzhead->name != 0)
    {
      ulg beg = s->pending;
      int val;
      do
      {
        if (s->pending == s->pending_buf_size)
        {
          do
          {
            if (s->gzhead->hcrc && (s->pending > beg))
              strm->adler = crc32(strm->adler, s->pending_buf + beg, s->pending - beg);
          }
          while (0);
          flush_pending(strm);
          if (s->pending != 0)
          {
            s->last_flush = -1;
            return 0;
          }
          beg = 0;
        }
        val = s->gzhead->name[s->gzindex++];
        {
          s->pending_buf[s->pending++] = (Bytef) val;
        }
        ;
      }
      while (val != 0);
      do
      {
        if (s->gzhead->hcrc && (s->pending > beg))
          strm->adler = crc32(strm->adler, s->pending_buf + beg, s->pending - beg);
      }
      while (0);
      s->gzindex = 0;
    }
    s->status = 91;
  }
  if (s->status == 91)
  {
    if (s->gzhead->comment != 0)
    {
      ulg beg = s->pending;
      int val;
      do
      {
        if (s->pending == s->pending_buf_size)
        {
          do
          {
            if (s->gzhead->hcrc && (s->pending > beg))
              strm->adler = crc32(strm->adler, s->pending_buf + beg, s->pending - beg);
          }
          while (0);
          flush_pending(strm);
          if (s->pending != 0)
          {
            s->last_flush = -1;
            return 0;
          }
          beg = 0;
        }
        val = s->gzhead->comment[s->gzindex++];
        {
          s->pending_buf[s->pending++] = (Bytef) val;
        }
        ;
      }
      while (val != 0);
      do
      {
        if (s->gzhead->hcrc && (s->pending > beg))
          strm->adler = crc32(strm->adler, s->pending_buf + beg, s->pending - beg);
      }
      while (0);
    }
    s->status = 103;
  }
  if (s->status == 103)
  {
    if (s->gzhead->hcrc)
    {
      if ((s->pending + 2) > s->pending_buf_size)
      {
        flush_pending(strm);
        if (s->pending != 0)
        {
          s->last_flush = -1;
          return 0;
        }
      }
      {
        s->pending_buf[s->pending++] = (Bytef) ((Byte) (strm->adler & 0xff));
      }
      ;
      {
        s->pending_buf[s->pending++] = (Bytef) ((Byte) ((strm->adler >> 8) & 0xff));
      }
      ;
      strm->adler = crc32(0L, 0, 0);
    }
    s->status = 113;
    flush_pending(strm);
    if (s->pending != 0)
    {
      s->last_flush = -1;
      return 0;
    }
  }
  if (((strm->avail_in != 0) || (s->lookahead != 0)) || ((flush != 0) && (s->status != 666)))
  {
    block_state bstate;
    bstate = (s->level == 0) ? (deflate_stored(s, flush)) : ((s->strategy == 2) ? (deflate_huff(s, flush)) : ((s->strategy == 3) ? (deflate_rle(s, flush)) : ((*configuration_table[s->level].func)(s, flush))));
    if ((bstate == finish_started) || (bstate == finish_done))
    {
      s->status = 666;
    }
    if ((bstate == need_more) || (bstate == finish_started))
    {
      if (strm->avail_out == 0)
      {
        s->last_flush = -1;
      }
      return 0;
    }
    if (bstate == block_done)
    {
      if (flush == 1)
      {
        _tr_align(s);
      }
      else
        if (flush != 5)
      {
        _tr_stored_block(s, (char *) 0, 0L, 0);
        if (flush == 3)
        {
          do
          {
            s->head[s->hash_size - 1] = 0;
            memset((Bytef *) s->head, 0, ((unsigned int) (s->hash_size - 1)) * (sizeof(*s->head)));
          }
          while (0);
          if (s->lookahead == 0)
          {
            s->strstart = 0;
            s->block_start = 0L;
            s->insert = 0;
          }
        }
      }
      flush_pending(strm);
      if (strm->avail_out == 0)
      {
        s->last_flush = -1;
        return 0;
      }
    }
  }
  if (flush != 4)
    return 0;
  if (s->wrap <= 0)
    return 1;
  if (s->wrap == 2)
  {
    {
      s->pending_buf[s->pending++] = (Bytef) ((Byte) (strm->adler & 0xff));
    }
    ;
    {
      s->pending_buf[s->pending++] = (Bytef) ((Byte) ((strm->adler >> 8) & 0xff));
    }
    ;
    {
      s->pending_buf[s->pending++] = (Bytef) ((Byte) ((strm->adler >> 16) & 0xff));
    }
    ;
    {
      s->pending_buf[s->pending++] = (Bytef) ((Byte) ((strm->adler >> 24) & 0xff));
    }
    ;
    {
      s->pending_buf[s->pending++] = (Bytef) ((Byte) (strm->total_in & 0xff));
    }
    ;
    {
      s->pending_buf[s->pending++] = (Bytef) ((Byte) ((strm->total_in >> 8) & 0xff));
    }
    ;
    {
      s->pending_buf[s->pending++] = (Bytef) ((Byte) ((strm->total_in >> 16) & 0xff));
    }
    ;
    {
      s->pending_buf[s->pending++] = (Bytef) ((Byte) ((strm->total_in >> 24) & 0xff));
    }
    ;
  }
  else
  {
    putShortMSB(s, (uInt) (strm->adler >> 16));
    putShortMSB(s, (uInt) (strm->adler & 0xffff));
  }
  flush_pending(strm);
  if (s->wrap > 0)
    s->wrap = -s->wrap;
  return (s->pending != 0) ? (0) : (1);
}

static uInt longest_match(deflate_state *s, IPos cur_match)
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

static block_state deflate_stored(deflate_state *s, int flush)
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

static block_state deflate_fast(deflate_state *s, int flush)
{
  IPos hash_head;
  int bflush;
  for (;;)
  {
    if (s->lookahead < ((258 + 3) + 1))
    {
      fill_window(s);
      if ((s->lookahead < ((258 + 3) + 1)) && (flush == 0))
      {
        return need_more;
      }
      if (s->lookahead == 0)
        break;
    }
    hash_head = 0;
    if (s->lookahead >= 3)
    {
      s->ins_h = ((s->ins_h << s->hash_shift) ^ s->window[s->strstart + (3 - 1)]) & s->hash_mask, hash_head = (s->prev[s->strstart & s->w_mask] = s->head[s->ins_h]), s->head[s->ins_h] = (Pos) s->strstart;
    }
    if ((hash_head != 0) && ((s->strstart - hash_head) <= (s->w_size - ((258 + 3) + 1))))
    {
      s->match_length = longest_match(s, hash_head);
    }
    if (s->match_length >= 3)
    {
      ;
      {
        uch len = (uch) (s->match_length - 3);
        ush dist = (ush) (s->strstart - s->match_start);
        s->sym_buf[s->sym_next++] = (uch) dist;
        s->sym_buf[s->sym_next++] = (uch) (dist >> 8);
        s->sym_buf[s->sym_next++] = len;
        dist--;
        s->dyn_ltree[(_length_code[len] + 256) + 1].fc.freq++;
        s->dyn_dtree[(dist < 256) ? (_dist_code[dist]) : (_dist_code[256 + (dist >> 7)])].fc.freq++;
        bflush = s->sym_next == s->sym_end;
      }
      ;
      s->lookahead -= s->match_length;
      if ((s->match_length <= s->max_lazy_match) && (s->lookahead >= 3))
      {
        s->match_length--;
        do
        {
          s->strstart++;
          s->ins_h = ((s->ins_h << s->hash_shift) ^ s->window[s->strstart + (3 - 1)]) & s->hash_mask, hash_head = (s->prev[s->strstart & s->w_mask] = s->head[s->ins_h]), s->head[s->ins_h] = (Pos) s->strstart;
        }
        while ((--s->match_length) != 0);
        s->strstart++;
      }
      else
      {
        s->strstart += s->match_length;
        s->match_length = 0;
        s->ins_h = s->window[s->strstart];
        s->ins_h = ((s->ins_h << s->hash_shift) ^ s->window[s->strstart + 1]) & s->hash_mask;
      }
    }
    else
    {
      ;
      {
        uch cc = s->window[s->strstart];
        s->sym_buf[s->sym_next++] = 0;
        s->sym_buf[s->sym_next++] = 0;
        s->sym_buf[s->sym_next++] = cc;
        s->dyn_ltree[cc].fc.freq++;
        bflush = s->sym_next == s->sym_end;
      }
      ;
      s->lookahead--;
      s->strstart++;
    }
    if (bflush)
    {
      {
        _tr_flush_block(s, (s->block_start >= 0L) ? ((charf *) (&s->window[(unsigned int) s->block_start])) : ((charf *) 0), (ulg) (((long) s->strstart) - s->block_start), 0);
        s->block_start = s->strstart;
        flush_pending(s->strm);
        ;
      }
      ;
      if (s->strm->avail_out == 0)
        return (0) ? (finish_started) : (need_more);
    }
    ;
  }

  s->insert = (s->strstart < (3 - 1)) ? (s->strstart) : (3 - 1);
  if (flush == 4)
  {
    {
      {
        _tr_flush_block(s, (s->block_start >= 0L) ? ((charf *) (&s->window[(unsigned int) s->block_start])) : ((charf *) 0), (ulg) (((long) s->strstart) - s->block_start), 1);
        s->block_start = s->strstart;
        flush_pending(s->strm);
        ;
      }
      ;
      if (s->strm->avail_out == 0)
        return (1) ? (finish_started) : (need_more);
    }
    ;
    return finish_done;
  }
  if (s->sym_next)
  {
    {
      _tr_flush_block(s, (s->block_start >= 0L) ? ((charf *) (&s->window[(unsigned int) s->block_start])) : ((charf *) 0), (ulg) (((long) s->strstart) - s->block_start), 0);
      s->block_start = s->strstart;
      flush_pending(s->strm);
      ;
    }
    ;
    if (s->strm->avail_out == 0)
      return (0) ? (finish_started) : (need_more);
  }
  ;
  return block_done;
}

static block_state deflate_slow(deflate_state *s, int flush)
{
  IPos hash_head;
  int bflush;
  for (;;)
  {
    if (s->lookahead < ((258 + 3) + 1))
    {
      fill_window(s);
      if ((s->lookahead < ((258 + 3) + 1)) && (flush == 0))
      {
        return need_more;
      }
      if (s->lookahead == 0)
        break;
    }
    hash_head = 0;
    if (s->lookahead >= 3)
    {
      s->ins_h = ((s->ins_h << s->hash_shift) ^ s->window[s->strstart + (3 - 1)]) & s->hash_mask, hash_head = (s->prev[s->strstart & s->w_mask] = s->head[s->ins_h]), s->head[s->ins_h] = (Pos) s->strstart;
    }
    s->prev_length = s->match_length, s->prev_match = s->match_start;
    s->match_length = 3 - 1;
    if (((hash_head != 0) && (s->prev_length < s->max_lazy_match)) && ((s->strstart - hash_head) <= (s->w_size - ((258 + 3) + 1))))
    {
      s->match_length = longest_match(s, hash_head);
      if ((s->match_length <= 5) && ((s->strategy == 1) || ((s->match_length == 3) && ((s->strstart - s->match_start) > 4096))))
      {
        s->match_length = 3 - 1;
      }
    }
    if ((s->prev_length >= 3) && (s->match_length <= s->prev_length))
    {
      uInt max_insert = (s->strstart + s->lookahead) - 3;
      ;
      {
        uch len = (uch) (s->prev_length - 3);
        ush dist = (ush) ((s->strstart - 1) - s->prev_match);
        s->sym_buf[s->sym_next++] = (uch) dist;
        s->sym_buf[s->sym_next++] = (uch) (dist >> 8);
        s->sym_buf[s->sym_next++] = len;
        dist--;
        s->dyn_ltree[(_length_code[len] + 256) + 1].fc.freq++;
        s->dyn_dtree[(dist < 256) ? (_dist_code[dist]) : (_dist_code[256 + (dist >> 7)])].fc.freq++;
        bflush = s->sym_next == s->sym_end;
      }
      ;
      s->lookahead -= s->prev_length - 1;
      s->prev_length -= 2;
      do
      {
        if ((++s->strstart) <= max_insert)
        {
          s->ins_h = ((s->ins_h << s->hash_shift) ^ s->window[s->strstart + (3 - 1)]) & s->hash_mask, hash_head = (s->prev[s->strstart & s->w_mask] = s->head[s->ins_h]), s->head[s->ins_h] = (Pos) s->strstart;
        }
      }
      while ((--s->prev_length) != 0);
      s->match_available = 0;
      s->match_length = 3 - 1;
      s->strstart++;
      if (bflush)
      {
        {
          _tr_flush_block(s, (s->block_start >= 0L) ? ((charf *) (&s->window[(unsigned int) s->block_start])) : ((charf *) 0), (ulg) (((long) s->strstart) - s->block_start), 0);
          s->block_start = s->strstart;
          flush_pending(s->strm);
          ;
        }
        ;
        if (s->strm->avail_out == 0)
          return (0) ? (finish_started) : (need_more);
      }
      ;
    }
    else
      if (s->match_available)
    {
      ;
      {
        uch cc = s->window[s->strstart - 1];
        s->sym_buf[s->sym_next++] = 0;
        s->sym_buf[s->sym_next++] = 0;
        s->sym_buf[s->sym_next++] = cc;
        s->dyn_ltree[cc].fc.freq++;
        bflush = s->sym_next == s->sym_end;
      }
      ;
      if (bflush)
      {
        {
          _tr_flush_block(s, (s->block_start >= 0L) ? ((charf *) (&s->window[(unsigned int) s->block_start])) : ((charf *) 0), (ulg) (((long) s->strstart) - s->block_start), 0);
          s->block_start = s->strstart;
          flush_pending(s->strm);
          ;
        }
        ;
      }
      s->strstart++;
      s->lookahead--;
      if (s->strm->avail_out == 0)
        return need_more;
    }
    else
    {
      s->match_available = 1;
      s->strstart++;
      s->lookahead--;
    }
  }

  ;
  if (s->match_available)
  {
    ;
    {
      uch cc = s->window[s->strstart - 1];
      s->sym_buf[s->sym_next++] = 0;
      s->sym_buf[s->sym_next++] = 0;
      s->sym_buf[s->sym_next++] = cc;
      s->dyn_ltree[cc].fc.freq++;
      bflush = s->sym_next == s->sym_end;
    }
    ;
    s->match_available = 0;
  }
  s->insert = (s->strstart < (3 - 1)) ? (s->strstart) : (3 - 1);
  if (flush == 4)
  {
    {
      {
        _tr_flush_block(s, (s->block_start >= 0L) ? ((charf *) (&s->window[(unsigned int) s->block_start])) : ((charf *) 0), (ulg) (((long) s->strstart) - s->block_start), 1);
        s->block_start = s->strstart;
        flush_pending(s->strm);
        ;
      }
      ;
      if (s->strm->avail_out == 0)
        return (1) ? (finish_started) : (need_more);
    }
    ;
    return finish_done;
  }
  if (s->sym_next)
  {
    {
      _tr_flush_block(s, (s->block_start >= 0L) ? ((charf *) (&s->window[(unsigned int) s->block_start])) : ((charf *) 0), (ulg) (((long) s->strstart) - s->block_start), 0);
      s->block_start = s->strstart;
      flush_pending(s->strm);
      ;
    }
    ;
    if (s->strm->avail_out == 0)
      return (0) ? (finish_started) : (need_more);
  }
  ;
  return block_done;
}

static block_state deflate_rle(deflate_state *s, int flush)
{
  int bflush;
  uInt prev;
  Bytef *scan;
  Bytef *strend;
  for (;;)
  {
    if (s->lookahead <= 258)
    {
      fill_window(s);
      if ((s->lookahead <= 258) && (flush == 0))
      {
        return need_more;
      }
      if (s->lookahead == 0)
        break;
    }
    s->match_length = 0;
    if ((s->lookahead >= 3) && (s->strstart > 0))
    {
      scan = (s->window + s->strstart) - 1;
      prev = *scan;
      if (((prev == (*(++scan))) && (prev == (*(++scan)))) && (prev == (*(++scan))))
      {
        strend = (s->window + s->strstart) + 258;
        do
        {
        }
        while (((((((((prev == (*(++scan))) && (prev == (*(++scan)))) && (prev == (*(++scan)))) && (prev == (*(++scan)))) && (prev == (*(++scan)))) && (prev == (*(++scan)))) && (prev == (*(++scan)))) && (prev == (*(++scan)))) && (scan < strend));
        s->match_length = 258 - ((uInt) (strend - scan));
        if (s->match_length > s->lookahead)
          s->match_length = s->lookahead;
      }
      ;
    }
    if (s->match_length >= 3)
    {
      ;
      {
        uch len = (uch) (s->match_length - 3);
        ush dist = (ush) 1;
        s->sym_buf[s->sym_next++] = (uch) dist;
        s->sym_buf[s->sym_next++] = (uch) (dist >> 8);
        s->sym_buf[s->sym_next++] = len;
        dist--;
        s->dyn_ltree[(_length_code[len] + 256) + 1].fc.freq++;
        s->dyn_dtree[(dist < 256) ? (_dist_code[dist]) : (_dist_code[256 + (dist >> 7)])].fc.freq++;
        bflush = s->sym_next == s->sym_end;
      }
      ;
      s->lookahead -= s->match_length;
      s->strstart += s->match_length;
      s->match_length = 0;
    }
    else
    {
      ;
      {
        uch cc = s->window[s->strstart];
        s->sym_buf[s->sym_next++] = 0;
        s->sym_buf[s->sym_next++] = 0;
        s->sym_buf[s->sym_next++] = cc;
        s->dyn_ltree[cc].fc.freq++;
        bflush = s->sym_next == s->sym_end;
      }
      ;
      s->lookahead--;
      s->strstart++;
    }
    if (bflush)
    {
      {
        _tr_flush_block(s, (s->block_start >= 0L) ? ((charf *) (&s->window[(unsigned int) s->block_start])) : ((charf *) 0), (ulg) (((long) s->strstart) - s->block_start), 0);
        s->block_start = s->strstart;
        flush_pending(s->strm);
        ;
      }
      ;
      if (s->strm->avail_out == 0)
        return (0) ? (finish_started) : (need_more);
    }
    ;
  }

  s->insert = 0;
  if (flush == 4)
  {
    {
      {
        _tr_flush_block(s, (s->block_start >= 0L) ? ((charf *) (&s->window[(unsigned int) s->block_start])) : ((charf *) 0), (ulg) (((long) s->strstart) - s->block_start), 1);
        s->block_start = s->strstart;
        flush_pending(s->strm);
        ;
      }
      ;
      if (s->strm->avail_out == 0)
        return (1) ? (finish_started) : (need_more);
    }
    ;
    return finish_done;
  }
  if (s->sym_next)
  {
    {
      _tr_flush_block(s, (s->block_start >= 0L) ? ((charf *) (&s->window[(unsigned int) s->block_start])) : ((charf *) 0), (ulg) (((long) s->strstart) - s->block_start), 0);
      s->block_start = s->strstart;
      flush_pending(s->strm);
      ;
    }
    ;
    if (s->strm->avail_out == 0)
      return (0) ? (finish_started) : (need_more);
  }
  ;
  return block_done;
}

static block_state deflate_huff(deflate_state *s, int flush)
{
  int bflush;
  for (;;)
  {
    if (s->lookahead == 0)
    {
      fill_window(s);
      if (s->lookahead == 0)
      {
        if (flush == 0)
          return need_more;
        break;
      }
    }
    s->match_length = 0;
    ;
    {
      uch cc = s->window[s->strstart];
      s->sym_buf[s->sym_next++] = 0;
      s->sym_buf[s->sym_next++] = 0;
      s->sym_buf[s->sym_next++] = cc;
      s->dyn_ltree[cc].fc.freq++;
      bflush = s->sym_next == s->sym_end;
    }
    ;
    s->lookahead--;
    s->strstart++;
    if (bflush)
    {
      {
        _tr_flush_block(s, (s->block_start >= 0L) ? ((charf *) (&s->window[(unsigned int) s->block_start])) : ((charf *) 0), (ulg) (((long) s->strstart) - s->block_start), 0);
        s->block_start = s->strstart;
        flush_pending(s->strm);
        ;
      }
      ;
      if (s->strm->avail_out == 0)
        return (0) ? (finish_started) : (need_more);
    }
    ;
  }

  s->insert = 0;
  if (flush == 4)
  {
    {
      {
        _tr_flush_block(s, (s->block_start >= 0L) ? ((charf *) (&s->window[(unsigned int) s->block_start])) : ((charf *) 0), (ulg) (((long) s->strstart) - s->block_start), 1);
        s->block_start = s->strstart;
        flush_pending(s->strm);
        ;
      }
      ;
      if (s->strm->avail_out == 0)
        return (1) ? (finish_started) : (need_more);
    }
    ;
    return finish_done;
  }
  if (s->sym_next)
  {
    {
      _tr_flush_block(s, (s->block_start >= 0L) ? ((charf *) (&s->window[(unsigned int) s->block_start])) : ((charf *) 0), (ulg) (((long) s->strstart) - s->block_start), 0);
      s->block_start = s->strstart;
      flush_pending(s->strm);
      ;
    }
    ;
    if (s->strm->avail_out == 0)
      return (0) ? (finish_started) : (need_more);
  }
  ;
  return block_done;
}


int *___errno_location(void);
typedef unsigned long size_t;
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;
typedef enum __ns_sect
{
  ns_s_qd = 0,
  ns_s_zn = 0,
  ns_s_an = 1,
  ns_s_pr = 1,
  ns_s_ns = 2,
  ns_s_ud = 2,
  ns_s_ar = 3,
  ns_s_max = 4
} ns_sect;
typedef struct __ns_msg
{
  const unsigned char *_msg;
  const unsigned char *_eom;
  uint16_t _id;
  uint16_t _flags;
  uint16_t _counts[ns_s_max];
  const unsigned char *_sections[ns_s_max];
  ns_sect _sect;
  int _rrnum;
  const unsigned char *_msg_ptr;
} ns_msg;
typedef struct __ns_rr
{
  char name[1025];
  uint16_t type;
  uint16_t rr_class;
  uint32_t ttl;
  uint16_t rdlength;
  const unsigned char *rdata;
} ns_rr;
unsigned int ns_get16(const unsigned char *);
unsigned long ns_get32(const unsigned char *);
int ns_skiprr(const unsigned char *, const unsigned char *, ns_sect, int);
int ns_name_uncompress(const unsigned char *, const unsigned char *, const unsigned char *, char *, size_t);
int ns_parserr(ns_msg *handle, ns_sect section, int rrnum, ns_rr *rr)
{
  int r;
  if ((section < 0) || (section >= ns_s_max))
    goto bad;
  if (section != handle->_sect)
  {
    handle->_sect = section;
    handle->_rrnum = 0;
    handle->_msg_ptr = handle->_sections[section];
  }
  if (rrnum == (-1))
    rrnum = handle->_rrnum;
  if ((rrnum < 0) || (rrnum >= handle->_counts[section]))
    goto bad;
  if (rrnum < handle->_rrnum)
  {
    handle->_rrnum = 0;
    handle->_msg_ptr = handle->_sections[section];
  }
  if (rrnum > handle->_rrnum)
  {
    r = ns_skiprr(handle->_msg_ptr, handle->_eom, section, rrnum - handle->_rrnum);
    if (r < 0)
      return -1;
    handle->_msg_ptr += r;
    handle->_rrnum = rrnum;
  }
  r = ns_name_uncompress(handle->_msg, handle->_eom, handle->_msg_ptr, rr->name, 1025);
  if (r < 0)
    return -1;
  handle->_msg_ptr += r;
  if ((2 * 2) > (handle->_eom - handle->_msg_ptr))
    goto size;
  (void) (rr->type = ns_get16((handle->_msg_ptr += 2) - 2));
  (void) (rr->rr_class = ns_get16((handle->_msg_ptr += 2) - 2));
  if (section != ns_s_qd)
  {
    if ((4 + 2) > (handle->_eom - handle->_msg_ptr))
      goto size;
    (void) (rr->ttl = ns_get32((handle->_msg_ptr += 4) - 4));
    (void) (rr->rdlength = ns_get16((handle->_msg_ptr += 2) - 2));
    if (rr->rdlength > (handle->_eom - handle->_msg_ptr))
      goto size;
    rr->rdata = handle->_msg_ptr;
    handle->_msg_ptr += rr->rdlength;
  }
  else
  {
    rr->ttl = 0;
    rr->rdlength = 0;
    rr->rdata = (void *) 0;
  }
  handle->_rrnum++;
  if (handle->_rrnum > handle->_counts[section])
  {
    handle->_sect = section + 1;
    if (handle->_sect == ns_s_max)
    {
      handle->_rrnum = -1;
      handle->_msg_ptr = (void *) 0;
    }
    else
    {
      handle->_rrnum = 0;
    }
  }
  return 0;
  bad:
  *___errno_location() = 19;

  return -1;
  size:
  *___errno_location() = 90;

  return -1;
}


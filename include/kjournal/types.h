#ifndef KJOURNAL_TYPES_H
#define KJOURNAL_TYPES_H

#include <kjournal/common.h>

namespace kjournal {

KF_PACK_TYPE_BEGIN
struct frame_header {
  volatile uint32_t length;
  uint32_t header_length;
  int64_t gen_time;
  int64_t trigger_time;
  volatile int32_t msg_type;
  uint32_t source;
  uint32_t dest;
} KF_PACK_TYPE_END;

KF_PACK_TYPE_BEGIN
struct page_header {
  uint32_t version;
  uint32_t page_header_length;
  uint32_t page_size;
  uint32_t frame_header_length;
  uint64_t last_frame_position;
} KF_PACK_TYPE_END;

} // namespace kjournal

#endif // KJOURNAL_TYPES_H
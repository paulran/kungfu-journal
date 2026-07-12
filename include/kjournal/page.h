#ifndef KJOURNAL_PAGE_H
#define KJOURNAL_PAGE_H

#include <kjournal/common.h>
#include <kjournal/data.h>
#include <kjournal/enums.h>
#include <kjournal/frame.h>
#include <kjournal/define.h>
#include <kjournal/types.h>

namespace kjournal {

class page {
public:
  ~page();

  [[nodiscard]] uint32_t get_page_size() const { return header_->page_size; }

  [[nodiscard]] location_ptr get_location() const { return location_; }

  [[nodiscard]] uint32_t get_dest_id() const { return dest_id_; }

  [[nodiscard]] uint32_t get_page_id() const { return page_id_; }

  [[nodiscard]] int64_t begin_time() const {
    return reinterpret_cast<frame_header *>(first_frame_address())->gen_time;
  }

  [[nodiscard]] int64_t end_time() const {
    return reinterpret_cast<frame_header *>(last_frame_address())->gen_time;
  }

  [[nodiscard]] uintptr_t address() const { return reinterpret_cast<uintptr_t>(header_); }

  [[nodiscard]] uintptr_t address_border() const {
    return address() + header_->page_size - sizeof(frame_header);
  }

  [[nodiscard]] uintptr_t first_frame_address() const { return address() + header_->page_header_length; }

  [[nodiscard]] uintptr_t last_frame_address() const { return address() + header_->last_frame_position; }

  [[nodiscard]] bool is_full() const {
    return last_frame_address() + reinterpret_cast<frame_header *>(last_frame_address())->length >
           address_border();
  }

  static page_ptr load(const location_ptr &location, uint32_t dest_id, uint32_t page_id, bool is_writing,
                       bool lazy);

  static std::string get_page_path(const location_ptr &location, uint32_t dest_id, uint32_t page_id);

  static uint32_t find_page_id(const location_ptr &location, uint32_t dest_id, int64_t time);

private:
  const location_ptr location_;
  const uint32_t dest_id_;
  const uint32_t page_id_;
  const bool lazy_;
  const size_t size_;
  const page_header *header_;

  page(location_ptr location, uint32_t dest_id, uint32_t page_id, size_t size, bool lazy, uintptr_t address);

  void set_last_frame_position(uint64_t position);

  friend class journal;

  friend class writer;

  friend class reader;
};

inline static uint32_t find_page_size(const location_ptr &location, uint32_t dest_id) {
  if (location->get_category() == ::kjournal::category::MD && dest_id != 1) {
    return 128 * 1024 * 1024;
  }
  if ((location->get_category() == ::kjournal::category::TD || location->get_category() == ::kjournal::category::STRATEGY) &&
      dest_id != 0) {
    return 16 * 1024 * 1024;
  }
  return 1024 * 1024;
}
} // namespace kjournal

#endif // KJOURNAL_PAGE_H
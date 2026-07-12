#ifndef KJOURNAL_PUBLISHER_H
#define KJOURNAL_PUBLISHER_H

#include <kjournal/common.h>

namespace kjournal {

class publisher {
public:
  virtual ~publisher() = default;

  virtual bool is_usable() { return true; }

  virtual void setup() {}

  virtual int notify() { return 0; }

  virtual int publish(const std::string &, int = 0) { return 0; }

  virtual void publish(uint64_t, uint32_t) {}
};
DECLARE_PTR(publisher)

class null_publisher : public publisher {
public:
  void publish(uint64_t, uint32_t) override {}
};

} // namespace kjournal

#endif // KJOURNAL_PUBLISHER_H
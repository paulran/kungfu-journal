#ifndef KJOURNAL_DEFINE_H
#define KJOURNAL_DEFINE_H

#include <kjournal/common.h>

#define __JOURNAL_VERSION__ 4

namespace kjournal {

FORWARD_DECLARE_STRUCT_PTR(frame)

FORWARD_DECLARE_CLASS_PTR(page)

FORWARD_DECLARE_CLASS_PTR(journal)

FORWARD_DECLARE_CLASS_PTR(reader)

FORWARD_DECLARE_CLASS_PTR(writer)

class journal_error : public std::runtime_error {
public:
  journal_error(const std::string &message) : runtime_error(message) {}
};
} // namespace kjournal

#endif // KJOURNAL_DEFINE_H
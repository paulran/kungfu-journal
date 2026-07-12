#ifndef KJOURNAL_ENUMS_H
#define KJOURNAL_ENUMS_H

#include <kjournal/common.h>

namespace kjournal {

enum class category : int32_t {
  STRATEGY = 0,
  MD = 1,
  TD = 2,
};

enum class mode : int32_t {
  LIVE = 0,
  REPLAY = 1,
};

enum class AssembleMode : uint32_t {
  Channel = 0,
  Location = 1,
};

} // namespace kjournal

#endif // KJOURNAL_ENUMS_H
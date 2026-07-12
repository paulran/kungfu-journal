#ifndef KJOURNAL_UTIL_H
#define KJOURNAL_UTIL_H

#define KUNGFU_HASH_SEED 42

#include <kjournal/common.h>

namespace kjournal {
uint32_t hash_32(const unsigned char *key, int32_t length, uint32_t seed = KUNGFU_HASH_SEED);

uint32_t hash_str_32(const std::string &key, uint32_t seed = KUNGFU_HASH_SEED);

void color_print(const std::string &level, const std::string &log);

bool in_color_terminal();

size_t get_thread_id();
} // namespace kjournal

#endif // KJOURNAL_UTIL_H
#include <kjournal/murmurhash3.h>
#include <string>

#include <kjournal/util.h>

namespace kjournal {
uint32_t hash_32(const unsigned char *key, int32_t length) {
  return hash_32(key, length, KUNGFU_HASH_SEED);
}

uint32_t hash_32(const unsigned char *key, int32_t length, uint32_t seed) {
  uint32_t h;
  MurmurHash3_x86_32(key, length, seed, &h);
  return h;
}

uint32_t hash_str_32(const std::string &key, uint32_t seed) {
  return hash_32(reinterpret_cast<const unsigned char *>(key.c_str()), key.length(), seed);
}

void color_print(const std::string &level, const std::string &log) { fmt::print("{}: {}\n", level, log); }

bool in_color_terminal() { return false; }

size_t get_thread_id() {
#ifdef _WIN32
  return GetCurrentThreadId();
#else
  return pthread_self();
#endif
}
} // namespace kjournal
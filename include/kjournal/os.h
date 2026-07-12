#ifndef KJOURNAL_OS_H
#define KJOURNAL_OS_H

#include <string>

#ifdef _WINDOWS
#define GETPID _getpid
#else
#include <unistd.h>
#define GETPID getpid
#endif

namespace kjournal {
uintptr_t load_mmap_buffer(const std::string &path, size_t size, bool is_writing = false, bool lazy = true);

bool release_mmap_buffer(uintptr_t address, [[maybe_unused]] size_t size, bool lazy);

[[maybe_unused]] void disable_os_signals_handler();

void handle_os_signals(void *hero);
} // namespace kjournal

#endif // KJOURNAL_OS_H
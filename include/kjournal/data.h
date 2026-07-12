#ifndef KJOURNAL_DATA_H
#define KJOURNAL_DATA_H

#include <kjournal/common.h>
#include <kjournal/enums.h>
#include <kjournal/util.h>

#include <filesystem>

namespace kjournal {

class location;
DECLARE_PTR(location)

class locator {
public:
  explicit locator(const std::string &home) : home_(home) {}

  [[nodiscard]] const std::string &home() const { return home_; }

  [[nodiscard]] std::string layout_file(const location_ptr &location, const std::string &name) const;

  [[nodiscard]] std::vector<uint32_t> list_page_id(const location_ptr &location, uint32_t dest_id) const;

private:
  const std::string home_;
};
DECLARE_PTR(locator)

class location {
public:
  static constexpr uint32_t PUBLIC = 0;
  static constexpr uint32_t SYNC = 1;

  location(mode mode, category category, const std::string &group, const std::string &name,
           const locator_ptr &locator)
      : mode_(mode), category_(category), group_(group), name_(name), locator_(locator),
        location_uid_(hash_str_32(group + name)) {}

  static location_ptr make_shared(::kjournal::mode m, ::kjournal::category c, const std::string &group,
                                  const std::string &name, const locator_ptr &locator) {
    return std::make_shared<location>(m, c, group, name, locator);
  }

  [[nodiscard]] ::kjournal::mode get_mode() const { return mode_; }

  [[nodiscard]] ::kjournal::category get_category() const { return category_; }

  [[nodiscard]] const std::string &group() const { return group_; }

  [[nodiscard]] const std::string &name() const { return name_; }

  [[nodiscard]] const locator_ptr &locator() const { return locator_; }

  [[nodiscard]] uint32_t location_uid() const { return location_uid_; }

  [[nodiscard]] std::string uname() const {
    return fmt::format("{}-{}-{}-{}", static_cast<int>(mode_), static_cast<int>(category_), group_, name_);
  }

  [[nodiscard]] std::string to_string() const { return uname(); }

private:
  const mode mode_;
  const category category_;
  const std::string group_;
  const std::string name_;
  const locator_ptr locator_;
  const uint32_t location_uid_;
};

inline std::string locator::layout_file(const location_ptr &location, const std::string &name) const {
  std::string mode_str = location->get_mode() == ::kjournal::mode::LIVE ? "live" : "replay";
  std::string category_str;
  switch (location->get_category()) {
  case ::kjournal::category::STRATEGY:
    category_str = "strategy";
    break;
  case ::kjournal::category::MD:
    category_str = "md";
    break;
  case ::kjournal::category::TD:
    category_str = "td";
    break;
  default:
    category_str = "unknown";
  }
  auto path = std::filesystem::path(home_) / mode_str / category_str / location->group() / location->name() / name;
  std::filesystem::create_directories(path.parent_path());
  return path.string();
}

inline std::vector<uint32_t> locator::list_page_id(const location_ptr &location, uint32_t dest_id) const {
  std::vector<uint32_t> page_ids;
  try {
    std::string mode_str = location->get_mode() == ::kjournal::mode::LIVE ? "live" : "replay";
    std::string category_str;
    switch (location->get_category()) {
    case ::kjournal::category::STRATEGY:
      category_str = "strategy";
      break;
    case ::kjournal::category::MD:
      category_str = "md";
      break;
    case ::kjournal::category::TD:
      category_str = "td";
      break;
    default:
      category_str = "unknown";
    }
    auto dir = std::filesystem::path(home_) / mode_str / category_str / location->group() / location->name();
    if (std::filesystem::exists(dir)) {
      std::string prefix = fmt::format("{:08x}.", dest_id);
      for (const auto &entry : std::filesystem::directory_iterator(dir)) {
        if (entry.is_regular_file()) {
          std::string filename = entry.path().filename().string();
          if (filename.size() > prefix.size() && filename.substr(0, prefix.size()) == prefix) {
            try {
              uint32_t page_id = std::stoul(filename.substr(prefix.size()));
              page_ids.push_back(page_id);
            } catch (...) {
            }
          }
        }
      }
      std::sort(page_ids.begin(), page_ids.end());
    }
  } catch (...) {
  }
  return page_ids;
}

} // namespace kjournal

#endif // KJOURNAL_DATA_H
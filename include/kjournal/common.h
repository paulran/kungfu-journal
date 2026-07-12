#ifndef KJOURNAL_COMMON_H
#define KJOURNAL_COMMON_H

#include <cstdint>
#include <cstdlib>
#include <sstream>
#include <string>
#include <typeinfo>
#include <unordered_map>
#include <utility>

#include <fmt/format.h>
#include <nlohmann/json.hpp>
#include <spdlog/spdlog.h>

#ifdef _WINDOWS
#define strcpy(dest, src) strcpy_s(dest, sizeof(dest), src)
#define strncpy(dest, src, max_length) strncpy_s(dest, sizeof(dest), src, max_length)
#define KF_PACK_TYPE_BEGIN __pragma(pack(push, 1))
#define KF_PACK_TYPE_END \
  ;                      \
  __pragma(pack(pop))
#else
#define KF_PACK_TYPE_BEGIN
#define KF_PACK_TYPE_END __attribute__((packed));
#endif

#define DECLARE_PTR(X) typedef std::shared_ptr<X> X##_ptr;
#define FORWARD_DECLARE_CLASS_PTR(X) \
  class X;                           \
  DECLARE_PTR(X)
#define FORWARD_DECLARE_STRUCT_PTR(X) \
  struct X;                           \
  DECLARE_PTR(X)

namespace kjournal {
uint32_t hash_32(const unsigned char *key, int32_t length);

template <typename V, size_t N, typename = void> struct array_to_string;

template <typename V, size_t N> struct array_to_string<V, N, std::enable_if_t<std::is_same_v<V, char>>> {
  std::string operator()(const V *v) { return std::string(v); };
};

template <typename V, size_t N> struct array_to_string<V, N, std::enable_if_t<not std::is_same_v<V, char>>> {
  std::string operator()(const V *v) {
    std::stringstream ss;
    ss << "[";
    for (int i = 0; i < N; i++) {
      ss << (i > 0 ? "," : "") << v[i];
    }
    ss << "]";
    return ss.str();
  };
};

KF_PACK_TYPE_BEGIN
template <typename T, size_t N> struct array {
  static constexpr size_t length = N;
  using element_type = T;
  using type = T[N];
  type value;

  array() {
    if constexpr (std::is_same_v<T, char>) {
      memset(value, '\0', sizeof(value));
    } else {
      memset(value, 0, sizeof(value));
    }
  }

  explicit array(const T *t) { memcpy(value, t, sizeof(value)); }

  explicit array(const unsigned char *t) { memcpy(value, t, sizeof(value)); }

  [[nodiscard]] size_t size() const { return N; }

  [[nodiscard]] std::string to_string() const { return array_to_string<T, N>{}(value); }

  operator T *() { return static_cast<T *>(value); }

  operator const T *() const { return static_cast<const T *>(value); }

  operator const void *() const { return static_cast<const void *>(value); }

  operator std::string() const { return to_string(); }

  T &operator[](int i) const { return const_cast<T &>(value[i]); }

  array<T, N> &operator=(const T *data) {
    if (value == data) {
      return *this;
    }
    if constexpr (std::is_same_v<T, char>) {
      memcpy(value, data, strlen(data));
    } else {
      memcpy(value, data, sizeof(value));
    }
    return *this;
  }

  array<T, N> &operator=(const array<T, N> &other) { return operator=(other.value); }
} KF_PACK_TYPE_END;

template <typename T, size_t N> [[maybe_unused]] void to_json(nlohmann::json &j, const array<T, N> &value) {
  j = value.value;
}

template <typename T, size_t N> [[maybe_unused]] void from_json(const nlohmann::json &j, array<T, N> &value) {
  for (int i = 0; i < N; i++) {
    value.value[i] = j[i].get<T>();
  }
}

template <typename T, size_t N> std::ostream &operator<<(std::ostream &os, array<T, N> t) {
  return os << t.to_string();
}

template <typename T> struct is_array : public std::false_type {};

template <typename T, size_t N> struct is_array<array<T, N>> : public std::true_type {};

template <typename T> static constexpr bool is_array_v = is_array<T>::value;

template <typename V, typename T> struct is_array_of : public std::false_type {};

template <typename V, size_t N, typename T> struct is_array_of<array<V, N>, T> {
  static constexpr bool value = std::is_same_v<V, T>;
};

template <typename V, typename T> static constexpr bool is_array_of_v = is_array_of<V, T>::value;

template <typename V, typename T>
static constexpr bool is_array_of_others_v = is_array_v<V> and not is_array_of_v<V, T>;

template <typename T> struct is_vector : public std::false_type {};

template <typename T, typename A> struct is_vector<std::vector<T, A>> : public std::true_type {};

template <typename DataType> static constexpr bool is_vector_v = is_vector<DataType>::value;

template <typename T, typename = void> struct size_fixed : public std::false_type {};

template <typename DataType>
struct size_fixed<DataType, std::enable_if_t<std::is_fundamental_v<DataType> or std::is_enum_v<DataType>>>
    : public std::true_type {};

template <typename DataType>
struct size_fixed<DataType, std::enable_if_t<std::is_class_v<DataType> and not DataType::has_data>> {
  static constexpr bool value = true;
};

template <typename DataType>
struct size_fixed<DataType, std::enable_if_t<std::is_class_v<DataType> and DataType::has_data>> {
  static constexpr bool value = true;
};

template <typename DataType> static constexpr bool size_fixed_v = size_fixed<DataType>::value;
template <typename DataType> static constexpr bool size_unfixed_v = not size_fixed<DataType>::value;

template <typename ValueType>
static constexpr bool is_numeric_v = std::is_arithmetic_v<ValueType> or std::is_enum_v<ValueType>;

struct event {
  virtual ~event() = default;

  [[nodiscard]] virtual int64_t gen_time() const = 0;

  [[nodiscard]] virtual int64_t trigger_time() const = 0;

  [[nodiscard]] virtual int32_t msg_type() const = 0;

  [[nodiscard]] virtual uint32_t source() const = 0;

  [[nodiscard]] virtual uint32_t dest() const = 0;

  [[nodiscard]] virtual uint32_t data_length() const = 0;

  [[nodiscard]] virtual const void *data_address() const = 0;

  [[nodiscard]] virtual const char *data_as_bytes() const = 0;

  [[nodiscard]] virtual std::string data_as_string() const = 0;

  [[nodiscard]] virtual std::string to_string() const = 0;

  template <typename T> std::enable_if_t<size_fixed_v<T> or std::is_same_v<T, nlohmann::json>, const T &> data() const {
    return *(reinterpret_cast<const T *>(data_address()));
  }

  template <typename T>
  std::enable_if_t<not size_fixed_v<T> and not std::is_same_v<T, nlohmann::json>, const T> data() const {
    return T(data_as_bytes(), data_length());
  }
};

DECLARE_PTR(event)
} // namespace kjournal

namespace fmt {
template <typename T, size_t N> struct formatter<kjournal::array<T, N>> {
  template <typename ParseContext> constexpr auto parse(ParseContext &ctx) const { return ctx.begin(); }

  template <typename FormatContext> auto format(const kjournal::array<T, N> &v, FormatContext &ctx) const {
    return fmt::format_to(ctx.out(), "{}", v.to_string());
  }
};
} // namespace fmt

#endif // KJOURNAL_COMMON_H
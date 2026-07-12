#include <iostream>
#include <thread>
#include <chrono>
#include <kjournal/journal.h>

using namespace kjournal;

struct test_data {
  static constexpr int32_t tag = 1001;
  static constexpr bool has_data = true;
  char name[32];
  double value;
  int64_t timestamp;
};

int main(int argc, char *argv[]) {
  std::string data_dir = "/tmp/kf_example_data";
  if (argc > 1) {
    data_dir = argv[1];
  }

  auto locator = std::make_shared<kjournal::locator>(data_dir);
  auto location = kjournal::location::make_shared(mode::LIVE, category::STRATEGY, "demo", "producer", locator);

  reader_ptr r = std::make_shared<reader>(false);
  r->join(location, location::PUBLIC, 0);

  std::cout << "Consumer started. Reading from: " << data_dir << std::endl;

  int count = 0;
  int timeout = 0;
  const int max_timeout = 100;

  while (timeout < max_timeout) {
    if (r->data_available()) {
      auto frame = r->current_frame();
      if (frame->msg_type() == test_data::tag) {
        auto data = frame->data<test_data>();
        count++;
        if (count % 1 == 0) {
          std::cout << "Read record " << count << ": "
                    << "name=" << data.name << ", "
                    << "value=" << data.value << std::endl;
        }
      }
      r->next();
      timeout = 0;
    } else {
      std::this_thread::sleep_for(std::chrono::milliseconds(10));
      timeout++;
    }
  }

  std::cout << "Consumer finished. Total read: " << count << " records" << std::endl;

  return 0;
}
#include <iostream>
#include <thread>
#include <chrono>
#include <kjournal/journal.h>
#include <kjournal/publisher.h>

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
  auto pub = std::make_shared<kjournal::null_publisher>();

  writer_ptr w = std::make_shared<writer>(location, location::PUBLIC, false, pub);

  std::cout << "Producer started. Location: " << location->uname() << std::endl;
  std::cout << "Writing data to: " << data_dir << std::endl;

  for (int i = 0; i < 100; ++i) {
    test_data td{};
    snprintf(td.name, sizeof(td.name), "data_%03d", i);
    td.value = 100.0 + i * 0.5;
    td.timestamp = time::now_in_nano();

    w->write(time::now_in_nano(), td);

    if (i % 10 == 0) {
      std::cout << "Written " << (i + 1) << " records, value: " << td.value << std::endl;
    }

    std::this_thread::sleep_for(std::chrono::milliseconds(10));
  }

  std::cout << "Producer finished. Total written: 100 records" << std::endl;

  return 0;
}
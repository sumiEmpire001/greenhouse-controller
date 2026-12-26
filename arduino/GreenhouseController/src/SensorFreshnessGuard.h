#ifndef LORD_SUMI_SENSOR_FRESHNESS_GUARD_H
#define LORD_SUMI_SENSOR_FRESHNESS_GUARD_H
#include <stdint.h>
namespace greenhouse {
// Rollover-safe freshness watchdog. Call observe() only after a validated sensor read.
class SensorFreshnessGuard {
 public:
  explicit SensorFreshnessGuard(uint32_t max_age_ms)
    : max_age_ms_(max_age_ms), last_good_ms_(0), have_good_(false) {}
  bool configuration_valid() const { return max_age_ms_ > 0U && max_age_ms_ < 0x80000000UL; }
  bool observe(uint32_t now_ms, bool reading_valid) {
    if (!configuration_valid() || !reading_valid) return false;
    last_good_ms_ = now_ms; have_good_ = true; return true;
  }
  bool healthy(uint32_t now_ms) const {
    return configuration_valid() && have_good_ &&
      static_cast<uint32_t>(now_ms - last_good_ms_) <= max_age_ms_;
  }
  void reset() { have_good_ = false; last_good_ms_ = 0U; }
 private:
  uint32_t max_age_ms_, last_good_ms_;
  bool have_good_;
};
}
#endif

#ifndef LORD_SUMI_SENSOR_FRESHNESS_GUARD_H
#define LORD_SUMI_SENSOR_FRESHNESS_GUARD_H
#include <stdint.h>
namespace greenhouse {
// Call observe only after a sample passes sensor-specific validation.
class SensorFreshnessGuard {
 public:
  explicit SensorFreshnessGuard(uint32_t max_age_ms):max_age_ms_(max_age_ms),last_good_ms_(0),have_good_(false){}
  bool configuration_valid()const{return max_age_ms_>0U&&max_age_ms_<0x80000000UL;}
  bool observe(uint32_t now_ms,bool reading_valid){
    if(!configuration_valid()||!reading_valid)return false;
    if(have_good_){const uint32_t elapsed=now_ms-last_good_ms_;if(elapsed>=0x80000000UL)return false;}
    last_good_ms_=now_ms;have_good_=true;return true;
  }
  bool healthy(uint32_t now_ms)const{
    if(!configuration_valid()||!have_good_)return false;
    const uint32_t age=now_ms-last_good_ms_;
    return age<0x80000000UL&&age<=max_age_ms_;
  }
  void reset(){have_good_=false;last_good_ms_=0U;}
 private:uint32_t max_age_ms_,last_good_ms_;bool have_good_;
};
}
#endif

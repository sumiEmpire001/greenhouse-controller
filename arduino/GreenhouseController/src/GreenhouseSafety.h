#ifndef LORD_SUMI_GREENHOUSE_SAFETY_H
#define LORD_SUMI_GREENHOUSE_SAFETY_H
#include <stdint.h>
#include "GreenhouseController.h"

namespace greenhouse {

struct SafetyConfig {
    uint32_t sensor_timeout_ms;
    uint32_t heartbeat_timeout_ms;
    SafetyConfig(uint32_t sensor_timeout=5000UL, uint32_t heartbeat_timeout=1000UL)
        : sensor_timeout_ms(sensor_timeout), heartbeat_timeout_ms(heartbeat_timeout) {}
};

struct SafetyInput {
    uint32_t now_ms;
    uint32_t sensor_sample_ms;
    uint32_t heartbeat_ms;
    bool emergency_stop;
    bool reset_requested;
    Decision requested;
    SafetyInput(uint32_t now, uint32_t sensor_sample, uint32_t heartbeat,
                bool emergency, bool reset, const Decision& request)
        : now_ms(now), sensor_sample_ms(sensor_sample), heartbeat_ms(heartbeat),
          emergency_stop(emergency), reset_requested(reset), requested(request) {}
};

// Software interlock only. It cannot protect against a stalled MCU or failed output stage.
class SafetySupervisor {
public:
    explicit SafetySupervisor(const SafetyConfig& config=SafetyConfig())
        : config_(config), latched_(false) {}

    Decision apply(const SafetyInput& input) {
        const bool healthy = valid_config() && input.requested.valid &&
            !input.emergency_stop && fresh(input.now_ms, input.sensor_sample_ms,
                                           config_.sensor_timeout_ms) &&
            fresh(input.now_ms, input.heartbeat_ms, config_.heartbeat_timeout_ms);
        if (!healthy) latched_ = true;
        else if (latched_ && input.reset_requested) latched_ = false;
        if (latched_) return Decision(false, State());
        return Decision(true, input.requested.state);
    }

    bool latched() const { return latched_; }

    void reset() { latched_ = true; } // Explicitly trip; clearing requires a healthy reset input.

private:
    SafetyConfig config_;
    bool latched_;

    bool valid_config() const {
        return config_.sensor_timeout_ms > 0UL &&
               config_.sensor_timeout_ms < 0x80000000UL &&
               config_.heartbeat_timeout_ms > 0UL &&
               config_.heartbeat_timeout_ms < 0x80000000UL;
    }

    static bool fresh(uint32_t now, uint32_t sample, uint32_t timeout) {
        const uint32_t age = now - sample; // unsigned subtraction is rollover-safe
        return age < 0x80000000UL && age <= timeout;
    }
};

} // namespace greenhouse
#endif

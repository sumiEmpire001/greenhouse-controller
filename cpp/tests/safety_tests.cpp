#include <iostream>
#include "GreenhouseController.h"
#include "GreenhouseSafety.h"
static int failures = 0;
static void check(bool condition, const char* scenario) {
    if (!condition) { std::cerr << "FAIL: " << scenario << std::endl; ++failures; }
}
int main() {
    using namespace greenhouse;
    SafetySupervisor supervisor(SafetyConfig(500U, 250U));
    const Decision request = decide(32.0, 20.0);
    Decision out = supervisor.apply(SafetyInput(1000U, 990U, 995U, false, false, request));
    check(out.valid && out.state.fan && out.state.pump, "healthy input passes requested state");
    out = supervisor.apply(SafetyInput(1600U, 990U, 1590U, false, false, request));
    check(!out.valid && !out.state.fan && !out.state.pump && supervisor.latched(),
          "stale sensor trips and turns every output off");
    out = supervisor.apply(SafetyInput(1610U, 1600U, 1605U, false, false, request));
    check(!out.valid && !out.state.fan && !out.state.pump,
          "healthy readings do not clear a latched trip without reset");
    out = supervisor.apply(SafetyInput(1620U, 1615U, 1618U, false, true, request));
    check(out.valid && out.state.fan && out.state.pump && !supervisor.latched(),
          "healthy explicit reset clears latch");
    out = supervisor.apply(SafetyInput(1700U, 1695U, 1698U, true, true, request));
    check(!out.valid && !out.state.fan && !out.state.pump && supervisor.latched(),
          "emergency stop cannot be overridden by reset");
    out = supervisor.apply(SafetyInput(1710U, 1705U, 1708U, false, true, request));
    check(out.valid && !supervisor.latched(), "released stop plus healthy reset clears latch");
    const Decision invalid(false, State(true, true));
    out = supervisor.apply(SafetyInput(1800U, 1790U, 1795U, false, true, invalid));
    check(!out.valid && !out.state.fan && !out.state.pump,
          "invalid upstream decision fails closed even with reset requested");
    SafetySupervisor wrap(SafetyConfig(100U, 100U));
    out = wrap.apply(SafetyInput(20U, 0xFFFFFFF0UL, 0xFFFFFFF5UL, false, false, request));
    check(out.valid && out.state.fan, "fresh samples remain valid across millis rollover");
    out = wrap.apply(SafetyInput(200U, 0xFFFFFFF0UL, 0xFFFFFFF5UL, false, false, request));
    check(!out.valid && !out.state.fan && !out.state.pump, "rollover age is still bounded");
    SafetySupervisor bad(SafetyConfig(0U, 100U));
    out = bad.apply(SafetyInput(100U, 100U, 100U, false, true, request));
    check(!out.valid && !out.state.fan && !out.state.pump, "zero timeout configuration fails closed");
    if (failures) std::cerr << failures << " checks failed" << std::endl;
    return failures ? 1 : 0;
}

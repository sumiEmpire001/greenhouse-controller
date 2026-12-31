#include <cassert>
#include <limits>
#include "GreenhouseController.h"
#include "SensorFreshnessGuard.h"
int main(){
 using namespace greenhouse;Decision start=decide(31,20);assert(start.valid&&start.state.fan&&start.state.pump);
 Decision hold=decide(28,40,start.state);assert(hold.valid&&hold.state.fan&&hold.state.pump);
 Decision stop=decide(27,45,hold.state);assert(stop.valid&&!stop.state.fan&&!stop.state.pump);
 assert(decide(30,30).state.fan&&decide(30,30).state.pump);assert(!decide(20,-1).valid&&!decide(20,101).valid);assert(!decide(std::numeric_limits<double>::quiet_NaN(),50).valid);
 assert(!decide(20,50,State(true,true),Settings(20,25)).valid);Decision unsafe=decide(20,std::numeric_limits<double>::infinity(),State(true,true));assert(!unsafe.valid&&!unsafe.state.fan&&!unsafe.state.pump);
 SensorFreshnessGuard guard(1500U);assert(!guard.healthy(100U));assert(guard.observe(100U,true));assert(guard.healthy(1600U));assert(!guard.healthy(1601U));assert(!guard.observe(1700U,false));assert(!guard.healthy(1700U));
 assert(!guard.observe(99U,true));assert(!guard.observe(0x80000064UL,true));assert(!guard.healthy(1700U));
 SensorFreshnessGuard wrap(20U);assert(wrap.observe(0xFFFFFFF0UL,true));assert(wrap.healthy(0x00000004UL));assert(!wrap.healthy(0x00000005UL));assert(!SensorFreshnessGuard(0U).configuration_valid());
}

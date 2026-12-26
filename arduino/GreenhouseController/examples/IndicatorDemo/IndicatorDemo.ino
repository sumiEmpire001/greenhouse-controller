#include <Arduino.h>
#include <GreenhouseController.h>
#include <SensorFreshnessGuard.h>
// Potentiometers simulate sensors; LEDs are indicators ONLY.
#if defined(ARDUINO_ARCH_ESP32)
const int TEMPERATURE_POT=34, MOISTURE_POT=35, FAN_LED=18, PUMP_LED=19;
const double ADC_MAX=4095.0;
#else
const int TEMPERATURE_POT=A0, MOISTURE_POT=A1, FAN_LED=8, PUMP_LED=9;
const double ADC_MAX=1023.0;
#endif
greenhouse::State state;
greenhouse::SensorFreshnessGuard freshness(2500U);
void setup() {
  Serial.begin(115200);
  pinMode(FAN_LED,OUTPUT); pinMode(PUMP_LED,OUTPUT);
  digitalWrite(FAN_LED,LOW); digitalWrite(PUMP_LED,LOW);
}
void loop() {
  const uint32_t now=millis();
  const double temperature=analogRead(TEMPERATURE_POT)*50.0/ADC_MAX;
  const double moisture=analogRead(MOISTURE_POT)*100.0/ADC_MAX;
  const bool sample_valid=isfinite(temperature) && isfinite(moisture) &&
      moisture>=0.0 && moisture<=100.0;
  if (sample_valid) freshness.observe(now,true);
  const bool fresh=freshness.healthy(now);
  const greenhouse::Decision result=greenhouse::decide(temperature,moisture,state);
  if (fresh && result.valid) state=result.state;
  else state=greenhouse::State(); // Fail closed: both indicator outputs OFF.
  digitalWrite(FAN_LED,state.fan?HIGH:LOW);
  digitalWrite(PUMP_LED,state.pump?HIGH:LOW);
  Serial.print("fresh="); Serial.print(fresh);
  Serial.print(" temperature_C="); Serial.print(temperature);
  Serial.print(" moisture_pct="); Serial.print(moisture);
  Serial.print(" fan_LED="); Serial.print(state.fan);
  Serial.print(" pump_LED="); Serial.println(state.pump);
  delay(1000);
}

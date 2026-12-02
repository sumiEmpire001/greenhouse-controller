#include <Arduino.h>
#include <GreenhouseController.h>
#include <GreenhouseSafety.h>

// Potentiometers simulate sensor readings. LEDs are indicators ONLY.
#if defined(ARDUINO_ARCH_ESP32)
const int TEMPERATURE_POT=34, MOISTURE_POT=35, FAN_LED=18, PUMP_LED=19;
const int ESTOP_NC_PIN=25, RESET_NO_PIN=26;
const double ADC_MAX=4095.0;
#else
const int TEMPERATURE_POT=A0, MOISTURE_POT=A1, FAN_LED=8, PUMP_LED=9;
const int ESTOP_NC_PIN=2, RESET_NO_PIN=3;
const double ADC_MAX=1023.0;
#endif

greenhouse::State requested_state;
greenhouse::SafetySupervisor supervisor;

void setup() {
  Serial.begin(115200);
  pinMode(FAN_LED,OUTPUT); pinMode(PUMP_LED,OUTPUT);
  digitalWrite(FAN_LED,LOW); digitalWrite(PUMP_LED,LOW);
  // Use a normally-closed emergency-stop contact to GND: open wire reads HIGH and trips.
  pinMode(ESTOP_NC_PIN,INPUT_PULLUP);
  // Separate normally-open reset button to GND.
  pinMode(RESET_NO_PIN,INPUT_PULLUP);
}

void loop() {
  const uint32_t now=millis();
  const double temperature=analogRead(TEMPERATURE_POT)*50.0/ADC_MAX;
  const double moisture=analogRead(MOISTURE_POT)*100.0/ADC_MAX;
  const greenhouse::Decision requested=greenhouse::decide(temperature,moisture,requested_state);
  if(requested.valid) requested_state=requested.state;

  const bool emergency_stop=digitalRead(ESTOP_NC_PIN)!=LOW;
  const bool reset_requested=digitalRead(RESET_NO_PIN)==LOW;
  const greenhouse::SafetyInput input(now,now,now,emergency_stop,reset_requested,requested);
  const greenhouse::Decision safe=supervisor.apply(input);
  digitalWrite(FAN_LED,safe.valid&&safe.state.fan?HIGH:LOW);
  digitalWrite(PUMP_LED,safe.valid&&safe.state.pump?HIGH:LOW);

  Serial.print("valid="); Serial.print(safe.valid);
  Serial.print(" latched="); Serial.print(supervisor.latched());
  Serial.print(" temp_C="); Serial.print(temperature);
  Serial.print(" moisture_pct="); Serial.println(moisture);
  delay(100);
}

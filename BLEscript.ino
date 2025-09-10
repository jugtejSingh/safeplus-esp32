#include <ArduinoBLE.h>


BLEService myService("0x0011");  // Custom service UUID
BLEIntCharacteristic myCharacteristic("0x013", BLERead);
const int PIN_BUTTON = 9;

void setup() {
  pinMode(PIN_BUTTON, INPUT_PULLUP);
  Serial.begin(9600);
  while (!Serial);

  if (!BLE.begin()) {
    Serial.println("Starting BLE failed!");
    while (1);
  }

   myService.addCharacteristic(myCharacteristic);

  BLE.setLocalName("Safeplus");
  BLE.setAdvertisedService(myService);
  BLE.addService(myService);

  BLE.advertise();

  Serial.println("BLE device is now advertising...");
}

void loop() {
  BLEDevice central = BLE.central();

  if (central) {
    
    Serial.println(central.address());

      while (central.connected()) {

        int buttonState = digitalRead(PIN_BUTTON);

        if (buttonState == LOW) {
          Serial.println("Button is pressed!");
          myCharacteristic.writeValue(random(0, 100)); // Example: sending random data
  }

      delay(20);
    }

    Serial.print("Disconnected from central: ");
    Serial.println(central.address());
  }
}
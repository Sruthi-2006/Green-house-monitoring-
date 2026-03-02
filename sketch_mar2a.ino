#include <Wire.h>
#include <DHT.h>

#define SLAVE_ADDRESS 8
#define DHTPIN 2
#define DHTTYPE DHT11

DHT dht(DHTPIN, DHTTYPE);

void setup() {
  Wire.begin(SLAVE_ADDRESS);
  Wire.onRequest(sendData);
  dht.begin();
}

void loop() {
  delay(2000);
}

void sendData() {
  int soilRaw = analogRead(A0);
  int ldrRaw  = analogRead(A1);

  float t = dht.readTemperature();

  // Convert soil to %
  int soil = map(soilRaw, 0, 1023, 100, 0);

  int temp;
  if (isnan(t)) {
    temp = 0;   // sensor error
  } else {
    temp = (int)t;
  }

  Wire.write(soil);
  Wire.write(temp);
  Wire.write(ldrRaw / 4);
}
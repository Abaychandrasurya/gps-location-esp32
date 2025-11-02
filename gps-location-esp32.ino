#include <TinyGPS++.h>
#include <HardwareSerial.h>

// Create GPS object
TinyGPSPlus gps;

// Use HardwareSerial port 2 (UART2) on ESP32
HardwareSerial gpsSerial(2);

// Pins for Neo-6M GPS
#define GPS_RX 16  // ESP32 RX (connect to TX of GPS)
#define GPS_TX 17  // ESP32 TX (connect to RX of GPS)

void setup() {
  Serial.begin(115200);         // Serial monitor
  gpsSerial.begin(9600, SERIAL_8N1, GPS_RX, GPS_TX); // GPS baud rate is 9600

  Serial.println("GPS Module Test - ESP32 + Neo-6M");
}

void loop() {
  // Check if GPS data is available
  while (gpsSerial.available() > 0) {
    gps.encode(gpsSerial.read());
  }

  if (gps.location.isUpdated()) {
    Serial.print("Latitude: ");
    Serial.println(gps.location.lat(), 6);
    Serial.print("Longitude: ");
    Serial.println(gps.location.lng(), 6);
    Serial.print("Altitude (meters): ");
    Serial.println(gps.altitude.meters());
    Serial.print("Satellites: ");
    Serial.println(gps.satellites.value());
    Serial.println("---------------------------");
  }
}

/*
 * DABBLE_SUMOBOT - Sumobot ESP32 dengan Controller GamePad via Dabble (Bluetooth)
 *
 * Pemetaan Pin (Motor Driver Dual H-Bridge 4-Pin PWM -> ESP32 -> Kode):
 *   Motor A (Roda Kiri):
 *     Driver IN1 / A1  <->  GPIO 21 (inA1)  <->  LEDC Channel 0 (PWM 5 kHz, 8-bit)
 *     Driver IN2 / A2  <->  GPIO 22 (inA2)  <->  LEDC Channel 1 (PWM 5 kHz, 8-bit)
 *   Motor B (Roda Kanan):
 *     Driver IN3 / B1  <->  GPIO 18 (inB1)  <->  LEDC Channel 2 (PWM 5 kHz, 8-bit)
 *     Driver IN4 / B2  <->  GPIO 19 (inB2)  <->  LEDC Channel 3 (PWM 5 kHz, 8-bit)
 *
 * Catatan Driver:
 *   - Driver 2-pin per motor (DRV8833 / MX1508 / L9110S / Mini L298N): hubungkan langsung.
 *   - Driver L298N standar (ada pin ENA & ENB): pastikan jumper ENA & ENB terpasang (HIGH/5V).
 *   - Wajib satukan GND ESP32 dengan GND motor driver (common ground).
 *
 * Kompatibilitas Board Package ESP32:
 *   - Mendukung arduino-esp32 Core 2.x (ledcSetup + ledcAttachPin)
 *     dan Core 3.x (ledcAttach + ledcWrite berbasis pin).
 */

#define CUSTOM_SETTINGS
#define INCLUDE_GAMEPAD_MODULE
#include <DabbleESP32.h>

// Ubah ke 1 jika ingin mencetak status tombol mentah ke Serial Monitor
#define DEBUG_KEYS 0

// Deteksi versi arduino-esp32 core (2.x vs 3.x)
#if defined(ESP_ARDUINO_VERSION_MAJOR) && (ESP_ARDUINO_VERSION_MAJOR >= 3)
  #define USE_LEDC_CORE3 1
#else
  #define USE_LEDC_CORE3 0
#endif

// PIN MOTOR A (RODA KIRI)
const int inA1 = 21;    // IN1 Motor A (di-attach ke channel PWM A1)
const int inA2 = 22;    // IN2 Motor A (di-attach ke channel PWM A2)
// PIN MOTOR B (RODA KANAN)
const int inB1 = 18;    // IN3 / B1 Motor B (di-attach ke channel PWM B1)
const int inB2 = 19;    // IN4 / B2 Motor B (di-attach ke channel PWM B2)

/* PWM settings :
 * - Pakai 4 channel (satu channel per pin IN1/IN2) agar bisa kontrol arah pada H-bridge
 *   (IN1 = PWM & IN2 = 0 -> maju, IN1 = 0 & IN2 = PWM -> mundur, keduanya 0 -> stop/coast)
 * - pwmFreq = 5000 (5 kHz) -> pertimbangan antara noise audible dan switching loss.
 * - pwmResolution = 8 -> resolusi 8-bit (nilai 0..255)
 */
const int pwmChannelA1 = 0;
const int pwmChannelA2 = 1;
const int pwmChannelB1 = 2;
const int pwmChannelB2 = 3;
const int pwmFreq = 5000;
const int pwmResolution = 8; // 8-bit (nilai 0..255)

// Kecepatan konstan (tidak berubah oleh tombol)
const int SPEED = 255; // full speed

// Helper LEDC kompatibel arduino-esp32 Core 2.x dan 3.x
void pwmAttach(int pin, int channel) {
#if USE_LEDC_CORE3
  (void)channel; // Pada Core 3.x, channel dikelola otomatis oleh pin
  ledcAttach(pin, pwmFreq, pwmResolution);
#else
  ledcSetup(channel, pwmFreq, pwmResolution);
  ledcAttachPin(pin, channel);
#endif
}

void pwmWrite(int pin, int channel, int duty) {
#if USE_LEDC_CORE3
  (void)channel;
  ledcWrite(pin, duty);
#else
  (void)pin;
  ledcWrite(channel, duty);
#endif
}

// Batas nilai speed berdasarkan resolusi PWM 8-bit (-255..255)
int clampSpeed(int s) {
  if (s > 255) return 255;
  if (s < -255) return -255;
  return s;
}

void setMotorA(int speed) { // Prosedur maju & mundur Motor A (Roda Kiri)
  speed = clampSpeed(speed);
  if (speed > 0) {
    pwmWrite(inA1, pwmChannelA1, speed);
    pwmWrite(inA2, pwmChannelA2, 0);
  } else if (speed < 0) {
    pwmWrite(inA1, pwmChannelA1, 0);
    pwmWrite(inA2, pwmChannelA2, -speed);
  } else {
    pwmWrite(inA1, pwmChannelA1, 0);
    pwmWrite(inA2, pwmChannelA2, 0);
  }
}

void setMotorB(int speed) { // Prosedur maju & mundur Motor B (Roda Kanan)
  speed = clampSpeed(speed);
  if (speed > 0) {
    pwmWrite(inB1, pwmChannelB1, speed);
    pwmWrite(inB2, pwmChannelB2, 0);
  } else if (speed < 0) {
    pwmWrite(inB1, pwmChannelB1, 0);
    pwmWrite(inB2, pwmChannelB2, -speed);
  } else {
    pwmWrite(inB1, pwmChannelB1, 0);
    pwmWrite(inB2, pwmChannelB2, 0);
  }
}

void stopAll() { // Prosedur stop (kedua motor coast / mati)
  setMotorA(0);
  setMotorB(0);
}

void spinRight(int speed) { // Prosedur spin kanan (berputar di tempat)
  speed = clampSpeed(speed);
  setMotorA(speed);
  setMotorB(-speed);
}

void spinLeft(int speed) { // Prosedur spin kiri (berputar di tempat)
  speed = clampSpeed(speed);
  setMotorA(-speed);
  setMotorB(speed);
}

void printKeyState() {
  Serial.print("KeyPressed: ");
  if (GamePad.isUpPressed())    { Serial.print("Up "); }
  if (GamePad.isDownPressed())  { Serial.print("Down "); }
  if (GamePad.isLeftPressed())  { Serial.print("Left "); }
  if (GamePad.isRightPressed()) { Serial.print("Right "); }

  if (GamePad.isSquarePressed())   { Serial.print("Square "); }
  if (GamePad.isCirclePressed())   { Serial.print("Circle "); }
  // Triangle & Cross tidak menggerakkan motor, tapi tetap tampil saat debugging
  if (GamePad.isCrossPressed())    { Serial.print("Cross "); }
  if (GamePad.isTrianglePressed()) { Serial.print("Triangle "); }

  if (GamePad.isStartPressed())  { Serial.print("Start "); }
  if (GamePad.isSelectPressed()) { Serial.print("Select "); }
  Serial.print('\t');
}

void setup() {
  Serial.begin(115200);
  delay(200);

  // Inisialisasi Dabble (Bluetooth) dengan nama device
  Dabble.begin("Sixa6"); // Nama Bluetooth ESP32 yang muncul di aplikasi Dabble
  Serial.println("Dabble GamePad ready. Tunggu koneksi...");

  // Set semua pin motor sebagai OUTPUT
  pinMode(inA1, OUTPUT);
  pinMode(inA2, OUTPUT);
  pinMode(inB1, OUTPUT);
  pinMode(inB2, OUTPUT);

  // Setup PWM LEDC dan attach ke masing-masing pin fisik ESP32
  pwmAttach(inA1, pwmChannelA1);
  pwmAttach(inA2, pwmChannelA2);
  pwmAttach(inB1, pwmChannelB1);
  pwmAttach(inB2, pwmChannelB2);

  // Memastikan motor berhenti saat start
  stopAll();
  Serial.println("Motor Control Ready");
  Serial.print("Initial SPEED: ");
  Serial.println(SPEED);
#if USE_LEDC_CORE3
  Serial.println("LEDC API: arduino-esp32 Core 3.x");
#else
  Serial.println("LEDC API: arduino-esp32 Core 2.x");
#endif
}

void loop() {
  Dabble.processInput(); // Dipanggil untuk membaca input dari smartphone

#if DEBUG_KEYS
  printKeyState();
#endif

  if (GamePad.isUpPressed() && GamePad.isCirclePressed()) {        // Up + Circle => maju + belok kanan (halus)
    Serial.println("Forward-Right (gentle) [Up + Circle]");
    setMotorA(SPEED);
    setMotorB(SPEED / 2); // 255 / 2 = 127 (pembagian integer)
  }
  else if (GamePad.isUpPressed() && GamePad.isSquarePressed()) {   // Up + Square => maju + belok kiri (halus)
    Serial.println("Forward-Left (gentle) [Up + Square]");
    setMotorA(SPEED / 2); // 127
    setMotorB(SPEED);
  }
  else if (GamePad.isDownPressed() && GamePad.isCirclePressed()) { // Down + Circle => mundur + belok kanan (halus)
    Serial.println("Backward-Right (gentle) [Down + Circle]");
    setMotorA(-SPEED);
    setMotorB(-SPEED / 2); // -127
  }
  else if (GamePad.isDownPressed() && GamePad.isSquarePressed()) { // Down + Square => mundur + belok kiri (halus)
    Serial.println("Backward-Left (gentle) [Down + Square]");
    setMotorA(-SPEED / 2); // -127
    setMotorB(-SPEED);
  }
  else if (GamePad.isUpPressed()) {                                // Maju lurus (kedua roda penuh)
    Serial.println("Forward");
    setMotorA(SPEED);
    setMotorB(SPEED);
  }
  else if (GamePad.isDownPressed()) {                              // Mundur lurus (kedua roda penuh mundur)
    Serial.println("Backward");
    setMotorA(-SPEED);
    setMotorB(-SPEED);
  }
  else if (GamePad.isRightPressed()) {                             // Pivot kanan: kiri penuh, kanan diam
    Serial.println("Turn Right (pivot): left full, right stop");
    setMotorA(SPEED);
    setMotorB(0);
  }
  else if (GamePad.isLeftPressed()) {                              // Pivot kiri: kanan penuh, kiri diam
    Serial.println("Turn Left (pivot): right full, left stop");
    setMotorA(0);
    setMotorB(SPEED);
  }
  else if (GamePad.isCirclePressed()) {                            // Spin kanan di tempat
    Serial.println("Spin Right (Circle)");
    spinRight(SPEED);
  }
  else if (GamePad.isSquarePressed()) {                            // Spin kiri di tempat
    Serial.println("Spin Left (Square)");
    spinLeft(SPEED);
  }
  else {
    stopAll(); // Otomatis berhenti jika tidak ada input gerak
  }

  delay(50); // Interval polling tombol (~20 Hz)
}
/*
  TinyKW - keyword spotting from an I2S microphone (e.g. INMP441)

  Wiring (Arduino Nano ESP32):
    mic SCK -> D2
    mic WS  -> D3
    mic SD  -> D4
    mic VDD -> 3V3
    mic GND -> GND
    mic L/R -> GND (left channel)
*/

#include <ESP_I2S.h>
#include <tinykw.h>

const int PIN_SCK = D2;
const int PIN_WS  = D3;
const int PIN_SD  = D4;

// Keyword encodings can be retrieved from https://tinykw.com/encoder
// "hello world" (English)
const uint8_t KEYWORD[48] = {
  0x11, 0xb4, 0x15, 0xc0, 0x54, 0xb6, 0xcc, 0x22,
  0xc5, 0xb6, 0xd6, 0x2e, 0x7a, 0xe3, 0xb9, 0x75,
  0xf6, 0xb6, 0xbc, 0x70, 0xf7, 0x29, 0x3b, 0x14,
  0x67, 0x9a, 0x81, 0x07, 0x93, 0x51, 0xa2, 0x90,
  0x40, 0x74, 0xc9, 0x06, 0xb6, 0x41, 0x6a, 0xf5,
  0x2a, 0xe2, 0x7c, 0x39, 0xfa, 0x9e, 0x5a, 0x92
};

// 0-255: higher = fewer false detections, lower = fewer missed detections
// It is recommended to start mid-range at 128.
const uint8_t DETECTION_THRESHOLD = 128;

I2SClass i2s;
static tkw_context ctx;

int32_t rawSamples[TKW_AUDIO_FRAME_SIZE];
int16_t samples[TKW_AUDIO_FRAME_SIZE];

// Callback called when keyword is detected.
void onDetection(uint8_t id, void* userCtx) {
  Serial.println("hello world detected!");
  digitalWrite(LED_BUILTIN, !digitalRead(LED_BUILTIN));  // toggle the LED
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_BUILTIN, OUTPUT);

  i2s.setPins(PIN_SCK, PIN_WS, -1, PIN_SD);
  if (!i2s.begin(I2S_MODE_STD, 16000, I2S_DATA_BIT_WIDTH_32BIT, I2S_SLOT_MODE_MONO, I2S_STD_SLOT_LEFT)) {
    Serial.println("Failed to start I2S");
    while (true) {}
  }

  tkw_init(&ctx);
  uint8_t id;
  tkw_status status = tkw_add_keyword(KEYWORD, DETECTION_THRESHOLD, &id, &ctx);
  if (status != TKW_OK) {
    Serial.printf("tkw_add_keyword: %s\n", tkw_status_string(status));
    while (true) {}
  }
  tkw_set_callback(onDetection, NULL, &ctx);

  Serial.println("Say \"hello world\"");
}

// Audio must be read every 30 ms so blocking the loop should be avoided (no delay())
void loop() {
  // read one 30 ms frame (480 samples at 16 kHz)
  i2s.readBytes((char*)rawSamples, sizeof(rawSamples));

  // the mic sends 24-bit samples in 32-bit slots: keep the top 16 bits
  for (int i = 0; i < TKW_AUDIO_FRAME_SIZE; i++) {
    samples[i] = rawSamples[i] >> 16;
  }

  // will call onDetection() when a keyword is detected
  tkw_process_frame(samples, TKW_AUDIO_FRAME_SIZE, &ctx);
}

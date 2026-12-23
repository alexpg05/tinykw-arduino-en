# TinyKW_EN for Arduino

Lightweight wake word detection and keyword spotting for ESP32-S3.

## Requirements

- An **ESP32-S3** board (e.g. Arduino Nano ESP32)
- The **esp32 by Espressif Systems** core, version 3.x or later (Boards Manager)
- An I2S microphone (e.g. INMP441)

This library includes the English model. Other languages are published as separate libraries (TinyKW_FR, ...): install only one.

## Installation

In the Arduino IDE, open the Library Manager, search for **TinyKW_EN** and click Install.

## Usage

```cpp
#include <tinykw.h>

static tkw_context ctx;

void onDetection(uint8_t id, void* userCtx) {
  // called when a keyword is detected
}

void setup() {
  uint8_t id;
  tkw_init(&ctx);
  // keyword encodings (48 bytes each) can be obtained from https://tinykw.com/encoder
  tkw_add_keyword(keywordBytes, 128, &id, &ctx);
  tkw_set_callback(onDetection, NULL, &ctx);
}

void loop() {
  // samples: 480 samples of 16-bit audio at 16 kHz (30 ms)
  tkw_process_frame(samples, TKW_AUDIO_FRAME_SIZE, &ctx);  // calls onDetection() when a keyword is detected
}
```

See **File → Examples → TinyKW_EN → MicrophoneKeyword** for a full example with an I2S microphone.

## License

TinyKW is licensed under the Apache License 2.0.
Please see [LICENSE](LICENSE) for details.

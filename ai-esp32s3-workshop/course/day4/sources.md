# Day 4 sources

## Final reference numbers — match the deck

Keep [1]–[21] unchanged across deck, guide and worksheets. Review date: **2026-12-13**. The round-one plan is the final answer at the end of `../r1-run.log`; the empty `r1-codex-plan.md` is not the plan.

This pass directly reopened [1], [10], [11], [12], [13], [14], [15], [19] and [21] online and inspected installed core files for [5]–[10], [12] and [20]. Other links/sections below are retained from the agreed round-one research; they are not claimed as newly fetched. `latest` and `master` are moving references; frozen core 3.3.8 and its installed headers determine classroom behavior.

| Ref | Source / exact URL | Relevant section |
|---|---|---|
| [1] | [Espressif: MultiNet command recognition](https://docs.espressif.com/projects/esp-sr/en/latest/esp32s3/speech_command_recognition/README.html) | Model overview; input format; speech command customization; MultiNet7 English phonemes. |
| [2] | [Espressif: WakeNet](https://docs.espressif.com/projects/esp-sr/en/latest/esp32s3/wake_word_engine/README.html) | Overview, Speech Feature, Use WakeNet. |
| [3] | [Espressif: audio front end](https://docs.espressif.com/projects/esp-sr/en/latest/esp32s3/audio_front_end/README.html) | Feed Audio Data; Fetch Processed Audio; channel format and detector states. |
| [4] | [Espressif: VADNet](https://docs.espressif.com/projects/esp-sr/en/latest/esp32s3/vadnet/README.html) | Overview: voice activity detection. |
| [5] | [Arduino 3.3.8 recognition implementation](https://github.com/espressif/arduino-esp32/blob/3.3.8/libraries/ESP_SR/src/esp32-hal-sr.c) | `sr_start`, `audio_detect_task`, `sr_set_mode`, `sr_handler_task`; model loading, phoneme conversion and registration errors. |
| [6] | [Arduino 3.3.8 recognition interface](https://github.com/espressif/arduino-esp32/blob/3.3.8/libraries/ESP_SR/src/esp32-hal-sr.h) | `sr_cmd_t`, modes and event definitions. |
| [7] | [Arduino 3.3.8 board menus](https://github.com/espressif/arduino-esp32/blob/3.3.8/boards.txt) | `esp32s3.menu.PartitionScheme.esp_sr_16`; menu label and `build.extra_flags`. |
| [8] | [Arduino 3.3.8 build/upload recipes](https://github.com/espressif/arduino-esp32/blob/3.3.8/platform.txt) | Copy ESP_SR Model; normal esptool serial-upload arguments. |
| [9] | [Arduino 3.3.8 speech partition CSV](https://github.com/espressif/arduino-esp32/blob/3.3.8/tools/partitions/esp_sr_16.csv) | `app0`, `app1`, `spiffs`, `model` offsets/sizes. |
| [10] | [Arduino I²S API](https://docs.espressif.com/projects/arduino-esp32/en/latest/libraries/i2s.html) | I²S configuration, `setPins`, `begin`, `configureRX`, receive transforms. Version-specific companion: [3.3.8 ESP_I2S.cpp](https://github.com/espressif/arduino-esp32/blob/3.3.8/libraries/ESP_I2S/src/ESP_I2S.cpp), 32-to-16 transform. Same reference number as the deck API entry. |
| [11] | [TDK/InvenSense INMP441 datasheet, revision 1.1](https://product.tdk.com/system/files/dam/doc/product/sw_piezo/mic/mems-mic/data_sheet/inmp441.pdf) | Pin descriptions p. 8; digital interface/timing pp. 11–12; electrical supply specification. |
| [12] | [ESP-SR MultiNet interface header](https://github.com/espressif/esp-sr/blob/master/include/esp32s3/esp_mn_iface.h) | `ESP_MN_MAX_PHRASE_NUM`, `ESP_MN_MAX_PHRASE_LEN`, `ESP_MN_MIN_PHRASE_LEN`; separately checked installed header. |
| [13] | [Edge Impulse: keyword spotting](https://docs.edgeimpulse.com/tutorials/end-to-end/keyword-spotting) | Collecting your first data; target, noise and unknown examples; varied collection and deployment. |
| [14] | [Edge Impulse: Audio MFCC](https://docs.edgeimpulse.com/studio/projects/processing-blocks/blocks/audio-mfcc) | Overview, feature format and coefficients after the discrete cosine transform. |
| [15] | [Edge Impulse: Audio MFE](https://docs.edgeimpulse.com/studio/projects/processing-blocks/blocks/audio-mfe) | Overview, mel-filterbank energies and time/frequency feature format. |
| [16] | [Edge Impulse: keyword transfer learning](https://docs.edgeimpulse.com/studio/projects/learning-blocks/blocks/transfer-learning-keyword) | Prepared training-based alternative for keyword models. |
| [17] | [Harvard TinyML CRESTLEX: creating an application](https://tinyml.seas.harvard.edu/CRESTLEX3/schedule/3/creating/) | Keywords, physical systems and custom deployment; teaching context. |
| [18] | [Coursera/Edge Impulse: Introduction to Embedded Machine Learning](https://www.coursera.org/learn/introduction-to-embedded-machine-learning) | Module 3, audio classification and keyword spotting; deployment and sensor-fusion teaching context. |
| [19] | [Pete Warden, Speech Commands (2018)](https://arxiv.org/abs/1804.03209) | Limited-vocabulary evaluation, background/unknown rejection and streaming assessment. [Full text](https://arxiv.org/html/1804.03209v1). |
| [20] | **Installed first-party artifacts**, no public URL claimed: `C:/Users/dyiaa/AppData/Local/Arduino15/packages/esp32/tools/esp32s3-libs/3.3.8/dio_opi/include/sdkconfig.h`, lines 533–539; sibling library tree `esp_sr/srmodels.bin`. | `CONFIG_MODEL_IN_FLASH`, `CONFIG_SR_VADN_VADNET1_MEDIUM`, `CONFIG_SR_WN_WN9_HIESP`, `CONFIG_SR_MN_EN_MULTINET7_QUANT`; bundled model identifiers. |
| [21] | [ESP-SR command registration source](https://github.com/espressif/esp-sr/blob/master/src/esp_mn_speech_commands.c) | `esp_mn_commands_phoneme_add`, model command validation and phrase allocation. |

## Claim → source

| Claim used in teaching | Source and practical boundary |
|---|---|
| MultiNet recognises a configured vocabulary offline; input is AFE-processed 16 kHz, 16-bit mono. | [1], overview/input. Documentation's “up to 300 commands” is not a performance promise for this class. |
| Wake detection, speech presence and command recognition answer different questions. | [1]–[4]. Diagram is conceptual; VAD/WakeNet operate within the front end. |
| Installed route selects WakeNet9 Hi ESP, MultiNet7 English and VADNet1 medium. | [20] configuration directly inspected; round-one plan reports binary strings `wn9_hiesp`, `mn7_en`, `vadnet1_medium`. Assets/configuration do not establish successful model loading. |
| Arduino accepts English text and converts it to phonemes; adding a phrase does not retrain model weights. | [5], `flite_g2p` and command addition; [1], MultiNet7 customization. |
| Aliases share an action ID; phrase index is separate from action ID. | [5][6], registration and callback fields. Workshop callback dispatches using `command_id`. |
| Wrapper text storage is 256 bytes; installed header has phrase-count constant 400 and length constants 63/2. | [6][12]. These are different constraints. [21] validates phonemes for MultiNet7. Do not advertise a 255-character sentence limit, guarantee 400 usable commands or equate length constants with a plain-English character allowance. Use short phrases and verify registration. |
| Digits/special characters are unsuitable command text for the documented workflow. | [1], customization note. “2–6 words” is our workshop guideline. |
| Normal serial Upload can copy and flash the bundled models automatically when ESP_SR and the selected speech partition are used. | [7][8]. Check generated files and verbose upload; exported app binary alone is not the complete model image. |
| Model area begins at 0xC10000, size 0x3E0000; each app slot is 0x300000, SPIFFS is 0x600000. | [9], inspected local CSV. Menu label is “ESP SR 16M (3MB APP/6MB SPIFFS/3.9MB MODEL)” in [7]. There are two app slots; the deck flash drawing is schematic, not to scale. |
| INMP441 supplies signed 24-bit samples in 32-clock channel slots; L/R low selects left; use 3V3 supply. | [11], pin, electrical and timing sections. Our GPIO choices come from local code, not the datasheet. |
| I²S captures 32-bit words; receive transform keeps upper 16 bits for the recognizer. | [10], API and frozen implementation. This is format conversion, not model training. |
| Spectrogram shows frequency energy over time; MFE uses mel bands; MFCC transforms this information into coefficients. | [14][15]. Neither represents a transcript. These definitions do not establish the exact feature implementation of every ESP-SR model. |
| Training keywords needs varied target, noise and unknown examples; EI's tutorial suggests about ten minutes per class. | [13]; [16] still needs labelled examples for transfer learning. “Hundreds of utterances” describes practical collection scale, not a universal minimum. |
| Keywords can control physical outputs; audio features/deployment/fusion form a useful teaching progression. | [17][18]. Educational precedents, not evidence that this exact ESP32 sketch works. |
| Background rejection and continuous-stream testing matter beyond clean-clip accuracy. | [19]. Our 36 attempts, 5-minute interval and freeze rule are workshop choices, not the paper's exact prescribed protocol. |
| One action per wake; wake/timeout preserve the commanded RGB; callback logs WAKE/TIMEOUT/ACTION. | Local `03_voice_commands.ino`; mode handling context [5]. Runtime correctness still needs the physical gate. |
| `Ready` and the requested start list do not prove that all phrases registered. | Local list prints before `ESP_SR.begin`; [5] logs conversion/update problems and may continue. Verify the full log and exercise each phrase. |
| False wake differs from unwanted action; event counts include commands requesting the current colour. | Definitions and local logging/policy. These are explicitly chosen evaluation measures. |

## Local inputs and evidence limits

- Read the supplied brief, agreed plan in `r1-run.log`, Day 3 `trainer-guide.md`, `worksheets.md`, `sources.md`, Day 4 `index.html`, all three current `.ino` files, the screenshot contact sheet and selected full-size slides, and the old `2026-12-05-sound-ai-troubleshooting.md`.
- Installed core root inspected: `C:/Users/dyiaa/AppData/Local/Arduino15/packages/esp32/hardware/esp32/3.3.8/`. The [12] installed header is under `.../esp32s3-libs/3.3.8/include/espressif__esp-sr/include/esp32s3/esp_mn_iface.h`.
- **Supplied compile evidence:** all three sketches compiled on core 3.3.8; voice sketch app size 1,435,710 bytes with ESP SR 16M. No fresh firmware compilation, physical microphone measurement, upload, cold boot or recognition trial is claimed in this writing task.
- The old log's one-voice phone-clip results and floating-wire faults are historical local observations. They are not new measurements, not a class result and not a benchmark of the current ESP-SR build.
- The guide's release targets, 30 cm condition, 5-second missed-wake observation window, 36 first attempts, trap counts, minute-145 freeze and 180-minute schedule are workshop protocol choices. A third speaker is unused in local tuning; their membership in original model training is unknown.
- Offline inference does not require Wi-Fi, a phone or a laptop. USB is used during class for deployment and event recording. Wake recognition is not speaker authentication.

# Day 5 — sources (accessed 2026-12-13)

| # | Source | Used for (claim → slide) |
|---|---|---|
| [1] | Edge Impulse — Transfer learning (images). https://docs.edgeimpulse.com/studio/projects/learning-blocks/blocks/transfer-learning-images | MobileNetV1 96×96 α0.1 as a small RGB/grayscale option; a new final layer trained on our classes → `transfer`, `impulse`, `lab-2b` |
| [2] | Espressif — Arduino-ESP32 USB CDC and DFU. https://docs.espressif.com/projects/arduino-esp32/en/latest/tutorials/cdc_dfu_flash.html | Native USB vs USB-serial bridge; match the CDC setting → trainer preflight |
| [3] | Edge Impulse — Dataset advanced settings. https://docs.edgeimpulse.com/studio/projects/data-acquisition/dataset/advanced-settings | Validation grouping by metadata; filenames alone do not create metadata → `splits` |
| [4] | Edge Impulse — Uploader. https://docs.edgeimpulse.com/studio/projects/data-acquisition/dataset/uploader | Category (Training/Test) chosen at upload; uploads stored in the project → `splits`, `responsible` |
| [5] | Edge Impulse — Run on Arduino. https://docs.edgeimpulse.com/hardware/deployments/run-arduino-2-0 | Arduino library export, quantized (int8) option, static-buffer known-sample check → `export`, `known-sample`, `lab-3` |
| [6] | Edge Impulse — Object detection with centroids (FOMO). https://docs.edgeimpulse.com/tutorials/end-to-end/object-detection-centroids | Centroids on a grid, counting, no object size → `task`, `fomo` |
| [7] | Freenove — FNK0085 Camera Web Server. https://docs.freenove.com/projects/fnk0085/en/latest/fnk0085/codes/C/32_Camera_Web_Server.html | Board camera example, 10 MHz XCLK start value, CameraWebServer fallback → `camera`, `cameraweb` |
| [8] | Espressif — esp32-camera driver. https://github.com/espressif/esp32-camera | JPEG capture, frame buffer in PSRAM, conversion to RGB888 → `pixels`, `camera` |
| [9] | Espressif — arduino-esp32 3.3.8 camera_pins.h. https://github.com/espressif/arduino-esp32/blob/3.3.8/libraries/ESP32/examples/Camera/CameraWebServer/camera_pins.h | S3-EYE pin map used by the Freenove board → `camera`, `pins` |
| [10] | Chrome for Developers — Web Serial. https://developer.chrome.com/docs/capabilities/serial | User-chosen port, streams, closing the port before upload → `lab-1`, collector |
| [11] | Edge Impulse — Impulse design, Images: resize modes. https://docs.edgeimpulse.com/studio/projects/impulse-design | Fit shortest axis vs Squash → `crop`, `impulse`, `match` |
| [12] | Edge Impulse — signal from an RGB565 frame buffer (example). https://github.com/edgeimpulse/example-signal-from-rgb565-frame-buffer | One packed 0xRRGGBB value per pixel (9,216 for 96×96) → `known-sample`, `match` |
| [13] | Stanford CS231n — Understanding CNNs. https://cs231n.github.io/understanding-cnn/ | Layers learn edges → shapes → parts (simplified) → `transfer` |
| [14] | Harvard TinyML (CRESTLEX). https://tinyml.seas.harvard.edu/CRESTLEX3/ | Responsible data collection; benchmark for course structure → `responsible` |
| [15] | ALQ-AI — EmotionCam project notes (internal, 2026). | MobileNetV2 α0.50, 128×128 RGB, SD → PSRAM, ~3 s per picture → `emotioncam` |
| [16] | Coursera / Edge Impulse — Computer Vision with Embedded ML. https://www.coursera.org/learn/computer-vision-with-embedded-machine-learning | Benchmark: collect → train → deploy → test sequence for image classification. That course is much wider; today is one guided classification pipeline, and detection (FOMO) is only a demo |

## Code sources
- `01_camera_capture`, `02_camera_classify`, `collector.html`, `camera_setup.h`, `known_sample.h`: written for this course. Note: `ei_dsp_blocks` is a pointer in current Edge Impulse exports, so the block count uses `ei_dsp_blocks_size`.
- Verified: `01_camera_capture` compiles on core 3.3.8 (370,385 bytes); the collector passed a fake-serial protocol test (10 frames counted, corrupted CRC rejected, ZIP + manifest valid).
- Not verified without hardware: real camera colours/orientation, transfer speed, model accuracy, timing.

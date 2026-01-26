#pragma once

#define APP_TITLE "ESP32CAM-RTSP"
#define APP_VERSION "1.0"

#define WIFI_SSID "Cam Config2"
#define WIFI_PASSWORD "password"
#define CONFIG_VERSION "1.7"

#define OTA_PASSWORD "ESP32CAM-RTSP"

#define RTSP_PORT 554

#define DEFAULT_FRAME_DURATION 200
#define DEFAULT_FRAME_SIZE "VGA (640x480)"
#define DEFAULT_JPEG_QUALITY (psramFound() ? 12 : 14)

#define DEFAULT_BRIGHTNESS 0
#define DEFAULT_CONTRAST 0
#define DEFAULT_SATURATION 0
#define DEFAULT_EFFECT "Normal"
#define DEFAULT_WHITE_BALANCE true
#define DEFAULT_WHITE_BALANCE_GAIN true
#define DEFAULT_WHITE_BALANCE_MODE "Auto"
#define DEFAULT_EXPOSURE_CONTROL true
#define DEFAULT_AEC2 true
#define DEFAULT_AE_LEVEL 0
#define DEFAULT_AEC_VALUE 300
#define DEFAULT_GAIN_CONTROL true
#define DEFAULT_AGC_GAIN 0
#define DEFAULT_GAIN_CEILING "2X"
#define DEFAULT_BPC false
#define DEFAULT_WPC true
#define DEFAULT_RAW_GAMMA true
#define DEFAULT_LENC true
#define DEFAULT_HORIZONTAL_MIRROR false
#define DEFAULT_VERTICAL_MIRROR false
#define DEFAULT_DCW true
#define DEFAULT_COLORBAR false

#define DEFAULT_LED_INTENSITY 0

// Auto reboot interval in seconds (default: 1 hour)
#ifndef AUTO_REBOOT_SECONDS
#define AUTO_REBOOT_SECONDS 3600
#endif

// SD recording configuration
#ifndef SD_RECORDING_ENABLED
#define SD_RECORDING_ENABLED true
#endif

// Timelapse photo interval (seconds)
#ifndef TIMELAPSE_SECONDS
#define TIMELAPSE_SECONDS 30
#endif

// Video chunk duration (seconds)
#ifndef VIDEO_CHUNK_SECONDS
#define VIDEO_CHUNK_SECONDS 900
#endif

// Interval between recorded video frames (milliseconds)
#ifndef RECORD_FRAME_INTERVAL_MS
#define RECORD_FRAME_INTERVAL_MS 1000
#endif

// Minimum free space percent to keep on SD; if below, delete oldest files
#ifndef SD_MAX_STORAGE_MB
#define SD_MAX_STORAGE_MB 512
#endif

// Base folder on SD card for storage
#ifndef SD_BASE_DIR
#define SD_BASE_DIR "/espcam_rtsp"
#endif
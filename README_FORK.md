# ESP32-CAM RTSP with SD Card Recording

A fork of [esp32cam-rtsp](https://github.com/rzeldent/esp32cam-rtsp) with enhanced SD card recording capabilities and NTP time synchronization.

> **⚠️ BETA TESTING**  
> This fork is currently in beta testing. Features are functional but may require fine-tuning for your specific use case. Feedback and issue reports are welcome!

## About This Fork

This project extends the excellent work by [rzeldent](https://github.com/rzeldent) to add persistent timelapse photography to SD card storage with proper timestamps. All credit for the core RTSP streaming functionality goes to the original author.

## Features

All features from the original project, plus:

### SD Card Recording
- **Automatic timelapse photography** - Captures JPEG images at configurable intervals (default: 30 seconds)
- **UTC timestamp filenames** - Images are named with `YYYYMMDD_HHMMSS.jpg` format when connected to WiFi
- **NTP time synchronization** - Automatically syncs clock when connected to internet
- **Automatic storage management** - Deletes oldest images when storage limit is reached
- **Web interface monitoring** - View SD card status, storage usage, and last capture time

### System Stability
- **Automatic hourly reboot** - Device reboots every hour to prevent memory leaks and maintain stability (configurable)
- **Configurable reboot interval** - Adjust `AUTO_REBOOT_SECONDS` in settings (default: 3600 = 1 hour)
- **Graceful restart handling** - Manual restart via web interface `/restart` endpoint

### Configuration
- Configurable photo interval (default: 30 seconds)
- Configurable maximum storage limit (default: 512 MB)
- Configurable auto-reboot interval (default: 1 hour)
- Enable/disable recording via web interface
- All settings persist through reboots

## Hardware Requirements

- ESP32-CAM board (AI Thinker or compatible)
- MicroSD card (FAT32 formatted, 32GB or smaller recommended)
- USB-to-serial adapter for programming

## Installation

### PlatformIO
```bash
git clone <this-repo-url>
cd espcam-rtsp2
pio run -t upload
pio device monitor
```

## Connecting to the Camera

### First Boot - Access Point Mode

On first boot, the device creates a WiFi access point:

**WiFi Network:** `Cam Config2`  
**Password:** `password`  
**Web Interface:** http://192.168.4.1

Steps:
1. Connect your phone/computer to the WiFi network `Cam Config2` using password `password`
2. Open a browser and navigate to http://192.168.4.1
3. Configure your WiFi credentials (SSID and password)
4. Save configuration - device will reboot and connect to your WiFi
5. Device will sync time via NTP when connected to internet

### After WiFi Configuration

Once connected to your WiFi network:
- Find the device IP from your router's DHCP list or serial monitor
- Access web interface at `http://<device-ip>`
- RTSP stream available at `rtsp://<device-ip>:554/mjpeg/1`

## SD Card Setup

1. Format microSD card as FAT32
2. Insert into ESP32-CAM before powering on
3. Device creates `/espcam_rtsp/photos/` directory structure
4. Photos are saved automatically to `/espcam_rtsp/photos/`

## Storage Management

The device automatically manages storage:
- Monitors total storage usage
- Deletes oldest photos when limit is reached
- Configurable maximum storage (default: 512 MB)
- View current usage in web interface

## Web Interface

Access via device IP address to view:
- Live camera stream
- Camera settings
- SD card status and storage usage
- Last photo capture time
- System information
- RTSP connection status

## RTSP Streaming

Stream URL: `rtsp://<device-ip>:554/mjpeg/1`

Compatible with:
- VLC Media Player
- ffmpeg
- Home Assistant
- Blue Iris
- Most RTSP-compatible clients

## Timestamps

- **With Internet**: Files named with UTC timestamps (e.g., `20260126_142530.jpg`)
- **Without Internet**: Files named with millisecond counters as fallback
- Time synced automatically after WiFi connection

## Configuration Options

Adjust in `include/settings.h`:
- `TIMELAPSE_SECONDS` - Photo capture interval (default: 30)
- `SD_MAX_STORAGE_MB` - Maximum storage before rotation (default: 512)
- `SD_RECORDING_ENABLED` - Enable/disable at compile time (default: true)
- `SD_BASE_DIR` - Base directory on SD card (default: "/espcam_rtsp")
- `AUTO_REBOOT_SECONDS` - Automatic reboot interval (default: 3600 = 1 hour)
- `WIFI_SSID` - Default AP name (default: "Cam Config2")
- `WIFI_PASSWORD` - Default AP password (default: "password")

## Troubleshooting

**SD card not detected:**
- Ensure card is FAT32 formatted
- Try 32GB or smaller capacity
- Check serial logs for error 0x102 (card initialization failure)
- Verify card is fully inserted

**No timestamps:**
- Check if device is connected to WiFi (not AP mode)
- Verify internet connectivity for NTP access
- Wait up to 10 seconds after WiFi connection for time sync

**Storage fills up:**
- Increase `SD_MAX_STORAGE_MB` value
- Reduce `TIMELAPSE_SECONDS` to capture less frequently
- Manually clear old photos via SD card reader

**Device seems unresponsive:**
- Wait for automatic hourly reboot
- Manually restart via web interface: `http://<device-ip>/restart`
- Power cycle the device if web interface is inaccessible
- Adjust `AUTO_REBOOT_SECONDS` for more/less frequent reboots

**RTSP connection shows wrong count:**
- Fixed in this fork - only counts actually connected clients
- Disconnected clients are properly removed from count

## Beta Testing Notes

This fork is actively being tested and improved. Known areas of focus:
- Long-term stability testing with SD card writes
- NTP sync reliability across different networks
- Storage management efficiency
- Reboot interval optimization

If you encounter issues, please check serial monitor output (`pio device monitor`) for detailed logs.

## Credits

- **Original Project**: [esp32cam-rtsp](https://github.com/rzeldent/esp32cam-rtsp) by [rzeldent](https://github.com/rzeldent)
- **Fork Enhancements**: 
  - SD card recording with timestamp filenames
  - NTP time synchronization
  - Automatic storage management
  - Hourly auto-reboot for stability
  - Improved RTSP client counting
  - Enhanced logging and diagnostics

## Contributing

This is a public beta - feedback and contributions are welcome! 
- Report issues on GitHub
- Test with different SD card types/sizes
- Share configuration tweaks that work well
- Suggest features or improvements

## License

This project maintains the same license as the original esp32cam-rtsp project.

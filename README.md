# ESP32-S3 N16R8 Buildroot Linux (ST7735 128x160 Display)

Custom Buildroot Linux 6.11 (Xtensa NOMMU FDPIC + XIP) port for **ESP32-S3 N16R8** (16MB Flash, 8MB Octal PSRAM) wired to an **ST7735S 128x160 SPI TFT display** matching the `esplama` hardware pinout, built via GitHub Actions.

## Hardware Pinout (`esplama`)

### ST7735S 128x160 BlackTab SPI Display (`spi2` + `fb_st7735r`, 160x128 landscape)
| Display Pin | ESP32-S3 GPIO | Notes |
|---|---|---|
| CS | GPIO 4 | `FSPICS0` |
| RST / RES | GPIO 5 | Active-low hardware reset |
| DC / A0 | GPIO 6 | Data/Command select |
| SDA / MOSI | GPIO 7 | `FSPID` (20 MHz) |
| SCL / SCK | GPIO 15 | `FSPICLK` |
| BL / LED | GPIO 16 | Backlight control |

### Optional Rotary Encoder (`esplama`)
| Encoder Pin | ESP32-S3 GPIO | Linux Device |
|---|---|---|
| GND | GPIO 3 | `gpio-hog` output low |
| VCC | GPIO 46 | `gpio-hog` output high |
| SW | GPIO 9 | `gpio-keys` (`KEY_ENTER`) |
| DT | GPIO 10 | `rotary-encoder` (`REL_WHEEL`) |
| CLK | GPIO 11 | `rotary-encoder` (`REL_WHEEL`) |

### Consoles
- **UART0**: `ttyS0` (GPIO 43 TX, GPIO 44 RX, 115200 8N1)
- **Native USB-Serial-JTAG**: `ttyACM0` (GPIO 19 D-, GPIO 20 D+, 115200 8N1)
- **ST7735 Framebuffer Console**: `tty0` / `tty1` (`/dev/fb0`, `MINI4x6` 40x21 text console + Tux logo)

Default `root` password: `esp32`

## Enabled Kernel Features
- Core & POSIX: `PREEMPT`, `HIGH_RES_TIMERS`, `EPOLL`, `SIGNALFD`, `TIMERFD`, `EVENTFD`, `FHANDLE`, `SYSVIPC`, `POSIX_MQUEUE`, `MODULES`, `BINFMT_ELF_FDPIC`
- Introspection & Debug: `KALLSYMS_ALL`, `IKCONFIG_PROC` (`/proc/config.gz`), `DEBUG_FS`, `MAGIC_SYSRQ`, `STACKTRACE`, `PERF_EVENTS`, `PRINTK_TIME`, `SYMBOLIC_ERRNAME`
- Graphics & Consoles: `FB`, `FB_TFT_ST7735R`, `FRAMEBUFFER_CONSOLE`, `FRAMEBUFFER_CONSOLE_ROTATION`, `FONT_MINI_4x6`, `FONT_6x8`, `FONT_6x10`, `FONT_8x8`, `LOGO_LINUX_CLUT224`, `SERIAL_ESP32`, `SERIAL_ESP32_ACM`
- Buses & Peripherals: `SPI_ESP32`, `SPI_SPIDEV`, `I2C_CHARDEV`, `I2C_GPIO`, `GPIO_ESP32`, `GPIO_CDEV`, `GPIO_SYSFS`, `INPUT_EVDEV`, `KEYBOARD_GPIO`, `INPUT_GPIO_ROTARY_ENCODER`, `MMC_SPI`, `USB_DWC2`, `HW_RANDOM_ESP32`
- Networking & Filesystems: `ESP32_WIFI`, `CFG80211`, `NF_TABLES`, `TUN`, `VETH`, `BRIDGE`, `IPV6`, `CRAMFS`, `SQUASHFS`, `JFFS2`, `EXT4`, `EXFAT`, `VFAT`, `OVERLAY_FS`, `FUSE_FS`, `NFS_V4`

## 16MB Flash Partition Layout
| Partition | Offset | Size | Contents |
|---|---|---|---|
| `nvs` | `0x00a000` | 20 KB | NVS |
| `phy_init` | `0x00f000` | 4 KB | PHY init |
| `factory` | `0x010000` | 640 KB | `network_adapter.bin` (IPC Wi-Fi/Flash/Linux loader) |
| `etc` | `0x0b0000` | 448 KB | `etc.jffs2` (writable `/etc`, includes `/etc/cmdline`) |
| `linux` | `0x120000` | 4.875 MB | `xipImage` (XIP kernel + built-in DTB) |
| `rootfs` | `0x600000` | 9.9375 MB | `rootfs.cramfs` (XIP read-only root filesystem) |

## Flashing
Using the release zip (`esp32s3-n16r8-lama-linux.zip`):
```bash
./flash.sh /dev/ttyACM0 921600
```
Or flash the single merged image:
```bash
esptool.py --chip esp32s3 -p /dev/ttyACM0 -b 921600 write_flash 0x0 esp32s3-n16r8-lama-merged.bin
```

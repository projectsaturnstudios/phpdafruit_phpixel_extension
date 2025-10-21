# phpixel - PHP extension for NeoPixel (WS281x) via SPI

`phpixel` is a PHP 8 extension that controls WS281x/NeoPixel LEDs over SPI on embedded Linux devices (Raspberry Pi 5, Jetson Orin, etc.). It wraps a clean, object-oriented API modeled after Adafruit_NeoPixel while using SPI for reliable hardware-timed signaling.

## Features
- SPI-based WS281x LED control (hardware-timed, jitter-free)
- Object-oriented PHP API (`NeoPixel` class)
- RGB and RGBW support, color order via `updateType()`
- Multi-device: multiple independent strips/fans at once
- Brightness control applied on transmit (`show()`)
- Safe error handling using `MicrocontrollerException`

## Requirements
- PHP 8.3 CLI
- SPI enabled and device nodes present (e.g., `/dev/spidev0.0`, `/dev/spidev1.0`)
- Build tools: `phpize`, `gcc`, `make`

## Build & Install
```bash
phpize
./configure
make
sudo make install
# Enable extension
echo "extension=phpixel.so" | sudo tee /etc/php/8.3/cli/conf.d/20-phpixel.ini
php -m | grep phpixel  # verify
```

## Usage
```php
$strip = new NeoPixel(15, '/dev/spidev0.0', 'GRB');
$strip->begin();
$strip->fill(0x00FF00);  // Green
$strip->show();
```

### API Summary
- `__construct(int $numPixels, string $devicePath, string $type)`
- `begin(): void`
- `updateLength(int $n): void`
- `updateType(string $type): void` (e.g., `RGB`, `GRB`, `GRBW`)
- `setPixelColor(int $n, int $r, int $g, int $b, int $w = 0): void`
- `fill(int $color, int $first = 0, int $count = 0): void` (packed 0xWWRRGGBB)
- `getPixelColor(int $n): int` (packed)
- `setBrightness(int $b): void` (0–255 applied in `show()`)
- `getBrightness(): int`
- `clear(): void`
- `show(): void`
- `getPixelCount(): int`
- `getDevicePath(): string`
- `getPixelType(): string`
- `setDevicePath(string $path): void`

### Examples
See `examples/dual_device_demo.php` for a complete showcase featuring:
- Synchronized color waves across multiple devices
- Smooth brightness fades and breathing effects
- Chase animations with device-to-device "energy transfer"
- Independent brightness control
- Real-world status indicator patterns

## Testing
PHPT tests are included:
```bash
make test
```

## Notes
- Brightness is not baked into pixel data; it’s applied during `show()` to preserve color fidelity.
- For Raspberry Pi 5 SPI1, enable overlay:
  - Add `dtoverlay=spi1-3cs` to `/boot/firmware/config.txt`
  - Use MOSI pin GPIO20 (physical pin 38) for SPI1

## License
MIT

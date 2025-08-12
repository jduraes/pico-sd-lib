# Pico SD Library

A comprehensive library for Raspberry Pi Pico SD card operations via SPI.

## Features

- **SD Card Driver**: Low-level SPI communication with SD cards
- **Partition Analysis**: Support for MBR and GPT partition tables
- **Filesystem Detection**: FAT12/16/32, exFAT, ext2/3/4 recognition
- **Directory Listings**: Unix-style directory output with long filename support
- **Table Formatting**: Professional ASCII table display utilities

## Modules

- `sd_card`: Core SD card SPI driver with robust initialization
- `sd_analyzer`: High-level partition and filesystem analysis
- `partition_display`: User-friendly partition table formatting
- `table_formatter`: Generic ASCII table formatting utilities

## Usage

### As Git Submodule

```bash
git submodule add https://github.com/jduraes/pico-sd-lib.git lib/pico-sd-lib
git submodule update --init --recursive
```

### CMake Integration

```cmake
# Add subdirectory
add_subdirectory(lib/pico-sd-lib)

# Link to your target
target_link_libraries(your_target pico_sd_lib)
```

## GPIO Configuration

Default SPI pins (configurable in sd_card.h):
- MISO: GPIO 16
- MOSI: GPIO 19  
- SCK: GPIO 18
- CS: GPIO 17

## Projects Using This Library

- [SDAnalyst](https://github.com/jduraes/SDAnalyst) - SD card content analyzer
- [sdform](https://github.com/jduraes/sdform) - SD card formatter (in development)

## License

MIT License - see LICENSE file for details.

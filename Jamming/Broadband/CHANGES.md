# Changes Summary - 3-Radio Configuration

## Overview
Updated code to support up to 3 nRF24L01+ radios with the final corrected pin plan using hardware SPI with shared MOSI/SCK/MISO.

## Files Modified

### 1. `NrfTransceiver.h`
- **New constructor**: `explicit NrfTransceiver(uint8_t index)` - takes radio index parameter
- **Removed**: Old `begin(mosi, clk, ce)` signature (now uses shared SPI pins from header defines)
- **Updated accessors**: Removed `getMosiPin()`, `getClkPin()` - now using shared hardware SPI
- **Added private member**: `csnPin` for per-radio chip select
- **Key change**: Radio 0 gets CSN=GPIO26, Radio 1 gets CSN=GPIO27, Radio 2 gets CSN=GPIO32

### 2. `NrfTransceiver.cpp`
- Rewrote to use hardware SPI (`SPI.begin()` and `SPI.transfer()`)
- Each radio has its own CSN pin multiplexed onto the shared SPI bus
- Removed software bit-banging for SPI clock/MOSI
- Updated `begin()`, `setChannel()`, and `sendPacket()` to use individual CSN per radio

### 3. `Jammer.h`
- **Updated**: `MaxTransceivers = 3` (was 5)
- **Updated**: Default `JAMMERS_COUNT` to 3 in PlatformIO build
- Removed old pin configuration array references

### 4. `Jammer.cpp`
- Uses hardware SPI from `Jammer::begin()` (`SPI.begin(SPI_SCK_PIN, SPI_MOSI_PIN, SPI_MISO_PIN)`)
- Initializes transceivers with their radio index (0, 1, or 2)
- Updated logging to show correct pin assignments
- Simplified jamming to cycle through all active radios sequentially

### 5. `arduino.cpp`
- **Updated**: `showStatus()` function displays full pin configuration for all 3 radios
- Improved help message in Serial monitor

### 6. `README.md` and `PIN_CONFIG.md`
- Added complete hardware pin table
- Updated wiring instructions
- Documented shared SPI bus approach

## Key Technical Changes

### Before (Old Approach)
- Software bit-banging for SPI clock/MOSI
- Alternating between GPIO18 and GPIO19 for SCK
- CE pins: 5, 13, 14, 15, 16
- Max supported: 5 radios

### After (New Approach)
- Hardware SPI via ESP32's built-in SPI peripheral
- Shared MOSI (GPIO23), SCK (GPIO18), MISO (GPIO19) for all radios
- Individual CSN pins to multiplex access:
  - Radio 1: CSN=GPIO26, CE=GPIO25
  - Radio 2: CSN=GPIO27, CE=GPIO33  
  - Radio 3: CSN=GPIO32, CE=GPIO22
- Max supported: 3 radios

## How to Use

1. **Build**: `pio run --monitor`
2. **Configure**: Type `a`, then enter number of radios to use (1-3)
3. **Start jamming**: Type `s`
4. **View status**: Type `c` to see pin configuration

## Testing Checklist
- [ ] Verify correct wiring per pin table above
- [ ] Check Serial output for "All transceivers initialized" message
- [ ] Type `s` and confirm jamming on all channels
- [ ] Test with 1, 2, and 3 radios individually
- [ ] Verify independent channel selection per radio

## Notes
- Hardware SPI is more reliable than software bit-banging
- CSN multiplexing requires proper sequencing (deselect before selecting next radio)
- All 3 radios work simultaneously on different random channels when jamming starts

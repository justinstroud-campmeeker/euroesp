# Daisy Patch Submodule TOF Distance-to-CV - Bill of Materials

## Complete Parts List

| Qty | Part | Description | Supplier | Part Number | Price |
|-----|------|-------------|----------|-------------|-------|
| 1 | Daisy Patch Submodule | High-performance Eurorack module processor | Electro-Smith | DAISY-PATCH-SM | $39.00 |
| 1 | VL53L1X TOF Sensor Module | Time-of-Flight distance sensor with I2C | Adafruit | 3967 | $14.95 |
| 4 | Male header pins | For VL53L1X if not pre-soldered | Adafruit | 392 | $0.50 |
| 2 | R1, R2 | 4.7kΩ resistor 1/4W (I2C pull-ups) | Digikey/Mouser | Generic | $0.20 |
| 1 | C1 | 100nF ceramic capacitor (NeoPixel decoupling) | Digikey/Mouser | Generic | $0.10 |
| 1 | WS2812B | NeoPixel LED (through-hole) | Adafruit | 1938 | $1.00 |
| 2 | J2, J3 | 3.5mm mono audio jacks (PJ-301M-12 or equivalent) | Thonk/Mouser | PJ301M-12 | $1.50 |
| 1 | J1 | 10-pin Eurorack power header (2x5 shrouded) | Digikey/Mouser | Generic | $1.00 |
| 1 | - | 16-pin ribbon cable (for Eurorack power) | Digikey/Mouser | Generic | $2.00 |
| 1 | - | Breadboard (830 points) - optional for prototyping | Amazon/Adafruit | Generic | $5.00 |
| 1 | - | Breadboard jumper wire kit | Amazon/Adafruit | Generic | $8.00 |
| 2 | - | 12-pin female headers (for Patch SM) | Adafruit | 2222 | $1.00 |

**Total Cost: ~$75** (excluding optional tools and shipping)

**Savings vs Daisy Seed version: -$8, but MUCH simpler build!**

---

## What You DON'T Need (Built into Patch SM!)

The Daisy Patch Submodule includes these features that required external components in the Seed version:

| Component | Saved Cost | Built into Patch SM |
|-----------|------------|---------------------|
| LM7805 voltage regulator | $0.50 | ✓ ±12V to ±5V and +3.3V regulators |
| TL072 op-amp | $0.60 | ✓ 4x buffered CV outputs (±5V) |
| DIP-8 socket | $0.25 | ✓ (integrated) |
| 10kΩ resistors (R3, R5, R6) | $0.30 | ✓ (voltage scaling built-in) |
| 56kΩ resistor (R4) | $0.10 | ✓ (output buffer) |
| 10kΩ resistors (R7, R8) | $0.20 | ✓ 2x buffered gate inputs |
| 1kΩ resistor (R9) | $0.10 | ✓ (input protection) |
| 100nF capacitor (C1) | $0.10 | ✓ (power filtering) |
| 10µF capacitors (C2, C3) | $0.30 | ✓ (power filtering) |
| 3.3V Zener diode (D1) | $0.15 | ✓ (input protection) |

**Total components saved: 15 parts, ~$2.60 cost, HUGE simplification!**

---

## Optional Parts

| Qty | Part | Description | Purpose | Price |
|-----|------|-------------|---------|-------|
| 1 | Additional 3.5mm jacks | For CV_OUT_2, GATE_IN_2 | Use additional Patch SM I/O | $0.75 |
| 1 | OLED display (128x64) | SSD1306 I2C display | Show distance/settings | $8.00 |
| 1 | Rotary encoder | With push button | Menu navigation | $2.00 |
| 1 | ST-Link V2 | USB debugger for STM32 | Advanced debugging | $25.00 |

---

## Tools Required

- Soldering iron and solder
- Wire strippers
- Small diagonal cutters
- Multimeter (for testing voltages and continuity)
- USB-C cable (for programming Patch SM)
- Computer with Daisy Web Programmer, Arduino IDE, or libDaisy

---

## Assembly Instructions

### Step 1: Power Connections (Simple!)
1. Connect J1 (10-pin Eurorack power header) to breadboard power rails
2. Connect +12V to Patch SM VIN pin
3. Connect -12V to Patch SM VINN pin
4. Connect GND to Patch SM GND and AGND pins
5. **That's it for power!** Patch SM regulates everything internally
6. **Test voltages:** Measure 3V3A pin should be 3.3V when powered

### Step 2: TOF Sensor and I2C
1. Solder 4-pin header to VL53L1X sensor if needed
2. Insert sensor into breadboard
3. Connect sensor VIN to Patch SM 3V3A pin (3.3V output)
4. Connect sensor GND to GND rail
5. Connect I2C pull-up resistors:
   - R1 (4.7kΩ) from 3V3A to sensor SCL line
   - R2 (4.7kΩ) from 3V3A to sensor SDA line
6. Connect sensor SCL to Patch SM B8 (I2C SCL)
7. Connect sensor SDA to Patch SM B9 (I2C SDA)

### Step 3: CV Output (Built-in!)
1. Connect Patch SM CV_OUT_1 pin directly to J2 tip (CV output jack)
2. Connect J2 sleeve to GND
3. **No op-amp needed!** Patch SM has buffered ±5V CV outputs
4. Optional: Connect CV_OUT_2 to second jack for additional CV channel

### Step 4: Gate Input (Built-in!)
1. Connect Patch SM GATE_IN_1 pin directly to J3 tip (gate input jack)
2. Connect J3 sleeve to GND
3. **No voltage divider needed!** Patch SM has buffered Eurorack-compatible gate inputs
4. Optional: Use GATE_IN_2 for second gate input

### Step 5: NeoPixel LED
1. Connect WS2812B NeoPixel:
   - VCC to Patch SM 3V3A pin
   - DIN to Patch SM B5 (or any available GPIO)
   - GND to GND rail
2. Add C1 (100nF) capacitor across NeoPixel VCC and GND (close to LED)

### Step 6: Final Checks
1. Double-check all power connections
2. Verify no shorts between power rails
3. Connect Eurorack power cable (red stripe = -12V side)
4. Power on and verify Patch SM LED indicator lights

---

## Software Installation

### Option 1: Daisy Web Programmer (Easiest - Recommended!)

1. Go to https://electro-smith.github.io/Programmer/
2. Connect Patch SM to computer via USB-C
3. Upload pre-compiled .bin files directly
4. No software installation required!

### Option 2: Arduino IDE (DaisyDuino)

1. Install Arduino IDE from https://www.arduino.cc/en/software
2. Add Daisy board support:
   - Download DaisyDuino from https://github.com/electro-smith/DaisyDuino
   - Follow installation instructions in repository README
3. Select board: Tools → Board → Daisy Patch SM
4. Install required libraries:
   - "Adafruit_VL53L1X" by Adafruit
   - "Adafruit NeoPixel" by Adafruit (or use built-in LED control)

### Option 3: libDaisy (C++ - Most Powerful)

1. Install prerequisites:
   - ARM GCC toolchain
   - Make (Linux/Mac) or MinGW (Windows)
   - Git
2. Clone libDaisy:
   ```bash
   git clone https://github.com/electro-smith/libDaisy.git
   cd libDaisy
   make
   ```
3. Use DaisyExamples as starting point

---

## Code Example (Arduino/DaisyDuino)

```cpp
#include "DaisyDuino.h"
#include <Wire.h>
#include <Adafruit_VL53L1X.h>

DaisyHardware hw;
Adafruit_VL53L1X vl53 = Adafruit_VL53L1X();

// Pin definitions (Patch SM specific)
#define SCL_PIN 8          // B8 - I2C SCL
#define SDA_PIN 9          // B9 - I2C SDA
#define GATE_PIN 7         // B7 - Gate input (alternative GPIO)
#define NEOPIXEL_PIN 5     // B5 - NeoPixel data

// Variables
uint16_t distance_mm = 0;
bool last_gate = false;
uint8_t neoR = 0, neoG = 0, neoB = 0;
unsigned long flash_time = 0;
bool is_flashing = false;

void setup() {
  // Initialize Daisy Patch SM hardware
  hw = DAISY.init(DAISY_PATCH_SM, AUDIO_SR_48K);

  Serial.begin(115200);
  delay(1000);

  // Initialize I2C
  Wire.begin();

  // Initialize TOF sensor
  if (!vl53.begin(0x29, &Wire)) {
    Serial.println("Failed to find VL53L1X sensor!");
    while (1) delay(10);
  }

  // Configure sensor
  vl53.setTimingBudget(50);  // 50ms
  vl53.startRanging();

  Serial.println("Daisy Patch SM TOF Module Ready!");
}

void loop() {
  // Read gate input from built-in gate input
  // Patch SM GATE_IN_1 is already buffered and processed
  bool gate_state = hw.gate_in_1.State();

  // Detect rising edge
  if (gate_state && !last_gate) {
    // Take TOF measurement
    if (vl53.dataReady()) {
      distance_mm = vl53.distance();

      if (distance_mm == -1 || distance_mm > 4000) {
        distance_mm = 4000;
      }

      // Update CV output using built-in CV output
      // Patch SM CV outputs are ±5V, 12-bit resolution
      // Map 0-4000mm to 0-4095 (0 to +5V output)
      uint16_t cv_value = map(distance_mm, 0, 4000, 0, 4095);
      hw.WriteCvOut(CV_OUT_1, cv_value);

      // Flash red on gate trigger
      neoR = 255; neoG = 0; neoB = 0;
      updateNeoPixel();
      flash_time = millis();
      is_flashing = true;

      Serial.print("Distance: ");
      Serial.print(distance_mm);
      Serial.print("mm, CV: ");
      Serial.println(cv_value);

      vl53.clearInterrupt();
    }
  }

  last_gate = gate_state;

  // Update NeoPixel color based on distance
  if (!is_flashing || (millis() - flash_time > 100)) {
    is_flashing = false;
    float ratio = (float)distance_mm / 4000.0;
    neoG = 255 * (1.0 - ratio);
    neoB = 255 * ratio;
    neoR = 0;
    updateNeoPixel();
  }

  delay(10);
}

void updateNeoPixel() {
  // Use Patch SM's built-in LED control or external NeoPixel
  // For external NeoPixel on B5, use standard NeoPixel library
  // or bit-bang WS2812B protocol
}
```

---

## Code Example (libDaisy C++)

```cpp
#include "daisy_patch_sm.h"
#include "daisysp.h"

using namespace daisy;
using namespace patch_sm;

DaisyPatchSM hw;

// TOF sensor variables
uint16_t distance_mm = 0;
bool last_gate = false;

// Mock VL53L1X reading (implement with I2C)
uint16_t readVL53L1X() {
    // TODO: Implement I2C communication
    return 1000;  // Placeholder
}

void setup() {
    // Initialize Patch SM hardware
    hw.Init();

    // Configure gate input (already buffered!)
    // hw.gate_in_1 is ready to use

    // Configure CV output (already buffered!)
    // hw.WriteCvOut() is ready to use

    // Initialize I2C for VL53L1X
    I2CHandle i2c;
    I2CHandle::Config i2c_config;
    i2c_config.periph = I2CHandle::Config::Peripheral::I2C_1;
    i2c_config.speed = I2CHandle::Config::Speed::I2C_400KHZ;
    i2c_config.pin_config.scl = hw.B8;  // SCL on B8
    i2c_config.pin_config.sda = hw.B9;  // SDA on B9
    i2c.Init(i2c_config);
}

void loop() {
    // Process gate input (built-in buffering!)
    hw.ProcessAnalogControls();
    hw.ProcessDigitalControls();

    bool gate_state = hw.gate_in_1.State();

    // Detect rising edge
    if (gate_state && !last_gate) {
        // Read distance
        distance_mm = readVL53L1X();

        // Update CV output (built-in ±5V buffer!)
        // Map 0-4000mm to 0.0-1.0 (0 to +5V)
        float cv_value = (float)distance_mm / 4000.0f;
        hw.WriteCvOut(CV_OUT_1, cv_value);
    }

    last_gate = gate_state;

    System::Delay(10);
}

int main(void) {
    setup();
    while(1) {
        loop();
    }
}
```

---

## Calibration and Testing

### 1. Power Supply Test
- Connect only Eurorack power to Patch SM
- Measure voltages:
  - VIN should be +12V
  - VINN should be -12V
  - 3V3A should be 3.3V
  - GND should be 0V
- If voltages incorrect, check power cable orientation

### 2. Patch SM Basic Test
- Connect Patch SM to computer via USB-C
- Upload "Blink" or LED test program
- Verify Patch SM responds and LED works

### 3. TOF Sensor Test
- Connect VL53L1X to 3V3A, GND, and I2C pins
- Upload I2C scanner sketch: sensor should appear at 0x29
- Upload VL53L1X example code
- Wave hand in front of sensor to verify readings

### 4. CV Output Test
- **Much simpler than Seed version!**
- Set CV output to minimum: Should output 0V at J2
- Set CV output to maximum: Should output ~+5V at J2
- Patch SM CV outputs are pre-calibrated to ±5V range
- No adjustment needed!

### 5. Gate Input Test
- **Much simpler than Seed version!**
- Apply Eurorack gate (0-5V) to J3
- Verify gate detection in code (use Serial.print)
- Patch SM gate inputs are buffered and Eurorack-compatible
- No voltage divider needed!

### 6. NeoPixel Test
- Upload NeoPixel test sketch
- LED should light in various colors
- Verify green→blue gradient based on distance
- Verify red flash on gate trigger

### 7. Full System Test
- Place objects at known distances
- Trigger gate input
- Verify CV output voltage proportional to distance
- Check NeoPixel color feedback
- Test complete gate→measure→CV workflow

---

## Troubleshooting

### No Power / Patch SM Not Starting
- Check Eurorack power cable orientation (red stripe = -12V)
- Verify ±12V present on VIN/VINN pins
- Check 3V3A pin reads 3.3V
- Verify all GND connections

### VL53L1X Not Detected
- Verify 3V3A output is 3.3V
- Check I2C pull-up resistors (R1, R2) installed
- Run I2C scanner to detect address (0x29)
- Verify SCL to B8, SDA to B9
- Try swapping SCL/SDA if not detected

### CV Output Not Working
- **No calibration needed** - outputs are buffered to ±5V
- Verify CV_OUT_1 connected to jack tip
- Check jack sleeve connected to GND
- Test with multimeter: should read 0-5V
- Check code is calling hw.WriteCvOut() correctly

### Gate Input Not Triggering
- **No voltage divider needed** - inputs are buffered
- Verify GATE_IN_1 connected to jack tip
- Check jack sleeve connected to GND
- Test with 5V input from power rail
- Use Serial.print to debug gate detection

### NeoPixel Not Lighting
- Check 3V3A power to VCC pin
- Verify GND connection
- Test data pin connection to B5
- Check C1 decoupling capacitor installed
- Try simple color set before gradient

### I2C Communication Errors
- Verify pull-ups to 3.3V (not 5V!)
- Try lowering I2C speed to 100kHz
- Check SCL/SDA not swapped
- Use oscilloscope to verify signals

---

## Design Notes

### Why Patch Submodule?

The Daisy Patch Submodule is **specifically designed for Eurorack modules**:

**Built-in Eurorack Features:**
- ±12V power input with integrated regulators
- 4x buffered CV outputs (±5V, 12-bit resolution)
- 2x buffered gate inputs (Eurorack compatible)
- Audio codec (AK4556) with line-level I/O
- Designed for panel-mount integration

**Vs Daisy Seed:**
- **Simpler:** No external power regulation needed
- **Cleaner:** No external op-amps for CV I/O
- **Easier:** Built-in Eurorack-compatible I/O
- **Cost:** Slightly more expensive but saves BOM cost
- **Size:** Same form factor as Seed

**Build Comparison:**

| Feature | Daisy Seed | Patch Submodule |
|---------|------------|-----------------|
| Total parts | ~20 | ~10 |
| External regulators | Yes (LM7805) | No (built-in) |
| CV output circuit | 4 resistors + op-amp | Built-in |
| Gate input circuit | 3 resistors + diode | Built-in |
| Power filtering caps | 3 capacitors | Built-in |
| Complexity | Medium | Low |
| Best for | General MCU projects | Eurorack modules |

### Patch Submodule Specifications

- **MCU**: STM32H750IBK6 ARM Cortex-M7 @ 480MHz
- **RAM**: 64MB SDRAM
- **Flash**: 8MB QSPI
- **Audio Codec**: AK4556 (stereo in/out, 48kHz)
- **CV Outputs**: 4x 12-bit, ±5V buffered
- **CV Inputs**: 2x 16-bit ADC, ±5V range
- **Gate Inputs**: 2x buffered, Eurorack compatible
- **Gate Outputs**: 2x buffered
- **GPIO**: 30+ pins available on headers
- **I2C**: Hardware I2C on B8/B9
- **Power Input**: ±12V Eurorack standard

### Pin Mapping Reference

```
Daisy Patch SM Pinout (relevant pins):
B8  - I2C SCL
B9  - I2C SDA
B7  - GPIO (alternative gate input)
B5  - GPIO (NeoPixel output)
CV_OUT_1 - Buffered CV output 1 (±5V)
CV_OUT_2 - Buffered CV output 2 (±5V)
GATE_IN_1 - Buffered gate input 1
GATE_IN_2 - Buffered gate input 2
AUDIO_OUT_L - Line level audio output
AUDIO_OUT_R - Line level audio output
3V3A - 3.3V analog power output
VIN - +12V power input
VINN - -12V power input
GND/AGND - Ground
```

### CV Output Range

- **Patch SM CV outputs:** ±5V buffered (12-bit = 4096 steps)
- **Voltage per step:** ~2.4mV
- **For 4000mm range:** ~6.1µV per mm
- **Note:** Output is 0 to +5V for positive-only values
- Use full ±5V range by offsetting in software

### Power Consumption

- Daisy Patch SM: ~200mA @ ±12V (typical)
- VL53L1X: ~19mA @ 3.3V (ranging)
- NeoPixel: ~60mA @ 3.3V (full brightness)
- **Total:** ~280mA from ±12V rails (well within Eurorack specs)

### I2C Configuration

- Hardware I2C on B8 (SCL) and B9 (SDA)
- Internal STM32 pull-ups available (may use external for reliability)
- 4.7kΩ external pull-ups recommended for 400kHz operation
- VL53L1X address: 0x29 (default)

---

## Upgrades and Modifications

### Add OLED Display
Show distance, settings, and status:
```cpp
#include <Adafruit_SSD1306.h>
Adafruit_SSD1306 display(128, 64, &Wire);

display.clearDisplay();
display.setTextSize(2);
display.setTextColor(SSD1306_WHITE);
display.setCursor(0, 0);
display.println("DIST:");
display.print(distance_mm);
display.println(" mm");
display.display();
```

### Use All 4 CV Outputs
Create polyphonic or multi-parameter output:
```cpp
hw.WriteCvOut(CV_OUT_1, distance_cv);      // Distance
hw.WriteCvOut(CV_OUT_2, velocity_cv);      // Rate of change
hw.WriteCvOut(CV_OUT_3, threshold_cv);     // Proximity trigger
hw.WriteCvOut(CV_OUT_4, envelope_cv);      // Shaped envelope
```

### Add Audio Output
Generate audio tones based on distance:
```cpp
void AudioCallback(AudioHandle::InputBuffer in,
                   AudioHandle::OutputBuffer out,
                   size_t size) {
    float freq = map(distance_mm, 0, 4000, 100, 2000);
    oscillator.SetFreq(freq);

    for (size_t i = 0; i < size; i++) {
        float sig = oscillator.Process();
        out[0][i] = sig;  // Left
        out[1][i] = sig;  // Right
    }
}
```

### Multiple TOF Sensors
Connect multiple sensors using I2C address reprogramming:
```cpp
vl53_1.setAddress(0x30);
vl53_2.setAddress(0x31);
vl53_3.setAddress(0x32);

// Use each sensor for different CV channel
hw.WriteCvOut(CV_OUT_1, sensor1_cv);
hw.WriteCvOut(CV_OUT_2, sensor2_cv);
hw.WriteCvOut(CV_OUT_3, sensor3_cv);
```

### Gate Output
Use Patch SM gate outputs to trigger other modules:
```cpp
// Trigger gate output when distance crosses threshold
if (distance_mm < 500) {
    hw.gate_out_1.Write(true);  // Gate high
} else {
    hw.gate_out_1.Write(false); // Gate low
}
```

### USB MIDI
Send distance as MIDI CC:
```cpp
hw.midi.SendControlChange(1, cv_value, 0);
```

---

## Safety Warnings

⚠️ **Eurorack Power:**
- Double-check power cable orientation (red stripe = -12V)
- Patch SM expects ±12V input on VIN/VINN pins
- Never reverse power polarity
- Use keyed 10-pin connector

⚠️ **Voltage Levels:**
- Patch SM is 3.3V logic internally
- CV/Gate I/O is buffered and protected
- Still avoid applying excessive voltage (>±10V) to any pins

⚠️ **ESD Protection:**
- Handle modules with care
- Touch grounded surface before handling
- Use anti-static bags for storage

---

## Additional Resources

- **Patch Submodule Datasheet**: https://www.electro-smith.com/daisy/patch-sm
- **Daisy Wiki**: https://github.com/electro-smith/DaisyWiki/wiki
- **Patch SM Examples**: https://github.com/electro-smith/DaisyExamples/tree/master/patch_sm
- **Daisy Forum**: https://forum.electro-smith.com/
- **VL53L1X Datasheet**: https://www.st.com/resource/en/datasheet/vl53l1x.pdf

---

## Version History

- **v1.0** - Initial Daisy Patch Submodule design
- Much simpler than Daisy Seed version!
- Based on Daisy Seed TOF v1.0

---

**This is the recommended version for Eurorack builds!** Patch Submodule makes everything much simpler.
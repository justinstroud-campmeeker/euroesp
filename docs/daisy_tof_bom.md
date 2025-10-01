# Daisy Seed TOF Distance-to-CV Module - Bill of Materials

## Complete Parts List

| Qty | Part | Description | Supplier | Part Number | Price |
|-----|------|-------------|----------|-------------|-------|
| 1 | Daisy Seed | High-performance audio/CV microcontroller (STM32H750) | Electro-Smith/Mouser | DAISY-SEED | $29.00 |
| 1 | VL53L1X TOF Sensor Module | Time-of-Flight distance sensor with I2C | Adafruit | 3967 | $14.95 |
| 4 | Male header pins | For VL53L1X if not pre-soldered | Adafruit | 392 | $0.50 |
| 1 | LM7805 | 5V voltage regulator (TO-220 package) | Digikey/Mouser | LM7805CT | $0.50 |
| 1 | TL072 | Dual op-amp (DIP-8 package) | Digikey/Mouser | TL072CP | $0.60 |
| 1 | WS2812B | NeoPixel LED (through-hole) | Adafruit | 1938 | $1.00 |
| 2 | R1, R2 | 4.7kΩ resistor 1/4W (I2C pull-ups) | Digikey/Mouser | Generic | $0.20 |
| 1 | R3 | 10kΩ resistor 1/4W | Digikey/Mouser | Generic | $0.10 |
| 1 | R4 | 56kΩ resistor 1/4W | Digikey/Mouser | Generic | $0.10 |
| 2 | R5, R6 | 10kΩ resistor 1/4W | Digikey/Mouser | Generic | $0.20 |
| 2 | R7, R8 | 10kΩ resistor 1/4W (gate input divider) | Digikey/Mouser | Generic | $0.20 |
| 1 | R9 | 1kΩ resistor 1/4W (protection) | Digikey/Mouser | Generic | $0.10 |
| 1 | C1 | 100nF ceramic capacitor | Digikey/Mouser | Generic | $0.10 |
| 2 | C2, C3 | 10µF electrolytic capacitor 25V | Digikey/Mouser | Generic | $0.30 |
| 1 | C4 | 100nF ceramic capacitor (NeoPixel decoupling) | Digikey/Mouser | Generic | $0.10 |
| 1 | D1 | 3.3V Zener diode (optional protection) | Digikey/Mouser | 1N4728A | $0.15 |
| 2 | J2, J3 | 3.5mm mono audio jacks (PJ-301M-12 or equivalent) | Thonk/Mouser | PJ301M-12 | $1.50 |
| 1 | J1 | 10-pin Eurorack power header (2x5 shrouded) | Digikey/Mouser | Generic | $1.00 |
| 1 | - | 16-pin ribbon cable (for Eurorack power) | Digikey/Mouser | Generic | $2.00 |
| 1 | - | Full-size breadboard (830 points) | Amazon/Adafruit | Generic | $5.00 |
| 1 | - | Breadboard jumper wire kit | Amazon/Adafruit | Generic | $8.00 |
| 2 | - | 20-pin female headers (for Daisy Seed) | Adafruit | 2222 | $1.00 |

**Total Cost: ~$67** (excluding optional tools and shipping)

---

## Optional Parts

| Qty | Part | Description | Purpose | Price |
|-----|------|-------------|---------|-------|
| 1 | DIP-8 IC Socket | Socket for TL072 | Allows IC replacement without desoldering | $0.25 |
| 1 | Heatsink TO-220 | Small heatsink for LM7805 | If regulator runs hot under load | $0.50 |
| 1 | Daisy Patch.Init() Kit | Breakout board with pots/jacks | Easier breadboard prototyping | $49.00 |
| 1 | ST-Link V2 | USB debugger for STM32 | Advanced debugging (not required) | $25.00 |

---

## Tools Required

- Soldering iron and solder
- Wire strippers
- Small diagonal cutters
- Multimeter (for testing voltages and continuity)
- USB-C or Micro-USB cable (for programming Daisy - check your model)
- Computer with Daisy Web Programmer, Arduino IDE, or libDaisy

---

## Assembly Instructions

### Step 1: Power Supply Section
1. Insert LM7805 voltage regulator into breadboard (pins straddling center channel)
2. Connect C1 (100nF) between LM7805 input and GND
3. Connect C2 (10µF, observe polarity) between LM7805 input and GND
4. Connect C3 (10µF, observe polarity) between LM7805 output and GND
5. Connect LM7805 input to +12V from Eurorack power connector (J1)
6. Connect LM7805 GND to breadboard GND rail
7. Connect LM7805 output (+5V) to breadboard +5V rail
8. **Test voltages before proceeding:** +5V rail should measure 5.0-5.2V

### Step 2: Daisy Seed Setup
1. Solder 20-pin female headers to Daisy Seed if not pre-installed
2. Insert Daisy Seed into breadboard with USB port accessible
3. **Important:** Connect Daisy VIN pin to +5V rail (NOT +12V!)
   - Daisy VIN accepts 4.5-17V but 5V is optimal
   - Daisy generates its own regulated 3.3V internally
4. Connect Daisy AGND and DGND pins to breadboard GND rail
5. **Test before proceeding:** Power on and check Daisy LED

### Step 3: TOF Sensor and I2C
1. Solder 4-pin header to VL53L1X sensor if needed
2. Insert sensor into breadboard
3. Connect sensor VIN to Daisy 3V3_A pin (analog 3.3V output)
4. Connect sensor GND to GND rail
5. Connect I2C pull-up resistors:
   - R1 (4.7kΩ) from 3V3_A to sensor SCL line
   - R2 (4.7kΩ) from 3V3_A to sensor SDA line
6. Connect sensor SCL to Daisy D11 (I2C SCL)
7. Connect sensor SDA to Daisy D12 (I2C SDA)

### Step 4: CV Output Circuit
1. Insert TL072 IC into breadboard (or into DIP-8 socket first)
   - Pin 1 orientation: notch at top, pin 1 bottom-left
2. Connect TL072 power:
   - Pin 4 to -12V from Eurorack connector
   - Pin 8 to +12V from Eurorack connector
3. Connect R3 (10kΩ) between Daisy D22 (DAC output) and TL072 pin 2 (inverting input)
4. Connect R4 (56kΩ) feedback resistor between TL072 pin 1 (output) and pin 2 (inverting input)
5. Build voltage divider for offset:
   - R5 (10kΩ) from +12V to TL072 pin 3 (non-inverting input)
   - R6 (10kΩ) from TL072 pin 3 to -12V
6. Connect TL072 pin 1 (output) to J2 tip (CV output jack)
7. Connect J2 sleeve to GND

### Step 5: Gate Input Circuit
1. Connect J3 tip (gate input jack) to R7 (10kΩ)
2. Connect R7 to junction of R8 (10kΩ to GND) - this creates voltage divider
3. Connect junction to R9 (1kΩ series protection resistor)
4. Connect R9 to Daisy D27 (gate input GPIO)
5. Optional: Add D1 (3.3V Zener diode) from D27 to GND for extra protection
6. Connect J3 sleeve to GND

### Step 6: NeoPixel LED
1. Connect WS2812B NeoPixel:
   - VCC to +5V rail
   - DIN to Daisy D15 (or any available GPIO)
   - GND to breadboard GND rail
2. Add C4 (100nF) capacitor across NeoPixel VCC and GND (close to LED)

### Step 7: Eurorack Power Connection
1. Connect 10-pin Eurorack power header (J1) with correct orientation:
   - Red stripe = -12V side
   - Pin layout (keyed shroud):
     ```
     -12V  GND
     GND   +5V (not used)
     GND   +5V (not used)
     GND   NC
     GND   +12V
     ```
2. Route power connections carefully with appropriate wire gauge (22-24 AWG recommended)

---

## Software Installation

### Option 1: Daisy Web Programmer (Easiest)

1. Go to https://electro-smith.github.io/Programmer/
2. Connect Daisy to computer via USB
3. Upload pre-compiled .bin files directly to Daisy
4. No software installation required!

### Option 2: Arduino IDE

1. Install Arduino IDE from https://www.arduino.cc/en/software
2. Add Daisy board support:
   - Download Daisy Arduino core from https://github.com/electro-smith/DaisyDuino
   - Follow installation instructions in repository README
3. Select board: Tools → Board → Daisy Seed
4. Install required libraries via Tools → Manage Libraries:
   - "Adafruit_VL53L1X" by Adafruit
   - "Adafruit NeoPixel" by Adafruit

### Option 3: libDaisy (Advanced)

1. Install prerequisites:
   - ARM GCC toolchain: https://developer.arm.com/downloads/-/gnu-rm
   - Make (Linux/Mac) or MinGW (Windows)
   - Git
2. Clone libDaisy repository:
   ```bash
   git clone https://github.com/electro-smith/libDaisy.git
   cd libDaisy
   make
   ```
3. Clone DaisyExamples:
   ```bash
   git clone https://github.com/electro-smith/DaisyExamples.git
   ```
4. Build and flash examples using `make program-dfu`

---

## Code Example (Arduino/DaisyDuino)

```cpp
#include "DaisyDuino.h"
#include <Wire.h>
#include <Adafruit_VL53L1X.h>

// Pin definitions
#define DAC_PIN 22        // Daisy D22 (DAC output)
#define GATE_PIN 27       // Daisy D27 (gate input)
#define NEOPIXEL_PIN 15   // Daisy D15 (NeoPixel data)
#define SCL_PIN 11        // Daisy D11 (I2C SCL)
#define SDA_PIN 12        // Daisy D12 (I2C SDA)

DaisyHardware hw;
Adafruit_VL53L1X vl53 = Adafruit_VL53L1X();

// NeoPixel control (using Daisy's built-in functions)
uint8_t neoR = 0, neoG = 0, neoB = 0;

// Variables
bool lastGateState = false;
uint16_t distance_mm = 0;
unsigned long flashTime = 0;
bool isFlashing = false;

void setup() {
  // Initialize Daisy hardware
  hw = DAISY.init(DAISY_SEED, AUDIO_SR_48K);

  Serial.begin(115200);
  delay(1000);

  // Initialize I2C
  Wire.begin();

  // Initialize TOF sensor
  if (!vl53.begin(0x29, &Wire)) {
    Serial.println("Failed to find VL53L1X sensor!");
    while (1) {
      delay(10);
    }
  }

  // Configure sensor
  vl53.setTimingBudget(50);  // 50ms timing budget
  vl53.startRanging();

  // Initialize gate input
  pinMode(GATE_PIN, INPUT);

  Serial.println("Daisy Seed TOF CV Module Ready!");
}

void loop() {
  // Read gate input
  bool gateState = digitalRead(GATE_PIN);

  // Detect rising edge on gate
  if (gateState && !lastGateState) {
    // Gate triggered - take measurement
    if (vl53.dataReady()) {
      distance_mm = vl53.distance();

      if (distance_mm == -1 || distance_mm > 4000) {
        distance_mm = 4000;  // Out of range
      }

      // Update CV output (0-4000mm → 0-4095 for 12-bit DAC)
      // Daisy DAC: 0-4095 = 0-3.3V
      uint16_t dac_value = map(distance_mm, 0, 4000, 0, 4095);
      hw.WriteCvOut(1, dac_value);  // CV out 1 (D22)

      // Flash red on gate trigger
      neoR = 255; neoG = 0; neoB = 0;
      updateNeoPixel();
      flashTime = millis();
      isFlashing = true;

      Serial.print("Distance: ");
      Serial.print(distance_mm);
      Serial.print(" mm, DAC: ");
      Serial.println(dac_value);

      vl53.clearInterrupt();
    }
  }

  lastGateState = gateState;

  // Update NeoPixel color based on distance (green → blue gradient)
  if (!isFlashing || (millis() - flashTime > 100)) {
    isFlashing = false;
    float ratio = (float)distance_mm / 4000.0;
    neoG = 255 * (1.0 - ratio);
    neoB = 255 * ratio;
    neoR = 0;
    updateNeoPixel();
  }

  delay(10);
}

void updateNeoPixel() {
  // Use Daisy's built-in NeoPixel control if available
  // Otherwise bit-bang WS2812B protocol manually
  // This is a placeholder - implement based on DaisyDuino version
  // For now, use external NeoPixel library or raw GPIO
}
```

---

## Code Example (libDaisy C++)

```cpp
#include "daisy_seed.h"
#include "daisysp.h"

using namespace daisy;
using namespace daisysp;

DaisySeed hw;

// Pin definitions
GPIO gate_input;
uint16_t distance_mm = 0;
bool last_gate = false;

// Mock VL53L1X reading function (implement with I2C)
uint16_t readVL53L1X() {
    // TODO: Implement I2C read from VL53L1X
    // For now, return dummy value
    return 1000;
}

void setup() {
    // Initialize hardware
    hw.Configure();
    hw.Init();
    hw.SetAudioBlockSize(4);

    // Configure gate input
    gate_input.Init(hw.GetPin(27), GPIO::Mode::INPUT);

    // Initialize I2C for VL53L1X
    I2CHandle i2c;
    I2CHandle::Config i2c_config;
    i2c_config.periph = I2CHandle::Config::Peripheral::I2C_1;
    i2c_config.speed = I2CHandle::Config::Speed::I2C_400KHZ;
    i2c_config.pin_config.scl = hw.GetPin(11);
    i2c_config.pin_config.sda = hw.GetPin(12);
    i2c.Init(i2c_config);

    // Initialize DAC (for CV output on D22)
    // Daisy Seed has built-in DAC on certain pins
}

void loop() {
    // Read gate input
    bool gate_state = gate_input.Read();

    // Detect rising edge
    if (gate_state && !last_gate) {
        // Read distance from sensor
        distance_mm = readVL53L1X();

        // Update CV output (0-4000mm → 0-4095 DAC)
        uint16_t dac_value = (distance_mm * 4095) / 4000;

        // Write to DAC (D22)
        // Use hw.dac.WriteValue() or similar based on Daisy API
    }

    last_gate = gate_state;

    // Process NeoPixel updates
    // ...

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
- **Before connecting anything:**
  - Measure Eurorack power: Should be +12V, GND, -12V
  - Connect only power section and LM7805
  - Measure +5V rail: Should be 5.0-5.2V
  - If voltage is incorrect, check connections and LM7805 orientation

### 2. Daisy Seed Test
- Connect Daisy to +5V and GND
- Power on: Daisy LED should light up
- Connect to computer via USB
- Upload "Blink" example to verify Daisy is working
- **Important:** Verify Daisy is receiving 5V on VIN, not 12V!

### 3. TOF Sensor Test
- Check 3V3_A output from Daisy: Should measure 3.3V
- Connect VL53L1X to 3V3_A, GND, and I2C pins
- Upload I2C scanner sketch to verify sensor address (0x29)
- Upload VL53L1X example code
- Open serial monitor: Should see distance readings
- Wave hand in front of sensor to verify readings change

### 4. CV Output Calibration
- Set Daisy DAC to 0: Should output ~-10V at J2
- Set Daisy DAC to 4095 (max): Should output ~+10V at J2
- If voltage range is incorrect:
  - Adjust R4 value (increase for more gain, decrease for less)
  - Check R5/R6 voltage divider for proper offset
  - Typical adjustment: R4 = 47kΩ to 68kΩ
- **Daisy DAC resolution:** 12-bit = 4096 steps = ~4.9mV per step

### 5. Gate Input Test
- Apply 5V gate signal to J3
- Measure voltage at Daisy D27: Should be ~2.5V
- Test with multimeter in continuity mode
- Verify gate trigger in code (use Serial.print)

### 6. NeoPixel Test
- Upload NeoPixel test sketch
- LED should light up in various colors
- If not working:
  - Check C4 capacitor is installed
  - Verify +5V power to NeoPixel VCC
  - Check data pin connection to D15

### 7. Full System Test
- Place object at known distances (use ruler or tape measure)
- Trigger gate input manually
- Verify CV output changes proportionally
- Check NeoPixel color gradient (green at close range, blue at far range)
- Verify red flash on gate trigger

---

## Troubleshooting

### No Power / Daisy Not Starting
- Check Eurorack power cable orientation (red stripe = -12V)
- Verify LM7805 is getting +12V input
- Measure +5V rail with multimeter
- **Critical:** Make sure Daisy VIN is connected to +5V, NOT +12V!
- Check all GND connections (AGND and DGND)

### VL53L1X Not Detected
- Verify 3V3_A output from Daisy is 3.3V
- Check I2C pull-up resistors (R1, R2) are installed
- Try running I2C scanner to detect address
- Check I2C wiring (SCL to D11, SDA to D12)
- Verify sensor has power (some modules have power LED)

### CV Output Stuck at 0V or Wrong Range
- Check TL072 power supply (should have ±12V)
- Verify R3 connection from Daisy D22 to op-amp
- Measure voltage divider (R5/R6 junction should be ~0V)
- Test Daisy DAC output directly (should vary 0-3.3V on D22)
- Verify op-amp pin connections (inverting vs non-inverting)

### Gate Input Not Triggering
- Check gate voltage (should be 0-5V)
- Verify voltage divider reducing to ~2.5V at D27
- Test with manual 5V connection from power rail
- Check R9 series resistor connection
- Add Serial.print statements in code to debug

### NeoPixel Not Lighting
- Verify +5V power to VCC pin
- Check GND connection
- Try different GPIO pin (not all pins support NeoPixel timing)
- Test with simple color set (white or red) before gradient
- Check C4 decoupling capacitor

### I2C Communication Errors
- Verify pull-up resistors are connected to 3.3V (not 5V!)
- Check I2C clock speed (try reducing to 100kHz)
- Make sure SCL/SDA aren't swapped
- Use logic analyzer or oscilloscope to verify I2C signals

### Daisy Won't Program
- Check USB cable (some are charge-only, need data cable)
- Try different USB port
- Put Daisy in bootloader mode: Hold BOOT button, press RESET, release BOOT
- Use Daisy Web Programmer as fallback
- Verify correct board selected in Arduino IDE

---

## Design Notes

### Why Daisy Seed?

- **High-performance audio processor**: STM32H750 @ 480MHz (much faster than ESP32 or Pico)
- **True 12-bit DAC**: 4096 steps vs 256 (ESP32) or PWM (Pico)
- **Built for Eurorack**: Designed specifically for audio/CV modules
- **Extensive DSP library**: DaisySP provides oscillators, filters, effects
- **Multiple programming options**: Arduino, C++, Pure Data, Max/MSP
- **Audio codec built-in**: Can add audio I/O with minimal external components

### Daisy Seed Specifications

- **MCU**: STM32H750IBK6 ARM Cortex-M7 @ 480MHz
- **RAM**: 64MB SDRAM
- **Flash**: 8MB QSPI
- **Audio Codec**: AK4556 (stereo in/out, 48kHz)
- **DAC**: 2x 12-bit, 0-3.3V
- **ADC**: 8x 16-bit (4 accessible on Seed)
- **GPIO**: 28 pins, 3.3V logic
- **I2C**: Hardware I2C with clock stretching
- **USB**: USB-C for programming and MIDI

### Pin Mapping Reference

```
Daisy Seed Pinout (relevant pins):
D22 - DAC output 1 (CV out)
D11 - I2C1 SCL
D12 - I2C1 SDA
D27 - GPIO input (gate)
D15 - GPIO output (NeoPixel)
3V3_A - Analog 3.3V output (for sensor power)
VIN - 5V input
AGND/DGND - Ground
```

### DAC Output Range

- Daisy DAC: 0-3.3V (12-bit = 4096 steps)
- After op-amp circuit: -10V to +10V (20Vpp)
- Voltage per step: ~4.9mV
- For 4000mm range: ~12.2µV per mm
- **Much better resolution than ESP32 (78mV/step) or Pico (PWM)**

### Power Consumption

- Daisy Seed: ~150mA @ 5V (typical), ~250mA (peak with audio)
- VL53L1X: ~19mA (ranging), ~5µA (standby)
- TL072: ~2.8mA per op-amp
- NeoPixel: ~60mA (full white), ~1mA (dim colors)
- **Total**: ~350mA max from +5V rail, ~5mA from ±12V

### I2C Pull-ups

- VL53L1X requires pull-ups on SCL/SDA
- Pull-ups must go to 3.3V (sensor voltage), not 5V!
- Use Daisy 3V3_A output for clean analog power
- 4.7kΩ is standard value for 400kHz I2C

---

## Upgrades and Modifications

### Add Audio Output
Daisy Seed has built-in audio codec (AK4556):
```cpp
void AudioCallback(AudioHandle::InputBuffer in,
                   AudioHandle::OutputBuffer out,
                   size_t size) {
    // Generate audio tone based on distance
    // Use DaisySP oscillators
}
```

### Multiple Distance Sensors
Use I2C address reprogramming for multiple VL53L1X:
```cpp
// Change sensor address from default 0x29
vl53_1.setAddress(0x30);
vl53_2.setAddress(0x31);
```

### Add OLED Display
Display distance and settings on 128x64 OLED:
```cpp
#include <Adafruit_SSD1306.h>
Adafruit_SSD1306 display(128, 64, &Wire);
display.println("Dist: " + String(distance_mm) + "mm");
```

### Polyphonic CV Output
Use Daisy's second DAC for second CV channel:
```cpp
hw.WriteCvOut(1, cv1_value);  // D22
hw.WriteCvOut(2, cv2_value);  // D23
```

### USB MIDI
Daisy supports USB MIDI natively:
```cpp
#include "daisysp.h"
// Send distance as MIDI CC
hw.midi.SendControlChange(1, cv_value, 0);
```

### Pure Data / Max/MSP
Program Daisy using visual programming:
1. Install Heavy compiler
2. Create Pd patch
3. Compile to Daisy binary
4. Upload via Web Programmer

---

## Safety Warnings

⚠️ **Eurorack Power Precautions:**
- Always double-check power cable orientation before plugging in
- **CRITICAL:** Connect Daisy VIN to +5V ONLY, never to +12V directly!
- Never connect/disconnect power while system is on
- Use proper 10-pin shrouded connector with keying
- ±12V can damage components if reversed

⚠️ **Voltage Levels:**
- Daisy is 3.3V logic - do NOT apply 5V directly to GPIO
- Gate input uses voltage divider for protection
- I2C pull-ups must be 3.3V, not 5V

⚠️ **Soldering Safety:**
- Work in ventilated area
- Don't touch soldering iron tip
- Unplug iron when not in use
- Avoid breathing solder fumes

⚠️ **ESD Protection:**
- Daisy Seed and VL53L1X are static sensitive
- Touch grounded metal before handling
- Use ESD wrist strap if available
- Store in anti-static bags

---

## Additional Resources

- **Daisy Wiki**: https://github.com/electro-smith/DaisyWiki/wiki
- **Daisy Forum**: https://forum.electro-smith.com/
- **DaisyExamples**: https://github.com/electro-smith/DaisyExamples
- **libDaisy Documentation**: https://electro-smith.github.io/libDaisy/
- **VL53L1X Datasheet**: https://www.st.com/resource/en/datasheet/vl53l1x.pdf
- **STM32H750 Datasheet**: https://www.st.com/resource/en/datasheet/stm32h750ib.pdf
- **Eurorack Power Standard**: http://www.doepfer.de/a100_man/a100t_e.htm

---

## Version History

- **v1.0** - Initial Daisy Seed design
- Based on ESP32-S3 TOF module v1.0 and Raspberry Pi Pico TOF module v1.0

---

**Need help?** Post on Electro-Smith Forum or Muffwiggler/ModWiggler
# ESP32-S3 TOF Distance-to-CV Module - Bill of Materials

## Complete Parts List

| Qty | Part | Description | Supplier | Part Number | Price |
|-----|------|-------------|----------|-------------|-------|
| 1 | Adafruit ESP32-S3 Feather with STEMMA QT | Microcontroller with built-in DAC and STEMMA QT connector | Adafruit | 5477 | $24.95 |
| 1 | VL53L1X TOF Sensor Module | Time-of-Flight distance sensor with STEMMA QT connector | Adafruit | 3967 | $14.95 |
| 1 | STEMMA QT Cable | 4-pin JST SH cable for I2C (100mm recommended) | Adafruit | 4210 | $0.95 |
| 1 | LM7805 | 5V voltage regulator (TO-220 package) | Digikey/Mouser | LM7805CT | $0.50 |
| 1 | TL072 | Dual op-amp (DIP-8 package) | Digikey/Mouser | TL072CP | $0.60 |
| 1 | WS2812B | NeoPixel LED (through-hole) | Adafruit | 1938 | $1.00 |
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

**Total Cost: ~$62** (excluding optional tools and shipping)

---

## Optional Parts

| Qty | Part | Description | Purpose | Price |
|-----|------|-------------|---------|-------|
| 1 | DIP-8 IC Socket | Socket for TL072 | Allows IC replacement without desoldering | $0.25 |
| 1 | Heatsink TO-220 | Small heatsink for LM7805 | If regulator runs hot under load | $0.50 |
| 1 | Panel-mount USB-C cable | Extension cable for ESP32 programming | Easier access for code updates | $8.00 |

---

## Tools Required

- Soldering iron and solder
- Wire strippers
- Small diagonal cutters
- Multimeter (for testing voltages and continuity)
- USB-C cable (for programming ESP32-S3)
- Computer with Arduino IDE or CircuitPython

---

## Assembly Instructions

### Step 1: Power Supply Section
1. Insert LM7805 voltage regulator into breadboard (pins straddling center channel)
2. Connect C1 (100nF) between LM7805 input and GND
3. Connect C2 (10µF, observe polarity) between LM7805 input and GND
4. Connect C3 (10µF, observe polarity) between LM7805 output and GND
5. Connect LM7805 input to +12V from Eurorack power connector (J1 red stripe pin)
6. Connect LM7805 GND to breadboard GND rail
7. Connect LM7805 output (+5V) to breadboard +5V rail
8. **Test voltages before proceeding:** +5V rail should measure 5.0-5.2V

### Step 2: Microcontroller and Sensor
1. Insert ESP32-S3 Feather into breadboard with STEMMA QT connector accessible
2. Connect ESP32 USB pin to +5V rail
3. Connect ESP32 GND to breadboard GND rail
4. Connect VL53L1X sensor to ESP32 using STEMMA QT cable (plug-and-play, no wiring needed)
   - Black wire: GND
   - Red wire: 3.3V power
   - Blue wire: SDA (I2C data)
   - Yellow wire: SCL (I2C clock)

### Step 3: CV Output Circuit
1. Insert TL072 IC into breadboard (or into DIP-8 socket first)
   - Pin 1 orientation: notch at top, pin 1 bottom-left
2. Connect TL072 power:
   - Pin 4 to -12V (blue wire from J1)
   - Pin 8 to +12V (red wire from J1)
3. Connect R3 (10kΩ) between ESP32 GPIO17 (DAC1) and TL072 pin 2 (inverting input)
4. Connect R4 (56kΩ) feedback resistor between TL072 pin 1 (output) and pin 2 (inverting input)
5. Build voltage divider for offset:
   - R5 (10kΩ) from +12V to TL072 pin 3 (non-inverting input)
   - R6 (10kΩ) from TL072 pin 3 to -12V
6. Connect TL072 pin 1 (output) to J2 tip (CV output jack)
7. Connect J2 sleeve to GND

### Step 4: Gate Input Circuit
1. Connect J3 tip (gate input jack) to R7 (10kΩ)
2. Connect R7 to junction of R8 (10kΩ to GND) - this creates voltage divider
3. Connect junction to R9 (1kΩ series protection resistor)
4. Connect R9 to ESP32 GPIO15
5. Optional: Add D1 (3.3V Zener diode) from GPIO15 to GND for extra protection
6. Connect J3 sleeve to GND

### Step 5: NeoPixel LED
1. Connect WS2812B NeoPixel:
   - VCC to +5V rail
   - DIN to ESP32 GPIO16
   - GND to breadboard GND rail
2. Add C4 (100nF) capacitor across NeoPixel VCC and GND (close to LED)

### Step 6: Eurorack Power Connection
1. Connect 10-pin Eurorack power header (J1) with correct orientation:
   - Red stripe = -12V side
   - Pin layout (keyed shroud):
     ```
     -12V  GND
     GND   +5V (not used in this design)
     GND   +5V (not used in this design)
     GND   NC
     GND   +12V
     ```
2. Route power connections carefully with appropriate wire gauge (22-24 AWG recommended)

---

## Software Installation

### Option 1: Arduino IDE

1. Install Arduino IDE from https://www.arduino.cc/en/software
2. Add ESP32 board support:
   - Go to File → Preferences
   - Add to "Additional Board Manager URLs":
     ```
     https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json
     ```
   - Go to Tools → Board → Boards Manager
   - Search "ESP32" and install "esp32 by Espressif Systems"
3. Select board: Tools → Board → ESP32 Arduino → Adafruit Feather ESP32-S3 No PSRAM
4. Install required libraries via Tools → Manage Libraries:
   - "Adafruit_VL53L1X" by Adafruit
   - "Adafruit NeoPixel" by Adafruit

### Option 2: CircuitPython

1. Download CircuitPython for ESP32-S3 from https://circuitpython.org/board/adafruit_feather_esp32s3_nopsram/
2. Enter bootloader mode:
   - Hold BOOT button, press and release RESET button, release BOOT button
3. Drag .UF2 file to FTHRS3BOOT drive
4. Install libraries:
   - Download library bundle from https://circuitpython.org/libraries
   - Copy `adafruit_vl53l1x.mpy` and `neopixel.mpy` to CIRCUITPY/lib/

---

## Code Example (Arduino)

```cpp
#include <Wire.h>
#include <Adafruit_VL53L1X.h>
#include <Adafruit_NeoPixel.h>

// Pin definitions
#define DAC_PIN 17        // ESP32-S3 DAC1
#define GATE_PIN 15       // Gate input
#define NEOPIXEL_PIN 16   // NeoPixel data
#define SDA_PIN 3         // STEMMA QT SDA (default)
#define SCL_PIN 4         // STEMMA QT SCL (default)

// Objects
Adafruit_VL53L1X vl53 = Adafruit_VL53L1X();
Adafruit_NeoPixel pixel(1, NEOPIXEL_PIN, NEO_GRB + NEO_KHZ800);

// Variables
bool lastGateState = false;
uint16_t distance_mm = 0;
unsigned long flashTime = 0;
bool isFlashing = false;

void setup() {
  Serial.begin(115200);

  // Initialize I2C with STEMMA QT pins
  Wire.begin(SDA_PIN, SCL_PIN);

  // Initialize TOF sensor
  if (!vl53.begin(0x29, &Wire)) {
    Serial.println("Failed to find VL53L1X sensor!");
    while (1) delay(10);
  }

  // Configure sensor
  vl53.setTimingBudget(50);  // 50ms timing budget
  vl53.startRanging();

  // Initialize NeoPixel
  pixel.begin();
  pixel.setBrightness(50);
  pixel.show();

  // Initialize gate input
  pinMode(GATE_PIN, INPUT);

  // Initialize DAC
  dacWrite(DAC_PIN, 0);

  Serial.println("ESP32-S3 TOF CV Module Ready!");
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

      // Update CV output (0-4000mm → 0-255 DAC value)
      uint8_t dac_value = map(distance_mm, 0, 4000, 0, 255);
      dacWrite(DAC_PIN, dac_value);

      // Flash red on gate trigger
      pixel.setPixelColor(0, pixel.Color(255, 0, 0));
      pixel.show();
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
    uint8_t green = 255 * (1.0 - ratio);
    uint8_t blue = 255 * ratio;
    pixel.setPixelColor(0, pixel.Color(0, green, blue));
    pixel.show();
  }

  delay(10);
}
```

---

## CircuitPython Code Example

```python
import board
import busio
import digitalio
import analogio
import time
import neopixel
import adafruit_vl53l1x

# Pin setup
i2c = busio.I2C(board.SCL, board.SDA)  # STEMMA QT uses default I2C
gate_in = digitalio.DigitalInOut(board.D15)
gate_in.direction = digitalio.Direction.INPUT
dac = analogio.AnalogOut(board.A0)  # GPIO17 is A0
np = neopixel.NeoPixel(board.D16, 1, brightness=0.2)

# Initialize TOF sensor
vl53 = adafruit_vl53l1x.VL53L1X(i2c)
vl53.distance_mode = 2  # Long range mode
vl53.timing_budget = 50  # 50ms
vl53.start_ranging()

last_gate = False
distance_mm = 0
flash_time = 0
is_flashing = False

print("ESP32-S3 TOF CV Module Ready!")

while True:
    # Read gate input
    gate_state = gate_in.value

    # Detect rising edge
    if gate_state and not last_gate:
        # Take measurement
        if vl53.data_ready:
            distance_mm = vl53.distance
            if distance_mm is None or distance_mm > 4000:
                distance_mm = 4000

            vl53.clear_interrupt()

            # Update CV output (0-4000mm → 0-65535 DAC)
            dac_value = int((distance_mm / 4000) * 65535)
            dac.value = dac_value

            # Flash red
            np[0] = (255, 0, 0)
            flash_time = time.monotonic()
            is_flashing = True

            print(f"Distance: {distance_mm} mm, DAC: {dac_value}")

    last_gate = gate_state

    # Update color (green → blue gradient)
    if not is_flashing or (time.monotonic() - flash_time > 0.1):
        is_flashing = False
        ratio = distance_mm / 4000
        green = int(255 * (1 - ratio))
        blue = int(255 * ratio)
        np[0] = (0, green, blue)

    time.sleep(0.01)
```

---

## Calibration and Testing

### 1. Power Supply Test
- **Before connecting anything:**
  - Measure Eurorack power: Should be +12V, GND, -12V
  - Connect only power section and LM7805
  - Measure +5V rail: Should be 5.0-5.2V
  - If voltage is incorrect, check connections and LM7805 orientation

### 2. Microcontroller Test
- Connect ESP32-S3 to +5V and GND
- Upload "Blink" example to verify board is working
- Test STEMMA QT connection: Run I2C scanner sketch

### 3. TOF Sensor Test
- Connect VL53L1X via STEMMA QT cable
- Upload VL53L1X example code
- Open serial monitor: Should see distance readings
- Wave hand in front of sensor to verify readings change

### 4. CV Output Calibration
- Set ESP32 DAC to 0: Should output ~-10V at J2
- Set ESP32 DAC to 255: Should output ~+10V at J2
- If voltage range is incorrect:
  - Adjust R4 value (increase for more gain, decrease for less)
  - Check R5/R6 voltage divider for proper offset
  - Typical adjustment: R4 = 47kΩ to 68kΩ

### 5. Gate Input Test
- Apply 5V gate signal to J3
- Measure voltage at ESP32 GPIO15: Should be ~2.5V
- Test with multimeter in continuity mode

### 6. NeoPixel Test
- Run NeoPixel test sketch
- LED should light up in various colors
- If not working:
  - Check C4 capacitor is installed
  - Verify +5V power
  - Check data pin connection

### 7. Full System Test
- Place object at known distances (use ruler or tape measure)
- Trigger gate input manually
- Verify CV output changes proportionally
- Check NeoPixel color gradient

---

## Troubleshooting

### No Power / ESP32 Not Starting
- Check Eurorack power cable orientation (red stripe = -12V)
- Verify LM7805 is getting +12V input
- Measure +5V rail with multimeter
- Check all GND connections

### VL53L1X Not Detected
- Verify STEMMA QT cable is fully inserted both ends
- Check I2C address (should be 0x29)
- Try different STEMMA QT cable
- Ensure sensor has power (3.3V LED should be on)

### CV Output Stuck at 0V or Wrong Range
- Check TL072 power supply (should have ±12V)
- Verify R3 connection from ESP32 DAC to op-amp
- Measure voltage divider (R5/R6 junction should be ~0V)
- Test ESP32 DAC output directly (should vary 0-3.3V)

### Gate Input Not Triggering
- Check gate voltage (should be 0-5V)
- Verify voltage divider reducing to ~2.5V
- Test with manual 5V connection from power rail
- Check R9 series resistor connection

### NeoPixel Not Lighting
- Verify +5V power to VCC pin
- Check GND connection
- Test data line with logic analyzer (should see WS2812B protocol)
- Try different NeoPixel (component may be damaged)

### Erratic Readings
- Add shielding to TOF sensor (ambient light interference)
- Increase timing budget in code (slower but more accurate)
- Check for loose connections on breadboard
- Add more decoupling capacitors near ICs

---

## Design Notes

### Why ESP32-S3 Instead of Pico?
- **True DAC**: ESP32-S3 has 8-bit DAC (smoother CV output than PWM)
- **STEMMA QT**: Plug-and-play I2C connection (no manual wiring)
- **Better I2C**: Hardware I2C with clock stretching support
- **More memory**: Better for complex audio/CV applications
- **CircuitPython support**: Easier prototyping

### STEMMA QT Pinout
The STEMMA QT connector (JST SH 4-pin) uses this standard pinout:
1. **Black** - GND
2. **Red** - 3.3V
3. **Blue** - SDA (I2C Data)
4. **Yellow** - SCL (I2C Clock)

### DAC Output Range
- ESP32-S3 DAC: 0-3.3V (8-bit resolution = 256 steps)
- After op-amp circuit: -10V to +10V (20Vpp)
- Voltage per step: ~78mV
- For 4000mm range: ~195µV per mm

### Gate Input Protection
The voltage divider (R7/R8) reduces 5V gate to 2.5V:
- Safe for 3.3V logic
- Optional Zener diode (D1) provides extra protection
- R9 limits current to protect GPIO

### Power Consumption
- ESP32-S3: ~180mA (peak with WiFi, ~40mA idle)
- VL53L1X: ~19mA (ranging), ~5µA (standby)
- TL072: ~2.8mA per op-amp
- NeoPixel: ~60mA (full white), ~1mA (dim colors)
- **Total**: ~300mA max from +5V rail, ~5mA from ±12V

---

## Upgrades and Modifications

### Add WiFi Control
ESP32-S3 can host web server for remote control:
```cpp
#include <WiFi.h>
#include <WebServer.h>

// Set distance threshold via web interface
// Log measurements to cloud
// OTA firmware updates
```

### Multiple Distance Zones
Use VL53L1X ROI (Region of Interest) feature:
```cpp
vl53.setROI(16, 16);  // Full FOV
vl53.setROI(8, 8);    // Center zone
vl53.setROI(4, 4);    // Narrow beam
```

### Add Second CV Output
Use GPIO18 (DAC2) for second channel:
- Velocity output
- Slew/envelope generator
- Gate echo/delay

### Bluetooth MIDI
Add Bluetooth LE MIDI for CV-to-MIDI conversion:
```cpp
#include <BLEMidi.h>

// Convert distance to MIDI CC
// Send note on/off on gate trigger
```

---

## Safety Warnings

⚠️ **Eurorack Power Precautions:**
- Always double-check power cable orientation before plugging in
- Never connect/disconnect power while system is on
- Use proper 10-pin shrouded connector with keying
- ±12V can damage components if reversed

⚠️ **Soldering Safety:**
- Work in ventilated area
- Don't touch soldering iron tip
- Unplug iron when not in use
- Avoid breathing solder fumes

⚠️ **ESD Protection:**
- ESP32-S3 and VL53L1X are static sensitive
- Touch grounded metal before handling
- Use ESD wrist strap if available
- Store in anti-static bags

---

## Additional Resources

- **ESP32-S3 Datasheet**: https://www.espressif.com/sites/default/files/documentation/esp32-s3_datasheet_en.pdf
- **VL53L1X Datasheet**: https://www.st.com/resource/en/datasheet/vl53l1x.pdf
- **TL072 Datasheet**: https://www.ti.com/lit/ds/symlink/tl072.pdf
- **Eurorack Power Standard**: http://www.doepfer.de/a100_man/a100t_e.htm
- **CircuitPython Guide**: https://learn.adafruit.com/welcome-to-circuitpython

---

## Version History

- **v1.0** - Initial ESP32-S3 design with STEMMA QT
- Based on Raspberry Pi Pico TOF module v1.0

---

**Questions? Need help?** Post on Adafruit Forums or Muffwiggler/ModWiggler
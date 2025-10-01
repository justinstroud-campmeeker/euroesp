/*
 * CATBOOTZ - Simple Drum Synth for Daisy Pod
 *
 * Features:
 * - 4 drum sounds: Kick (C3), Snare (D3), Closed Hat (E3), Hat Ratchet (F3)
 * - Polyphonic (sounds can overlap)
 * - MIDI input via TRS jack
 * - Audio output via headphone jack and line out
 *
 * Controls:
 * - Encoder: Select sound to edit (Kick/Snare/Hat), click to preview
 * - Pot1: Pitch control for selected sound
 * - Pot2: Decay control for selected sound
 * - Button1: Increase amplitude
 * - Button2: Decrease amplitude
 *
 * LED colors:
 * - Green: Kick selected
 * - Blue: Snare selected
 * - Red: Hat selected
 */

#include "DaisyDuino.h"

// MIDI note numbers
#define MIDI_C3  48  // Kick
#define MIDI_D3  50  // Snare
#define MIDI_E3  52  // Closed Hat
#define MIDI_F3  53  // Hat Ratchet

// Selected sound for editing
enum Sound {
  SOUND_KICK = 0,
  SOUND_SNARE = 1,
  SOUND_HAT = 2
};

Sound selected_sound = SOUND_KICK;

// Sound parameters (pitch, decay, amplitude)
struct SoundParams {
  float pitch;      // 0.0 - 1.0
  float decay;      // 0.0 - 1.0
  float amplitude;  // 0.0 - 1.0
};

SoundParams kick_params =  {0.3f, 0.5f, 0.8f};
SoundParams snare_params = {0.5f, 0.3f, 0.7f};
SoundParams hat_params =   {0.8f, 0.2f, 0.6f};

// Voice structure for polyphony
struct Voice {
  bool active;
  float phase;
  float env;
  float freq;
  float decay_rate;
  float amplitude;
  int type;  // 0=kick, 1=snare, 2=hat
};

#define MAX_VOICES 8
Voice voices[MAX_VOICES];

// Ratchet variables
bool ratchet_active = false;
int ratchet_count = 0;
uint32_t ratchet_timer = 0;
uint32_t ratchet_interval = 0;  // Calculated from MIDI clock

// MIDI timing
uint32_t midi_clock_counter = 0;
uint32_t last_clock_time = 0;
uint32_t clock_interval = 125;  // Default ~120 BPM (in ms)

// Controls
DaisyHardware hw;
int last_encoder_value = 0;
bool last_encoder_pressed = false;

// Sample rate
float sample_rate = 48000.0f;

void setup() {
  // Initialize Daisy Pod
  hw = DAISY.init(DAISY_POD, AUDIO_SR_48K);
  sample_rate = DAISY.get_samplerate();

  // Initialize voices
  for (int i = 0; i < MAX_VOICES; i++) {
    voices[i].active = false;
    voices[i].phase = 0.0f;
    voices[i].env = 0.0f;
  }

  // Start audio callback
  DAISY.begin(AudioCallback);

  // Enable MIDI
  DAISY.midi.listen();

  Serial.begin(115200);
  Serial.println("CATBOOTZ Drum Synth Ready!");

  // Set initial LED color (green for kick)
  updateLED();
}

void loop() {
  // Process MIDI messages
  while (DAISY.midi.hasEvents()) {
    MidiEvent m = DAISY.midi.popEvent();
    handleMidi(m);
  }

  // Read controls
  processControls();

  // Update ratchet
  updateRatchet();

  delay(1);
}

void handleMidi(MidiEvent m) {
  switch (m.type) {
    case NoteOn:
      if (m.data[1] > 0) {  // Velocity > 0
        handleNoteOn(m.data[0], m.data[1]);
      }
      break;

    case NoteOff:
      // We let sounds decay naturally, no note-off handling needed
      break;

    case TimingClock:
      // Track MIDI clock for ratchet timing
      uint32_t now = millis();
      if (last_clock_time > 0) {
        uint32_t interval = now - last_clock_time;
        // Average over multiple clocks for stability
        clock_interval = (clock_interval * 3 + interval) / 4;
      }
      last_clock_time = now;
      midi_clock_counter++;

      // 24 MIDI clocks per quarter note
      // 16th note = 6 clocks
      if (midi_clock_counter % 6 == 0) {
        // This is a 16th note boundary
      }
      break;
  }
}

void handleNoteOn(uint8_t note, uint8_t velocity) {
  float vel = velocity / 127.0f;

  switch (note) {
    case MIDI_C3:  // Kick
      triggerSound(0, kick_params, vel);
      Serial.println("Kick!");
      break;

    case MIDI_D3:  // Snare
      triggerSound(1, snare_params, vel);
      Serial.println("Snare!");
      break;

    case MIDI_E3:  // Closed Hat
      triggerSound(2, hat_params, vel);
      Serial.println("Hat!");
      break;

    case MIDI_F3:  // Hat Ratchet
      startRatchet();
      Serial.println("Ratchet!");
      break;
  }
}

void triggerSound(int type, SoundParams params, float velocity) {
  // Find available voice
  for (int i = 0; i < MAX_VOICES; i++) {
    if (!voices[i].active) {
      voices[i].active = true;
      voices[i].phase = 0.0f;
      voices[i].env = 1.0f;
      voices[i].type = type;
      voices[i].amplitude = params.amplitude * velocity;

      // Set frequency based on type and pitch parameter
      if (type == 0) {  // Kick
        voices[i].freq = 50.0f + params.pitch * 150.0f;  // 50-200 Hz
        voices[i].decay_rate = 0.998f - params.decay * 0.008f;  // Fast to medium decay
      } else if (type == 1) {  // Snare
        voices[i].freq = 150.0f + params.pitch * 300.0f;  // 150-450 Hz
        voices[i].decay_rate = 0.99f - params.decay * 0.01f;  // Medium decay
      } else {  // Hat
        voices[i].freq = 8000.0f + params.pitch * 4000.0f;  // 8k-12k Hz
        voices[i].decay_rate = 0.985f - params.decay * 0.015f;  // Fast decay
      }

      return;
    }
  }

  // No free voice, steal oldest
  voices[0].active = true;
  voices[0].phase = 0.0f;
  voices[0].env = 1.0f;
  voices[0].type = type;
  voices[0].amplitude = params.amplitude * velocity;

  if (type == 0) {
    voices[0].freq = 50.0f + params.pitch * 150.0f;
    voices[0].decay_rate = 0.998f - params.decay * 0.008f;
  } else if (type == 1) {
    voices[0].freq = 150.0f + params.pitch * 300.0f;
    voices[0].decay_rate = 0.99f - params.decay * 0.01f;
  } else {
    voices[0].freq = 8000.0f + params.pitch * 4000.0f;
    voices[0].decay_rate = 0.985f - params.decay * 0.015f;
  }
}

void startRatchet() {
  ratchet_active = true;
  ratchet_count = 0;
  ratchet_timer = millis();

  // Calculate interval for 4 hats in one 16th note
  // 16th note = 6 MIDI clocks
  ratchet_interval = (clock_interval * 6) / 4;  // Divide 16th note into 4

  // Trigger first hat immediately
  triggerSound(2, hat_params, 0.8f);
}

void updateRatchet() {
  if (!ratchet_active) return;

  uint32_t now = millis();

  if (now - ratchet_timer >= ratchet_interval) {
    ratchet_count++;
    ratchet_timer = now;

    if (ratchet_count < 4) {
      // Trigger next hat in ratchet
      triggerSound(2, hat_params, 0.8f);
    } else {
      // Ratchet complete
      ratchet_active = false;
    }
  }
}

void processControls() {
  // Read encoder
  int encoder_value = hw.encoder.Process();
  bool encoder_pressed = hw.encoder.RisingEdge();

  // Encoder rotation - select sound
  if (encoder_value != last_encoder_value) {
    int delta = encoder_value - last_encoder_value;

    if (delta > 0) {
      selected_sound = (Sound)((selected_sound + 1) % 3);
    } else if (delta < 0) {
      selected_sound = (Sound)((selected_sound + 2) % 3);  // +2 mod 3 = -1 mod 3
    }

    last_encoder_value = encoder_value;
    updateLED();

    Serial.print("Selected: ");
    Serial.println(selected_sound == SOUND_KICK ? "KICK" :
                   selected_sound == SOUND_SNARE ? "SNARE" : "HAT");
  }

  // Encoder press - preview sound
  if (encoder_pressed) {
    SoundParams* params = getSelectedParams();
    triggerSound(selected_sound, *params, 1.0f);
    Serial.println("Preview!");
  }

  // Read potentiometers
  float pot1 = hw.GetKnobValue((DaisyPod::Knob)0);  // Pitch
  float pot2 = hw.GetKnobValue((DaisyPod::Knob)1);  // Decay

  SoundParams* params = getSelectedParams();
  params->pitch = pot1;
  params->decay = pot2;

  // Read buttons
  if (hw.button1.RisingEdge()) {
    params->amplitude = constrain(params->amplitude + 0.1f, 0.0f, 1.0f);
    Serial.print("Amplitude: ");
    Serial.println(params->amplitude);
  }

  if (hw.button2.RisingEdge()) {
    params->amplitude = constrain(params->amplitude - 0.1f, 0.0f, 1.0f);
    Serial.print("Amplitude: ");
    Serial.println(params->amplitude);
  }
}

SoundParams* getSelectedParams() {
  switch (selected_sound) {
    case SOUND_KICK:  return &kick_params;
    case SOUND_SNARE: return &snare_params;
    case SOUND_HAT:   return &hat_params;
    default:          return &kick_params;
  }
}

void updateLED() {
  // Set LED color based on selected sound
  if (selected_sound == SOUND_KICK) {
    hw.SetLed(0, 1.0f, 0.0f);  // Green
  } else if (selected_sound == SOUND_SNARE) {
    hw.SetLed(0, 0.0f, 1.0f);  // Blue
  } else {  // HAT
    hw.SetLed(1, 1.0f, 0.0f);  // Red
  }
  hw.UpdateLeds();
}

void AudioCallback(float **in, float **out, size_t size) {
  for (size_t i = 0; i < size; i++) {
    float sample = 0.0f;

    // Process all active voices
    for (int v = 0; v < MAX_VOICES; v++) {
      if (voices[v].active) {
        float voice_sample = 0.0f;

        if (voices[v].type == 0) {
          // Kick: Sine wave with pitch bend down
          float freq = voices[v].freq * (1.0f + voices[v].env * 2.0f);
          voice_sample = sinf(voices[v].phase * 2.0f * PI) * voices[v].env;
          voices[v].phase += freq / sample_rate;
          if (voices[v].phase >= 1.0f) voices[v].phase -= 1.0f;

        } else if (voices[v].type == 1) {
          // Snare: Sine + noise
          float tonal = sinf(voices[v].phase * 2.0f * PI) * 0.3f;
          float noise = (random(0, 1000) / 500.0f - 1.0f) * 0.7f;
          voice_sample = (tonal + noise) * voices[v].env;
          voices[v].phase += voices[v].freq / sample_rate;
          if (voices[v].phase >= 1.0f) voices[v].phase -= 1.0f;

        } else {
          // Hat: High-pass filtered noise
          float noise = random(0, 1000) / 500.0f - 1.0f;
          voice_sample = noise * voices[v].env;
        }

        // Apply amplitude
        sample += voice_sample * voices[v].amplitude;

        // Update envelope
        voices[v].env *= voices[v].decay_rate;

        // Deactivate if envelope is very quiet
        if (voices[v].env < 0.001f) {
          voices[v].active = false;
        }
      }
    }

    // Soft clip to prevent clipping
    sample = tanhf(sample * 1.5f) * 0.7f;

    // Output to both channels
    out[0][i] = sample;
    out[1][i] = sample;
  }
}

float constrain(float value, float min, float max) {
  if (value < min) return min;
  if (value > max) return max;
  return value;
}
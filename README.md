# EuroESP

Landing repo for various ideas and projects relating to my Eurorack modular synthesizer endeavors. Some ideas are...questionable. Some might have legs. All are for pure enjoyment.

## Status and Summary

Since I've let Claude into my professional life, I've found the agent useful for tying off loose ends (projects I've had on the back burner for a while, basically the shrapnel from my ADHD.) To that end, I've started documenting ideas for rack modules that might be interesting. This repo is the library of those endeavors.

Everything is in the docs folder for the most part. Some of the schematics look like they were drawn by a blind raccoon. Blame Claude, but be nice. The damn thing did a pretty amazing job of trudging through my madness.

There are two modules I'm keen on building in the near term, mostly because I've alreayd done some prototyping and I have the bulk of the parts on hand.:

* Furthur - This is a simple affair. It's a microcontroller that reads a VL series time-of-flight sensor and reports the distance in CV-relative voltage. It doesn't fire continuously, mostly because the sensors (depending on their distance rating) have varying time resolutions. Instead, the module accepts a gate signal (5v) at which point it outputs the distance. This is just another way for the user to interact with their gear.

* Multipass - This is a bigger effort. Essentially I want to build an open ended module that has a basic set of ins and outs, and uses the fairly sophisticated ESP32-S3 Metro platform with a fully funcitonal touch screen for user interaction and customization. First order of business is getting further working.

* Catbootz - Simple as hell drum sound module that uses the Daisy pod platform (not technically Eurorack.) It plays one of four sounds, and is polyphonic (insofar as one sound can play on top of another.) The sounds are:
    * Kick drum, triggered by C3
    * Snare, triggered by D3
    * Closed hat, triggered by E3
    * A ratchet of four hats on the 16th note, synced to incoming MIDI. Triggered by F3.

The pod accepts incoming MIDI via the integrated TRS jack and plays the resulting sound out of both the amplified headphone jack and the line out jack. The controls on the pod function as follows:

* Rotary encoder - Select a sound to edit (kick, snare or hat.) The LEDs light up green for kick, blue for snare, and red for hat. Clicking the encoder plays the sound.
* Pot1 - Pitch of the selected sound.
* Pot2 - Decay of the selected sound.
* Button1 - Increase the amplitude of the selected sound
* Button2 - Decrease the amplitude of the selected sound

No sequencer is currently planned, I just wanted a simple-as-hell drum synth.

The appeal of Catboot is simple: it's a no-nonsense, menuless percussive standin. The sine wave off a Daisy sounds great, but that's not why this little guy is useful.Synthesized drums provide a good reference point for any drum implementation. I wanted to emulate a certain kind of kick with this module...I call it a kick with a snap to it. It's meticulously clean, lets us know it's there and means business, and almost sounds pre-mastered.

Secondly, I think fully synthesized drums sound great and they are just begging for some effects.
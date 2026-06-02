# SS Sound Script

**SS Sound Script** is a high-performance C++ library designed for algorithmic sound synthesis and real-time audio playback. It provides a robust framework for generating a variety of percussive and melodic sounds from the ground up using mathematical functions, and playing them back with minimal latency.

## Features

- **Algorithmic Synthesis**: Generate sounds such as kicks, snares, hats, and pianos without external audio files.
- **Real-time Playback**: Powered by `miniaudio` for low-latency audio output across multiple platforms.
- **WAV Export**: Save any generated sound directly to a 32-bit PCM `.wav` file.
- **Dynamic Manipulation**:
  - **Pitch Shifting**: Resample audio buffers to change pitch factor.
  - **Volume Control**: Scale audio amplitude.
  - **Looping**: Enable seamless playback loops.
- **Note-based Piano**: Synthesis of specific notes (e.g., `c4`, `a4`, `fs4`) with harmonic overtones and strike noise simulation.
- **Asset Pipeline**: Includes a system to generate `.wav` samples and convert them into C headers for embedded or resource-constrained environments.

## Supported Instruments

The library includes pre-defined synthesis algorithms for:

- **Drums**: `kick`, `snare`, `drum`, `clap`, `rim`, `conga`, `cowbell`.
- **Cymbals**: `hat` (closed), `open_hat`, `crash`, `shaker`.
- **Melodic**: `piano` (with full note support), `bass`.

## Technical Architecture

### Core Components

1.  **`Sample` Class**: The foundation of the library. It manages the raw audio buffer (stereo, 44.8kHz) and contains the synthesis logic. It handles memory allocation, mixing, and WAV file serialisation.
2.  **`Sound` Class**: Inherits from `Sample` and provides a playback-oriented interface. It integrates with `miniaudio` to manage device lifecycles, playback callbacks, and real-time state (position, looping).

### Synthesis Techniques

- **Oscillators**: Uses sine waves with frequency modulation (e.g., for kicks and congas).
- **Noise Generation**: White noise filtered with envelopes and high-pass filters for hats, snares, and claps.
- **Additive Synthesis**: Pianos are synthesised using multiple harmonics with independent decay rates to mimic string resonance.
- **Envelopes**: Exponential decay envelopes are applied to simulate natural acoustic properties.

## Installation & Building

### Prerequisites

- A C++98 (or later) compliant compiler (e.g., `g++`, `clang++`).
- `make` build utility.
- POSIX-compliant environment (for threading and dynamic loading support required by `miniaudio`).

### Build Instructions

To build the static library and the sample project:

```bash
# Clone the repository
git clone <repository-url>
cd ss_sound_script

# Build the library (ss_sound_script.a) and samples
make
```

This will:
1. Compile the core library `ss_sound_script.a`.
2. Navigate to the `samples` directory.
3. Build the `sample_main` utility.
4. Run `sample_main` to generate a suite of `.wav` assets.
5. Convert the `.wav` files into C headers using `xxd`.
6. Archive these headers into `ss_samples.a`.

## Usage Example

```cpp
#include "SoundScript.hpp"
#include <iostream>

int	main(void)
{
    try
    {
        // Initialise a kick drum sound
        Sound	kick("kick");
        
        // Customise playback
        kick.volume(0.8f).pitch(0.9f).loop(true);
        
        // Start playback
        kick.play();
        
        std::cout << "Playing kick drum loop... Press Enter to stop." << std::endl;
        std::cin.get();
        
        kick.stop();
        
        // Save to file
        kick.save(); // Generates kick.wav
        
    } catch (const std::exception &e)
    {
        return (std::cerr << "[ ERROR ]: " << e.what() << std::endl, 1);
    }
    return (0);
}
```

### Piano Note Usage

```cpp
Sound	piano("piano");
piano.note("c4").play(); // Plays Middle C
```

## API Reference

### `Sound` Class

- `Sound(const std::string &type, float pitch = 1.0f)`: Initialises a sound of the specified type.
- `note(const std::string &note_name)`: Changes the frequency to a specific musical note (applies to `piano`).
- `pitch(float factor)`: Resamples the buffer by the given factor (> 0).
- `volume(float factor)`: Multiplies all samples in the buffer by the factor.
- `loop(bool flag = true)`: Sets whether the sound should restart automatically when it reaches the end.
- `play()`: Starts non-blocking real-time playback.
- `stop()`: Halts playback and uninitialises the audio device.
- `save()`: Writes the current buffer to a file named `<type>.wav`.

## Constants

- **Sample Rate**: 44,800 Hz (defined as `RATE`).
- **Format**: 32-bit Float PCM (Stereo).

## License

Created by **Ser Superior** (marcioeduine@gmail.com).
Modified and maintained by **Ser Superior**.
Uses **miniaudio** for audio backend support.
# ss_sound_script

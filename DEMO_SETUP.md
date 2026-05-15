# Demo Scene Setup Guide

## Overview
The demo scene contains 3 audio objects with distinct characteristics, each featuring a unique image and audio file.

## Demo Objects Created

### 1. **Strings** (Red Circle)
- **Location**: `objects/demo/strings/`
- **Frequency**: 220 Hz (A3 note)
- **Wave Type**: Sine wave
- **Audio File**: `strings.wav`
- **Image File**: `strings.png` (red circle)
- **Description**: Smooth, warm sine wave sound at musical note pitch

### 2. **Synth** (Blue Square)
- **Location**: `objects/demo/synth/`
- **Frequency**: 440 Hz (A4 note, concert pitch)
- **Wave Type**: Square wave
- **Audio File**: `synth.wav`
- **Image File**: `synth.png` (blue square)
- **Description**: Bright, electronic square wave at standard pitch

### 3. **Drums** (Green Triangle)
- **Location**: `objects/demo/drums/`
- **Frequency**: 150 Hz (low bass)
- **Wave Type**: Sawtooth wave
- **Audio File**: `drums.wav`
- **Image File**: `drums.png` (green triangle)
- **Description**: Rich, complex sawtooth wave at sub-bass frequency

## Features of Each Audio File

All audio files are:
- **Format**: WAV (RIFF)
- **Sample Rate**: 44100 Hz
- **Bit Depth**: 16-bit
- **Channels**: Mono
- **Duration**: 2 seconds
- **Waveform Envelope**: Natural ADSR-like envelope with attack and release

## How to Use in the Application

### Method 1: Object Library Browser
1. Launch the application: `./ObjectAudioEditor`
2. Look at the **"Object Library"** panel on the right
3. The default path should be set to `"objects"`
4. You should see three demo objects listed:
   - strings
   - synth
   - drums
5. Click the **"Spawn"** button next to each object to add it to the scene
6. Objects will appear in the top-down view with their respective icons
7. Click on objects to select them and adjust properties in the Properties panel

### Method 2: Manual Demo Mode
1. Go to **File → Spawn Demo** to quickly generate sine wave test objects
2. Or use **File → Add Audio** to manually load specific WAV and image files

## Scene Properties You Can Adjust

Once objects are spawned, you can:
- **Move Objects**: Click and drag objects in the scene view
- **Adjust Volume**: Use the Volume slider (0.0 to 2.0)
- **Toggle Active State**: Mute/unmute objects
- **Enable Reverb**: Add reverb effect to audio
- **Set Movement**: Make objects move automatically
  - Check "Moving" to enable
  - Set "Speed" (0.0 to 10.0)
  - Set "Direction" (0 to 2π radians)

## Files Generated

```
objects/demo/
├── README.txt                 (Original folder info)
├── strings/
│   ├── strings.wav           (Sine wave audio)
│   ├── strings.png           (Red circle image)
│   └── info.txt              (Object metadata)
├── synth/
│   ├── synth.wav             (Square wave audio)
│   ├── synth.png             (Blue square image)
│   └── info.txt              (Object metadata)
└── drums/
    ├── drums.wav             (Sawtooth wave audio)
    ├── drums.png             (Green triangle image)
    └── info.txt              (Object metadata)
```

## Technical Details

### Audio Generation
- **Sine Wave**: Pure tone, smooth and musical
- **Square Wave**: Two-state oscillation, hollow and electronic
- **Sawtooth Wave**: Ramp waveform, rich harmonics

### Envelope (ADSR-like)
- **Attack**: 0.1 seconds (fade in from silence)
- **Sustain**: Full duration minus attack and release (constant level)
- **Release**: 0.3 seconds (fade out to silence)
- **Amplitude**: 70% of maximum to prevent clipping

### Image Properties
- **Size**: 256x256 pixels
- **Format**: PNG with RGB color
- **Background**: Dark gray (40, 40, 50)
- **Shapes**: 
  - Strings: Circle (red)
  - Synth: Square (blue)
  - Drums: Triangle (green)
- **Labels**: White text with object name

## Running the Application

From the build directory:
```bash
cd build
./ObjectAudioEditor
```

Then in the application:
1. Check the **Object Library** panel
2. Verify it's set to `"objects"` as the directory
3. Click **Spawn** next to each demo object to add to scene
4. Objects should appear in the scene view with their custom images
5. Click on an object to play its audio and adjust its properties

## Troubleshooting

**Objects not appearing in Object Library?**
- Verify directory path is set to `"objects"`
- Click **Refresh** button
- Check that the files exist in `objects/demo/strings/`, `objects/demo/synth/`, and `objects/demo/drums/`

**Audio not playing?**
- Ensure OpenAL is initialized (should see "OpenAL: OK" in the Audio Test panel)
- Check that objects are marked as "Active (unmute)"
- Verify volume is above 0.0

**Custom images not showing as textures?**
- The application will fall back to procedural icons if image loading fails
- This is normal behavior and images should still display as colored shapes

## Customization

To create more demo objects:
1. Create a new subfolder in `objects/demo/`
2. Add a `.wav` file (must be mono 16-bit WAV)
3. Add a `.png` or `.jpg` file (preferably square, 256x256 recommended)
4. Name the audio and image files identically (e.g., `myobject.wav` and `myobject.png`)
5. The application will automatically discover and list the new object

# 🚀 Quick Start: Demo Scene Usage

## What Was Created?

**3 Demo Audio Objects** with different images and sounds:
1. **Strings** (Red Circle) - 220 Hz sine wave, warm musical tone
2. **Synth** (Blue Square) - 440 Hz square wave, bright electronic sound
3. **Drums** (Green Triangle) - 150 Hz sawtooth wave, deep bass tone

---

## ⚡ Quick Setup (30 seconds)

### Step 1: Build (if not already built)
```bash
cd build
make -j4
```

### Step 2: Run Application
```bash
./ObjectAudioEditor
```

### Step 3: Load Demo Objects (in the app)
1. Look at the **"Object Library"** panel on the right
2. You should see 3 objects listed:
   - `strings`
   - `synth`
   - `drums`
3. Click **"Spawn"** next to each one to add them to the scene

### Step 4: Interact with Scene
- **Top-down view** in the "Scene" panel shows all objects
- **Click** an object to select it (turns yellow)
- **Drag** objects to move them around
- **Properties** panel shows controls for the selected object

---

## 🎵 Controls & Properties

Once an object is selected:

| Control | Effect |
|---------|--------|
| **Volume Slider** | 0.0 = silent, 1.0 = normal, 2.0 = very loud |
| **Active (unmute)** | Toggle checkbox to play/mute object |
| **Reverb** | Enable for echo/reverb effect |
| **Moving** | Check to make object move automatically |
| **Speed** | How fast the object moves (0.0-10.0) |
| **Direction** | Direction of movement in radians (0-2π) |
| **Remove** | Delete object from scene |

---

## 📍 Scene Physics

- Objects are positioned in **3D space** (X, Z coordinates)
- Listener is at the **center** (0, 0)
- Audio **attenuates with distance**
- Objects have **visual radius** that you can see in the scene view
- **White circle** shows the hearing range

---

## 💾 Save/Load Your Scene

### Save:
1. Go to **File → Save Scene**
2. Enter a filename (e.g., `my_scene.txt`)
3. Click **Save**

### Load:
1. Go to **File → Load Scene**
2. Enter the filename (e.g., `my_scene.txt`)
3. Click **Load**

Scene files are text-based and can be edited manually!

---

## 🧪 Test Audio System

In the **"Audio Test"** panel at the bottom:
- Display shows "OpenAL: OK" if audio is working
- Use the slider to change frequency
- Click **"Generate & Play Tone"** to test audio output
- Click **"Stop"** to stop playback

---

## 📁 File Locations

```
Desktop/Digital Media Contents/Term Project/
├── build/
│   └── ObjectAudioEditor          (Run this)
├── objects/demo/
│   ├── strings/
│   │   ├── strings.wav            (Audio)
│   │   └── strings.png            (Image)
│   ├── synth/
│   │   ├── synth.wav              (Audio)
│   │   └── synth.png              (Image)
│   └── drums/
│       ├── drums.wav              (Audio)
│       └── drums.png              (Image)
└── create_demo_assets.py          (Script that created all files)
```

---

## ❓ Troubleshooting

| Problem | Solution |
|---------|----------|
| Objects not showing in library | Verify directory is set to `"objects"` in Object Library panel |
| No audio playing | Check "Active (unmute)" is checked, Volume > 0.0, and OpenAL shows "OK" |
| Custom images show as colored shapes | Normal! Falls back to procedural icons if images don't load |
| App crashes on startup | Make sure OpenAL is installed |

---

## 🎨 Adding More Objects

Want to add more objects to the scene?

### Option 1: Use the Generator Script
```bash
python3 create_demo_assets.py
# Modify the script to add more objects
```

### Option 2: Manual Setup
1. Create folder: `objects/demo/myobject/`
2. Add WAV file: `myobject.wav` (mono, 16-bit, any sample rate)
3. Add image: `myobject.png` or `myobject.jpg` (any size)
4. Restart app - new object auto-discovers!

### Option 3: Use UI
1. Go to **File → Add Audio**
2. Navigate to your WAV file
3. (Optional) Select an image file
4. Click **Load & Spawn**
5. New object appears in scene!

---

## 🎵 Audio Specifications

All demo audio files:
- **Format**: WAV (PCM)
- **Sample Rate**: 44,100 Hz
- **Bit Depth**: 16-bit
- **Channels**: Mono
- **Duration**: 2 seconds
- **Waveforms Used**:
  - Sine (pure tone)
  - Square (hollow, electronic)
  - Sawtooth (bright, buzzy)

---

## 📖 More Information

See detailed documentation:
- `DEMO_SETUP.md` - Full setup guide and technical details
- `DEMO_SUMMARY.md` - Complete technical summary
- `create_demo_assets.py` - Asset generation script (well-commented)

---

## 🎯 Next Steps

1. ✅ Spawn the 3 demo objects
2. 🎛️ Adjust their properties
3. 🎵 Listen to the different sounds
4. 💾 Save your scene arrangement
5. 🎨 Create your own objects!

---

**Enjoy the Object-Based Audio Editor!** 🎶

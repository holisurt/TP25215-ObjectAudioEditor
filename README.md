## TP25215 — Object-Based Audio Editor

This repository contains a working prototype of an object-based 2D spatial audio editor written in C++ using OpenAL (audio), ImGui (UI), GLFW + OpenGL (rendering).

Quick build (Ubuntu/Debian):

```bash
sudo apt update
sudo apt install -y build-essential cmake git libopenal-dev libgl1-mesa-dev libx11-dev libxrandr-dev libxinerama-dev libxcursor-dev libxi-dev
mkdir -p build && cd build
cmake ..
cmake --build . -- -j
```

Run the app from the `build` folder:

```bash
./ObjectAudioEditor
```

Binary produced: [build/ObjectAudioEditor](build/ObjectAudioEditor)

## Tutorial — How to use the editor

This section explains the main workflow: add audio objects, optionally attach an image path, move objects in the 2D scene, and control properties.

1) Add audio (WAV) and (optional) image

- From the top menu select `File -> Add Audio`.
- Enter the full or workspace-relative path to a `.wav` file in the `WAV Path` field.
- Optionally enter a JPEG/PNG path in the `Image Path (optional)` field. Note: the current prototype uses a generated icon as a thumbnail fallback; adding real JPEG thumbnails is on the roadmap but you can still store the image path with the object.
- Click `Load & Spawn` to add the object to the scene — it will spawn at a random position and start playing (looped) in the scene.

Tips:
- Use absolute paths (e.g. `/home/you/Music/sound.wav`) or workspace-relative paths (e.g. `assets/sound.wav`).
- The app expects uncompressed PCM WAV files (standard .wav). If a file cannot be loaded, you'll get no object.

2) Scene basics (top-down view)

- The `Scene` window shows a top-down map. The listener is centered.
- Objects appear as icons (or colored procedural thumbnails) with their name shown.
- Hover an object to see its name tooltip.

3) Move, select, and edit properties

- Click an object to select it. The `Properties` panel (right) shows the selected object's controls.
- Drag with the left mouse button to move objects — their audio position updates in real time.
- Properties available:
	- `Volume`: adjust playback gain.
	- `Active (unmute)`: toggle mute on/off.
	- `Reverb`: toggle (prototype flag; EFX reverb is a future improvement).
	- `Moving`: toggle automatic movement.
	- `Speed` and `Direction`: control automatic movement when `Moving` is checked.
	- `Remove`: deletes the object from the scene and frees its audio resources.

4) Quick audio test

- The `Audio Test` panel can generate a simple sine tone (frequency and duration) to test playback and output.

5) Save and load scenes

- Use `File -> Save Scene` to save all current objects (simple tab-separated format). Default filename suggestion is `scene.txt`.
- Use `File -> Load Scene` and provide the saved path to restore objects (the loader attempts to reload referenced .wav files and recreate sources).

6) Demo

- `File -> Spawn Demo` will create 3 demo objects with generated tones for quick testing.
- Or use the **Object Library** panel to load pre-made demo objects:
  - **Strings** (Red Circle): 220 Hz sine wave
  - **Synth** (Blue Square): 440 Hz square wave  
  - **Drums** (Green Triangle): 150 Hz sawtooth wave

  Click the `Spawn` button next to each object in the Object Library to add it to the scene. See [QUICK_START.md](QUICK_START.md) for a quick 30-second setup guide!

7) Uploading images

- For now, the `Image Path` field stores the path but the UI uses a generated icon until full image loading (stb_image) is added. To prepare images for future use, put your JPEG/PNG files somewhere accessible and supply the path in the `Add Audio` dialog.

## Project structure

- `src/` — application source: `Application`, `Renderer`, `AudioEngine`, `AudioManager`, `AudioObject`, and `main.cpp`.
- `CMakeLists.txt` — builds the app and fetches ImGui/GLFW.

## GitHub / push notes

If you'd like to push this project to GitHub from this machine, you can use the `gh` CLI or a GitHub token. Example commands (manual):

```bash
# initialize repo (if needed)
git init
git checkout -b main
git add -A
git commit -m "Initial project: Object-Based Audio Editor"

# create remote (manually on github.com) or use `gh`:
# gh repo create TP25215-ObjectAudioEditor --public --source=. --remote=origin --push --confirm

# or push to an existing remote:
git remote add origin git@github.com:<your-username>/TP25215-ObjectAudioEditor.git
git push -u origin main
```

## Notes & next steps

- Current prototype implements core real-time spatial audio behavior and a simple UI. Features planned: loading image thumbnails, improved file browsing, EFX reverb support, better file dialogs, and scene export formats.

## Demo Scene Documentation

Complete demo setup with 3 audio objects, images, and audio files has been created:

- **[QUICK_START.md](QUICK_START.md)** — 30-second quick start guide for loading and using the demo
- **[DEMO_SETUP.md](DEMO_SETUP.md)** — Complete technical setup guide with detailed object descriptions
- **[DEMO_SUMMARY.md](DEMO_SUMMARY.md)** — Full summary report of what was created
- **[create_demo_assets.py](create_demo_assets.py)** — Script used to generate demo audio and images

Demo objects are located in: `objects/demo/`

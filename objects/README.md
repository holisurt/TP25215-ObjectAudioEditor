Objects library

Place each object in its own subfolder under `objects/`.
Each object folder should contain:
- one WAV file (e.g., `sound.wav`)
- one image (jpg/png) for the thumbnail (optional)

Example:

objects/
  demo/
    demo.wav
    thumbnail.jpg

The editor will scan `objects/` and let you spawn objects into the scene. If a WAV or image is missing, the editor will fall back to a generated tone and a procedural icon.

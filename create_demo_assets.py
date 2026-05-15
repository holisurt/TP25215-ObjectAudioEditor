#!/usr/bin/env python3
"""
Generate demo audio objects for the Object-Based Audio Editor
Creates 3 objects with different images and audio files
"""

import os
import wave
import struct
import math
from pathlib import Path
from PIL import Image, ImageDraw

# Setup directories
BASE_DIR = Path(__file__).parent
OBJECTS_DIR = BASE_DIR / "objects"
DEMO_DIR = OBJECTS_DIR / "demo"

# Create subdirectories for each demo object
OBJECT_DIRS = {
    "strings": DEMO_DIR / "strings",
    "synth": DEMO_DIR / "synth", 
    "drums": DEMO_DIR / "drums"
}

for folder in OBJECT_DIRS.values():
    folder.mkdir(parents=True, exist_ok=True)

def create_wav_file(filename, frequency, duration=2.0, sample_rate=44100, wave_type="sine"):
    """Generate a WAV file with a sine wave or other wave type"""
    num_samples = int(duration * sample_rate)
    
    # Generate audio samples
    samples = []
    envelope_attack = 0.1  # seconds
    envelope_release = 0.3  # seconds
    attack_samples = int(envelope_attack * sample_rate)
    release_samples = int(envelope_release * sample_rate)
    
    for i in range(num_samples):
        # Calculate envelope (ADSR-like)
        if i < attack_samples:
            envelope = i / attack_samples
        elif i > num_samples - release_samples:
            envelope = (num_samples - i) / release_samples
        else:
            envelope = 1.0
        
        # Generate wave
        t = i / sample_rate
        if wave_type == "sine":
            value = math.sin(2.0 * math.pi * frequency * t)
        elif wave_type == "square":
            value = 1.0 if math.sin(2.0 * math.pi * frequency * t) > 0 else -1.0
        elif wave_type == "sawtooth":
            value = 2.0 * (t * frequency - math.floor(t * frequency + 0.5))
        else:
            value = math.sin(2.0 * math.pi * frequency * t)
        
        # Apply envelope and amplitude
        value = value * envelope * 0.7  # Reduce amplitude to avoid clipping
        
        # Convert to 16-bit PCM
        sample = int(value * 32767)
        sample = max(-32768, min(32767, sample))  # Clamp
        samples.append(sample)
    
    # Write WAV file
    with wave.open(str(filename), 'w') as wav_file:
        wav_file.setnchannels(1)  # Mono
        wav_file.setsampwidth(2)  # 16-bit
        wav_file.setframerate(sample_rate)
        
        for sample in samples:
            wav_file.writeframes(struct.pack('<h', sample))
    
    print(f"Created audio: {filename}")

def create_image(filename, color, shape="circle", text=""):
    """Create a simple procedural image"""
    size = (256, 256)
    image = Image.new('RGB', size, color=(40, 40, 50))  # Dark background
    draw = ImageDraw.Draw(image)
    
    if shape == "circle":
        # Draw circle
        margin = 20
        bbox = [margin, margin, size[0]-margin, size[1]-margin]
        draw.ellipse(bbox, fill=color, outline=(255, 255, 255), width=3)
    elif shape == "square":
        # Draw square
        margin = 30
        bbox = [margin, margin, size[0]-margin, size[1]-margin]
        draw.rectangle(bbox, fill=color, outline=(255, 255, 255), width=3)
    elif shape == "triangle":
        # Draw triangle
        margin = 30
        points = [
            (size[0]//2, margin),
            (size[0]-margin, size[1]-margin),
            (margin, size[1]-margin)
        ]
        draw.polygon(points, fill=color, outline=(255, 255, 255))
    
    # Add text label
    if text:
        text_bbox = draw.textbbox((0, 0), text)
        text_size = (text_bbox[2] - text_bbox[0], text_bbox[3] - text_bbox[1])
        text_pos = ((size[0] - text_size[0]) // 2, size[1] - 40)
        draw.text(text_pos, text, fill=(255, 255, 255), anchor="mm")
    
    image.save(str(filename))
    print(f"Created image: {filename}")

# Create 3 demo objects with different characteristics
demo_objects = [
    {
        "name": "strings",
        "dir": OBJECT_DIRS["strings"],
        "frequency": 220.0,  # A3
        "wave_type": "sine",
        "color": (255, 100, 100),  # Red
        "shape": "circle",
        "description": "Strings"
    },
    {
        "name": "synth",
        "dir": OBJECT_DIRS["synth"],
        "frequency": 440.0,  # A4
        "wave_type": "square",
        "color": (100, 200, 255),  # Blue
        "shape": "square",
        "description": "Synth"
    },
    {
        "name": "drums",
        "dir": OBJECT_DIRS["drums"],
        "frequency": 150.0,  # Low bass
        "wave_type": "sawtooth",
        "color": (200, 255, 100),  # Green
        "shape": "triangle",
        "description": "Drums"
    }
]

# Generate assets for each object
for obj in demo_objects:
    obj_dir = obj["dir"]
    obj_dir.mkdir(parents=True, exist_ok=True)
    
    # Create audio file
    audio_path = obj_dir / f"{obj['name']}.wav"
    create_wav_file(
        audio_path,
        frequency=obj["frequency"],
        duration=2.0,
        sample_rate=44100,
        wave_type=obj["wave_type"]
    )
    
    # Create image file
    image_path = obj_dir / f"{obj['name']}.png"
    create_image(
        image_path,
        color=obj["color"],
        shape=obj["shape"],
        text=obj["description"]
    )
    
    # Create a simple description file
    info_path = obj_dir / "info.txt"
    with open(info_path, 'w') as f:
        f.write(f"Object: {obj['name']}\n")
        f.write(f"Frequency: {obj['frequency']} Hz\n")
        f.write(f"Wave Type: {obj['wave_type']}\n")
        f.write(f"Audio File: {obj['name']}.wav\n")
        f.write(f"Image File: {obj['name']}.png\n")

print("\n✓ Demo assets created successfully!")
print(f"\nCreated objects in: {DEMO_DIR}")
print("\nDemo objects:")
for obj in demo_objects:
    print(f"  - {obj['name']}: Frequency {obj['frequency']} Hz ({obj['wave_type']})")

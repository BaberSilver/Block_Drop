"""Creates the game's music and sound effects in assets/.

The tunes are old public-domain melodies (the folk song "Korobeiniki", Beethoven's
"Ode to Joy" and Petzold's Minuet in G), synthesized here without any recording.
"""
import pathlib
import struct
import wave

SAMPLE_RATE = 22050
BEAT_SECONDS = 60 / 144
ASSETS = pathlib.Path(__file__).resolve().parent.parent / "assets"

SEMITONES = {"C": -9, "D": -7, "E": -5, "F": -4, "G": -2, "A": 0, "B": 2}

KOROBEINIKI = """
E5:1 B4:.5 C5:.5 D5:1 C5:.5 B4:.5
A4:1 A4:.5 C5:.5 E5:1 D5:.5 C5:.5
B4:1.5 C5:.5 D5:1 E5:1
C5:1 A4:1 A4:1 R:1
R:.5 D5:1 F5:.5 A5:1 G5:.5 F5:.5
E5:1.5 C5:.5 E5:1 D5:.5 C5:.5
B4:1 B4:.5 C5:.5 D5:1 E5:1
C5:1 A4:1 A4:1 R:1
"""

ODE_TO_JOY = """
E5:1 E5:1 F5:1 G5:1
G5:1 F5:1 E5:1 D5:1
C5:1 C5:1 D5:1 E5:1
E5:1.5 D5:.5 D5:2
E5:1 E5:1 F5:1 G5:1
G5:1 F5:1 E5:1 D5:1
C5:1 C5:1 D5:1 E5:1
D5:1.5 C5:.5 C5:2
"""

MINUET = """
D5:1 G4:.5 A4:.5 B4:.5 C5:.5
D5:1 G4:1 G4:1
E5:1 C5:.5 D5:.5 E5:.5 F#5:.5
G5:1 G4:1 G4:1
C5:1 D5:.5 C5:.5 B4:.5 A4:.5
B4:1 C5:.5 B4:.5 A4:.5 G4:.5
F#4:1 G4:.5 A4:.5 B4:.5 G4:.5
A4:3
"""

# file name: (melody, bass note of each bar, beats per bar)
TRACKS = {
    "music_korobeiniki.wav": (KOROBEINIKI, ["E2", "A2", "E2", "A2", "D2", "C2", "E2", "A2"], 4),
    "music_ode.wav": (ODE_TO_JOY, ["C2", "G2", "C2", "G2", "C2", "G2", "C2", "C2"], 4),
    "music_minuet.wav": (MINUET, ["G2", "G2", "C2", "G2", "C2", "G2", "D2", "D2"], 3),
}


def frequency(note):
    octave = int(note[-1])
    semitone = SEMITONES[note[0]] + (1 if "#" in note else 0)
    return 440.0 * 2 ** (semitone / 12 + octave - 4)


def square(phase):
    return 1.0 if phase < 0.5 else -1.0


def triangle(phase):
    return 4.0 * abs(phase - 0.5) - 1.0


def tone(hertz, seconds, shape=square, volume=0.2):
    count = int(seconds * SAMPLE_RATE)
    fade = min(200, count // 2)
    samples = []
    for i in range(count):
        envelope = min(1.0, i / fade, (count - i) / fade) * (1.0 - 0.5 * i / count)
        samples.append(shape((i * hertz / SAMPLE_RATE) % 1.0) * volume * envelope)
    return samples


def silence(seconds):
    return [0.0] * int(seconds * SAMPLE_RATE)


def melody_track(melody):
    track = []
    for token in melody.split():
        note, beats = token.split(":")
        seconds = float(beats) * BEAT_SECONDS
        track += silence(seconds) if note == "R" else tone(frequency(note), seconds, volume=0.16)
    return track


def bass_track(bass_notes, beats_per_bar):
    track = []
    for note in bass_notes:
        for step in range(2 * beats_per_bar):
            octave_up = 2 if step % 2 else 1
            track += tone(frequency(note) * octave_up, BEAT_SECONDS / 2, triangle, 0.22)
    return track


def notes(*pitches, seconds, shape=square, volume=0.25):
    return [sample for hertz in pitches for sample in tone(hertz, seconds, shape, volume)]


def save(name, samples):
    with wave.open(str(ASSETS / name), "wb") as output:
        output.setnchannels(1)
        output.setsampwidth(2)
        output.setframerate(SAMPLE_RATE)
        output.writeframes(b"".join(struct.pack("<h", int(s * 32767)) for s in samples))


def main():
    for name, (melody, bass_notes, beats_per_bar) in TRACKS.items():
        mixed = zip(melody_track(melody), bass_track(bass_notes, beats_per_bar))
        save(name, [a + b for a, b in mixed])
    save("move.wav", notes(330, seconds=0.03, volume=0.15))
    save("rotate.wav", notes(440, 660, seconds=0.03, volume=0.15))
    save("drop.wav", notes(160, 100, seconds=0.05, shape=triangle, volume=0.5))
    save("clear.wav", notes(523, 659, 784, 1047, seconds=0.07))
    save("gameover.wav", notes(392, 330, 262, 196, seconds=0.18))


if __name__ == "__main__":
    main()

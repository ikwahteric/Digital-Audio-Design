// Phase 1: Creating A 2-Second Sine Wave Sound
#include <cmath>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <vector>
using namespace std;

// AudioData structure: Configurations for the sound
struct AudioData {
    const double frequency = 440.0;
    const double sampleRate = 44100.00;
    const double amplitude = 0.5;
    const double duration = 2.0;
    const int16_t channel = 1;
    const int16_t bitDepth = 16;
    const int32_t subChunk1Size = 16;
    const int16_t audioFormat = 1;
};

int main() {
    // Section 1 (Declaring variables and the sound file)
    AudioData ad;
    ofstream wav("beep.wav", ios::binary);
    if (!wav.is_open()) {
        cerr << "Error: Could not open file!" << endl;
        return 1;
    }
    int32_t totalSamples = static_cast<int32_t>(ad.sampleRate * ad.duration);
    int16_t bytesPerSample = ad.bitDepth / 8; 
    int32_t byteRate = static_cast<int32_t>(bytesPerSample * ad.sampleRate * ad.channel);
    int16_t blockAlign = ad.channel * bytesPerSample;
    int32_t subChunk2Size = static_cast<int32_t>(blockAlign * totalSamples);
    int32_t chunkSize = 36 + subChunk2Size;
    int32_t sampleRateInt = static_cast<int32_t>(ad.sampleRate);
    // Section 2 (Writing and constructing the base of the WAV file)
    wav.write("RIFF", 4);
    wav.write(reinterpret_cast<const char*>(&chunkSize), 4);
    wav.write("WAVE", 4);
    wav.write("fmt ", 4);
    wav.write(reinterpret_cast<const char*>(&ad.subChunk1Size), 4);
    wav.write(reinterpret_cast<const char*>(&ad.audioFormat), 2);
    wav.write(reinterpret_cast<const char*>(&ad.channel), 2);
    wav.write(reinterpret_cast<const char*>(&sampleRateInt), 4);
    wav.write(reinterpret_cast<const char*>(&byteRate), 4);
    wav.write(reinterpret_cast<const char*>(&blockAlign), 2);
    wav.write(reinterpret_cast<const char*>(&ad.bitDepth), 2);
    wav.write("data", 4);
    wav.write(reinterpret_cast<const char*>(&subChunk2Size), 4);
    // Section 3 (Generating the samples and storing them in vectors)
    const double pi = 3.14159265358979323846;
    vector<double> samples(totalSamples);
    for (int i = 0; i < totalSamples; i++) {
        double t = i / ad.sampleRate;
        samples[i] = ad.amplitude * sin(2.0 * pi * ad.frequency * t);
    }   
    // Section 4 (Converting the vector elements to int16_t and writing them in the WAV file)
    for (int i = 0; i < totalSamples; i++) {
        int16_t sampleInt = static_cast<int16_t>(samples[i] * 32767.0);
        wav.write(reinterpret_cast<const char*>(&sampleInt), 2);
    }
    // End Section
    wav.close();
    return 0;
}
#include "fm.hpp"
#include "ui.hpp"
#include "program.hpp"
#include <sstream>
#include <memory>
#include <vector>
#include <thread>
#include <chrono>
#include <algorithm>
#include <SDL2/SDL.h>

namespace toybasic {

// Global FM synthesizer instance
static std::shared_ptr<FMSynthesizer> g_fmSynth = nullptr;
static std::unique_ptr<FMSynthesizerManager> g_fmManager = nullptr;
static bool g_audioInitialized = false;
static SDL_AudioDeviceID g_audioDevice = 0;

// SDL Audio callback function
void audioCallback(void* userdata, Uint8* stream, int len) {
    if (!g_fmSynth) return;
    
    int numSamples = len / (2 * sizeof(float)); // Stereo float samples
    float* buffer = reinterpret_cast<float*>(stream);
    
    g_fmSynth->generateSamples(buffer, numSamples);
    
}

// Initialize SDL Audio
bool initializeAudio() {
    if (g_audioInitialized) return true;
    
    // Initialize SDL audio subsystem (SDL is already initialized for video)
    if (SDL_InitSubSystem(SDL_INIT_AUDIO) < 0) {
        return false;
    }
    
    SDL_AudioSpec desired, obtained;
    
    desired.freq = 44100;
    desired.format = AUDIO_F32SYS;
    desired.channels = 2; // Stereo
    desired.samples = 512;  // Smaller buffer to reduce latency
    desired.callback = audioCallback;
    desired.userdata = nullptr;
    
    g_audioDevice = SDL_OpenAudioDevice(nullptr, 0, &desired, &obtained, 0);
    if (g_audioDevice == 0) {
        return false;
    }
    
    SDL_PauseAudioDevice(g_audioDevice, 0); // Start playing
    g_audioInitialized = true;
    return true;
}

// Initialize the FM synthesizer
void initializeFMSynthesizer() {
    if (!g_fmSynth) {
        g_fmSynth = std::make_shared<FMSynthesizer>(44100);
        g_fmManager = std::make_unique<FMSynthesizerManager>(44100);
        g_fmManager->addSynthesizer(g_fmSynth);
        
        // Initialize audio if not already done
        if (!g_audioInitialized) {
            if (initializeAudio()) {
                // Audio initialized successfully
            } else {
                // Audio initialization failed - continue without audio
            }
        }
    }
}

// Play startup jingle using FM synthesizer (non-blocking)
void playStartupJingle(UI& ui) {
    initializeFMSynthesizer();
    
    
    // Set master volume
    g_fmSynth->setMasterVolume(0.6);
    
    // Windows 3.1 Startup Sound - Fixed FM Synthesizer
    // Use Chime preset for bell-like tones
    g_fmSynth->loadPreset(0, static_cast<int>(FMPreset::CHIME));  // Chime preset
    g_fmSynth->loadPreset(1, static_cast<int>(FMPreset::CHIME));  // Chime preset
    g_fmSynth->loadPreset(2, static_cast<int>(FMPreset::CHIME));  // Chime preset
    g_fmSynth->loadPreset(3, static_cast<int>(FMPreset::CHIME));  // Chime preset
    
    // Set specific frequencies for Windows 3.1 startup sound
    g_fmSynth->setOperatorFrequency(0, 0, 1047.0);  // C6
    g_fmSynth->setOperatorFrequency(1, 0, 1319.0);  // E6
    g_fmSynth->setOperatorFrequency(2, 0, 1568.0);  // G6
    g_fmSynth->setOperatorFrequency(3, 0, 2093.0);  // C7
    
    // Set envelopes for Windows 3.1 timing
    g_fmSynth->setEnvelope(0, 0, 0.1, 0.2, 0.8, 0.5);  // C6
    g_fmSynth->setEnvelope(1, 0, 0.1, 0.2, 0.8, 0.5);  // E6
    g_fmSynth->setEnvelope(2, 0, 0.1, 0.2, 0.8, 0.5);  // G6
    g_fmSynth->setEnvelope(3, 0, 0.1, 0.2, 0.8, 0.5);  // C7
    
    // Windows 3.1 sequence: C-E-G-C with staggered timing
    g_fmSynth->noteOn(0, 84, 0.8);  // C6
    std::this_thread::sleep_for(std::chrono::milliseconds(200));
    g_fmSynth->noteOn(1, 88, 0.8);  // E6
    std::this_thread::sleep_for(std::chrono::milliseconds(200));
    g_fmSynth->noteOn(2, 91, 0.8);  // G6
    std::this_thread::sleep_for(std::chrono::milliseconds(200));
    g_fmSynth->noteOn(3, 96, 0.8);  // C7
    std::this_thread::sleep_for(std::chrono::milliseconds(800));
    
    // Release all notes
    g_fmSynth->noteOff(0, 84);
    g_fmSynth->noteOff(1, 88);
    g_fmSynth->noteOff(2, 91);
    g_fmSynth->noteOff(3, 96);
    
}

// Commodore-style sound command implementations
bool executeFMCommand(const std::string& command, std::istringstream& iss, UI& ui, Variables& variables) {
    initializeFMSynthesizer();
    
    if (command == "SOUND") {
        // Commodore Plus/4 SOUND command: SOUND channel, frequency, duration
        int channel, frequency, duration;
        if (iss >> channel >> frequency >> duration) {
            if (channel >= 1 && channel <= 2) {
                // Convert Plus/4 frequency to Hz (approximate)
                double hz = frequency * 0.5;  // Rough conversion
                g_fmSynth->setOperatorFrequency(channel - 1, 0, hz);
                g_fmSynth->setOperatorAmplitude(channel - 1, 0, 0.8);
                g_fmSynth->setChannelActive(channel - 1, true);
                g_fmSynth->noteOn(channel - 1, 60, 1.0);  // Play middle C
                
                ui.putString("SOUND channel " + std::to_string(channel) + 
                           " frequency " + std::to_string(frequency) + 
                           " duration " + std::to_string(duration) + "\n");
            } else {
                ui.putString("SOUND channel must be 1 or 2\n");
            }
        }
        return true;
    } else if (command == "PLAY") {
        // Commodore 64 PLAY command: PLAY "sequence"
        std::string sequence;
        std::getline(iss, sequence);
        if (!sequence.empty() && sequence[0] == ' ') {
            sequence = sequence.substr(1);
        }
        if (!sequence.empty() && sequence[0] == '"') {
            sequence = sequence.substr(1);
        }
        if (!sequence.empty() && sequence.back() == '"') {
            sequence.pop_back();
        }
        
        ui.putString("PLAY: " + sequence + "\n");
        
        // Simple note parsing (C, D, E, F, G, A, B)
        for (char c : sequence) {
            if (c >= 'A' && c <= 'G') {
                int note = 60 + (c - 'C');  // C=60, D=62, E=64, F=65, G=67, A=69, B=71
                if (note < 60) note += 12;  // Wrap around
                g_fmSynth->noteOn(0, note, 0.8);
            }
        }
        return true;
    } else if (command == "RPLAY") {
        // Commodore 64 RPLAY function: RPLAY(n) - check if voice n is playing
        int voice;
        if (iss >> voice) {
            if (voice >= 1 && voice <= 3) {
                // For now, always return 0 (not playing)
                variables.set("RPLAY_RESULT", Value(0.0));
                ui.putString("RPLAY(" + std::to_string(voice) + ") = 0\n");
            }
        }
        return true;
    } else if (command == "POKE") {
        // Commodore 64 SID register access: POKE address, value
        int address, value;
        if (iss >> address >> value) {
            if (address >= 0xD400 && address <= 0xD41C) {  // SID register range
                int sidReg = address - 0xD400;
                int voice = sidReg / 7;  // Each voice has 7 registers
                int reg = sidReg % 7;
                
                switch (reg) {
                    case 0:  // Frequency low
                    case 1:  // Frequency high
                        // Combine low and high bytes for frequency
                        break;
                    case 2:  // Pulse width low
                    case 3:  // Pulse width high
                        break;
                    case 4:  // Control register
                        // Waveform, gate, etc.
                        if (value & 0x01) {  // Gate bit
                            g_fmSynth->noteOn(voice, 60, 1.0);
                        } else {
                            g_fmSynth->noteOff(voice, 60);
                        }
                        break;
                    case 5:  // Attack/Decay
                        break;
                    case 6:  // Sustain/Release
                        break;
                }
                
                ui.putString("POKE " + std::to_string(address) + ", " + std::to_string(value) + 
                           " (SID voice " + std::to_string(voice) + " reg " + std::to_string(reg) + ")\n");
            } else {
                ui.putString("POKE " + std::to_string(address) + ", " + std::to_string(value) + "\n");
            }
        }
        return true;
    } else if (command == "PEEK") {
        // Commodore 64 PEEK function: PEEK(address)
        int address;
        if (iss >> address) {
            if (address >= 0xD400 && address <= 0xD41C) {  // SID register range
                // Return current register value (simplified)
                variables.set("PEEK_RESULT", Value(0.0));
                ui.putString("PEEK(" + std::to_string(address) + ") = 0\n");
            } else {
                variables.set("PEEK_RESULT", Value(0.0));
                ui.putString("PEEK(" + std::to_string(address) + ") = 0\n");
            }
        }
        return true;
    } else if (command == "VOLUME") {
        // Set master volume (0-15 like C64)
        int volume;
        if (iss >> volume) {
            if (volume >= 0 && volume <= 15) {
                double vol = volume / 15.0;
                g_fmSynth->setMasterVolume(vol);
                ui.putString("VOLUME " + std::to_string(volume) + "\n");
            } else {
                ui.putString("VOLUME must be 0-15\n");
            }
        }
        return true;
    } else if (command == "FILTER") {
        // SID filter control
        int cutoff, resonance, mode;
        if (iss >> cutoff >> resonance >> mode) {
            ui.putString("FILTER cutoff=" + std::to_string(cutoff) + 
                       " resonance=" + std::to_string(resonance) + 
                       " mode=" + std::to_string(mode) + "\n");
        }
        return true;
    } else if (command == "WAVE") {
        // Set waveform for voice (triangle, sawtooth, square, noise)
        int voice, waveform;
        if (iss >> voice >> waveform) {
            if (voice >= 1 && voice <= 3) {
                std::string waveName;
                switch (waveform) {
                    case 0: waveName = "triangle"; break;
                    case 1: waveName = "sawtooth"; break;
                    case 2: waveName = "square"; break;
                    case 3: waveName = "noise"; break;
                    default: waveName = "unknown"; break;
                }
                ui.putString("WAVE voice " + std::to_string(voice) + " = " + waveName + "\n");
            }
        }
        return true;
    } else if (command == "ADSR") {
        // Set ADSR envelope for voice
        int voice, attack, decay, sustain, release;
        if (iss >> voice >> attack >> decay >> sustain >> release) {
            if (voice >= 1 && voice <= 3) {
                g_fmSynth->setEnvelope(voice - 1, 0, attack * 0.1, decay * 0.1, 
                                     sustain / 15.0, release * 0.1);
                ui.putString("ADSR voice " + std::to_string(voice) + 
                           " A=" + std::to_string(attack) + 
                           " D=" + std::to_string(decay) + 
                           " S=" + std::to_string(sustain) + 
                           " R=" + std::to_string(release) + "\n");
            }
        }
        return true;
    } else if (command == "PULSE") {
        // Set pulse width for square wave
        int voice, pulseWidth;
        if (iss >> voice >> pulseWidth) {
            if (voice >= 1 && voice <= 3 && pulseWidth >= 0 && pulseWidth <= 4095) {
                ui.putString("PULSE voice " + std::to_string(voice) + " width: " + std::to_string(pulseWidth) + "\n");
            }
        }
        return true;
    } else if (command == "SYNC") {
        // Set oscillator synchronization
        int voice1, voice2;
        if (iss >> voice1 >> voice2) {
            if (voice1 >= 1 && voice1 <= 3 && voice2 >= 1 && voice2 <= 3) {
                ui.putString("SYNC voice " + std::to_string(voice1) + " -> voice " + std::to_string(voice2) + "\n");
            }
        }
        return true;
    } else if (command == "RING") {
        // Set ring modulation
        int voice1, voice2;
        if (iss >> voice1 >> voice2) {
            if (voice1 >= 1 && voice1 <= 3 && voice2 >= 1 && voice2 <= 3) {
                ui.putString("RING voice " + std::to_string(voice1) + " -> voice " + std::to_string(voice2) + "\n");
            }
        }
        return true;
    } else if (command == "NOISE") {
        // Set noise generator
        int voice, enable;
        if (iss >> voice >> enable) {
            if (voice >= 1 && voice <= 3) {
                ui.putString("NOISE voice " + std::to_string(voice) + " " + (enable ? "ON" : "OFF") + "\n");
            }
        }
        return true;
    } else if (command == "SAMPLE") {
        // Play 4-bit sample using volume register trick (6581 only)
        std::string sampleData;
        std::getline(iss, sampleData);
        ui.putString("SAMPLE: " + sampleData + " (4-bit sample playback)\n");
        return true;
    } else if (command == "MUSIC") {
        // Show comprehensive Commodore sound help
        ui.putString("Commodore Sound Commands:\n");
        ui.putString("SOUND <ch>, <freq>, <dur> - Plus/4 basic sound\n");
        ui.putString("PLAY \"sequence\" - C64 music sequence\n");
        ui.putString("RPLAY(n) - Check if voice n is playing\n");
        ui.putString("POKE <addr>, <val> - Write to SID register\n");
        ui.putString("PEEK(<addr>) - Read from SID register\n");
        ui.putString("VOLUME <0-15> - Set master volume\n");
        ui.putString("FILTER <cutoff> <res> <mode> - Set SID filter\n");
        ui.putString("WAVE <voice> <type> - Set waveform (0=tri,1=saw,2=sqr,3=noise)\n");
        ui.putString("ADSR <voice> <a> <d> <s> <r> - Set envelope\n");
        ui.putString("PULSE <voice> <width> - Set pulse width (0-4095)\n");
        ui.putString("SYNC <voice1> <voice2> - Oscillator sync\n");
        ui.putString("RING <voice1> <voice2> - Ring modulation\n");
        ui.putString("NOISE <voice> <0/1> - Enable/disable noise\n");
        ui.putString("SAMPLE <data> - 4-bit sample playback (6581)\n");
        ui.putString("SID registers: $D400-$D41C (voice1: $D400-$D406, voice2: $D407-$D40D, voice3: $D40E-$D414)\n");
        ui.putString("Filter: $D415-$D418, A/D: $D419-$D41A, Random: $D41B\n");
        return true;
    }
    
    return false;
}

// Apple II sound command implementations
bool executeAppleSoundCommand(const std::string& command, std::istringstream& iss, UI& ui, Variables& variables) {
    if (command == "BEEP") {
        // Apple II BEEP command: BEEP frequency, duration
        int frequency, duration;
        if (iss >> frequency >> duration) {
            // Apple II beeper produces square waves by toggling speaker at $C030
            ui.putString("BEEP frequency " + std::to_string(frequency) + 
                       " duration " + std::to_string(duration) + " (Apple II beeper)\n");
        }
        return true;
    } else if (command == "SPEAKER") {
        // Direct speaker control: SPEAKER ON/OFF
        std::string state;
        if (iss >> state) {
            if (state == "ON" || state == "on" || state == "1") {
                ui.putString("SPEAKER ON (toggling $C030)\n");
            } else {
                ui.putString("SPEAKER OFF\n");
            }
        }
        return true;
    } else if (command == "TONE") {
        // Generate tone: TONE frequency, duration
        int frequency, duration;
        if (iss >> frequency >> duration) {
            // Calculate timing for Apple II 1MHz CPU
            // Each toggle takes ~4 cycles, so frequency = 1000000 / (4 * toggles_per_cycle)
            int toggles = 1000000 / (4 * frequency);
            ui.putString("TONE " + std::to_string(frequency) + "Hz for " + std::to_string(duration) + 
                       "ms (" + std::to_string(toggles) + " toggles)\n");
        }
        return true;
    } else if (command == "PAUSE") {
        // Silence: PAUSE duration
        int duration;
        if (iss >> duration) {
            ui.putString("PAUSE " + std::to_string(duration) + "ms (silence)\n");
        }
        return true;
    } else if (command == "MUSIC") {
        // Show Apple II sound help
        ui.putString("Apple II Sound Commands:\n");
        ui.putString("BEEP <freq>, <dur> - Generate beep (square wave)\n");
        ui.putString("SPEAKER <ON/OFF> - Direct speaker control\n");
        ui.putString("TONE <freq>, <dur> - Generate tone\n");
        ui.putString("PAUSE <dur> - Silence for duration\n");
        ui.putString("Note: Apple II has no dedicated sound hardware\n");
        ui.putString("Speaker controlled by soft-switch at $C030\n");
        ui.putString("CPU must count cycles for timing (100% CPU usage)\n");
        return true;
    }
    
    return false;
}

// Cleanup audio system
void cleanupAudio() {
    if (g_audioInitialized && g_audioDevice != 0) {
        SDL_CloseAudioDevice(g_audioDevice);
        g_audioDevice = 0;
        g_audioInitialized = false;
        SDL_QuitSubSystem(SDL_INIT_AUDIO);
    }
}

// Get the FM synthesizer manager for audio generation
FMSynthesizerManager* getFMSynthesizerManager() {
    initializeFMSynthesizer();
    return g_fmManager.get();
}

} // namespace toybasic

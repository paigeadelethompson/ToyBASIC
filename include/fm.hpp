#pragma once

#include <vector>
#include <array>
#include <cmath>
#include <memory>

namespace toybasic {

// Preset enumeration for easy access
enum class FMPreset {
    SINE_WAVE = 0,      // Pure sine wave
    FM_BELL = 1,        // Classic FM bell sound
    BASS = 2,           // Deep bass sound
    LEAD = 3,           // Lead synth sound
    PAD = 4,            // Pad/string sound
    PLUCK = 5,          // Plucked string
    BRASS = 6,          // Brass instrument
    STRING = 7,         // String ensemble
    ORGAN = 8,          // Hammond organ
    CHIME = 9,          // Bell chime
    BASS_DRUM = 10,     // Kick drum
    SNARE = 11,         // Snare drum
    HI_HAT = 12,        // Hi-hat cymbal
    TOM = 13,           // Tom drum
    CRASH = 14,         // Crash cymbal
    CUSTOM = 15,        // User custom preset
    // Additional presets
    PIANO = 16,         // Piano-like sound
    FLUTE = 17,         // Flute sound
    SAXOPHONE = 18,     // Saxophone
    GUITAR = 19,        // Electric guitar
    SYNTH_BASS = 20,    // Synth bass
    ARPEGGIATOR = 21,   // Arpeggiated sound
    PAD_SWEEP = 22,     // Sweeping pad
    NOISE = 23,         // Noise generator
    MAX_PRESETS = 24
};

// FM Synthesizer with 8 channels, 4 operators per channel
class FMSynthesizer {
public:
    // Constructor
    FMSynthesizer(int sampleRate = 44100);
    
    // Destructor
    ~FMSynthesizer();
    
    // Channel management
    void setChannelActive(int channel, bool active);
    bool isChannelActive(int channel) const;
    
    // Operator configuration
    void setOperatorFrequency(int channel, int opIndex, double frequency);
    void setOperatorAmplitude(int channel, int opIndex, double amplitude);
    void setOperatorPhase(int channel, int opIndex, double phase);
    void setOperatorModulationIndex(int channel, int opIndex, double index);
    
    // Algorithm configuration (determines how operators modulate each other)
    void setAlgorithm(int channel, int algorithm);
    
    // Envelope configuration
    void setEnvelope(int channel, int opIndex, double attack, double decay, 
                    double sustain, double release);
    void triggerEnvelope(int channel, int opIndex, bool on);
    
    // Global parameters
    void setMasterVolume(double volume);
    void setSampleRate(int sampleRate);
    
    // Audio generation
    void generateSamples(float* buffer, int numSamples);
    void generateSample(float& left, float& right);
    
    // Preset configurations
    void loadPreset(int channel, int preset);
    void setPreset(int preset, const std::vector<double>& frequencies,
                   const std::vector<double>& amplitudes,
                   const std::vector<double>& modulationIndices,
                   int algorithm);
    
    // Real-time control
    void setPitchBend(int channel, double bend);
    void setModulationWheel(int channel, double mod);
    void setVelocity(int channel, double velocity);
    
    // Voice management
    void noteOn(int channel, int note, double velocity = 1.0);
    void noteOff(int channel, int note);
    void allNotesOff(int channel);
    
    // Effects
    void setReverb(double amount);
    void setChorus(double amount);
    void setDistortion(double amount);

private:
    // Operator structure
    struct Operator {
        double frequency = 440.0;
        double amplitude = 0.5;
        double phase = 0.0;
        double modulationIndex = 1.0;
        double output = 0.0;
        
        // Envelope parameters
        double attack = 0.01;
        double decay = 0.1;
        double sustain = 0.7;
        double release = 0.3;
        
        // Envelope state
        enum EnvelopeState {
            ATTACK, DECAY, SUSTAIN, RELEASE, OFF
        } envelopeState = OFF;
        
        double envelopeLevel = 0.0;
        double envelopeTime = 0.0;
        double envelopeTarget = 0.0;
        
        // Modulation
        double pitchBend = 1.0;
        double modulationWheel = 0.0;
        double velocity = 1.0;
        
        // Phase accumulator
        double phaseAccumulator = 0.0;
        double phaseIncrement = 0.0;
    };
    
    // Channel structure
    struct Channel {
        std::array<Operator, 4> operators;
        bool active = false;
        int algorithm = 0;  // 0-7, determines modulation routing
        double masterVolume = 1.0;
        
        // Current note
        int currentNote = -1;
        double currentVelocity = 1.0;
        
        // Effects
        double reverbAmount = 0.0;
        double chorusAmount = 0.0;
        double distortionAmount = 0.0;
    };
    
    // Member variables
    std::array<Channel, 8> channels_;
    int sampleRate_;
    double masterVolume_;
    double timeStep_;
    
    // Preset storage
    struct Preset {
        std::vector<double> frequencies;
        std::vector<double> amplitudes;
        std::vector<double> modulationIndices;
        int algorithm;
    };
    std::array<Preset, 24> presets_;
    
    // Effects
    double reverbAmount_;
    double chorusAmount_;
    double distortionAmount_;
    
    // Helper functions
    void updateOperatorPhase(Operator& op);
    void updateEnvelope(Operator& op);
    double generateOperatorOutput(Operator& op, double modulation = 0.0);
    double applyEffects(double sample, int channel);
    
    // Algorithm implementations
    double processAlgorithm0(Channel& channel);  // 1->2->3->4
    double processAlgorithm1(Channel& channel);  // 1+2->3->4
    double processAlgorithm2(Channel& channel);  // 1->2+3->4
    double processAlgorithm3(Channel& channel);  // 1+2+3->4
    double processAlgorithm4(Channel& channel);  // 1->2, 1->3->4
    double processAlgorithm5(Channel& channel);  // 1+2->3, 1->4
    double processAlgorithm6(Channel& channel);  // 1->2, 3->4
    double processAlgorithm7(Channel& channel);  // 1+2+3+4 (parallel)
    
    // Envelope calculation
    double calculateEnvelopeLevel(const Operator& op);
    
    // Note to frequency conversion
    double noteToFrequency(int note);
    
    // Initialize presets
    void initializePresets();
};

// FM Synthesizer Manager - handles multiple synthesizers and routing
class FMSynthesizerManager {
public:
    FMSynthesizerManager(int sampleRate = 44100);
    ~FMSynthesizerManager();
    
    // Synthesizer management
    void addSynthesizer(std::shared_ptr<FMSynthesizer> synth);
    void removeSynthesizer(std::shared_ptr<FMSynthesizer> synth);
    
    // Audio generation
    void generateSamples(float* buffer, int numSamples);
    
    // Global controls
    void setMasterVolume(double volume);
    void setSampleRate(int sampleRate);
    
    // MIDI-like interface
    void noteOn(int channel, int note, double velocity = 1.0);
    void noteOff(int channel, int note);
    void controlChange(int channel, int controller, double value);
    void programChange(int channel, int program);
    
    // Effects
    void setGlobalReverb(double amount);
    void setGlobalChorus(double amount);
    void setGlobalDistortion(double amount);

private:
    std::vector<std::shared_ptr<FMSynthesizer>> synthesizers_;
    int sampleRate_;
    double masterVolume_;
    
    // Global effects
    double globalReverb_;
    double globalChorus_;
    double globalDistortion_;
    
    // MIDI state
    std::array<int, 16> currentPrograms_;
    std::array<double, 16> channelVolumes_;
    std::array<double, 16> channelPitchBends_;
    std::array<double, 16> channelModulations_;
};

} // namespace toybasic

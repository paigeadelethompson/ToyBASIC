#include "fm.hpp"
#include <algorithm>
#include <cstring>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

namespace toybasic {

// Constructor
FMSynthesizer::FMSynthesizer(int sampleRate) 
    : sampleRate_(sampleRate), masterVolume_(1.0), timeStep_(1.0 / sampleRate),
      reverbAmount_(0.0), chorusAmount_(0.0), distortionAmount_(0.0) {
    initializePresets();
}

// Destructor
FMSynthesizer::~FMSynthesizer() {
}

// Channel management
void FMSynthesizer::setChannelActive(int channel, bool active) {
    if (channel >= 0 && channel < 8) {
        channels_[channel].active = active;
    }
}

bool FMSynthesizer::isChannelActive(int channel) const {
    if (channel >= 0 && channel < 8) {
        return channels_[channel].active;
    }
    return false;
}

// Operator configuration
void FMSynthesizer::setOperatorFrequency(int channel, int opIndex, double frequency) {
    if (channel >= 0 && channel < 8 && opIndex >= 0 && opIndex < 4) {
        channels_[channel].operators[opIndex].frequency = frequency;
        channels_[channel].operators[opIndex].phaseIncrement = 
            2.0 * M_PI * frequency / sampleRate_;
    }
}

void FMSynthesizer::setOperatorAmplitude(int channel, int opIndex, double amplitude) {
    if (channel >= 0 && channel < 8 && opIndex >= 0 && opIndex < 4) {
        channels_[channel].operators[opIndex].amplitude = 
            std::clamp(amplitude, 0.0, 1.0);
    }
}

void FMSynthesizer::setOperatorPhase(int channel, int opIndex, double phase) {
    if (channel >= 0 && channel < 8 && opIndex >= 0 && opIndex < 4) {
        channels_[channel].operators[opIndex].phase = phase;
    }
}

void FMSynthesizer::setOperatorModulationIndex(int channel, int opIndex, double index) {
    if (channel >= 0 && channel < 8 && opIndex >= 0 && opIndex < 4) {
        channels_[channel].operators[opIndex].modulationIndex = index;
    }
}

// Algorithm configuration
void FMSynthesizer::setAlgorithm(int channel, int algorithm) {
    if (channel >= 0 && channel < 8 && algorithm >= 0 && algorithm < 8) {
        channels_[channel].algorithm = algorithm;
    }
}

// Envelope configuration
void FMSynthesizer::setEnvelope(int channel, int opIndex, double attack, double decay, 
                                double sustain, double release) {
    if (channel >= 0 && channel < 8 && opIndex >= 0 && opIndex < 4) {
        auto& op = channels_[channel].operators[opIndex];
        op.attack = std::max(0.001, attack);
        op.decay = std::max(0.001, decay);
        op.sustain = std::clamp(sustain, 0.0, 1.0);
        op.release = std::max(0.001, release);
    }
}

void FMSynthesizer::triggerEnvelope(int channel, int opIndex, bool on) {
    if (channel >= 0 && channel < 8 && opIndex >= 0 && opIndex < 4) {
        auto& op = channels_[channel].operators[opIndex];
        if (on) {
            op.envelopeState = Operator::ATTACK;
            op.envelopeTime = 0.0;
            op.envelopeTarget = 1.0;
        } else {
            op.envelopeState = Operator::RELEASE;
            op.envelopeTime = 0.0;
            op.envelopeTarget = 0.0;
        }
    }
}

// Global parameters
void FMSynthesizer::setMasterVolume(double volume) {
    masterVolume_ = std::clamp(volume, 0.0, 1.0);
}

void FMSynthesizer::setSampleRate(int sampleRate) {
    sampleRate_ = sampleRate;
    timeStep_ = 1.0 / sampleRate;
    
    // Update all phase increments
    for (auto& channel : channels_) {
        for (auto& op : channel.operators) {
            op.phaseIncrement = 2.0 * M_PI * op.frequency / sampleRate_;
        }
    }
}

// Audio generation
void FMSynthesizer::generateSamples(float* buffer, int numSamples) {
    for (int i = 0; i < numSamples; i += 2) {
        float left = 0.0f, right = 0.0f;
        generateSample(left, right);
        
        buffer[i] = left * masterVolume_;
        buffer[i + 1] = right * masterVolume_;
    }
}

void FMSynthesizer::generateSample(float& left, float& right) {
    double leftSample = 0.0, rightSample = 0.0;
    
    for (int ch = 0; ch < 8; ch++) {
        if (!channels_[ch].active) continue;
        
        // Update envelopes for all operators in this channel
        for (int op = 0; op < 4; op++) {
            updateEnvelope(channels_[ch].operators[op]);
        }
        
        double channelOutput = 0.0;
        
        // Process based on algorithm
        switch (channels_[ch].algorithm) {
            case 0: channelOutput = processAlgorithm0(channels_[ch]); break;
            case 1: channelOutput = processAlgorithm1(channels_[ch]); break;
            case 2: channelOutput = processAlgorithm2(channels_[ch]); break;
            case 3: channelOutput = processAlgorithm3(channels_[ch]); break;
            case 4: channelOutput = processAlgorithm4(channels_[ch]); break;
            case 5: channelOutput = processAlgorithm5(channels_[ch]); break;
            case 6: channelOutput = processAlgorithm6(channels_[ch]); break;
            case 7: channelOutput = processAlgorithm7(channels_[ch]); break;
        }
        
        // Apply effects
        channelOutput = applyEffects(channelOutput, ch);
        
        // Update operators
        for (auto& op : channels_[ch].operators) {
            updateOperatorPhase(op);
        }
        
        // Pan to stereo (simple left/right distribution)
        double pan = (ch % 2 == 0) ? -0.5 : 0.5;  // Alternate channels
        leftSample += channelOutput * (0.5 - pan);
        rightSample += channelOutput * (0.5 + pan);
    }
    
    left = static_cast<float>(leftSample);
    right = static_cast<float>(rightSample);
}

// Preset management
void FMSynthesizer::loadPreset(int channel, int preset) {
    if (channel >= 0 && channel < 8 && preset >= 0 && preset < 16) {
        const auto& p = presets_[preset];
        
        for (int op = 0; op < 4; op++) {
            if (op < p.frequencies.size()) {
                setOperatorFrequency(channel, op, p.frequencies[op]);
            }
            if (op < p.amplitudes.size()) {
                setOperatorAmplitude(channel, op, p.amplitudes[op]);
            }
            if (op < p.modulationIndices.size()) {
                setOperatorModulationIndex(channel, op, p.modulationIndices[op]);
            }
        }
        
        setAlgorithm(channel, p.algorithm);
    }
}

void FMSynthesizer::setPreset(int preset, const std::vector<double>& frequencies,
                              const std::vector<double>& amplitudes,
                              const std::vector<double>& modulationIndices,
                              int algorithm) {
    if (preset >= 0 && preset < 16) {
        presets_[preset].frequencies = frequencies;
        presets_[preset].amplitudes = amplitudes;
        presets_[preset].modulationIndices = modulationIndices;
        presets_[preset].algorithm = algorithm;
    }
}

// Real-time control
void FMSynthesizer::setPitchBend(int channel, double bend) {
    if (channel >= 0 && channel < 8) {
        for (auto& op : channels_[channel].operators) {
            op.pitchBend = bend;
            op.phaseIncrement = 2.0 * M_PI * op.frequency * bend / sampleRate_;
        }
    }
}

void FMSynthesizer::setModulationWheel(int channel, double mod) {
    if (channel >= 0 && channel < 8) {
        for (auto& op : channels_[channel].operators) {
            op.modulationWheel = mod;
        }
    }
}

void FMSynthesizer::setVelocity(int channel, double velocity) {
    if (channel >= 0 && channel < 8) {
        channels_[channel].currentVelocity = std::clamp(velocity, 0.0, 1.0);
        for (auto& op : channels_[channel].operators) {
            op.velocity = velocity;
        }
    }
}

// Voice management
void FMSynthesizer::noteOn(int channel, int note, double velocity) {
    if (channel >= 0 && channel < 8) {
        channels_[channel].currentNote = note;
        channels_[channel].currentVelocity = velocity;
        
        // Don't overwrite frequencies - just trigger envelopes
        for (int op = 0; op < 4; op++) {
            triggerEnvelope(channel, op, true);
        }
        setChannelActive(channel, true);
    }
}

void FMSynthesizer::noteOff(int channel, int note) {
    if (channel >= 0 && channel < 8 && channels_[channel].currentNote == note) {
        for (int op = 0; op < 4; op++) {
            triggerEnvelope(channel, op, false);
        }
    }
}

void FMSynthesizer::allNotesOff(int channel) {
    if (channel >= 0 && channel < 8) {
        for (int op = 0; op < 4; op++) {
            triggerEnvelope(channel, op, false);
        }
        channels_[channel].currentNote = -1;
    }
}

// Effects
void FMSynthesizer::setReverb(double amount) {
    reverbAmount_ = std::clamp(amount, 0.0, 1.0);
}

void FMSynthesizer::setChorus(double amount) {
    chorusAmount_ = std::clamp(amount, 0.0, 1.0);
}

void FMSynthesizer::setDistortion(double amount) {
    distortionAmount_ = std::clamp(amount, 0.0, 1.0);
}

// Helper functions
void FMSynthesizer::updateOperatorPhase(Operator& op) {
    op.phaseAccumulator += op.phaseIncrement * op.pitchBend;
    if (op.phaseAccumulator >= 2.0 * M_PI) {
        op.phaseAccumulator -= 2.0 * M_PI;
    }
    op.phase = op.phaseAccumulator;
}

void FMSynthesizer::updateEnvelope(Operator& op) {
    op.envelopeTime += timeStep_;
    
    switch (op.envelopeState) {
        case Operator::ATTACK:
            op.envelopeLevel = op.envelopeTime / op.attack;
            if (op.envelopeLevel >= 1.0) {
                op.envelopeLevel = 1.0;
                op.envelopeState = Operator::DECAY;
                op.envelopeTime = 0.0;
            }
            break;
            
        case Operator::DECAY:
            op.envelopeLevel = 1.0 - (op.envelopeTime / op.decay) * (1.0 - op.sustain);
            if (op.envelopeLevel <= op.sustain) {
                op.envelopeLevel = op.sustain;
                op.envelopeState = Operator::SUSTAIN;
            }
            break;
            
        case Operator::SUSTAIN:
            op.envelopeLevel = op.sustain;
            break;
            
        case Operator::RELEASE:
            op.envelopeLevel = op.sustain * (1.0 - op.envelopeTime / op.release);
            if (op.envelopeLevel <= 0.0) {
                op.envelopeLevel = 0.0;
                op.envelopeState = Operator::OFF;
            }
            break;
            
        case Operator::OFF:
            op.envelopeLevel = 0.0;
            break;
    }
}

double FMSynthesizer::generateOperatorOutput(Operator& op, double modulation) {
    double output = sin(op.phase + modulation * op.modulationIndex);
    return output * op.amplitude * op.envelopeLevel * op.velocity;
}

double FMSynthesizer::applyEffects(double sample, int channel) {
    // Simple distortion
    if (distortionAmount_ > 0.0) {
        sample = tanh(sample * (1.0 + distortionAmount_ * 10.0));
    }
    
    // Simple chorus (slight pitch modulation)
    if (chorusAmount_ > 0.0) {
        double chorusMod = sin(2.0 * M_PI * 0.5 * timeStep_) * chorusAmount_ * 0.1;
        sample *= (1.0 + chorusMod);
    }
    
    // Simple reverb (basic delay)
    if (reverbAmount_ > 0.0) {
        // This is a very basic reverb - in a real implementation you'd use
        // proper delay lines and filtering
        sample *= (1.0 + reverbAmount_ * 0.3);
    }
    
    return sample;
}

// Algorithm implementations
double FMSynthesizer::processAlgorithm0(Channel& channel) {
    // 1->2->3->4 (serial)
    auto& ops = channel.operators;
    double mod1 = generateOperatorOutput(ops[0], 0.0);
    double mod2 = generateOperatorOutput(ops[1], mod1);
    double mod3 = generateOperatorOutput(ops[2], mod2);
    return generateOperatorOutput(ops[3], mod3);
}

double FMSynthesizer::processAlgorithm1(Channel& channel) {
    // 1->2 (simple modulation)
    auto& ops = channel.operators;
    double mod1 = generateOperatorOutput(ops[0], 0.0);
    return generateOperatorOutput(ops[1], mod1);
}

double FMSynthesizer::processAlgorithm2(Channel& channel) {
    // 1->2+3->4
    auto& ops = channel.operators;
    double mod1 = generateOperatorOutput(ops[0], 0.0);
    double mod2 = generateOperatorOutput(ops[1], mod1);
    double mod3 = generateOperatorOutput(ops[2], mod1);
    return generateOperatorOutput(ops[3], mod2 + mod3);
}

double FMSynthesizer::processAlgorithm3(Channel& channel) {
    // 1+2+3->4
    auto& ops = channel.operators;
    double mod1 = generateOperatorOutput(ops[0], 0.0);
    double mod2 = generateOperatorOutput(ops[1], 0.0);
    double mod3 = generateOperatorOutput(ops[2], 0.0);
    return generateOperatorOutput(ops[3], mod1 + mod2 + mod3);
}

double FMSynthesizer::processAlgorithm4(Channel& channel) {
    // 1->2, 1->3->4
    auto& ops = channel.operators;
    double mod1 = generateOperatorOutput(ops[0], 0.0);
    double mod2 = generateOperatorOutput(ops[1], mod1);
    double mod3 = generateOperatorOutput(ops[2], mod1);
    double mod4 = generateOperatorOutput(ops[3], mod3);
    return mod2 + mod4;
}

double FMSynthesizer::processAlgorithm5(Channel& channel) {
    // 1+2->3, 1->4
    auto& ops = channel.operators;
    double mod1 = generateOperatorOutput(ops[0], 0.0);
    double mod2 = generateOperatorOutput(ops[1], 0.0);
    double mod3 = generateOperatorOutput(ops[2], mod1 + mod2);
    double mod4 = generateOperatorOutput(ops[3], mod1);
    return mod3 + mod4;
}

double FMSynthesizer::processAlgorithm6(Channel& channel) {
    // 1->2, 3->4
    auto& ops = channel.operators;
    double mod1 = generateOperatorOutput(ops[0], 0.0);
    double mod2 = generateOperatorOutput(ops[1], mod1);
    double mod3 = generateOperatorOutput(ops[2], 0.0);
    double mod4 = generateOperatorOutput(ops[3], mod3);
    return mod2 + mod4;
}

double FMSynthesizer::processAlgorithm7(Channel& channel) {
    // 1+2+3+4 (parallel)
    auto& ops = channel.operators;
    double mod1 = generateOperatorOutput(ops[0], 0.0);
    double mod2 = generateOperatorOutput(ops[1], 0.0);
    double mod3 = generateOperatorOutput(ops[2], 0.0);
    double mod4 = generateOperatorOutput(ops[3], 0.0);
    return mod1 + mod2 + mod3 + mod4;
}

double FMSynthesizer::calculateEnvelopeLevel(const Operator& op) {
    return op.envelopeLevel;
}

double FMSynthesizer::noteToFrequency(int note) {
    // A4 = 440 Hz, MIDI note 69
    return 440.0 * pow(2.0, (note - 69) / 12.0);
}

void FMSynthesizer::initializePresets() {
    // Preset 0: Sine Wave - Pure sine wave, no modulation
    presets_[0] = {{440.0, 0.0, 0.0, 0.0}, {1.0, 0.0, 0.0, 0.0}, {0.0, 0.0, 0.0, 0.0}, 7};
    
    // Preset 1: FM Bell - Classic FM bell with carrier + modulator
    presets_[1] = {{440.0, 880.0, 0.0, 0.0}, {0.0, 0.8, 0.0, 0.0}, {0.0, 2.5, 0.0, 0.0}, 1};
    
    // Preset 2: Bass - Deep bass with subharmonic
    presets_[2] = {{110.0, 55.0, 0.0, 0.0}, {0.0, 0.6, 0.0, 0.0}, {0.0, 1.2, 0.0, 0.0}, 1};
    
    // Preset 3: Lead - Bright lead with multiple harmonics
    presets_[3] = {{440.0, 880.0, 1320.0, 0.0}, {0.0, 0.7, 0.5, 0.0}, {0.0, 1.8, 0.8, 0.0}, 0};
    
    // Preset 4: Pad - Rich pad with multiple operators
    presets_[4] = {{220.0, 330.0, 440.0, 550.0}, {0.0, 0.5, 0.4, 0.3}, {0.0, 0.3, 0.2, 0.1}, 7};
    
    // Preset 5: Pluck - Sharp attack with quick decay
    presets_[5] = {{440.0, 880.0, 0.0, 0.0}, {0.0, 0.9, 0.0, 0.0}, {0.0, 4.0, 0.0, 0.0}, 1};
    
    // Preset 6: Brass - Bright brass with formant filtering
    presets_[6] = {{220.0, 440.0, 660.0, 0.0}, {0.0, 0.8, 0.6, 0.0}, {0.0, 2.2, 1.5, 0.0}, 0};
    
    // Preset 7: String - String ensemble with harmonics
    presets_[7] = {{440.0, 880.0, 1320.0, 1760.0}, {0.0, 0.6, 0.4, 0.3}, {0.0, 0.2, 0.1, 0.05}, 7};
    
    // Preset 8: Organ - Hammond organ with drawbars
    presets_[8] = {{220.0, 440.0, 660.0, 880.0}, {0.0, 0.8, 0.6, 0.4}, {0.0, 0.0, 0.0, 0.0}, 7};
    
    // Preset 9: Chime - Bell-like chime with harmonics
    presets_[9] = {{880.0, 1760.0, 2640.0, 0.0}, {0.0, 0.7, 0.5, 0.0}, {0.0, 0.8, 0.4, 0.0}, 0};
    
    // Preset 10: Bass Drum - Kick drum with pitch envelope
    presets_[10] = {{60.0, 120.0, 0.0, 0.0}, {0.0, 1.0, 0.0, 0.0}, {0.0, 8.0, 0.0, 0.0}, 1};
    
    // Preset 11: Snare - Snare drum with noise component
    presets_[11] = {{200.0, 400.0, 0.0, 0.0}, {0.0, 0.8, 0.0, 0.0}, {0.0, 3.5, 0.0, 0.0}, 1};
    
    // Preset 12: Hi-hat - High frequency noise
    presets_[12] = {{8000.0, 12000.0, 0.0, 0.0}, {0.0, 0.4, 0.0, 0.0}, {0.0, 2.0, 0.0, 0.0}, 1};
    
    // Preset 13: Tom - Tom drum with pitch sweep
    presets_[13] = {{150.0, 300.0, 0.0, 0.0}, {0.0, 0.9, 0.0, 0.0}, {0.0, 5.0, 0.0, 0.0}, 1};
    
    // Preset 14: Crash - Crash cymbal with multiple frequencies
    presets_[14] = {{2000.0, 4000.0, 6000.0, 0.0}, {0.0, 0.5, 0.3, 0.0}, {0.0, 0.8, 0.5, 0.0}, 7};
    
    // Preset 15: Custom - User customizable
    presets_[15] = {{440.0, 0.0, 0.0, 0.0}, {0.0, 1.0, 0.0, 0.0}, {0.0, 0.0, 0.0, 0.0}, 7};
    
    // Preset 16: Piano - Piano-like with multiple harmonics
    presets_[16] = {{440.0, 880.0, 1320.0, 1760.0}, {0.0, 0.8, 0.6, 0.4}, {0.0, 0.1, 0.05, 0.02}, 7};
    
    // Preset 17: Flute - Flute with breathy harmonics
    presets_[17] = {{440.0, 880.0, 1320.0, 0.0}, {0.0, 0.7, 0.3, 0.0}, {0.0, 0.3, 0.1, 0.0}, 0};
    
    // Preset 18: Saxophone - Sax with formant characteristics
    presets_[18] = {{220.0, 440.0, 660.0, 0.0}, {0.0, 0.9, 0.7, 0.0}, {0.0, 1.8, 1.2, 0.0}, 0};
    
    // Preset 19: Guitar - Electric guitar with distortion
    presets_[19] = {{220.0, 440.0, 660.0, 0.0}, {0.0, 0.8, 0.5, 0.0}, {0.0, 2.5, 1.5, 0.0}, 0};
    
    // Preset 20: Synth Bass - Modern synth bass
    presets_[20] = {{110.0, 220.0, 0.0, 0.0}, {0.0, 0.9, 0.0, 0.0}, {0.0, 3.0, 0.0, 0.0}, 1};
    
    // Preset 21: Arpeggiator - Arpeggiated sound
    presets_[21] = {{440.0, 554.37, 659.25, 0.0}, {0.0, 0.6, 0.4, 0.0}, {0.0, 0.5, 0.3, 0.0}, 7};
    
    // Preset 22: Pad Sweep - Sweeping pad with LFO
    presets_[22] = {{220.0, 330.0, 440.0, 550.0}, {0.0, 0.4, 0.3, 0.2}, {0.0, 0.2, 0.1, 0.05}, 7};
    
    // Preset 23: Noise - Noise generator
    presets_[23] = {{1000.0, 2000.0, 4000.0, 8000.0}, {0.0, 0.3, 0.2, 0.1}, {0.0, 5.0, 3.0, 2.0}, 7};
}

// FMSynthesizerManager implementation
FMSynthesizerManager::FMSynthesizerManager(int sampleRate) 
    : sampleRate_(sampleRate), masterVolume_(1.0),
      globalReverb_(0.0), globalChorus_(0.0), globalDistortion_(0.0) {
    currentPrograms_.fill(0);
    channelVolumes_.fill(1.0);
    channelPitchBends_.fill(1.0);
    channelModulations_.fill(0.0);
}

FMSynthesizerManager::~FMSynthesizerManager() {
}

void FMSynthesizerManager::addSynthesizer(std::shared_ptr<FMSynthesizer> synth) {
    synthesizers_.push_back(synth);
}

void FMSynthesizerManager::removeSynthesizer(std::shared_ptr<FMSynthesizer> synth) {
    synthesizers_.erase(
        std::remove(synthesizers_.begin(), synthesizers_.end(), synth),
        synthesizers_.end()
    );
}

void FMSynthesizerManager::generateSamples(float* buffer, int numSamples) {
    // Clear buffer
    std::memset(buffer, 0, numSamples * sizeof(float));
    
    // Generate samples from all synthesizers
    for (auto& synth : synthesizers_) {
        if (synth) {
            std::vector<float> tempBuffer(numSamples);
            synth->generateSamples(tempBuffer.data(), numSamples);
            
            // Mix into main buffer
            for (int i = 0; i < numSamples; i++) {
                buffer[i] += tempBuffer[i] * masterVolume_;
            }
        }
    }
}

void FMSynthesizerManager::setMasterVolume(double volume) {
    masterVolume_ = std::clamp(volume, 0.0, 1.0);
}

void FMSynthesizerManager::setSampleRate(int sampleRate) {
    sampleRate_ = sampleRate;
    for (auto& synth : synthesizers_) {
        if (synth) {
            synth->setSampleRate(sampleRate);
        }
    }
}

void FMSynthesizerManager::noteOn(int channel, int note, double velocity) {
    for (auto& synth : synthesizers_) {
        if (synth) {
            synth->noteOn(channel, note, velocity * channelVolumes_[channel]);
        }
    }
}

void FMSynthesizerManager::noteOff(int channel, int note) {
    for (auto& synth : synthesizers_) {
        if (synth) {
            synth->noteOff(channel, note);
        }
    }
}

void FMSynthesizerManager::controlChange(int channel, int controller, double value) {
    if (channel < 0 || channel >= 16) return;
    
    switch (controller) {
        case 1:  // Modulation wheel
            channelModulations_[channel] = value;
            for (auto& synth : synthesizers_) {
                if (synth) {
                    synth->setModulationWheel(channel, value);
                }
            }
            break;
            
        case 7:  // Volume
            channelVolumes_[channel] = value;
            break;
            
        case 11:  // Expression
            // Could be used for additional volume control
            break;
    }
}

void FMSynthesizerManager::programChange(int channel, int program) {
    if (channel >= 0 && channel < 16) {
        currentPrograms_[channel] = program;
        for (auto& synth : synthesizers_) {
            if (synth) {
                synth->loadPreset(channel, program);
            }
        }
    }
}

void FMSynthesizerManager::setGlobalReverb(double amount) {
    globalReverb_ = std::clamp(amount, 0.0, 1.0);
    for (auto& synth : synthesizers_) {
        if (synth) {
            synth->setReverb(amount);
        }
    }
}

void FMSynthesizerManager::setGlobalChorus(double amount) {
    globalChorus_ = std::clamp(amount, 0.0, 1.0);
    for (auto& synth : synthesizers_) {
        if (synth) {
            synth->setChorus(amount);
        }
    }
}

void FMSynthesizerManager::setGlobalDistortion(double amount) {
    globalDistortion_ = std::clamp(amount, 0.0, 1.0);
    for (auto& synth : synthesizers_) {
        if (synth) {
            synth->setDistortion(amount);
        }
    }
}

} // namespace toybasic

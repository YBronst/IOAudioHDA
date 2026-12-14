//
//  IOAudioHDAController.hpp
//  IOAudioHDA
//
//  HDA controller driver. Resets the controller, enumerates the codecs with
//  the Immediate Command interface, publishes the widget graph in the
//  IORegistry and creates an audio engine when an analog output path exists.
//
//  The codec is configured once at start; each engine (output, input) only
//  attaches its converter to its stream while running. Volume drives amps.
//
//  Copyright (c) 2026 chris1111. All rights reserved.
//

#ifndef IOAudioHDA_IOAudioHDAController_hpp
#define IOAudioHDA_IOAudioHDAController_hpp

#include "IOAudioDevice.h"
#include "HDARegisters.hpp"
#include <IOKit/IOMemoryDescriptor.h>
#include <IOKit/IOLocks.h>
#include <IOKit/pci/IOPCIDevice.h>
#include <IOKit/IOTimerEventSource.h>
#include <kern/thread_call.h>
#include <libkern/OSKextLib.h>

class IOAudioHDAEngine;

namespace hda {

constexpr uint32_t kMaxCodecs      = 4;
constexpr uint32_t kMaxWidgets     = 128;
constexpr uint32_t kMaxConnections = 32;

struct Widget {
    uint8_t  node;
    uint8_t  type;
    uint8_t  numConnections;
    uint32_t caps;
    uint32_t pinCaps;
    uint32_t config;
    uint8_t  connections[kMaxConnections];
};

struct Codec {
    uint8_t  address;
    uint8_t  audioGroup;      // audio function group node, 0 if none
    uint8_t  firstNode;
    uint8_t  numWidgets;
    uint32_t vendorID;
    uint32_t subsystemID;
    Widget   widgets[kMaxWidgets];
};

struct InputPath {
    uint8_t codec;
    uint8_t adc;
    uint8_t via;              // selector or mixer between pin and ADC, 0 if direct
    uint8_t pin;
    uint8_t adcConnection;    // index of the via (or pin) in the ADC connection list
    uint8_t viaConnection;    // index of the pin in the via connection list
};

struct OutputPath {
    uint8_t codec;
    uint8_t dac;
    uint8_t via;              // selector or mixer between DAC and pin, 0 if direct
    uint8_t pin;
    uint8_t pinConnection;    // index of the DAC (or via) in the pin connection list
    uint8_t viaConnection;    // index of the DAC in the via connection list
};

} // namespace hda

class IOAudioHDAController : public IOAudioDevice {
    OSDeclareDefaultStructors(IOAudioHDAController)
    friend class IOAudioHDAEngine;

public:
    IOService *probe(IOService *provider, SInt32 *score) override;
    bool initHardware(IOService *provider) override;
    IOReturn performPowerStateChange(IOAudioDevicePowerState oldPowerState,
                                     IOAudioDevicePowerState newPowerState,
                                     UInt32 *microsecondsUntilComplete) override;
    void stop(IOService *provider) override;
    void free() override;

    bool sendVerb(uint32_t codec, uint32_t node, uint32_t verb, uint32_t payload, uint32_t *response);
    bool sendVerb16(uint32_t codec, uint32_t node, uint32_t verb, uint32_t payload);

    // Used by the engines
    // Output groups: one device per output when split (0 speakers, 1 headphones, 2 line out),
    // otherwise everything is group 0. Each output device has its own stream descriptor.
    uint32_t streamBase(bool input, int group = 0) const {
        return input ? inputStream : outputStream + streamSlot[group] * hda::kSDSize;
    }
    void startConverters(bool input, int group, uint8_t streamTag);
    void stopConverters(bool input, int group);
    bool getVolumeRange(bool input, int group, uint32_t *numSteps, uint32_t *stepSize, uint32_t *offset) const;
    void setVolume(bool input, int group, uint32_t gain, bool mute);
    const char *outputName(int group) const;
    // One device per output: the device's only data source and its USB-Audio terminal type,
    // so macOS knows which device is the headphones (menu bar icon). False/0 otherwise.
    bool outputSource(int group, SInt32 *value, const char **name) const;
    UInt32 outputTerminalType(int group) const;

    // Data sources: output = one per output found (speakers, line out, headphones),
    // input = built-in / external microphone. Fewer than 2 means no selector.
    uint32_t dataSources(bool input, SInt32 *values, const char **names, uint32_t max) const;
    SInt32 currentDataSource(bool input) const;
    SInt32 inputSourceValue(const char **name) const;   // the only input, named after its pin
    void selectDataSource(bool input, SInt32 value);

private:
    uint16_t pciVendor {0};
    uint32_t outputStream {0};          // register offset of output stream descriptor 0
    uint32_t inputStream {0};           // register offset of input stream descriptor 0
    hda::InputPath inputPath {};
    bool inputPathValid {false};
    hda::OutputPath outputPaths[3] {};  // speaker, headphones, line out
    bool outputPathValid[3] {};

    // Amps that set the volume: output list (one per distinct DAC/via/pin) and one input amp
    struct VolumeNode { uint8_t codec; uint8_t node; bool inputAmp; uint8_t index; };
    VolumeNode volumeNodes[3][3] {};
    uint32_t numVolumeNodes[3] {};
    uint32_t volumeSteps[3] {}, volumeStepSize[3] {}, volumeOffset[3] {};
    bool splitOutputs {false};          // one audio device per output (speakers, headphones, line out)
    IOAudioHDAEngine *groupEngine[3] {};
    bool hotplugHeadphones {false};     // Headphones device exists only while plugged
    uint32_t streamSlot[3] {};          // output stream descriptor used by each group
    int dacUser[3] { -1, -1, -1 };      // group currently attached to the DAC of each output
    VolumeNode inputVolumeNode {};
    bool hasInputVolume {false};
    uint32_t inputSteps {0}, inputStepSize {0}, inputOffset {0};
    IOAudioHDAEngine *inputEngine {nullptr};

    // Jack detection (polled)
    hda::InputPath micJackPath {};
    bool micSwitch {false}, micPlugged {false}, micJackActive {false};
    bool outputPresence[3] {};          // output pin reports plug presence
    bool outputPlugged[3] {};
    int activeOutput {-1};              // index in outputPaths of the only enabled output
    bool jackStateKnown {false};
    IOTimerEventSource *jackTimer {nullptr};

    IOPCIDevice *pciDevice {nullptr};
    IOMemoryMap *registerMap {nullptr};
    volatile uint8_t *registers {nullptr};
    IOLock *verbLock {nullptr};

    hda::Codec *codecs[hda::kMaxCodecs] {};
    uint32_t numCodecs {0};
    IOAudioHDAEngine *engine {nullptr};

    uint8_t  read8(uint32_t offset) const;
    uint16_t read16(uint32_t offset) const;
    uint32_t read32(uint32_t offset) const;
    void     write8(uint32_t offset, uint8_t value);
    void     write16(uint32_t offset, uint16_t value);
    void     write32(uint32_t offset, uint32_t value);

    void setState(const char *state);
    bool resetController(uint16_t *codecMask);
    void restoreAfterWake();
    bool getParameter(uint32_t codec, uint32_t node, uint32_t parameter, uint32_t *value);
    bool sendCommand(uint32_t command, uint32_t *response);
    void applyIntelSettings();

    const hda::Codec *findCodec(uint32_t address) const;
    uint32_t ampOffset(const hda::Codec *codec, const hda::Widget *widget, bool output);
    bool isDigitalMic(const hda::Widget *pin) const;
    static uint32_t boostStep(uint32_t caps, uint32_t maxQuarterDb);
    void setPowerD0(const hda::Codec *codec, const hda::Widget *widget);
    void unmuteOutputAmp(const hda::Codec *codec, const hda::Widget *widget);
    void configurePath(const hda::OutputPath &path, uint16_t format, bool headphones);
    void setupOutputs(uint16_t format);
    void addVolumeNode(const hda::OutputPath &path, int group);
    int groupOf(int index) const { return splitOutputs ? index : 0; }
    bool sameDAC(int a, int b) const {
        return outputPaths[a].codec == outputPaths[b].codec && outputPaths[a].dac == outputPaths[b].dac;
    }
    bool dacShared(int index) const;
    void applySplitRoute();
    void setOutputPin(int index, bool on);
    void disableUnusedPins();
    bool findInputPath(const hda::Codec *codec, int pass, hda::InputPath *path) const;
    void setupMicJack();
    bool readPresence(uint32_t codec, uint32_t node);
    void applyOutputRoute(int index);
    int autoOutput() const;
    static SInt32 outputSourceValue(int index);
    void applyInputRoute(bool jack);
    void startJackDetection();
    static void jackTimerFired(OSObject *owner, IOTimerEventSource *sender);
    void pollJacks();
    void syncHeadphoneDevice();

    // Graft onto macOS's IOAudioFamily, then create the audio devices
    IOTimerEventSource *familyTimer {nullptr};
    thread_call_t familyLoadCall {nullptr};
    uint32_t familyWaitTicks {0};
    uint32_t familyNextRequest {2};           // tick of the next load request (1 s ticks)
    volatile OSReturn familyLoadResult {0};   // result of the last load request
    bool startFamilyWait();
    bool startHardware();
    static void familyTimerFired(OSObject *owner, IOTimerEventSource *sender);
    static void requestFamilyLoad(thread_call_param_t owner, thread_call_param_t);
    int graftAppleFamily();
    bool createAudioDevices();
    void setupInput(uint16_t format);
    void publishVolume(const char *key, uint32_t codec, uint32_t node, uint32_t caps);

    OSDictionary *probeCodec(uint32_t address);
    OSArray *probeWidgets(hda::Codec *codec);
    void readConnections(hda::Codec *codec, hda::Widget *widget, char *line, size_t size);

    const hda::Widget *findWidget(const hda::Codec *codec, uint32_t node) const;
    bool isAnalogDAC(const hda::Widget *widget) const;
    bool findOutputPath(const hda::Codec *codec, uint32_t device, hda::OutputPath *path, uint32_t excludeDAC = 0) const;
    void publishPath(const char *key, const hda::OutputPath &path);
};

#endif

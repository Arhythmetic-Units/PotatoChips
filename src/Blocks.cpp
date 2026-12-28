// The digital oscillator from the Mutable Instruments Edges module.
// Copyright 2020 Christian Kauten
//
// Author: Christian Kauten (kautenja@auburn.edu)
//
// This program is free software: you can redistribute it and/or modify
// it under the terms of the GNU General Public License as published by
// the Free Software Foundation, either version 3 of the License, or
// (at your option) any later version.
// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
// GNU General Public License for more details.
// You should have received a copy of the GNU General Public License
// along with this program.  If not, see <http://www.gnu.org/licenses/>.
//

#include <atomic>
#include "plugin.hpp"
#include "dsp/mi_edges/wavetable.hpp"
#include "dsp/trigger_threshold.hpp"
#include "dsp/trigger_divider.hpp"
#include "dsp/math.hpp"
#include "dsp/eurorack.hpp"

// ---------------------------------------------------------------------------
// MARK: Module
// ---------------------------------------------------------------------------

/// @brief The digital oscillator from the Mutable Instruments Edges module.
struct Blocks : rack::Module {
    static constexpr std::size_t NUM_VOICES = 4;

    /// the indexes of parameters (knobs, switches, etc.) on the module
    enum ParamIds {
        ENUMS(PARAM_FREQ,  NUM_VOICES),
        ENUMS(PARAM_FM,    NUM_VOICES),
        ENUMS(PARAM_LEVEL, NUM_VOICES),
        ENUMS(PARAM_SHAPE, NUM_VOICES),
        NUM_PARAMS
    };

    /// the indexes of input ports on the module
    enum InputIds {
        ENUMS(INPUT_FREQ,   NUM_VOICES),
        ENUMS(INPUT_FM,     NUM_VOICES),
        ENUMS(INPUT_LEVEL,  NUM_VOICES),
        NUM_INPUTS
    };

    /// the indexes of output ports on the module
    enum OutputIds {
        ENUMS(OUTPUT_AUDIO, NUM_VOICES),
        NUM_OUTPUTS
    };

    /// the indexes of lights on the module
    enum LightIds {
        ENUMS(LIGHTS_LEVEL, 3 * NUM_VOICES),
        ENUMS(LIGHTS_SHAPE, 3 * NUM_VOICES),
        NUM_LIGHTS
    };

    using Shape = Oscillator::MutableIntstrumentsEdges::DigitalOscillator::Shape;
    static constexpr int SHAPES = static_cast<int>(Shape::Count);
    /// Menu and patch selection. Only the engine writes the oscillators.
    std::atomic<uint8_t> shapes[NUM_VOICES];

    /// the digital oscillator instance (1 for each channel)
    Oscillator::MutableIntstrumentsEdges::DigitalOscillator oscillator[PORT_MAX_CHANNELS][NUM_VOICES];

    /// whether to normal outputs into a mix
    bool normal_outputs = true;

    /// whether to hard clips outputs in the mix
    bool hard_clip = true;

    /// a VU meter for measuring the output audio level from the emulator
    rack::dsp::VuMeter2 vuMeter[NUM_VOICES];

    /// a trigger for handling presses to the change mode button
    Trigger::Threshold triggers[NUM_VOICES];

    /// a clock divider for running CV acquisition slower than audio rate
    Trigger::Divider cvDivider;

    /// a clock divider for running LED updates slower than audio rate
    Trigger::Divider lightDivider;

    /// Initialize a new Blocks oscillator module.
    Blocks() {
        config(NUM_PARAMS, NUM_INPUTS, NUM_OUTPUTS, NUM_LIGHTS);
        for (unsigned i = 0; i < NUM_VOICES; i++) {
            shapes[i] = 0;
            std::string name = "Voice " + std::to_string(i + 1);
            configParam(PARAM_FREQ + i, -2.5f, 2.5f, 0.f, name + " Frequency", " Hz", 2, dsp::FREQ_C4);
            configParam(PARAM_FM + i, -1.f, 1.f, 0.f, name + " FM");
            configParam(PARAM_LEVEL + i, 0, 255, 255, name + " Level");
            getParamQuantity(PARAM_LEVEL + i)->snapEnabled = true;
            configParam<TriggerParamQuantity>(PARAM_SHAPE + i, 0, 1, 0, name + " Shape");
            configInput(INPUT_FREQ + i, name + " Frequency");
            configInput(INPUT_FM + i, name + " FM");
            configInput(INPUT_LEVEL + i, name + " Level");
            configOutput(OUTPUT_AUDIO + i, name);
            configButton(PARAM_SHAPE + i, name + " Shape");
        }
        // set the division of the CV and LED frame dividers
        cvDivider.setDivision(16);
        lightDivider.setDivision(512);
    }

    /// @brief Respond to the module being randomized by the engine.
    inline void onRandomize() override {
        for (unsigned voice = 0; voice < NUM_VOICES; voice++) {
            shapes[voice] = random::u32() % SHAPES;
        }
    }

    /// @brief Respond to the module being reset by the engine.
    void onReset() override {
        // reset the CV and light divider clocks
        for (auto& shape : shapes) shape = 0;
        for (auto& trigger : triggers) trigger.reset();
        cvDivider.reset();
        lightDivider.reset();
        // reset the audio processing unit for all poly channels
        for (unsigned channel = 0; channel < PORT_MAX_CHANNELS; channel++)
            for (unsigned voice = 0; voice < NUM_VOICES; voice++)
                oscillator[channel][voice].reset();
    }

    /// @brief Return a JSON representation of this module's state
    ///
    /// @returns a new JSON object with this object's serialized state data
    ///
    json_t* dataToJson() override {
        json_t* rootJ = json_object();
        for (unsigned voice = 0; voice < NUM_VOICES; voice++) {
            const auto key = "shape" + std::to_string(voice + 1);
            const auto value = shapes[voice].load();
            json_object_set_new(rootJ, key.c_str(), json_integer(value));
        }
        return rootJ;
    }

    /// @brief Return the object to the given serialized state.
    ///
    /// @returns a JSON object with object serialized state data to restore
    ///
    void dataFromJson(json_t* rootJ) override {
        for (unsigned voice = 0; voice < NUM_VOICES; voice++) {
            const auto key = "shape" + std::to_string(voice + 1);
            json_t* shapeObject = json_object_get(rootJ, key.c_str());
            if (validChoice(shapeObject, SHAPES))
                shapes[voice] = static_cast<uint8_t>(json_integer_value(shapeObject));
        }
    }

    /// @brief Get the frequency from the panel controls.
    ///
    /// @param oscillator the oscillator to return the frequency for
    /// @param channel the polyphonic channel to return the frequency for
    /// @returns the floating frequency value from the panel
    ///
    float getFrequency(const unsigned& oscillator, const unsigned& channel) {
        // get the pitch from the parameter and control voltage
        float pitch = params[PARAM_FREQ + oscillator].getValue();
        const auto pitchCV = normalChain(&inputs[INPUT_FREQ], oscillator, channel, 0.f);
        pitch += pitchCV;
        // get the attenuverter parameter value
        const auto att = params[PARAM_FM + oscillator].getValue();
        const auto mod = normalChain(&inputs[INPUT_FM], oscillator, channel, 5.f);
        pitch += att * mod / 5.f;
        // convert the pitch to frequency based on standard exponential scale
        return Math::clip(rack::dsp::FREQ_C4 * powf(2.0, pitch), 0.0f, 20000.0f);
    }

    /// @brief Return the volume level from the panel controls.
    ///
    /// @param oscillator the oscillator to return the volume level of
    /// @param channel the polyphony channel of the given oscillator
    /// @returns the volume level of the given oscillator
    ///
    inline float getVolume(const unsigned& oscillator, const unsigned& channel) {
        // get the level from the parameter knob
        auto level = params[PARAM_LEVEL + oscillator].getValue();
        const auto voltage = normalChain(&inputs[INPUT_LEVEL], oscillator, channel, 10.f);
        // apply the control voltage to the level. Normal to a constant
        // 10V source instead of checking if the cable is connected
        level = roundf(level * Math::Eurorack::fromDC(voltage));
        // get the 8-bit attenuation by inverting the level and clipping
        // to the legal bounds of the parameter
        return Math::clip(level / 255.f, 0.f, 1.f);
    }

    /// @brief Process the lights on the module.
    ///
    /// @param args the sample arguments (sample rate, sample time, etc.)
    /// @param channels the number of active polyphonic channels
    ///
    inline void processLights(const ProcessArgs& args, const unsigned& channels) {
        for (unsigned voice = 0; voice < NUM_VOICES; voice++) {
            setVULight3(vuMeter[voice], &lights[LIGHTS_LEVEL + voice * 3]);
            // set the waveform light in RGB order
            const auto shape = static_cast<int>(oscillator[0][voice].getShape()) + 1;
            auto deltaTime = args.sampleTime * lightDivider.getDivision();
            bool red = shape & 0x4;
            lights[LIGHTS_SHAPE + 3 * voice + 0].setSmoothBrightness(red, deltaTime);
            bool green = shape & 0x2;
            lights[LIGHTS_SHAPE + 3 * voice + 1].setSmoothBrightness(green, deltaTime);
            bool blue = shape & 0x1;
            lights[LIGHTS_SHAPE + 3 * voice + 2].setSmoothBrightness(blue, deltaTime);
        }
    }

    /// @brief Process a sample.
    void process(const ProcessArgs &args) override {
        const unsigned channels = updatePolyphony(*this);
        // Set the shape parameter for each voice
        for (unsigned voice = 0; voice < NUM_VOICES; voice++) {
            auto shape = shapes[voice].load();
            if (triggers[voice].process(params[PARAM_SHAPE + voice].getValue())) {
                const uint8_t next = (shape + 1) % SHAPES;
                if (shapes[voice].compare_exchange_strong(shape, next)) shape = next;
            }
            if (oscillator[0][voice].getShape() != static_cast<Shape>(shape)) {
                for (auto& channel : oscillator)
                    channel[voice].setShape(static_cast<Shape>(shape));
            }
        }
        // process audio samples on the DSP engines.
        for (unsigned channel = 0; channel < channels; channel++) {
            for (unsigned voice = 0; voice < NUM_VOICES; voice++) {
                oscillator[channel][voice].setFrequency(getFrequency(voice, channel));
                oscillator[channel][voice].process(args.sampleTime);
                const auto gain = getVolume(voice, channel);
                auto output = gain * oscillator[channel][voice].getValue();
                if (normal_outputs) {  // mix outputs from previous voices
                    const bool shouldNormal = voice && !outputs[voice - 1].isConnected();
                    const float lastOutput = shouldNormal ? outputs[voice - 1].getVoltage(channel) : 0.f;
                    output += Math::Eurorack::fromAC(lastOutput);
                }
                vuMeter[voice].process(args.sampleTime / channels, output);
                if (hard_clip) output = Math::clip(output, -1.f, 1.f);
                outputs[OUTPUT_AUDIO + voice].setVoltage(Math::Eurorack::toAC(output), channel);
            }
        }
        if (lightDivider.process()) processLights(args, channels);
    }
};

// ---------------------------------------------------------------------------
// MARK: Widget
// ---------------------------------------------------------------------------

/// The widget structure that lays out the panel of the module and the UI menus.
struct BlocksWidget : rack::ModuleWidget {
    explicit BlocksWidget(Blocks *module) {
        setModule(module);
        static const auto panel = "res/Blocks.svg";
        setPanel(createThemedPanel(plugin_instance, panel));
        // panel screws
        addChild(createWidget<ThemedScrew>(Vec(RACK_GRID_WIDTH, 0)));
        addChild(createWidget<ThemedScrew>(Vec(box.size.x - 2 * RACK_GRID_WIDTH, 0)));
        addChild(createWidget<ThemedScrew>(Vec(RACK_GRID_WIDTH, RACK_GRID_HEIGHT - RACK_GRID_WIDTH)));
        addChild(createWidget<ThemedScrew>(Vec(box.size.x - 2 * RACK_GRID_WIDTH, RACK_GRID_HEIGHT - RACK_GRID_WIDTH)));
        // parameter knobs, inputs, outputs for each voice
        for (unsigned i = 0; i < Blocks::NUM_VOICES; i++) {
            addParam(createParam<Trimpot>(Vec(12 + 35 * i, 32), module, Blocks::PARAM_FREQ + i));
            addInput(createInput<ThemedPJ301MPort>(Vec(10 + 35 * i, 71), module, Blocks::INPUT_FREQ + i));
            addInput(createInput<ThemedPJ301MPort>(Vec(10 + 35 * i, 99), module, Blocks::INPUT_FM + i));
            addParam(createParam<Trimpot>(Vec(12 + 35 * i, 144), module, Blocks::PARAM_FM + i));
            addParam(createParam<Trimpot>(Vec(12 + 35 * i, 170), module, Blocks::PARAM_LEVEL + i));
            addInput(createInput<ThemedPJ301MPort>(Vec(10 + 35 * i, 210), module, Blocks::INPUT_LEVEL + i));
            addChild(createLight<LargeLight<RedGreenBlueLight>>(Vec(14 + 35 * i, 246), module, Blocks::LIGHTS_SHAPE + 3 * i));
            addParam(createParam<TL1105>(Vec(14 + 35 * i, 282), module, Blocks::PARAM_SHAPE + i));
            addChild(createLight<SmallLight<RedGreenBlueLight>>(Vec(29 + 35 * i, 319), module, Blocks::LIGHTS_LEVEL + 3 * i));
            addOutput(createOutput<ThemedPJ301MPort>(Vec(10 + 35 * i, 324), module, Blocks::OUTPUT_AUDIO + i));
        }
    }

    void appendContextMenu(Menu* menu) override {
        // get a pointer to the module
        Blocks* const module = dynamic_cast<Blocks*>(this->module);

        // string representations of the envelope modes
        static const std::string LABELS[6] = {
            "Sine",
            "Triangle",
            "NES Triangle",
            "Sample+Hold",
            "LFSR Long",
            "LFSR Short",
        };

        /// @brief a structure for holding changes to the oscillator shape.
        struct ShapeValueItem : MenuItem {
            /// the module to update
            Blocks* module;
            /// the voice to update the shape of
            unsigned voice = 0;
            /// the selected shape for this menu item
            uint8_t shape;

            /// Respond to an action update to this item
            void onAction(const event::Action& e) override {
                module->shapes[voice] = shape;
            }
        };

        /// @brief An individual oscillator shape menu item.
        struct ShapeItem : MenuItem {
            /// the module to update
            Blocks* module;
            /// the voice to update the shape of
            unsigned voice = 0;

            /// @brief Create a child menu with selections for oscillator shapes.
            Menu* createChildMenu() override {
                Menu* menu = new Menu;
                for (int i = 0; i < Blocks::SHAPES; i++) {
                    ShapeValueItem* item = new ShapeValueItem;
                    item->text = LABELS[i];
                    item->rightText = CHECKMARK(module->shapes[voice] == i);
                    item->module = module;
                    item->voice = voice;
                    item->shape = i;
                    menu->addChild(item);
                }
                return menu;
            }
        };

        // Iterate over each voice and add a menu item for the
        for (unsigned voice = 0; voice < Blocks::NUM_VOICES; voice++) {
            ShapeItem* shapeItem = new ShapeItem;
            shapeItem->text = "Oscillator " + std::to_string(voice + 1) + " Shape";
            shapeItem->rightText = RIGHT_ARROW;
            shapeItem->module = module;
            shapeItem->voice = voice;
            menu->addChild(shapeItem);
        }
    }
};

/// the global instance of the model
Model *modelBlocks = createModel<Blocks, BlocksWidget>("Blocks");

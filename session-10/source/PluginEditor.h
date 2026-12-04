#pragma once
#include <JuceHeader.h>
#include "PluginProcessor.h"

class ShapeComponent : public juce::Component
{
public:
    ShapeComponent(juce::Colour backgroundColour);

    // pure virtual function, deklariert durch = 0, macht eine Klasse abstrakt
    virtual void paintShape(Graphics &g) = 0;

private:
    void paint(Graphics &g) override;
    juce::Colour backgroundColour;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(ShapeComponent)
};

class CircleComponent : public ShapeComponent
{
public:
    // using verwendet den Konstruktor der Klasse, von der wir ableiten
    using ShapeComponent::ShapeComponent;

    // TODO: Definition für paintShape
    void paintShape(Graphics &g) override;
}

// TODO: neue Klasse squareShape und ein Shape der Wahl, dafür juce_Graphics Klasse anschauen

class HelloJuceAudioProcessorEditor : public juce::AudioProcessorEditor
{
public:
    explicit HelloJuceAudioProcessorEditor(HelloJuceAudioProcessor &);
    void paint(juce::Graphics &) override; // das überschreibt die void paint
    void resized() override;               // überschreibt die resized component Funktion

private:
    juce::OwnedArray<ShapeComponent> shapes;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(HelloJuceAudioProcessorEditor)
};
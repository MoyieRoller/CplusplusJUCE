#pragma once
#include <JuceHeader.h>
#include "PluginProcessor.h"

class HelloJuceAudioProcessorEditor : public juce::AudioProcessorEditor
{
public:
    explicit HelloJuceAudioProcessorEditor(HelloJuceAudioProcessor&);
    void paint(juce::Graphics&) override; // das überschreibt die void paint
    void resized () override; // überschreiben die resized component funktion

private:
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(HelloJuceAudioProcessorEditor)
};

// neue Klasse schreiben, die von Component ableitet (like this "public juce::AudioProcessorEditor")
// Klasse soll gesamenten Hintergrund füllen
// in void paint schauen und daraus kopieren, wie man Hintergrund füllt
// 4 instanzen (untersch. Farben) erstellen und im Konstruktor adden, von HelloJuceAudioProcessorEditor, add AndMakeVisisble (instanz);
// Instanz.setBounds (x,y,widht,height);
// wo ruft man auf? in einer Funktion, die immer aufgerufen wird, wenn sich die Größe ändert
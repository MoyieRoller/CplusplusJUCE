#include "PluginEditor.h"

HelloJuceAudioProcessorEditor::HelloJuceAudioProcessorEditor(HelloJuceAudioProcessor &processor)
    : AudioProcessorEditor(processor)
{
    // TODO: update, um jeweilige Components zu erstellen -> circle, squre, etc.

    addAndMakeVisible(shapes.add(new ShapeComponent(juce::Colours::red)));
    addAndMakeVisible(shapes.add(new ShapeComponent(juce::Colours::blue)));
    addAndMakeVisible(shapes.add(new ShapeComponent(juce::Colours::green)));
    addAndMakeVisible(shapes.add(new ShapeComponent(juce::Colours::yellow)));

    setSize(400, 240);
}

void HelloJuceAudioProcessorEditor::paint(juce::Graphics &g)
{
    g.fillAll(juce::Colours::darkslategrey);
    g.setColour(juce::Colours::white);
    g.setFont(juce::FontOptions(32.0f));
    g.drawText("Hello JUCE", getLocalBounds(), juce::Justification::centred);
}

void HelloJuceAudioProcessorEditor::resized()
{
    int numColumn = 2;
    int numRows = (int)ceil(shapes.size() / (float)numColumn);

    auto bounds = getLocalBounds();

    int vShape = bounds.getWidth() / numColumn;
    int hShape = bounds.getHeight() / numRows;

    int shapeIndex = 0;
    for (int x = 0; x < numColumn; x++)
    {
        auto columnBounds = bounds.removeFromLeft(vShape);
        for (int y = 0; y < numRows; y++)
        {
            // ist ein Pointer, folgender Typ: ShapeComponent *
            auto shape = shapes[shapeIndex++];

            if (shape == nullptr)
                continue;

            auto sBounds = columnBounds.removeFromTop(hShape);
            shape->setBounds(sBounds);
        }
    }
}

ShapeComponent::ShapeComponent(juce::Colour backgroundColour_)
    : backgroundColour(backgroundColour_)
{
}

void ShapeComponent::paint(juce::Graphics &g)
{
    // g.fillAll(backgroundColour);
    paintShape(g);
}

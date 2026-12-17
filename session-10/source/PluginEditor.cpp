#include "PluginEditor.h"

HelloJuceAudioProcessorEditor::HelloJuceAudioProcessorEditor(HelloJuceAudioProcessor &processor)
    : AudioProcessorEditor(processor)
{
    addAndMakeVisible(shapes.add(new CircleComponent(juce::Colours::red)));
    addAndMakeVisible(shapes.add(new CircleComponent(juce::Colours::blue)));
    addAndMakeVisible(shapes.add(new SquareComponent(juce::Colours::green)));
    addAndMakeVisible(shapes.add(new SquareComponent(juce::Colours::yellow)));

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
    int numColumns = 2;
    int numRows = (int)ceil(shapes.size() / (float)numColumns);

    auto bounds = getLocalBounds();

    auto wShape = bounds.getWidth() / numColumns;
    auto hShape = bounds.getHeight() / numRows;

    int shapeIndex = 0;

    for (int x = 0; x < numColumns; x++)
    {
        auto columnBounds = bounds.removeFromLeft(wShape);

        for (int y = 0; y < numRows; y++)
        {
            // ShapeComponent *
            auto shape = shapes[shapeIndex++];

            if (shape == nullptr)
                continue; //

            auto sBounds = columnBounds.removeFromTop(hShape);

            shape->setBounds(sBounds);
        }
    }
}

ShapeComponent::ShapeComponent(juce::String name_, juce::Colour backgroundColour_)
    : name(name_),
      backgroundColour(backgroundColour_)
{

}

void ShapeComponent::paint(juce::Graphics &g)
{
    paintShape(g);
}

// void ShapeComponent::mouseDown(const juce::MouseEvent &e)
// {
//     DBG("Clicked " + name);

//     // geht nicht, sad
//     if (getAlpha() >= 1)
//         animator.fadeOut(this, 1312);
//     else
//         animator.fadeIn(this, 161);
// }

void ShapeComponent::mouseDown(const juce::MouseEvent &e)
{
    dragger.startDraggingComponent(this, e);
}

void ShapeComponent::mouseDrag(const juce::MouseEvent &e)
{   
    dragger.dragComponent(this, e, nullptr);
}

CircleComponent::CircleComponent(juce::Colour backgroundColour)
    : ShapeComponent("Circle", backgroundColour)
{
}

void CircleComponent::paintShape(juce::Graphics &g)
{
    auto bounds = getLocalBounds().toFloat();
    auto size = juce::jmin(getWidth(), getHeight());

    g.setColour(backgroundColour);
    // WARNING: only one JUCE_LIVE_CONSTANT instance is allowed per line
    g.drawEllipse(bounds.withSizeKeepingCentre(size, size).reduced(15), 7.f);
}

SquareComponent::SquareComponent(juce::Colour backgroundColour)
    : ShapeComponent("Square", backgroundColour)
{
}

void SquareComponent::paintShape(juce::Graphics &g)
{
    auto bounds = getLocalBounds().toFloat();
    auto size = juce::jmin(getWidth(), getHeight());

    g.setColour(backgroundColour);
    g.fillRect(bounds.withSizeKeepingCentre(size, size).reduced(25));
}

/*
TODO:
juce::ComponentDragger anschauen -> eine Funktion davon implementieren
*/
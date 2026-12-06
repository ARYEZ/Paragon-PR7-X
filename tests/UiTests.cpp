#include <atomic>
#if defined (__linux__)
 #include <dlfcn.h>
#endif
#include <ctime>
#include <thread>
#include <catch2/catch_test_macros.hpp>
#include <map>
#include <catch2/matchers/catch_matchers_floating_point.hpp>

#include "Parameters.h"
#include "PluginEditor.h"
#include "PluginProcessor.h"
#include "ui/EqPage.h"
#include "ui/Finish.h"
#include "ui/PedalBody.h"
#include "ui/PerformanceControls.h"
#include "ui/OraclePage.h"
#include "ui/MarsPage.h"
#include "ui/StereoPage.h"
#include "ui/SignalChain.h"
#include "ui/RackUnit.h"
#include "ui/LedDisplay.h"

using Catch::Matchers::WithinAbs;

namespace
{
    template <typename Type>
    void findAll (juce::Component& parent, std::vector<Type*>& found)
    {
        for (auto* child : parent.getChildren())
        {
            if (auto* match = dynamic_cast<Type*> (child))
                found.push_back (match);
            findAll (*child, found);
        }
    }

    // Every visible component sits inside its parent and has some size.
    void checkLayout (juce::Component& parent, const juce::String& path)
    {
        for (auto* child : parent.getChildren())
        {
            if (! child->isVisible() || dynamic_cast<juce::TooltipWindow*> (child) != nullptr)
                continue;

            const auto name = path + "/" + (child->getName().isNotEmpty() ? child->getName()
                                                                          : juce::String (typeid (*child).name()));
            INFO (name << " at " << child->getBounds().toString() << " in " << parent.getLocalBounds().toString());
            CHECK_FALSE (child->getBounds().isEmpty());
            CHECK (parent.getLocalBounds().expanded (1).contains (child->getBounds()));
            checkLayout (*child, name);
        }
    }

    std::vector<float> playThrough (ParagonX1AudioProcessor& processor, const std::vector<float>& input)
    {
        juce::AudioBuffer<float> buffer (2, (int) input.size());
        buffer.clear();
        std::copy (input.begin(), input.end(), buffer.getWritePointer (0));
        juce::MidiBuffer midi;
        processor.processBlock (buffer, midi);
        return { buffer.getReadPointer (1), buffer.getReadPointer (1) + buffer.getNumSamples() };
    }

    void set (ParagonX1AudioProcessor& processor, const char* id, float plainValue)
    {
        auto* parameter = processor.getParameters().getParameter (id);
        parameter->setValueNotifyingHost (parameter->convertTo0to1 (plainValue));
    }
}

TEST_CASE ("The window lays out cleanly at every size", "[ui]")
{
    ParagonX1AudioProcessor processor;
    std::unique_ptr<juce::AudioProcessorEditor> editor (processor.createEditor());

    for (const auto width : { 960, 1280, 1920 })
    {
        DYNAMIC_SECTION (width << " wide")
        {
            editor->setSize (width, width * 9 / 16);
            REQUIRE (editor->getWidth() == width);

            // The view is scaled, not re-laid-out: its transform matches the window.
            auto* view = editor->getChildComponent (0);
            REQUIRE (view != nullptr);
            CHECK_THAT (view->getTransform().mat00, WithinAbs ((float) width / (float) MainView::width, 0.001));

            checkLayout (*view, "view");
        }
    }
}

TEST_CASE ("The window opens as big as fits above the taskbar, up to 1824 x 1026", "[ui]")
{
    using Editor = ParagonX1AudioProcessorEditor;
    // 1080p with a 40-pixel taskbar: room left for the DAW's title bar and toolbar.
    const auto fullHd = Editor::openingSize ({ 1920, 1040 });
    CHECK (fullHd == juce::Point<int> (1706, 959));
    CHECK (fullHd.y + 80 <= 1040);
    CHECK (Editor::openingSize ({ 2560, 1400 }) == juce::Point<int> (1824, 1026));
    const auto laptop = Editor::openingSize ({ 1366, 728 });
    CHECK (laptop.x <= 1366 - 40);
    CHECK (laptop.y + 80 <= 728);
    CHECK (Editor::openingSize ({ 800, 600 }).x == 960);   // never below the smallest size
}

TEST_CASE ("OBSIDIAN and AURORA recolour the unit's printing, and every open window follows", "[ui]")
{
    // 0.24.0: two finishes, OBSIDIAN (black, the default) and AURORA (white);
    // Pearl White is retired, and asking for it gives Obsidian.
    Finish::set (Finish::Type::aurora, false);
    ParagonX1AudioProcessor processor;
    std::unique_ptr<juce::AudioProcessorEditor> first (processor.createEditor()), second (processor.createEditor());

    // RIG LEVEL is printed on the unit: ink on white, light on black.
    const auto rigLevelColour = [] (juce::Component& editor)
    {
        std::vector<juce::Label*> labels;
        findAll (editor, labels);
        for (auto* label : labels)
            if (label->getText() == "RIG LEVEL")
                return label->findColour (juce::Label::textColourId);
        return juce::Colour();
    };
    CHECK (! Finish::isBlack());
    CHECK (Finish::neonRings());
    CHECK (rigLevelColour (*first) == ParagonColours::ink);

    // Chosen in one window (here, without saving the preference), it shows in both.
    Finish::set (Finish::Type::obsidian, false);
    CHECK (Finish::isBlack());
    CHECK (Finish::neonRings());
    CHECK (rigLevelColour (*first) == Finish::ink());
    CHECK (rigLevelColour (*second) == Finish::ink());
    CHECK (Finish::ink().getPerceivedBrightness() > 0.8f);

    // The retired Pearl White isn't offered: asking for it gives Obsidian.
    Finish::set (Finish::Type::aurora, false);
    Finish::set (Finish::Type::retiredPearlWhite, false);
    CHECK (Finish::get() == Finish::Type::obsidian);

    // SETTINGS offers just the two, by their names.
    std::vector<juce::TextButton*> buttons;
    findAll (*first, buttons);
    const auto hasButton = [&] (const juce::String& text)
    {
        return std::any_of (buttons.begin(), buttons.end(), [&] (auto* b) { return b->getButtonText() == text; });
    };
    CHECK (hasButton ("OBSIDIAN"));
    CHECK (hasButton ("AURORA"));
    CHECK_FALSE (hasButton ("PEARL WHITE"));

    // The key and knob drawing works in both finishes.
    for (const auto type : { Finish::Type::aurora, Finish::Type::obsidian })
    {
        Finish::set (type, false);
        first->setSize (1280, 720);
        const auto image = first->createComponentSnapshot (first->getLocalBounds());
        CHECK (image.isValid());
    }
    CHECK (rigLevelColour (*first) == Finish::ink());
}

TEST_CASE ("AURORA's pearl is 10% less bright; OBSIDIAN is unchanged", "[ui]")
{
    // The unit's pearl (chassis, face and two section panels) drawn with and
    // without the dimming: on Aurora every pearl pixel comes out at 90% (to
    // within rounding), so pure white is about 230; on Obsidian the two are
    // identical, and so is the whole unit, printing and badge included.
    PedalBody body;
    body.setSize (600, 400);   // chassis: 10 px in at the sides and top, 5 at the bottom
    PedalBody::Geometry geometry;
    geometry.face = { 40.0f, 40.0f, 520.0f, 320.0f };
    geometry.sections = { { 60.0f, 160.0f, 480.0f, 80.0f }, { 60.0f, 260.0f, 480.0f, 80.0f } };
    geometry.badge = { 60.0f, 50.0f, 200.0f, 90.0f };
    body.setGeometry (geometry);

    const auto draw = [&body] (bool dim)
    {
        juce::Image image (juce::Image::ARGB, 600, 400, true, juce::SoftwareImageType());
        juce::Graphics g (image);
        g.fillAll (juce::Colours::black);
        body.paintPearl (g, dim);
        return image;
    };
    const auto brightness = [] (juce::Colour c) { return juce::jmax (c.getRed(), c.getGreen(), c.getBlue()); };

    Finish::set (Finish::Type::aurora, false);
    body.refinish();
    const auto bright = draw (false), dimmed = draw (true);
    int worst = 0, brightest = 0, outsideChanged = 0;
    const auto chassis = juce::Rectangle<float> (10.0f, 10.0f, 580.0f, 385.0f);
    juce::Path inside, outside;   // 2 px in from the chassis's edge, and 2 px out (the glow, which isn't pearl)
    inside.addRoundedRectangle (chassis.reduced (2.0f), 26.0f);
    outside.addRoundedRectangle (chassis.expanded (2.0f), 30.0f);
    for (int y = 0; y < 400; ++y)
        for (int x = 0; x < 600; ++x)
        {
            const auto before = bright.getPixelAt (x, y), after = dimmed.getPixelAt (x, y);
            const auto centre = juce::Point<float> ((float) x + 0.5f, (float) y + 0.5f);
            if (! outside.contains (centre))
            {
                outsideChanged += before != after ? 1 : 0;
                continue;
            }
            if (! inside.contains (centre))
                continue;
            for (const auto [b, a] : { std::pair { before.getRed(), after.getRed() }, { before.getGreen(), after.getGreen() }, { before.getBlue(), after.getBlue() } })
                worst = juce::jmax (worst, std::abs ((int) a - juce::roundToInt ((1.0f - Finish::auroraDimming) * (float) b)));
            brightest = juce::jmax (brightest, (int) brightness (after));
        }
    CHECK (worst <= 1);
    CHECK (Finish::auroraDimming == 0.10f);
    CHECK (brightest <= 231);
    CHECK (brightest >= 215);   // still a white unit, not grey: the brightest pearl near 230
    CHECK (outsideChanged == 0);  // the glow round it is left alone
    CHECK (Finish::pearl (juce::Colours::white) == juce::Colour (230, 230, 230));
    CHECK (Finish::stampEdge() == juce::Colour (230, 230, 230).withAlpha (0.7f));

    Finish::set (Finish::Type::obsidian, false);
    body.refinish();
    const auto blackPlain = draw (false), blackDimmed = draw (true);
    int blackDifference = 0;
    for (int y = 0; y < 400; ++y)
        for (int x = 0; x < 600; ++x)
            if (blackPlain.getPixelAt (x, y) != blackDimmed.getPixelAt (x, y))
                ++blackDifference;
    CHECK (blackDifference == 0);
    CHECK (Finish::pearl (juce::Colours::white) == juce::Colours::white);
    CHECK (Finish::stampEdge() == juce::Colours::black.withAlpha (0.75f));
}

TEST_CASE ("The chain's blocks open their stomps' pages; there's no dock under the unit (from 0.17.0)", "[ui]")
{
    ParagonX1AudioProcessor processor;
    std::unique_ptr<juce::AudioProcessorEditor> editor (processor.createEditor());

    // The dock (the rig browser, the selected rig, ECHELON's overview) went for rows 3 and 4.
    std::vector<EqOverview*> eqPanels;
    findAll (*editor, eqPanels);
    CHECK (eqPanels.empty());

    std::vector<SignalChain*> chains;
    findAll (*editor, chains);
    REQUIRE (chains.size() == 1);
    std::vector<EqPage*> eqPages;
    std::vector<LimiterPage*> limiterPages;
    findAll (*editor, eqPages);
    findAll (*editor, limiterPages);
    REQUIRE (eqPages.size() == 1);
    REQUIRE (limiterPages.size() == 1);

    // ECHELON in the chain opens its page; BACK TO PEDAL comes back to the unit.
    chains[0]->onSelect (0);
    CHECK (eqPages[0]->isVisible());
    eqPages[0]->onClose();
    CHECK_FALSE (eqPages[0]->isVisible());

    // The LIMITER's EDIT opens its own page; BACK TO PEDAL comes back.
    std::vector<RackUnit*> racks;
    findAll (*editor, racks);
    REQUIRE (racks.size() == 6);
    racks[5]->getEdit().onClick();
    CHECK (limiterPages[0]->isVisible());
    std::vector<juce::TextButton*> buttons;
    findAll (*limiterPages[0], buttons);
    const auto back = std::find_if (buttons.begin(), buttons.end(), [] (auto* b) { return b->getButtonText() == "BACK TO PEDAL"; });
    REQUIRE (back != buttons.end());
    (*back)->onClick();
    CHECK_FALSE (limiterPages[0]->isVisible());
    CHECK (racks[0]->isVisible());   // back on the unit
}

TEST_CASE ("Six rack units, one to a row in the chain's order, each switched by its POWER footswitch", "[ui]")
{
    ParagonX1AudioProcessor processor;
    std::unique_ptr<juce::AudioProcessorEditor> editor (processor.createEditor());
    editor->setSize (1600, 900);

    // 0.18.0: the four rows are rack units, after the owner's photo of a
    // rack (SPX90, PCM70, SDE-3000): ECHELON, DOMINION, CONSTRICTOR, LIMITER.
    // 0.22.0: six, with MARS and BINARY before GUILLOTINE.
    std::vector<RackUnit*> racks;
    findAll (*editor, racks);
    REQUIRE (racks.size() == 6);
    const juce::StringArray names { "ECHELON", "DOMINION", "CONSTRICTOR", "MARS", "BINARY", "GUILLOTINE" };
    // 0.27.0: four show at a time (scrolled to the top, then to the bottom).
    std::vector<MainView*> views;
    findAll (*editor, views);
    REQUIRE (views.size() == 1);
    for (const auto first : { 0, 2 })
    {
        views.front()->setFirstRack (first);
        for (size_t i = (size_t) first; i < (size_t) first + MainView::racksShown; ++i)
        {
            INFO (names[(int) i]);
            CHECK (racks[i]->getSpec().name == names[(int) i]);
            CHECK (racks[i]->isVisible());
            if (i > (size_t) first)
            {
                CHECK (racks[i]->getX() == racks[(size_t) first]->getX());                   // stacked, left edges level
                CHECK (racks[i]->getY() >= racks[i - 1]->getBottom());                       // under the one above, not overlapping
            }
        }
        CHECK (racks[(size_t) first + MainView::racksShown - 1]->getBottom() <= editor->getChildComponent (0)->getHeight());
    }
    views.front()->setFirstRack (0);

    // The footswitches are the units' POWER switches: no stomps or rig pads any more.
    std::vector<Footswitch*> switches;
    findAll (*editor, switches);
    REQUIRE (switches.size() == 6);
    const auto isOn = [&] (const char* id) { return processor.getParameters().getRawParameterValue (id)->load() > 0.5f; };
    const char* onIds[] = { ParamIDs::eqOn, ParamIDs::domOn, ParamIDs::compOn, ParamIDs::marsOn, ParamIDs::stereoOn, ParamIDs::limitOn };
    for (size_t i = 0; i < racks.size(); ++i)
    {
        INFO (names[(int) i]);
        CHECK (&racks[i]->getPower() == switches[i]);
        REQUIRE_FALSE (isOn (onIds[i]));
        racks[i]->getPower().toggle();
        CHECK (isOn (onIds[i]));
    }

    // ORACLE, stomp 1 before 0.18.0, is a small key beside BYPASS: it opens
    // its page, and is lit while ORACLE listens.
    auto* oracleKey = dynamic_cast<juce::Button*> (editor->findChildWithID ("oracleKey"));
    if (oracleKey == nullptr)
    {
        std::vector<juce::TextButton*> buttons;
        findAll (*editor, buttons);
        for (auto* b : buttons)
            if (b->getComponentID() == "oracleKey")
                oracleKey = b;
    }
    REQUIRE (oracleKey != nullptr);
    std::vector<OraclePage*> oraclePages;
    findAll (*editor, oraclePages);
    REQUIRE (oraclePages.size() == 1);
    CHECK_FALSE (oraclePages[0]->isVisible());
    oracleKey->onClick();
    CHECK (oraclePages[0]->isVisible());
    oraclePages[0]->onClose();
    CHECK_FALSE (oraclePages[0]->isVisible());
    CHECK_FALSE (oracleKey->getToggleState());   // its LED dark: ORACLE is off
}

TEST_CASE ("Rack units: the keys switch what they're labelled, the knobs are their parameters", "[ui]")
{
    ParagonX1AudioProcessor processor;
    std::unique_ptr<juce::AudioProcessorEditor> editor (processor.createEditor());
    std::vector<RackUnit*> racks;
    findAll (*editor, racks);
    REQUIRE (racks.size() == 6);
    const auto value = [&] (const char* id) { return processor.getParameters().getRawParameterValue (id)->load(); };
    const auto press = [&] (RackUnit& rack, const juce::String& label)
    {
        for (const auto& key : rack.getSpec().keys)
            if (key.label == label)
            {
                key.press();
                return key.isOn();
            }
        FAIL ("no key " << label);
        return false;
    };

    CHECK (press (*racks[0], "AUTO GAIN"));
    CHECK (value (ParamIDs::eqAutoGain) > 0.5f);
    CHECK (press (*racks[1], "DELTA"));
    CHECK (value (ParamIDs::domDelta) > 0.5f);
    CHECK (press (*racks[1], "HARD"));
    CHECK (juce::roundToInt (value (ParamIDs::domMode)) == 1);
    CHECK (press (*racks[2], "FET"));
    CHECK (juce::roundToInt (value (ParamIDs::compCharacter)) == 2);
    CHECK (press (*racks[2], "OPTO"));   // the characters are one choice: OPTO replaces FET
    CHECK (juce::roundToInt (value (ParamIDs::compCharacter)) == 1);
    const auto truePeak = value (ParamIDs::limitTruePeak) > 0.5f;
    CHECK (press (*racks[3], "8x"));   // MARS's QUALITY, one choice: 8x is Superb
    CHECK (juce::roundToInt (value (ParamIDs::marsQuality)) == 2);
    CHECK (press (*racks[3], "1x"));
    CHECK (juce::roundToInt (value (ParamIDs::marsQuality)) == 0);
    CHECK (press (*racks[4], "MONO"));   // BINARY's listening in mono
    CHECK (value (ParamIDs::stereoListenMono) > 0.5f);
    CHECK_FALSE (press (*racks[4], "WIDTH"));   // on by default (under BINARY's POWER): pressing turns it off
    CHECK (value (ParamIDs::stereoWidthOn) < 0.5f);
    CHECK (press (*racks[5], "TRUE PEAK") == ! truePeak);

    // ECHELON's MATCH opens ECHELON's page.
    std::vector<EqPage*> eqPages;
    findAll (*editor, eqPages);
    REQUIRE (eqPages.size() == 1);
    press (*racks[0], "MATCH");
    CHECK (eqPages[0]->isVisible());

    const std::array<std::array<const char*, 2>, 6> knobs { { { ParamIDs::eqOutput, ParamIDs::eqGainScale },
                                                              { ParamIDs::domDepth, ParamIDs::domDetail },
                                                              { ParamIDs::compThreshold, ParamIDs::compRatio },
                                                              { ParamIDs::marsInput, ParamIDs::marsMix },
                                                              { ParamIDs::stereoMonoFreq, ParamIDs::stereoWidth },
                                                              { ParamIDs::limitGain, ParamIDs::limitCeiling } } };
    for (size_t i = 0; i < racks.size(); ++i)
        for (size_t k = 0; k < 2; ++k)
            CHECK (juce::String (racks[i]->getSpec().knobs[k].parameterId) == knobs[i][k]);
}

TEST_CASE ("BYPASS passes the clean guitar, on both channels", "[ui][bypass]")
{
    ParagonX1AudioProcessor processor;
    processor.setPlayConfigDetails (1, 2, 48000.0, 512);
    processor.prepareToPlay (48000.0, 512);

    // Make the processed sound very different from the input...
    set (processor, ParamIDs::eqOn, 1.0f);
    set (processor, ParamIDs::eqOutput, 12.0f);
    set (processor, ParamIDs::inputGain, 12.0f);
    set (processor, ParamIDs::bypass, 1.0f);

    std::vector<float> input (512);
    for (size_t i = 0; i < input.size(); ++i)
        input[i] = 0.3f * std::sin (0.05f * (float) i);

    for (int block = 0; block < 4; ++block)
        playThrough (processor, input);   // let the 20 ms bypass fade finish (one block is ~11 ms)
    const auto output = playThrough (processor, input);
    for (size_t i = 0; i < input.size(); ++i)
        REQUIRE_THAT (output[i], WithinAbs (input[i], 1.0e-6));

    CHECK (processor.getBypassParameter() == processor.getParameters().getParameter (ParamIDs::bypass));
}

TEST_CASE ("No latency: BYPASS and the processed sound line up with the input", "[ui][bypass]")
{
    // Nothing in PR7-X's chain looks ahead (the NAM amp, which did, went with
    // PR7-B's bass blocks), so the DAW needn't compensate and bypassing
    // can't shift the sound in time.
    ParagonX1AudioProcessor processor;
    processor.setPlayConfigDetails (1, 2, 44100.0, 512);
    processor.prepareToPlay (44100.0, 512);
    CHECK (processor.getLatencySamples() == 0);

    std::vector<float> click (512, 0.0f);
    click[10] = 0.5f;
    for (const auto bypassed : { false, true })
    {
        INFO ("Bypassed: " << (bypassed ? "yes" : "no"));
        set (processor, ParamIDs::bypass, bypassed ? 1.0f : 0.0f);
        for (int block = 0; block < 4; ++block)
            playThrough (processor, std::vector<float> (512, 0.0f));   // let the bypass fade finish
        const auto output = playThrough (processor, click);
        CHECK_THAT (output[10], WithinAbs (0.5, 1.0e-6));
        CHECK_THAT (output[11], WithinAbs (0.0, 1.0e-6));
    }
}

TEST_CASE ("BYPASS is global: rigs don't change it and it doesn't mark them modified", "[ui][bypass]")
{
    ParagonX1AudioProcessor processor;
    const auto folder = juce::File::getSpecialLocation (juce::File::tempDirectory).getChildFile ("ParagonX1UiTests").getChildFile (juce::Uuid().toString());
    processor.useRigFolder (folder);

    processor.loadRig (*processor.getRigLibrary().findFactory ("Init"));
    set (processor, ParamIDs::eqAutoGain, 1.0f);
    REQUIRE (processor.saveCurrentRigAs ("Reverb Rig"));
    const auto reverbRig = processor.getCurrentRig().file;
    processor.loadRig (*processor.getRigLibrary().findFactory ("Init"));
    set (processor, ParamIDs::bypass, 1.0f);
    CHECK_FALSE (processor.isRigModified());

    processor.loadRig (*processor.getRigLibrary().find (reverbRig));
    CHECK (processor.getParameters().getRawParameterValue (ParamIDs::eqAutoGain)->load() > 0.5f);   // the rig did load
    CHECK (processor.getParameters().getRawParameterValue (ParamIDs::bypass)->load() > 0.5f);
    folder.deleteRecursively();
}

TEST_CASE ("Rigs off the unit (0.18.0): the arrows step through them", "[ui][rigs]")
{
    ParagonX1AudioProcessor processor;
    const auto folder = juce::File::createTempFile ("rigRow");
    processor.useRigFolder (folder);
    std::unique_ptr<juce::AudioProcessorEditor> editor (processor.createEditor());

    std::vector<InkArrowButton*> arrows;
    findAll (*editor, arrows);
    REQUIRE (arrows.size() == 2);   // up, then down, beside the screen
    const auto& entries = processor.getRigLibrary().getEntries();
    REQUIRE (entries.size() > 2);
    processor.loadRig (entries[0]);
    arrows[1]->onClick();
    CHECK (processor.getCurrentRig().name == entries[1].rig.name);
    arrows[0]->onClick();
    CHECK (processor.getCurrentRig().name == entries[0].rig.name);

    folder.deleteRecursively();
}

TEST_CASE ("Opening the window changes nothing in the sound: the rack units only read and show", "[ui][sound]")
{
    // Asked after 0.18.0 ("it sounds a little different"): two processors with
    // the same rig, one with its window open and its timers running (the rack
    // units' meters, keys and knobs), play the same stereo mix. The settings
    // and the sound must come out identical, sample for sample.
    const auto prepare = [] (ParagonX1AudioProcessor& processor)
    {
        processor.setPlayConfigDetails (2, 2, 48000.0, 256);
        processor.prepareToPlay (48000.0, 256);
        const auto* rig = processor.getRigLibrary().findFactory ("Modern Metal Mix");   // ECHELON, DOMINION, CONSTRICTOR
        REQUIRE (rig != nullptr);
        processor.loadRig (*rig);
        set (processor, ParamIDs::limitOn, 1.0f);
        set (processor, ParamIDs::limitMode, 8.0f);   // Modern
        set (processor, ParamIDs::limitGain, 6.0f);
        set (processor, ParamIDs::limitTruePeak, 1.0f);
    };
    ParagonX1AudioProcessor closed, open;
    prepare (closed);
    prepare (open);
    juce::MemoryBlock before;
    open.getStateInformation (before);

    std::unique_ptr<juce::AudioProcessorEditor> editor (open.createEditor());
    editor->setSize (1600, 900);
    juce::MemoryBlock afterOpening;
    open.getStateInformation (afterOpening);
    CHECK (afterOpening == before);   // opening it set nothing

    juce::Random random (3);
    juce::AudioBuffer<float> a (2, 256), b (2, 256);
    juce::MidiBuffer midi;
    double largest = 0.0;
    for (int block = 0, n = 0; block < 600; ++block)
    {
        for (int i = 0; i < 256; ++i, ++n)
        {
            const auto t = n / 48000.0, beat = std::fmod (t, 0.5);
            const auto kick = 0.6 * std::exp (-beat * 14.0) * std::sin (2.0 * juce::MathConstants<double>::pi * (50.0 + 60.0 * std::exp (-beat * 40.0)) * beat);
            const auto left = kick + 0.05 * std::sin (2.0 * juce::MathConstants<double>::pi * 2500.0 * t) + 0.06 * (random.nextFloat() * 2.0 - 1.0);
            const auto right = 0.9 * kick + 0.06 * (random.nextFloat() * 2.0 - 1.0);
            for (auto* buffer : { &a, &b })
            {
                buffer->setSample (0, i, (float) left);
                buffer->setSample (1, i, (float) right);
            }
        }
        closed.processBlock (a, midi);
        open.processBlock (b, midi);
        for (int ch = 0; ch < 2; ++ch)
            for (int i = 0; i < 256; ++i)
                largest = std::max (largest, (double) std::abs (a.getSample (ch, i) - b.getSample (ch, i)));
        if (block % 20 == 0)   // the window's timers (30 Hz) run as they would
        {
            juce::Thread::sleep (35);
            juce::Timer::callPendingTimersSynchronously();
        }
    }
    CHECK (largest == 0.0);
    juce::MemoryBlock afterPlaying;
    open.getStateInformation (afterPlaying);
    CHECK (afterPlaying == before);
}

TEST_CASE ("MARS and BINARY: EDIT and the chain open their pages, BACK comes back", "[ui][mars][stereo]")
{
    ParagonX1AudioProcessor processor;
    std::unique_ptr<juce::AudioProcessorEditor> editor (processor.createEditor());
    editor->setSize (1600, 900);
    std::vector<RackUnit*> racks;
    findAll (*editor, racks);
    REQUIRE (racks.size() == 6);
    std::vector<MarsPage*> marsPages;
    std::vector<StereoPage*> stereoPages;
    findAll (*editor, marsPages);
    findAll (*editor, stereoPages);
    REQUIRE (marsPages.size() == 1);
    REQUIRE (stereoPages.size() == 1);

    const auto backOf = [] (juce::Component& page)
    {
        std::vector<juce::TextButton*> buttons;
        findAll (page, buttons);
        const auto back = std::find_if (buttons.begin(), buttons.end(), [] (auto* b) { return b->getButtonText() == "BACK TO PEDAL"; });
        REQUIRE (back != buttons.end());
        (*back)->onClick();
    };

    CHECK_FALSE (marsPages[0]->isVisible());
    racks[3]->getEdit().onClick();
    CHECK (marsPages[0]->isVisible());
    CHECK_FALSE (racks[3]->isVisible());
    backOf (*marsPages[0]);
    CHECK_FALSE (marsPages[0]->isVisible());
    CHECK (racks[3]->isVisible());

    racks[4]->getEdit().onClick();
    CHECK (stereoPages[0]->isVisible());
    backOf (*stereoPages[0]);
    CHECK_FALSE (stereoPages[0]->isVisible());

    // The signal chain: six blocks, MARS fourth and BINARY fifth, opening their pages.
    std::vector<SignalChain*> chains;
    findAll (*editor, chains);
    REQUIRE (chains.size() == 1);
    chains[0]->onSelect (3);
    CHECK (marsPages[0]->isVisible());
    chains[0]->onSelect (4);
    CHECK (stereoPages[0]->isVisible());
    CHECK_FALSE (marsPages[0]->isVisible());
}

TEST_CASE ("MARS's page: picking a band moves its controls to that band", "[ui][mars]")
{
    ParagonX1AudioProcessor processor;
    MarsPage page (processor);
    page.setSize (1420, 720);
    auto& state = processor.getParameters();
    state.getParameter (ParamIDs::marsBands)->setValueNotifyingHost (state.getParameter (ParamIDs::marsBands)->convertTo0to1 (2.0f));   // 3 bands

    std::vector<juce::Slider*> sliders;
    findAll (page, sliders);
    const auto driveKnob = std::find_if (sliders.begin(), sliders.end(), [] (auto* s) { return s->getTooltip().startsWith ("How hard the band is driven"); });
    REQUIRE (driveKnob != sliders.end());

    page.selectBand (2);
    (*driveKnob)->setValue (0.8, juce::sendNotificationSync);
    CHECK_THAT (state.getRawParameterValue (ParamIDs::marsBand (2, "Drive"))->load(), Catch::Matchers::WithinAbs (0.8, 0.001));
    CHECK_THAT (state.getRawParameterValue (ParamIDs::marsBand (0, "Drive"))->load(), Catch::Matchers::WithinAbs (0.3, 0.001));   // band 1 untouched
    page.selectBand (0);
    CHECK_THAT ((*driveKnob)->getValue(), Catch::Matchers::WithinAbs (0.3, 0.001));

    // The display: its frequency scale goes both ways.
    auto& display = page.getDisplay();
    CHECK_THAT (display.frequencyAt (display.xFor (1000.0f)), Catch::Matchers::WithinRel (1000.0, 0.01));
}

// Hidden (run with "[uicpu]"): how much of one core the open window takes,
// on a screen (xvfb -s "-screen 0 1920x1080x24"), with audio running.
// PARAGON_UICPU_RACK=n opens rack unit n's page (0 ECHELON ... 5 BINARY) by
// its EDIT; PARAGON_UICPU_ORACLE=1 ORACLE's page; PARAGON_UICPU_PARAMS=id=value,...;
// PARAGON_UICPU_NOISE=1 plays noise (meters moving) instead of silence.
TEST_CASE ("CPU of the open window", "[.][uicpu]")
{
    ParagonX1AudioProcessor processor;
    processor.setPlayConfigDetails (2, 2, 48000.0, 256);
    processor.prepareToPlay (48000.0, 256);
    // PARAGON_UICPU_NOWINDOW=1: the sound alone (no window), to tell the two apart.
    const auto noWindow = juce::SystemStats::getEnvironmentVariable ("PARAGON_UICPU_NOWINDOW", {}) == "1";
    std::unique_ptr<juce::AudioProcessorEditor> editor (processor.createEditor());
    if (noWindow) editor.reset();
#if defined (__linux__)
    if (auto* x11 = dlopen ("libX11.so.6", RTLD_NOW))
        if (auto* setHandler = (void* (*) (int (*) (void*, void*))) dlsym (x11, "XSetErrorHandler"))
            setHandler ([] (void*, void*) { return 0; });
#endif
    if (editor != nullptr)
    {
        editor->addToDesktop (0);
        editor->setVisible (true);
    }
    if (const auto rack = juce::SystemStats::getEnvironmentVariable ("PARAGON_UICPU_RACK", {}); editor != nullptr && rack.isNotEmpty())
    {
        std::vector<RackUnit*> racks;
        findAll (*editor, racks);
        REQUIRE (racks.size() > (size_t) rack.getIntValue());
        racks[(size_t) rack.getIntValue()]->getEdit().onClick();
    }
    if (editor != nullptr && juce::SystemStats::getEnvironmentVariable ("PARAGON_UICPU_ORACLE", {}) == "1")
    {
        std::function<juce::Component* (juce::Component&)> byId = [&] (juce::Component& c) -> juce::Component*
        {
            if (c.getComponentID() == "oracleKey") return &c;
            for (auto* child : c.getChildren()) if (auto* f = byId (*child)) return f;
            return nullptr;
        };
        if (auto* key = dynamic_cast<juce::Button*> (byId (*editor)))
            key->onClick();
    }
    for (const auto& pair : juce::StringArray::fromTokens (juce::SystemStats::getEnvironmentVariable ("PARAGON_UICPU_PARAMS", {}), ",", {}))
        set (processor, pair.upToFirstOccurrenceOf ("=", false, false).toRawUTF8(), pair.fromFirstOccurrenceOf ("=", false, false).getFloatValue());
    const auto noise = juce::SystemStats::getEnvironmentVariable ("PARAGON_UICPU_NOISE", {}) == "1";

    std::atomic<bool> running { true };
    std::thread audio ([&]
    {
        juce::AudioBuffer<float> buffer (2, 256);
        juce::MidiBuffer midi;
        juce::Random random (3);
        while (running)
        {
            buffer.clear();
            if (noise)
                for (int ch = 0; ch < 2; ++ch)
                    for (int i = 0; i < 256; ++i)
                        buffer.setSample (ch, i, 0.2f * (random.nextFloat() * 2.0f - 1.0f));
            processor.processBlock (buffer, midi);
            std::this_thread::sleep_for (std::chrono::microseconds (5333));
        }
    });

    std::clock_t cpuStart = 0;
    double wallStart = 0.0, cpu = 0.0, wall = 0.0;
    // PARAGON_UICPU_SETTLE=seconds before measuring (default 2): GUILLOTINE's history fills over its first few seconds.
    const auto settleMs = 1000 * juce::jmax (1, juce::SystemStats::getEnvironmentVariable ("PARAGON_UICPU_SETTLE", "2").getIntValue());
    juce::Timer::callAfterDelay (settleMs, [&] { cpuStart = std::clock(); wallStart = juce::Time::getMillisecondCounterHiRes(); });
    juce::Timer::callAfterDelay (settleMs + 10000, [&]
    {
        cpu = (double) (std::clock() - cpuStart) / CLOCKS_PER_SEC;
        wall = (juce::Time::getMillisecondCounterHiRes() - wallStart) / 1000.0;
        juce::MessageManager::getInstance()->stopDispatchLoop();
    });
    juce::MessageManager::getInstance()->runDispatchLoop();
    std::printf ("window: %.1f%% of a core (whole process)\n", 100.0 * cpu / wall);
    running = false;
    audio.join();
}

namespace
{
    // Loud stereo noise through the plugin, so meters and readings move.
    void playNoiseThrough (ParagonX1AudioProcessor& processor, int blocks, float level)
    {
        juce::AudioBuffer<float> buffer (2, 256);
        juce::MidiBuffer midi;
        juce::Random random (5);
        for (int block = 0; block < blocks; ++block)
        {
            for (int ch = 0; ch < 2; ++ch)
                for (int i = 0; i < buffer.getNumSamples(); ++i)
                    buffer.setSample (ch, i, level * (random.nextFloat() * 2.0f - 1.0f));
            processor.processBlock (buffer, midi);
        }
    }
}

TEST_CASE ("The rack units redraw only what changed: nothing while idle, their readings when they move, everything for a setting", "[ui]")
{
    ParagonX1AudioProcessor processor;
    processor.setPlayConfigDetails (2, 2, 48000.0, 256);
    processor.prepareToPlay (48000.0, 256);
    std::unique_ptr<juce::AudioProcessorEditor> editor (processor.createEditor());
    std::vector<RackUnit*> racks;
    findAll (*editor, racks);
    REQUIRE (racks.size() == 6);

    // Redrawing all six 30 times a second for nothing took most of a core:
    // once drawn, an idle unit draws nothing.
    for (auto* rack : racks)
    {
        CHECK (rack->checkRedraw() == RackUnit::Redraw::whole);
        for (int tick = 0; tick < 3; ++tick)
            CHECK (rack->checkRedraw() == RackUnit::Redraw::nothing);
    }

    // A setting: the whole unit (its knobs' values, keys, screen).
    auto& constrictor = *racks[2];
    REQUIRE (constrictor.getSpec().name == "CONSTRICTOR");
    set (processor, ParamIDs::compOn, 1.0f);
    set (processor, ParamIDs::compThreshold, -40.0f);
    CHECK (constrictor.checkRedraw() == RackUnit::Redraw::whole);
    CHECK (constrictor.checkRedraw() == RackUnit::Redraw::nothing);

    // Loud sound: its gain reduction moves, so its ladder and screen redraw,
    // not the whole unit.
    playNoiseThrough (processor, 40, 0.8f);
    CHECK (constrictor.checkRedraw() == RackUnit::Redraw::parts);
}

TEST_CASE ("A rack unit redrawn only where a reading moved matches the unit drawn whole", "[ui]")
{
    // The timer redraws only the ladder, the keys' LEDs and the screen when
    // a reading moves: everything that changes must lie inside them, or the
    // unit would keep stale pixels.
    ParagonX1AudioProcessor processor;
    processor.setPlayConfigDetails (2, 2, 48000.0, 256);
    processor.prepareToPlay (48000.0, 256);
    std::unique_ptr<juce::AudioProcessorEditor> editor (processor.createEditor());
    std::vector<RackUnit*> racks;
    findAll (*editor, racks);
    REQUIRE (racks.size() == 6);
    for (const auto* id : { ParamIDs::domOn, ParamIDs::compOn, ParamIDs::marsOn, ParamIDs::stereoOn, ParamIDs::limitOn })
        set (processor, id, 1.0f);
    set (processor, ParamIDs::compThreshold, -40.0f);

    // Both finishes (0.24.0: Obsidian, the default, and Aurora), so the test
    // doesn't depend on which one a fresh process starts in.
    std::map<Finish::Type, int> checked;
    for (const auto finish : { Finish::Type::obsidian, Finish::Type::aurora })
    for (auto* rack : racks)
    {
        Finish::set (finish, false);
        CAPTURE (Finish::names[(int) finish], rack->getSpec().name);
        {
            std::vector<MainView*> views;   // (0.27.0: four show at a time; this one scrolled into view)
            findAll (*editor, views);
            REQUIRE (views.size() == 1);
            views.front()->showRackUnit ((int) (std::find (racks.begin(), racks.end(), rack) - racks.begin()));
        }
        REQUIRE (! rack->getBounds().isEmpty());
        // Quiet first, so the readings fall back; then loud sound moves them.
        playNoiseThrough (processor, 400, 0.0f);
        rack->checkRedraw();
        rack->checkRedraw();
        const auto draw = [rack] (juce::Image& image, juce::Rectangle<int> clip)
        {
            juce::Graphics g (image);
            if (! clip.isEmpty())
                g.reduceClipRegion (clip);
            rack->paintEntireComponent (g, false);
        };
        rack->checkRedraw();
        juce::Image before (juce::Image::ARGB, rack->getWidth(), rack->getHeight(), true);
        draw (before, {});

        // A reading moves (loud sound, then the timer's check).
        playNoiseThrough (processor, 40, 0.8f);
        if (rack->checkRedraw() != RackUnit::Redraw::parts)
            continue;   // nothing moved on this one, or a setting did
        auto patched = before.createCopy();
        juce::RectangleList<int> parts;
        parts.add (rack->ladderArea());
        parts.add (rack->keyLedArea());
        parts.add (rack->screenArea());
        for (const auto& part : parts)
        {
            // The window draws what's behind the unit first; here that's nothing.
            patched.clear (part);
            draw (patched, part);
        }
        ++checked[finish];
        juce::Image whole (juce::Image::ARGB, rack->getWidth(), rack->getHeight(), true);
        draw (whole, {});

        // Out of 255. Stale pixels (a reading drawn outside the parts that
        // are redrawn) would differ a lot, anywhere. Smoothing where a
        // redrawn part meets its own edge differs by a point, or two on
        // macOS (its drawing smooths a clip's edge a little differently on
        // Obsidian's dark metal): allowed only on a part's 1-pixel rim.
        const auto onRim = [&parts] (int x, int y)
        {
            for (const auto& part : parts)
                if (part.expanded (1).contains (x, y) && ! part.reduced (1).contains (x, y))
                    return true;
            return false;
        };
        int worst = 0, worstInside = 0;
        for (int y = 0; y < whole.getHeight(); ++y)
            for (int x = 0; x < whole.getWidth(); ++x)
            {
                const auto a = whole.getPixelAt (x, y), b = patched.getPixelAt (x, y);
                const auto difference = juce::jmax (std::abs ((int) a.getRed() - (int) b.getRed()), std::abs ((int) a.getGreen() - (int) b.getGreen()),
                                                    std::abs ((int) a.getBlue() - (int) b.getBlue()), std::abs ((int) a.getAlpha() - (int) b.getAlpha()));
                worst = juce::jmax (worst, difference);
                if (! onRim (x, y))
                    worstInside = juce::jmax (worstInside, difference);
            }
        CHECK (worstInside <= 1);   // everywhere but the rims: the same, to the smoothing's point
        CHECK (worst <= 3);         // the rims: a point or two of smoothing, invisible
    }
    // The units whose reading moved (of DOMINION, CONSTRICTOR, MARS, BINARY
    // and GUILLOTINE; a held reading may not move again on the second pass).
    CHECK (checked[Finish::Type::obsidian] >= 3);
    CHECK (checked[Finish::Type::aurora] >= 3);
}

TEST_CASE ("A screen draws the same whatever colour was set before it (its kept shadow isn't faded)", "[ui]")
{
    // The frame's shadow is kept as a picture, and JUCE draws a picture at
    // the current colour's opacity: a half-clear colour left by whatever was
    // drawn before (the faceplate's INPUT meter, for one) faded it.
    const juce::Rectangle<float> bounds (20.3f, 30.6f, 180.0f, 70.0f);
    const auto render = [&] (juce::Colour before)
    {
        juce::Image image (juce::Image::ARGB, 240, 140, true);
        juce::Graphics g (image);
        g.fillAll (juce::Colours::white);
        g.setColour (before);
        LedDisplay::paintScreen (g, bounds, 1.0f);
        return image;
    };
    const auto opaque = render (juce::Colours::black), faint = render (juce::Colours::orange.withAlpha (0.3f));
    int worst = 0;
    for (int y = 0; y < opaque.getHeight(); ++y)
        for (int x = 0; x < opaque.getWidth(); ++x)
            worst = juce::jmax (worst, std::abs ((int) opaque.getPixelAt (x, y).getRed() - (int) faint.getPixelAt (x, y).getRed()));
    CHECK (worst == 0);
}

TEST_CASE ("0.27.0: four rack units show at a time, at full size; the wheel, the bar and the chain scroll to the others", "[ui]")
{
    ParagonX1AudioProcessor processor;
    std::unique_ptr<juce::AudioProcessorEditor> editor (processor.createEditor());
    std::vector<MainView*> views;
    findAll (*editor, views);
    REQUIRE (views.size() == 1);
    auto& view = *views.front();
    std::vector<RackUnit*> racks;
    findAll (view, racks);
    REQUIRE (racks.size() == 6);
    std::vector<RackScroller*> scrollers;
    findAll (view, scrollers);
    REQUIRE (scrollers.size() == 1);
    auto& scroller = *scrollers.front();

    const auto shown = [&]
    {
        juce::String s;
        for (auto* rack : racks)
            s << (rack->isVisible() ? "1" : "0");
        return s;
    };
    CHECK (view.getFirstRack() == 0);
    CHECK (shown() == "111100");
    // At full size again: drawn in the shape it was designed in (six rows squeezed each to ~65% of its height).
    const auto shape = (float) racks[0]->getHeight() / (float) racks[0]->getWidth();
    CHECK_THAT (shape, Catch::Matchers::WithinRel (RackUnit::referenceHeight / RackUnit::referenceWidth, 0.04f));
    CHECK (RackUnit::lettering >= 1.5f);
    // The four rows sit one under another, the bar beside them.
    for (int i = 0; i < 3; ++i)
        CHECK (racks[(size_t) i]->getBottom() <= racks[(size_t) i + 1]->getY());
    CHECK (scroller.getX() >= racks[0]->getRight());
    CHECK (scroller.getY() == racks[0]->getY());

    const auto mouse = [&] (juce::Component& c, juce::Point<float> at)
    {
        const auto now = juce::Time::getCurrentTime();
        return juce::MouseEvent (juce::Desktop::getInstance().getMainMouseSource(), at, juce::ModifierKeys::leftButtonModifier,
                                 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, &c, &c, now, at, now, 1, false);
    };
    const auto wheel = [&] (juce::Point<float> at, float deltaY)
    {
        juce::MouseWheelDetails details {};
        details.deltaY = deltaY;
        view.mouseWheelMove (mouse (view, at), details);
    };
    const auto overRack = racks[1]->getBounds().getCentre().toFloat();

    // The wheel: a notch down (Windows: 0.47) a unit; it stops at the end; up comes back.
    wheel (overRack, -0.47f);
    CHECK (view.getFirstRack() == 1);
    CHECK (shown() == "011110");
    wheel (overRack, -0.47f);
    CHECK (view.getFirstRack() == 2);   // (one notch, one unit: never two)
    wheel (overRack, -0.47f);
    CHECK (view.getFirstRack() == 2);
    CHECK (shown() == "001111");
    wheel (overRack, 0.47f);
    CHECK (view.getFirstRack() == 1);
    // A trackpad's small steps add up to a unit.
    for (int i = 0; i < 3; ++i)   // (0.21: not yet a unit)
        wheel (overRack, 0.07f);
    CHECK (view.getFirstRack() == 1);
    wheel (overRack, 0.07f);
    CHECK (view.getFirstRack() == 0);
    // Not over the rack (the header): nothing.
    wheel ({ 20.0f, 20.0f }, -0.47f);
    CHECK (view.getFirstRack() == 0);

    // The bar: clicked below the lit part, it moves there; dragged from the lit part, it follows.
    const auto h = (float) scroller.getHeight();
    scroller.mouseDown (mouse (scroller, { (float) scroller.getWidth() * 0.5f, h - 2.0f }));
    CHECK (view.getFirstRack() == 2);
    scroller.mouseDown (mouse (scroller, { (float) scroller.getWidth() * 0.5f, 2.0f }));
    CHECK (view.getFirstRack() == 0);
    scroller.mouseDown (mouse (scroller, { (float) scroller.getWidth() * 0.5f, h * 0.3f }));   // (on the lit part: nothing yet)
    CHECK (view.getFirstRack() == 0);
    scroller.mouseDrag (mouse (scroller, { (float) scroller.getWidth() * 0.5f, h * 0.3f + h / 6.0f }));   // one unit down
    CHECK (view.getFirstRack() == 1);

    // The chain: a block scrolls its unit into view (and opens its page, as before).
    std::vector<SignalChain*> chains;
    findAll (view, chains);
    REQUIRE (chains.size() == 1);
    chains.front()->onSelect (5);   // GUILLOTINE
    CHECK (view.getFirstRack() == 2);
    chains.front()->onSelect (3);   // MARS: already in view, no scroll
    CHECK (view.getFirstRack() == 2);
    chains.front()->onSelect (0);   // ECHELON
    CHECK (view.getFirstRack() == 0);
    CHECK (! racks[0]->isVisible());   // (behind ECHELON's page)
    view.setFirstRack (0);
}

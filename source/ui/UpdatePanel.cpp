#include "UpdatePanel.h"

#include "ui/DockPanels.h"
#include "ui/ParagonLookAndFeel.h"

using namespace paragon::updates;

namespace
{
    void styleKey (juce::TextButton& button, bool primary)
    {
        button.setColour (juce::TextButton::buttonColourId, primary ? ParagonColours::accentDim.withAlpha (0.6f) : juce::Colour (0xff151217));
        button.setColour (juce::TextButton::textColourOffId, primary ? ParagonColours::accent : ParagonColours::text);
    }

    // What UPDATE leaves waiting. On Windows the helper runs in a console window of its own (cmd.exe, started by
    // the studio's startHelper) that sits there until the DAW closes: closing it would stop the update.
    juce::String waitingText (const juce::String& host)
    {
        auto text = "THE UPDATE INSTALLS WHEN YOU CLOSE " + host + ".";
       #if JUCE_WINDOWS
        text << "\nA SMALL BLACK WINDOW WAITS FOR THAT: LEAVE IT OPEN. IT COPIES THE NEW VERSION, THEN CLOSES BY ITSELF.";
       #endif
        return text;
    }

    struct Downloaded
    {
        juce::File zip;
        juce::String error;
    };

    struct Unpacked
    {
        juce::File folder;
        juce::String error;
    };
}

UpdatePanel::UpdatePanel (std::unique_ptr<PluginUpdates::Settings> s)
    : settings (std::move (s))
{
    notes.setMultiLine (true, true);
    notes.setReadOnly (true);
    notes.setCaretVisible (false);
    notes.setScrollbarsShown (true);
    notes.setFont (juce::FontOptions (14.0f));
    notes.setColour (juce::TextEditor::backgroundColourId, juce::Colour (0xff09070a));
    notes.setColour (juce::TextEditor::outlineColourId, ParagonColours::panelEdge);
    notes.setColour (juce::TextEditor::focusedOutlineColourId, ParagonColours::panelEdge);
    notes.setColour (juce::TextEditor::textColourId, ParagonColours::text);
    notes.setColour (juce::TextEditor::highlightColourId, ParagonColours::accentDim);
    addChildComponent (notes);

    styleKey (updateKey, true);
    for (auto* key : { &downloadKey, &laterKey, &cancelKey, &againKey, &folderKey })
        styleKey (*key, false);
    for (auto* key : { &updateKey, &downloadKey, &laterKey, &cancelKey, &againKey, &folderKey })
        addChildComponent (*key);

    updateKey.setTooltip ("Downloads it, and copies it over this PR7-X when you close your DAW");
    downloadKey.setTooltip ("Downloads the zip into Documents/Paragon/Paragon PR7-X/Updates, to install yourself");
    updateKey.onClick = [this] { download (true); };
    downloadKey.onClick = [this] { download (false); };
    againKey.onClick = [this] { check (false); };
    folderKey.onClick = [this] { openFolder (folderToOpen); };
    cancelKey.onClick = [this]
    {
        job.reset();   // (cancels it: a part downloaded is deleted)
        stopTimer();
        if (answer.has_value() && answer->newer)
            showAnswer (*answer, false);
        else
            setState (State::idle, {});
    };
    laterKey.onClick = [this]
    {
        setState (State::idle, {});
        if (onClose)
            onClose();
    };
}

UpdatePanel::~UpdatePanel()
{
    job.reset();
}

void UpdatePanel::setLit (bool shouldBeLit)
{
    if (lit == shouldBeLit)
        return;
    lit = shouldBeLit;
    if (onLitChanged)
        onLitChanged();
}

void UpdatePanel::setState (State newState, const juce::String& newTitle, const juce::String& newSubtitle)
{
    state = newState;
    title = newTitle;
    subtitle = newSubtitle;
    const auto busy = newState == State::checking || newState == State::downloading || newState == State::unpacking;

    notes.setVisible (newState == State::ready && notes.getText().isNotEmpty());
    updateKey.setVisible (newState == State::ready && answer.has_value() && answer->asset.has_value());
    downloadKey.setVisible (updateKey.isVisible());
    laterKey.setVisible (! busy && newState != State::idle);
    laterKey.setButtonText (newState == State::ready ? "LATER" : "CLOSE");
    cancelKey.setVisible (busy && newState != State::unpacking);
    againKey.setVisible (newState == State::upToDate || newState == State::failed);
    folderKey.setVisible ((newState == State::downloaded || newState == State::notWritable || newState == State::notInstalled
                           || newState == State::failed) && folderToOpen.isDirectory());
    shownProgress = -2;
    resized();
    repaint();
}

//==============================================================================
void UpdatePanel::check (bool quiet)
{
    const auto showChecking = [this] { setState (State::checking, "CHECKING FOR UPDATES...", "ASKING GITHUB FOR PARAGON PR7-X'S RELEASES"); };
    if (job != nullptr)
    {
        if (! quiet && checkingQuietly)   // (asked while the quiet check runs: it answers out loud instead)
        {
            checkingQuietly = false;
            showChecking();
        }
        return;
    }
    checkingQuietly = quiet;
    if (! quiet)
        showChecking();
    auto src = source;
    job = std::make_shared<Job<Answer>> (
        [src] (const std::atomic<bool>& cancelled) { return checkReleases (src, &cancelled); },
        [this] (Answer a)
        {
            job.reset();
            showAnswer (a, std::exchange (checkingQuietly, false));
        });
}

bool UpdatePanel::checkIfDue()
{
    if (! automatic || job != nullptr)
        return false;
    // Found by an earlier check (today's, in another window) and not installed: lit again straight away.
    const auto found = settings->foundVersion();
    if (found.isNotEmpty() && compareVersions (found, source.currentVersion) > 0 && settings->pendingVersion().isEmpty())
        setLit (true);
    if (! settings->autoCheck())
        return false;
    const auto now = juce::Time::getCurrentTime();
    if (now - settings->lastCheck() < juce::RelativeTime::days (1.0))
        return false;
    settings->setLastCheck (now);   // (when it starts: at most once a day even when GitHub can't be reached)
    check (true);
    return true;
}

void UpdatePanel::showAnswer (const Answer& a, bool quiet)
{
    // An UPDATE already waiting for this DAW to close: say so instead of offering it again.
    const auto pending = settings->pendingVersion();
    const auto waiting = pending.isNotEmpty() && settings->pendingProcess() == currentProcessId()
                         && a.reached && compareVersions (pending, a.newest) >= 0;
    if (a.reached)
        settings->setFoundVersion (a.newer ? a.newest : juce::String());

    if (quiet)
    {
        if (a.reached && a.newer && ! waiting)
        {
            answer = a;
            notes.setText (a.notesText (source.notesEndAt), false);
            setLit (true);
        }
        return;   // (otherwise nothing shown: a quiet check says nothing)
    }

    answer = a;
    folderToOpen = juce::File();
    if (! a.reached)
    {
        setState (State::failed, "COULDN'T CHECK", a.error.toUpperCase());
        return;
    }
    if (waiting)
    {
        setLit (false);
        setState (State::waiting, pending + " IS READY TO INSTALL", waitingText (PluginUpdates::hostName()));
        return;
    }
    if (! a.newer)
    {
        setLit (false);
        setState (State::upToDate, "UP TO DATE: " + source.currentVersion, "THIS IS THE NEWEST PARAGON PR7-X");
        return;
    }
    setLit (true);
    notes.setText (a.notesText (source.notesEndAt), false);
    notes.moveCaretToTop (false);
    juce::String sub = "YOU HAVE " + source.currentVersion + ". WHAT'S NEW:";
    if (! a.asset.has_value())
        sub = a.noAsset.toUpperCase();
    setState (State::ready, a.newest + " IS READY", sub);
}

bool UpdatePanel::showJustInstalled()
{
    const auto current = source.currentVersion;
    const auto pending = settings->pendingVersion();
    const auto lastSeen = settings->lastSeenVersion();
    settings->setLastSeenVersion (current);
    folderToOpen = juce::File();

    if (pending.isNotEmpty())
    {
        if (settings->pendingProcess() == currentProcessId())
            return false;   // (the same DAW still open: the copy hasn't happened yet)
        settings->setPending ({}, 0);
        if (compareVersions (current, pending) >= 0)
        {
            setState (State::installed, "UPDATED TO " + current, "PARAGON PR7-X " + current + " IS INSTALLED");
            return true;
        }
        folderToOpen = source.downloadFolder;
        setState (State::notInstalled, pending + " WASN'T INSTALLED",
                  "THE COPY DIDN'T HAPPEN: SEE UPDATE LOG.TXT IN THE UPDATES FOLDER, OR COPY "
                      + PluginUpdates::bundleName.toUpperCase() + " FROM THERE BY HAND");
        return true;
    }
    if (lastSeen.isNotEmpty() && compareVersions (current, lastSeen) > 0)
    {
        setState (State::installed, "UPDATED TO " + current, "PARAGON PR7-X " + current + " IS INSTALLED");
        return true;
    }
    return false;
}

//==============================================================================
void UpdatePanel::download (bool thenInstall)
{
    if (job != nullptr || ! answer.has_value() || ! answer->asset.has_value())
        return;
    const auto asset = *answer->asset;
    const auto version = answer->newest;
    progress = std::make_shared<std::atomic<double>> (-1.0);
    setState (State::downloading, "DOWNLOADING " + version, asset.name.toUpperCase());
    startTimerHz (15);   // (only while it downloads: the bar)

    auto src = source;
    auto prog = progress;
    job = std::make_shared<Job<Downloaded>> (
        [src, asset, prog] (const std::atomic<bool>& cancelled)
        {
            Downloaded d;
            d.zip = downloadAsset (asset, src.downloadFolder, src, d.error, &cancelled, [prog] (double p) { prog->store (p); });
            return d;
        },
        [this, thenInstall, version] (Downloaded d)
        {
            job.reset();
            stopTimer();
            if (d.error.isNotEmpty() || ! d.zip.existsAsFile())
            {
                setState (State::failed, "THE DOWNLOAD FAILED", d.error.toUpperCase());
                return;
            }
            if (! thenInstall)
            {
                folderToOpen = d.zip.getParentDirectory();
                setState (State::downloaded, version + " DOWNLOADED",
                          "SAVED IN " + folderToOpen.getFullPathName().toUpperCase() + ". CLOSE YOUR DAW, UNZIP IT AND COPY "
                              + PluginUpdates::bundleName.toUpperCase() + " INTO YOUR VST3 FOLDER");
                return;
            }
            unpackAndInstall (d.zip, PluginUpdates::loadedBundle(), automatic);
        });
}

void UpdatePanel::installFrom (const juce::File& zip, const juce::File& loaded, bool startTheHelper)
{
    // (tests: the same steps as UPDATE after its download, unpacked on this thread so no message loop is needed)
    const auto unpacked = zip.getParentDirectory().getChildFile (zip.getFileNameWithoutExtension());
    juce::String error;
    if (! extractZip (zip, unpacked, error))
    {
        setState (State::failed, "COULDN'T UNPACK IT", error.toUpperCase());
        return;
    }
    finishInstall (unpacked, loaded, startTheHelper);
}

void UpdatePanel::unpackAndInstall (const juce::File& zip, const juce::File& loaded, bool startTheHelper)
{
    const auto unpacked = zip.getParentDirectory().getChildFile (zip.getFileNameWithoutExtension());
    setState (State::unpacking, "UNPACKING...", zip.getFileName().toUpperCase());
    job = std::make_shared<Job<Unpacked>> (
        [zip, unpacked] (const std::atomic<bool>&)
        {
            Unpacked u;
            if (extractZip (zip, unpacked, u.error))
                u.folder = unpacked;
            return u;
        },
        [this, loaded, startTheHelper] (Unpacked u)
        {
            job.reset();
            if (u.error.isNotEmpty())
            {
                setState (State::failed, "COULDN'T UNPACK IT", u.error.toUpperCase());
                return;
            }
            finishInstall (u.folder, loaded, startTheHelper);
        });
}

void UpdatePanel::finishInstall (const juce::File& unpacked, const juce::File& loaded, bool startTheHelper)
{
    folderToOpen = unpacked;
    const auto newBundle = PluginUpdates::bundleIn (unpacked);
    const auto version = answer.has_value() ? answer->newest : juce::String();
    const auto host = PluginUpdates::hostName();
    if (newBundle == juce::File())
    {
        setState (State::failed, "COULDN'T INSTALL IT", "THE ZIP HAS NO " + PluginUpdates::bundleName.toUpperCase());
        return;
    }
    if (loaded == juce::File())
    {
        setState (State::notWritable, "INSTALL IT BY HAND",
                  "COULDN'T FIND WHERE THIS PR7-X IS INSTALLED. CLOSE " + host + " AND COPY "
                      + PluginUpdates::bundleName.toUpperCase() + " FROM THE FOLDER JUST OPENED INTO YOUR VST3 FOLDER");
        openFolder (unpacked);
        return;
    }
    if (! canWriteTo (loaded.getParentDirectory()) || (loaded.exists() && ! loaded.hasWriteAccess()))
    {
        // C:\Program Files\Common Files\VST3 needs administrator rights, which the helper hasn't got.
        setState (State::notWritable, "INSTALL IT BY HAND",
                  loaded.getParentDirectory().getFullPathName().toUpperCase() + " NEEDS ADMINISTRATOR RIGHTS TO CHANGE. CLOSE " + host
                      + ", THEN COPY " + PluginUpdates::bundleName.toUpperCase() + " FROM THE FOLDER JUST OPENED INTO IT (WINDOWS WILL ASK TO CONFIRM)");
        openFolder (unpacked);
        return;
    }

    const auto plan = PluginUpdates::installPlan (newBundle, loaded, currentProcessId(), source.downloadFolder.getChildFile ("update log.txt"));
    if (startTheHelper)
    {
        juce::String error;
        if (! startHelper (plan, source.downloadFolder, error))
        {
            setState (State::failed, "COULDN'T START THE INSTALL", error.toUpperCase());
            return;
        }
    }
    settings->setPending (version, currentProcessId());
    setLit (false);
    folderToOpen = juce::File();
    setState (State::waiting, version + " IS READY TO INSTALL", waitingText (host));
}

void UpdatePanel::showDownloadingForSnapshot (double fraction)
{
    progress = std::make_shared<std::atomic<double>> (fraction);
    setState (State::downloading, "DOWNLOADING " + (answer.has_value() ? answer->newest : juce::String()),
              answer.has_value() && answer->asset.has_value() ? answer->asset->name.toUpperCase() : juce::String());
}

void UpdatePanel::showWaitingForSnapshot()
{
    setState (State::waiting, (answer.has_value() ? answer->newest : juce::String()) + " IS READY TO INSTALL",
              waitingText (PluginUpdates::hostName()));
}

void UpdatePanel::openFolder (const juce::File& folder)
{
    if (automatic && folder.isDirectory())
        folder.startAsProcess();
}

void UpdatePanel::timerCallback()
{
    // The bar redraws only when the percentage it shows moves.
    if (progress == nullptr)
        return;
    const auto p = progress->load();
    const auto shown = p < 0.0 ? -1 : (int) std::floor (p * 100.0);
    if (shown != shownProgress)
    {
        shownProgress = shown;
        repaint (barArea.expanded (2).withTrimmedBottom (-20));
    }
}

//==============================================================================
void UpdatePanel::paint (juce::Graphics& g)
{
    if (state == State::idle)
        return;
    DockStyle::drawPanel (g, getLocalBounds().toFloat());
    auto inner = getLocalBounds().reduced (28, 22);

    const auto good = state == State::upToDate || state == State::installed || state == State::ready || state == State::waiting;
    g.setColour (good ? ParagonColours::accent : (state == State::failed || state == State::notInstalled || state == State::notWritable)
                                                       ? ParagonColours::meterRed
                                                       : ParagonColours::text);
    g.setFont (juce::FontOptions (24.0f, juce::Font::bold));
    g.drawText (title, inner.removeFromTop (32), juce::Justification::centredLeft, true);
    inner.removeFromTop (4);
    g.setColour (ParagonColours::textDim);
    g.setFont (juce::FontOptions (13.5f, juce::Font::bold));
    g.drawFittedText (subtitle, inner.removeFromTop (40), juce::Justification::topLeft, 3, 1.0f);

    if (state == State::downloading)
    {
        g.setColour (juce::Colour (0xff09070a));
        g.fillRoundedRectangle (barArea.toFloat(), 4.0f);
        const auto p = progress != nullptr ? progress->load() : -1.0;
        if (p >= 0.0)
        {
            auto fill = barArea.toFloat().reduced (2.0f);
            fill.setWidth (fill.getWidth() * (float) juce::jlimit (0.0, 1.0, p));
            g.setGradientFill (juce::ColourGradient (juce::Colour (0xffff2d6f), fill.getX(), 0.0f,
                                                     ParagonColours::accent, (float) barArea.getRight(), 0.0f, false));
            g.fillRoundedRectangle (fill, 3.0f);
        }
        g.setColour (ParagonColours::panelEdge);
        g.drawRoundedRectangle (barArea.toFloat().reduced (0.5f), 4.0f, 1.0f);
        g.setColour (ParagonColours::text);
        g.setFont (juce::FontOptions (13.0f, juce::Font::bold));
        g.drawText (p >= 0.0 ? juce::String ((int) std::floor (p * 100.0)) + "%" : juce::String ("STARTING..."),
                    barArea.translated (0, barArea.getHeight() + 4).withHeight (16), juce::Justification::centredLeft, false);
    }
}

void UpdatePanel::resized()
{
    auto inner = getLocalBounds().reduced (28, 22);
    inner.removeFromTop (32 + 4 + 40 + 10);
    auto keys = inner.removeFromBottom (36);
    inner.removeFromBottom (14);
    notes.setBounds (inner);
    barArea = inner.removeFromTop (22).withWidth (juce::jmin (560, inner.getWidth()));

    // The keys from the left, in the order they're read: the main one first.
    for (auto* key : { &updateKey, &downloadKey, &againKey, &folderKey, &cancelKey, &laterKey })
        if (key->isVisible())
        {
            key->setBounds (keys.removeFromLeft (key == &downloadKey ? 180 : 150));
            keys.removeFromLeft (12);
        }
}

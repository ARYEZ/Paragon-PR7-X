#pragma once

#include <juce_gui_basics/juce_gui_basics.h>

#include "PluginUpdates.h"

// CHECK FOR UPDATES' page (0.26.0): shown over the SETTINGS page while it has
// something to say. It does the asking, downloading and unpacking on threads
// of their own (paragon::updates::Job) and hands each answer back here.
//
//   CHECKING...                       (CANCEL)
//   UP TO DATE: 0.26.0                CHECK AGAIN, CLOSE
//   0.27.0 IS READY + every newer version's notes
//                                     UPDATE, DOWNLOAD ONLY, LATER
//   DOWNLOADING 0.27.0 + a bar        CANCEL
//   DOWNLOADED (DOWNLOAD ONLY)        OPEN FOLDER, CLOSE
//   THE UPDATE INSTALLS WHEN YOU CLOSE REAPER
//   CAN'T WRITE TO ... (not writable: the unpacked folder is opened to copy by hand)
//   UPDATED TO 0.27.0 / NOT INSTALLED (once, the next time a window opens)
//
// Closing the window cancels a check or download in progress (a part
// downloaded is deleted).
class UpdatePanel final : public juce::Component,
                          private juce::Timer
{
public:
    enum class State { idle, checking, upToDate, ready, failed, downloading, downloaded, unpacking, waiting, notWritable, installed, notInstalled };

    explicit UpdatePanel (std::unique_ptr<PluginUpdates::Settings> settings);
    ~UpdatePanel() override;

    // Off in the tests (no plug-in wrapper there): no network on its own, no folders opened.
    void setAutomatic (bool on) { automatic = on; }
    void setSource (const paragon::updates::UpdateSource& s) { source = s; }   // (tests: another version)
    PluginUpdates::Settings& getSettings() { return *settings; }

    // Asks GitHub. `quiet`: only lights the key if there's a newer one, says nothing otherwise.
    void check (bool quiet);
    // The quiet check when a window opens: at most once a day, unless turned off. True if it started one.
    bool checkIfDue();
    // The answer to a check (from the thread, or handed in by the tests).
    void showAnswer (const paragon::updates::Answer&, bool quiet);
    // When a window opens: "UPDATED TO x.y.z" once after the version went up, or that the
    // last UPDATE didn't happen. True if it has something to show (the page should open).
    bool showJustInstalled();

    bool isLit() const { return lit; }                // a newer version found and not installed yet
    bool isBusy() const { return job != nullptr; }
    bool hasSomethingToShow() const { return state != State::idle; }

    std::function<void()> onLitChanged;   // the CHECK FOR UPDATES key and the header's SETTINGS
    std::function<void()> onClose;        // CLOSE / LATER: back to the settings

    State getState() const { return state; }
    juce::String getTitle() const { return title; }
    juce::String getSubtitle() const { return subtitle; }
    juce::String getNotes() const { return notes.getText(); }
    juce::TextButton& getUpdateKey() { return updateKey; }
    juce::TextButton& getDownloadKey() { return downloadKey; }
    juce::TextButton& getLaterKey() { return laterKey; }
    juce::TextButton& getCancelKey() { return cancelKey; }
    juce::TextButton& getAgainKey() { return againKey; }
    juce::TextButton& getFolderKey() { return folderKey; }

    // (tests) the install step, from a zip already downloaded, into `loaded` (a bundle path) instead of the running one,
    // unpacked on the calling thread.
    void installFrom (const juce::File& zip, const juce::File& loaded, bool startTheHelper);

    // (snapshots) the page downloading, at `fraction`, and waiting for the DAW to close, after showAnswer.
    void showDownloadingForSnapshot (double fraction);
    void showWaitingForSnapshot();

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    std::unique_ptr<PluginUpdates::Settings> settings;
    paragon::updates::UpdateSource source = PluginUpdates::source();
    bool automatic = false, lit = false, checkingQuietly = false;

    State state = State::idle;
    juce::String title, subtitle;
    juce::TextEditor notes;
    juce::TextButton updateKey { "UPDATE" }, downloadKey { "DOWNLOAD ONLY" }, laterKey { "LATER" },
                     cancelKey { "CANCEL" }, againKey { "CHECK AGAIN" }, folderKey { "OPEN FOLDER" };

    std::optional<paragon::updates::Answer> answer;   // the last check's, while it's relevant
    juce::File folderToOpen;

    // One job at a time: a check, a download or an unpacking.
    std::shared_ptr<void> job;   // a paragon::updates::Job<...>: destroying it cancels it and waits for its thread
    std::shared_ptr<std::atomic<double>> progress;
    int shownProgress = -2;
    juce::Rectangle<int> barArea;

    void setState (State, const juce::String& title, const juce::String& subtitle = {});
    void setLit (bool);
    void download (bool thenInstall);
    void unpackAndInstall (const juce::File& zip, const juce::File& loaded, bool startTheHelper);
    void finishInstall (const juce::File& unpacked, const juce::File& loaded, bool startTheHelper);
    void openFolder (const juce::File&);
    void timerCallback() override;
};

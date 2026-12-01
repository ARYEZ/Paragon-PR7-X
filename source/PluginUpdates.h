#pragma once

#include "engine/Updates.h"

#include <juce_data_structures/juce_data_structures.h>

// CHECK FOR UPDATES (0.26.0, the owner's ask for every PR7 plug-in): what is
// PR7-X's own around the studio's engine/Updates.h (PR7-S 0.299.1, copied
// unchanged). The page that uses it is ui/UpdatePanel.
//
// A plug-in can't replace itself while the DAW has it loaded (Windows locks
// the file), so UPDATE unpacks the new zip and leaves a helper script waiting
// for the DAW's process (ours: the plug-in lives inside it) to end; then it
// copies the new Paragon PR7-X.vst3 over the loaded one. It restarts nothing.
namespace PluginUpdates
{
    inline const juce::String bundleName { "Paragon PR7-X.vst3" };

    // This repository, this version, the release zips' names (ParagonPR7-X-v0.26.0-Windows-VST3.zip ...),
    // and Documents/Paragon/Paragon PR7-X/Updates to download into.
    paragon::updates::UpdateSource source();
    juce::File downloadFolder();

    // The .vst3 bundle a plug-in module sits in: the nearest folder above it named *.vst3.
    // (On Windows the module itself is also named "Paragon PR7-X.vst3", inside
    // Paragon PR7-X.vst3/Contents/x86_64-win/, so the walk starts from its folder.) None if it isn't in one.
    juce::File findVst3Bundle (const juce::File& module);
    // The bundle this running copy was loaded from (from JUCE's currentExecutableFile, which is the plug-in's module).
    juce::File loadedBundle();
    // The new bundle in an unpacked release zip, or none.
    juce::File bundleIn (const juce::File& unpacked);

    // The helper's plan: wait for `processId` (the DAW's), then copy the new bundle's contents over the loaded one.
    // It waits a week, since the DAW may stay open for days; nothing is started afterwards.
    paragon::updates::HelperPlan installPlan (const juce::File& newBundle, const juce::File& loaded, int processId, const juce::File& log);

    // The DAW's name for the messages ("REAPER"), or "YOUR DAW" when it isn't known.
    juce::String hostName();

    // What CHECK FOR UPDATES remembers, in the settings file the finish is kept in
    // (tests give a file of their own). Each read and write opens the file afresh,
    // so two PR7-X windows, and the finish, don't overwrite each other's keys.
    class Settings
    {
    public:
        Settings();                                  // the real settings file
        explicit Settings (const juce::File& file);  // another (tests)

        bool autoCheck() const;                      // the quiet daily check (on unless turned off)
        void setAutoCheck (bool);
        juce::Time lastCheck() const;                // when the last quiet check started
        void setLastCheck (juce::Time);
        juce::String foundVersion() const;           // the newest version a check found (the key stays lit while it's newer)
        void setFoundVersion (const juce::String&);
        juce::String lastSeenVersion() const;        // the version that last opened a window here
        void setLastSeenVersion (const juce::String&);
        // An UPDATE waiting for the DAW to close: the version and the process that will copy it once it ends.
        juce::String pendingVersion() const;
        int pendingProcess() const;
        void setPending (const juce::String& version, int processId);   // empty version: none

    private:
        juce::File file;
        juce::PropertiesFile::Options options;
        juce::var get (const char* key) const;
        void set (const char* key, const juce::var&);
    };
}

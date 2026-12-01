#include "PluginUpdates.h"

#include "ui/Finish.h"

#include <juce_audio_processors/juce_audio_processors.h>

namespace PluginUpdates
{
    juce::File downloadFolder()
    {
        return juce::File::getSpecialLocation (juce::File::userDocumentsDirectory)
            .getChildFile ("Paragon").getChildFile ("Paragon PR7-X").getChildFile ("Updates");
    }

    paragon::updates::UpdateSource source()
    {
        paragon::updates::UpdateSource s;
        s.repository = "ARYEZ/Paragon-PR7-X";
        s.product = "Paragon PR7-X";
        s.currentVersion = JucePlugin_VersionString;
        // As .github/workflows/build.yml names them: ParagonPR7-X-${TAG}-${os}-VST3.zip
        s.windowsAsset = "-Windows-VST3.zip";
        s.linuxAsset = "-Linux-VST3.zip";
        s.macAsset = {};   // (no macOS build since 0.26.0: a Mac would be told none is made)
        s.downloadFolder = downloadFolder();
        return s;   // (notes end at "## Installing", the text .github/release-install.md adds to every release)
    }

    juce::File findVst3Bundle (const juce::File& module)
    {
        for (auto folder = module.getParentDirectory(); ! folder.isRoot() && folder != folder.getParentDirectory();
             folder = folder.getParentDirectory())
            if (folder.hasFileExtension ("vst3"))
                return folder;
        return {};
    }

    juce::File loadedBundle()
    {
        return findVst3Bundle (juce::File::getSpecialLocation (juce::File::currentExecutableFile));
    }

    juce::File bundleIn (const juce::File& unpacked)
    {
        const auto bundle = unpacked.getChildFile (bundleName);
        return bundle.isDirectory() ? bundle : juce::File();
    }

    paragon::updates::HelperPlan installPlan (const juce::File& newBundle, const juce::File& loaded, int processId, const juce::File& log)
    {
        paragon::updates::HelperPlan plan;
        plan.copies.push_back ({ newBundle, loaded });   // a folder's contents into a folder
        plan.waitForPid = processId;
        plan.waitSeconds = 7 * 24 * 60 * 60;
        plan.log = log;
        return plan;
    }

    juce::String hostName()
    {
        const auto name = juce::String (juce::PluginHostType().getHostDescription()).trim();
        return name.isEmpty() || name == "Unknown" ? juce::String ("YOUR DAW") : name.toUpperCase();
    }

    //==============================================================================
    Settings::Settings() : Settings (Finish::settingsOptions().getDefaultFile()) {}

    Settings::Settings (const juce::File& f) : file (f), options (Finish::settingsOptions()) {}

    juce::var Settings::get (const char* key) const
    {
        juce::PropertiesFile props (file, options);
        return props.containsKey (key) ? juce::var (props.getValue (key)) : juce::var();
    }

    void Settings::set (const char* key, const juce::var& value)
    {
        file.getParentDirectory().createDirectory();
        juce::PropertiesFile props (file, options);
        props.setValue (key, value);
        props.saveIfNeeded();
    }

    bool Settings::autoCheck() const
    {
        const auto v = get ("updateCheckAuto");
        return v.isVoid() || v.toString().getIntValue() != 0;
    }
    void Settings::setAutoCheck (bool on) { set ("updateCheckAuto", on ? 1 : 0); }

    juce::Time Settings::lastCheck() const { return juce::Time (get ("updateLastCheck").toString().getLargeIntValue()); }
    void Settings::setLastCheck (juce::Time t) { set ("updateLastCheck", juce::String (t.toMilliseconds())); }

    juce::String Settings::foundVersion() const { return get ("updateFoundVersion").toString(); }
    void Settings::setFoundVersion (const juce::String& v) { set ("updateFoundVersion", v); }

    juce::String Settings::lastSeenVersion() const { return get ("updateLastSeenVersion").toString(); }
    void Settings::setLastSeenVersion (const juce::String& v) { set ("updateLastSeenVersion", v); }

    juce::String Settings::pendingVersion() const { return get ("updateJustInstalled").toString(); }
    int Settings::pendingProcess() const { return get ("updateInstallProcess").toString().getIntValue(); }
    void Settings::setPending (const juce::String& version, int processId)
    {
        set ("updateJustInstalled", version);
        set ("updateInstallProcess", version.isEmpty() ? 0 : processId);
    }
}

// CHECK FOR UPDATES (0.26.0): the studio's engine/Updates.h (PR7-S 0.299.1, copied unchanged) with the
// tests of it that don't need the studio, ported from PR7-S's tests/UpdateTests.cpp, plus PR7-X's own:
// its source, the .vst3 bundle found from a module path, the helper swapping a bundle once the "DAW"
// has gone, and the page with answers handed in. `[.updates-live]` really asks GitHub (hidden: run by hand).
#include <catch2/catch_test_macros.hpp>

#include "PluginEditor.h"
#include "PluginProcessor.h"
#include "PluginUpdates.h"
#include "ui/DockPanels.h"
#include "ui/PerformanceControls.h"
#include "ui/UpdatePanel.h"

#include <thread>
#if ! JUCE_WINDOWS
 #include <unistd.h>
#endif

using namespace paragon::updates;

namespace
{
    // Shaped like GitHub's answer for this repository (fields we don't read left out): newest first, a draft
    // and a prerelease that mustn't count, the zips named as build.yml names them.
    const char* releasesJson = R"([
      { "tag_name": "v0.28.0", "name": "Paragon PR7-X v0.28.0", "draft": true, "prerelease": false,
        "body": "a draft", "html_url": "https://example.com/draft", "assets": [] },
      { "tag_name": "v0.27.1-beta", "name": "beta", "draft": false, "prerelease": true,
        "body": "a prerelease", "html_url": "https://example.com/beta", "assets": [] },
      { "tag_name": "v0.27.0", "name": "Paragon PR7-X v0.27.0", "draft": false, "prerelease": false,
        "html_url": "https://github.com/ARYEZ/Paragon-PR7-X/releases/tag/v0.27.0",
        "body": "\n**Bold news.** The `code` and [a link](https://example.com).\n\n* one\n* two\n\n\n## Installing\n\nDownload the zip for your computer below.",
        "assets": [
          { "name": "ParagonPR7-X-v0.27.0-Linux-VST3.zip", "size": 9000000,
            "browser_download_url": "https://github.com/ARYEZ/Paragon-PR7-X/releases/download/v0.27.0/ParagonPR7-X-v0.27.0-Linux-VST3.zip" },
          { "name": "ParagonPR7-X-v0.27.0-Windows-VST3.zip", "size": 8000000,
            "browser_download_url": "https://github.com/ARYEZ/Paragon-PR7-X/releases/download/v0.27.0/ParagonPR7-X-v0.27.0-Windows-VST3.zip" } ] },
      { "tag_name": "v0.26.5", "name": "Paragon PR7-X v0.26.5", "draft": false, "prerelease": false,
        "body": "- **Seven** things.\n\n## Installing\nnot this", "html_url": "x",
        "assets": [ { "name": "ParagonPR7-X-v0.26.5-Windows-VST3.zip", "size": 10, "browser_download_url": "w" } ] },
      { "tag_name": "v0.26.0", "name": "Paragon PR7-X v0.26.0", "draft": false, "prerelease": false,
        "body": "ours", "html_url": "y", "assets": [] },
      { "tag_name": "v0.25.0", "name": "old", "draft": false, "prerelease": false, "body": "older", "html_url": "z", "assets": [] }
    ])";

    UpdateSource sourceAt (const juce::String& version)
    {
        auto s = PluginUpdates::source();
        s.currentVersion = version;
        return s;
    }

    std::vector<Release> releases()
    {
        juce::String error;
        return parseReleases (releasesJson, error);
    }

    template <typename Type>
    Type* findFirst (juce::Component& parent, const juce::String& id = {})
    {
        for (auto* child : parent.getChildren())
        {
            if (auto* t = dynamic_cast<Type*> (child); t != nullptr && (id.isEmpty() || child->getComponentID() == id))
                return t;
            if (auto* t = findFirst<Type> (*child, id))
                return t;
        }
        return nullptr;
    }

    // A zip shaped as a release's: Paragon PR7-X.vst3 at the top, the module inside it.
    juce::File makeReleaseZip (const juce::File& folder, const juce::String& moduleText)
    {
        const auto source = folder.getChildFile ("zip source");
        const auto module = source.getChildFile (PluginUpdates::bundleName).getChildFile ("Contents").getChildFile ("x86_64-linux").getChildFile ("Paragon PR7-X.so");
        module.getParentDirectory().createDirectory();
        module.replaceWithText (moduleText);
        juce::ZipFile::Builder builder;
        for (const auto& entry : juce::RangedDirectoryIterator (source, true, "*", juce::File::findFiles))
            builder.addFile (entry.getFile(), 6, entry.getFile().getRelativePathFrom (source).replaceCharacter ('\\', '/'));
        const auto zip = folder.getChildFile ("ParagonPR7-X-v0.27.0-Linux-VST3.zip");
        juce::FileOutputStream out (zip);
        builder.writeToStream (out, nullptr);
        return zip;
    }
}

TEST_CASE ("0.26.0: PR7-X's update source: this repository, this version, its zips' names", "[updates]")
{
    const auto s = PluginUpdates::source();
    CHECK (s.repository == "ARYEZ/Paragon-PR7-X");
    CHECK (s.product == "Paragon PR7-X");
    CHECK (s.currentVersion == JucePlugin_VersionString);
    CHECK (s.releasesUrl() == "https://api.github.com/repos/ARYEZ/Paragon-PR7-X/releases?per_page=30");
    CHECK (s.downloadFolder.getFullPathName().endsWith (juce::File::addTrailingSeparator ("Paragon") + "Paragon PR7-X" + juce::File::getSeparatorString() + "Updates"));
    CHECK (s.downloadFolder.isAChildOf (juce::File::getSpecialLocation (juce::File::userDocumentsDirectory)));
    // As build.yml names them: ParagonPR7-X-${TAG}-${os}-VST3.zip
    CHECK (juce::String ("ParagonPR7-X-v0.26.0-Windows-VST3.zip").endsWith (s.assetEndingFor (Platform::windows)));
    CHECK (juce::String ("ParagonPR7-X-v0.26.0-Linux-VST3.zip").endsWith (s.assetEndingFor (Platform::linux)));
    CHECK (s.assetEndingFor (Platform::mac).isEmpty());   // (no macOS build since 0.26.0)
    CHECK (s.notesEndAt == "## Installing");   // (.github/release-install.md starts with it)
}

TEST_CASE ("0.26.0: the .vst3 bundle found from the plug-in module's path", "[updates]")
{
    using PluginUpdates::findVst3Bundle;
   #if JUCE_WINDOWS
    // Windows: the module is itself named *.vst3, inside the bundle.
    const juce::File vst3 ("C:\\Program Files\\Common Files\\VST3");
    CHECK (findVst3Bundle (vst3.getChildFile ("Paragon PR7-X.vst3\\Contents\\x86_64-win\\Paragon PR7-X.vst3"))
           == vst3.getChildFile ("Paragon PR7-X.vst3"));
    CHECK (findVst3Bundle (juce::File ("C:\\Plugins\\Paragon PR7-X.dll")) == juce::File());
   #else
    const juce::File home ("/home/me/.vst3");
    // Windows' layout (the module named *.vst3 too), Linux's and macOS's.
    CHECK (findVst3Bundle (home.getChildFile ("Paragon PR7-X.vst3/Contents/x86_64-win/Paragon PR7-X.vst3")) == home.getChildFile ("Paragon PR7-X.vst3"));
    CHECK (findVst3Bundle (home.getChildFile ("Paragon PR7-X.vst3/Contents/x86_64-linux/Paragon PR7-X.so")) == home.getChildFile ("Paragon PR7-X.vst3"));
    const juce::File mac ("/Users/me/Library/Audio/Plug-Ins/VST3");
    CHECK (findVst3Bundle (mac.getChildFile ("Paragon PR7-X.vst3/Contents/MacOS/Paragon PR7-X")) == mac.getChildFile ("Paragon PR7-X.vst3"));
    // Not in a bundle (the tests' own program): none.
    CHECK (findVst3Bundle (juce::File ("/usr/lib/Paragon PR7-X.so")) == juce::File());
    CHECK (findVst3Bundle (juce::File ("/Paragon PR7-X.so")) == juce::File());
   #endif
    CHECK (PluginUpdates::loadedBundle() == juce::File());   // (this test program isn't in a .vst3)
}

TEST_CASE ("0.26.0 (from PR7-S 0.296.0): versions compare number by number", "[updates]")
{
    CHECK (compareVersions ("0.26.0", "0.27.0") < 0);
    CHECK (compareVersions ("0.9.10", "0.9.9") > 0);      // (not as text)
    CHECK (compareVersions ("v0.26.0", "0.26.0") == 0);
    CHECK (compareVersions ("1.2", "1.2.0") == 0);
    CHECK (compareVersions ("1.2.3-beta", "1.2.3") == 0);
    CHECK (versionOfTag ("v0.26.0") == "0.26.0");
    CHECK (versionNumbers ("garbage").empty());
}

TEST_CASE ("0.26.0 (from PR7-S 0.296.0): GitHub's releases read, drafts and prereleases left out", "[updates]")
{
    juce::String error;
    const auto list = parseReleases (releasesJson, error);
    CHECK (error.isEmpty());
    REQUIRE (list.size() == 4);
    CHECK (list[0].version == "0.27.0");
    CHECK (list[3].version == "0.25.0");
    REQUIRE (list[0].assets.size() == 2);
    CHECK (list[0].assetEndingWith ("-Windows-VST3.zip")->name == "ParagonPR7-X-v0.27.0-Windows-VST3.zip");

    juce::String limited;
    CHECK (parseReleases (R"({ "message": "API rate limit exceeded" })", limited).empty());
    CHECK (limited.contains ("rate limit"));
    juce::String bad;
    CHECK (parseReleases ("<html>", bad).empty());
    CHECK (bad.isNotEmpty());
}

TEST_CASE ("0.26.0 (from PR7-S 0.296.0): the answer: newer or not, the notes since ours, the zip for this computer", "[updates]")
{
    const auto list = releases();
    const auto ours = answerFrom (sourceAt ("0.26.0"), list, Platform::windows);
    CHECK (ours.reached);
    CHECK (ours.newer);
    CHECK (ours.newest == "0.27.0");
    REQUIRE (ours.since.size() == 2);   // 0.27.0 and 0.26.5, not ours or older
    REQUIRE (ours.asset.has_value());
    CHECK (ours.asset->name == "ParagonPR7-X-v0.27.0-Windows-VST3.zip");
    CHECK (answerFrom (sourceAt ("0.26.0"), list, Platform::linux).asset->name.endsWith ("-Linux-VST3.zip"));
    const auto mac = answerFrom (sourceAt ("0.26.0"), list, Platform::mac);
    CHECK (! mac.asset.has_value());
    CHECK (mac.noAsset.contains ("macOS"));

    const auto notes = ours.notesText ("## Installing");
    CHECK (notes.startsWith ("0.27.0\nBold news. The code and a link."));
    CHECK (notes.contains ("- one\n- two"));
    CHECK (notes.contains ("0.26.5\n- Seven things."));
    CHECK (! notes.contains ("Download the zip"));
    CHECK (! notes.contains ("not this"));

    CHECK (! answerFrom (sourceAt ("0.27.0"), list, Platform::windows).newer);
    CHECK (! answerFrom (sourceAt ("0.30.0"), list, Platform::windows).newer);   // (ahead of the releases: a build here)
}

TEST_CASE ("0.26.0: the install plan waits for the DAW's process and copies the bundle, starting nothing", "[updates]")
{
    const auto plan = PluginUpdates::installPlan (juce::File ("/home/me/Documents/Paragon/Paragon PR7-X/Updates/new/Paragon PR7-X.vst3"),
                                                  juce::File ("/home/me/.vst3/Paragon PR7-X.vst3"), 4321,
                                                  juce::File ("/home/me/Documents/Paragon/Paragon PR7-X/Updates/update log.txt"));
    REQUIRE (plan.copies.size() == 1);
    CHECK (plan.waitForPid == 4321);
    CHECK (plan.waitSeconds >= 24 * 60 * 60);   // (a DAW stays open for hours)
    CHECK (plan.thenStart == juce::File());
   #if ! JUCE_WINDOWS
    const auto sh = helperScript (plan, Platform::linux);
    CHECK (sh.contains ("while kill -0 4321"));
    CHECK (sh.contains ("cp -a '/home/me/Documents/Paragon/Paragon PR7-X/Updates/new/Paragon PR7-X.vst3'/. '/home/me/.vst3/Paragon PR7-X.vst3'/"));
    CHECK (! sh.contains ("nohup"));   // (restarts nothing)
   #endif
    const auto cmd = helperScript (plan, Platform::windows);
    CHECK (cmd.contains ("tasklist /FI \"PID eq 4321\""));
    CHECK (cmd.contains ("robocopy "));
    CHECK (! cmd.contains ("start \"\""));
}

TEST_CASE ("0.26.0 (from PR7-S 0.299.1): the Windows helper runs through cmd.exe, its path quoted twice", "[updates]")
{
    CHECK (helperCommandLine ("C:\\Users\\me\\Documents\\Paragon\\Paragon PR7-X\\Updates\\update.cmd")
           == "/d /c \"\"C:\\Users\\me\\Documents\\Paragon\\Paragon PR7-X\\Updates\\update.cmd\"\"");
}

TEST_CASE ("0.26.0 (from PR7-S 0.296.0): a folder tried for writing, a release zip unpacked and its bundle found", "[updates]")
{
    const juce::TemporaryFile temp;
    const auto folder = temp.getFile();
    REQUIRE (folder.createDirectory());
    CHECK (canWriteTo (folder));
    CHECK (folder.getNumberOfChildFiles (juce::File::findFilesAndDirectories) == 0);   // (the probe removed)
    CHECK (! canWriteTo (folder.getChildFile ("missing")));

    const auto zip = makeReleaseZip (folder, "the new module");
    const auto into = folder.getChildFile ("unpacked");
    into.getChildFile ("leftover.txt").create();
    juce::String error;
    REQUIRE (extractZip (zip, into, error));
    CHECK (! into.getChildFile ("leftover.txt").exists());
    const auto bundle = PluginUpdates::bundleIn (into);
    CHECK (bundle == into.getChildFile ("Paragon PR7-X.vst3"));
    CHECK (findFileNamed (bundle, "Paragon PR7-X.so").loadFileAsString() == "the new module");
    CHECK (PluginUpdates::bundleIn (folder) == juce::File());

    const auto broken = folder.getChildFile ("broken.zip");
    broken.replaceWithText ("not a zip");
    juce::String brokenError;
    CHECK (! extractZip (broken, folder.getChildFile ("b"), brokenError));
    CHECK (brokenError.isNotEmpty());
}

#if ! JUCE_WINDOWS
TEST_CASE ("0.26.0: the Linux helper waits for the DAW to end, then copies the new bundle over the loaded one", "[updates]")
{
    const juce::TemporaryFile temp;
    const auto folder = temp.getFile();
    const auto zip = makeReleaseZip (folder, "new");
    const auto unpacked = folder.getChildFile ("unpacked");
    juce::String error;
    REQUIRE (extractZip (zip, unpacked, error));

    // The installed bundle, with the old module and a file of the user's beside it.
    const auto loaded = folder.getChildFile ("it's .vst3").getChildFile ("Paragon PR7-X.vst3");
    const auto oldModule = loaded.getChildFile ("Contents").getChildFile ("x86_64-linux").getChildFile ("Paragon PR7-X.so");
    oldModule.getParentDirectory().createDirectory();
    oldModule.replaceWithText ("old");
    loaded.getChildFile ("keep.txt").replaceWithText ("mine");

    // The "DAW": a process that says its own id, then lives a second.
    juce::ChildProcess daw;
    REQUIRE (daw.start (juce::StringArray { "/bin/sh", "-c", "echo $$; exec sleep 1" }));
    juce::String said;
    char buffer[1];
    for (int i = 0; i < 100 && ! said.containsChar ('\n'); ++i)
    {
        const auto got = daw.readProcessOutput (buffer, (int) sizeof (buffer));
        if (got > 0)
            said += juce::String::fromUTF8 (buffer, got);
        else
            juce::Thread::sleep (10);
    }
    const auto dawId = said.trim().getIntValue();
    REQUIRE (dawId > 0);

    const auto plan = PluginUpdates::installPlan (PluginUpdates::bundleIn (unpacked), loaded, dawId, folder.getChildFile ("update log.txt"));
    const auto script = folder.getChildFile ("update.sh");
    script.replaceWithText (helperScript (plan, Platform::linux), false, false, "\n");
    std::thread reaper ([&daw] { daw.waitForProcessToFinish (10000); });   // (a finished child nobody waits for still answers kill -0)
    const auto started = juce::Time::getMillisecondCounterHiRes();
    juce::ChildProcess helper;
    REQUIRE (helper.start (juce::StringArray { "/bin/sh", script.getFullPathName() }));
    helper.waitForProcessToFinish (20000);
    reaper.join();
    INFO (script.loadFileAsString() + "\n---\n" + plan.log.loadFileAsString());
    CHECK (juce::Time::getMillisecondCounterHiRes() - started > 500.0);   // (it waited for the DAW)
    CHECK (helper.getExitCode() == 0);
    CHECK (oldModule.loadFileAsString() == "new");
    CHECK (loaded.getChildFile ("keep.txt").loadFileAsString() == "mine");
    CHECK (plan.log.loadFileAsString().contains ("Copied."));
}
#endif

TEST_CASE ("0.26.0: CHECK FOR UPDATES' settings, kept in a settings file", "[updates]")
{
    const juce::TemporaryFile temp (".settings");
    PluginUpdates::Settings settings (temp.getFile());
    CHECK (settings.autoCheck());   // (on unless turned off)
    settings.setAutoCheck (false);
    CHECK (! PluginUpdates::Settings (temp.getFile()).autoCheck());   // (in the file, for the next window)
    const auto when = juce::Time (2026, 11, 1, 12, 0);
    settings.setLastCheck (when);
    CHECK (settings.lastCheck() == when);
    settings.setPending ("0.27.0", 99);
    CHECK (settings.pendingVersion() == "0.27.0");
    CHECK (settings.pendingProcess() == 99);
    settings.setPending ({}, 99);
    CHECK (settings.pendingVersion().isEmpty());
    CHECK (settings.pendingProcess() == 0);
    // Another key in the same file (the finish's) is kept.
    {
        juce::PropertiesFile other (temp.getFile(), juce::PropertiesFile::Options());
        other.setValue ("chassisFinish", 2);
        other.saveIfNeeded();
    }
    settings.setLastSeenVersion ("0.26.0");
    CHECK (juce::PropertiesFile (temp.getFile(), juce::PropertiesFile::Options()).getIntValue ("chassisFinish") == 2);
}

TEST_CASE ("0.26.0: the update page with answers handed in", "[updates]")
{
    const juce::TemporaryFile temp (".settings");
    UpdatePanel panel (std::make_unique<PluginUpdates::Settings> (temp.getFile()));
    panel.setSize (1200, 600);
    int litChanges = 0;
    panel.onLitChanged = [&] { ++litChanges; };
    CHECK (! panel.checkIfDue());   // (not automatic in tests: no network on its own)

    // A quiet check finding nothing: nothing shown, nothing lit.
    panel.setSource (sourceAt ("0.27.0"));
    panel.showAnswer (answerFrom (sourceAt ("0.27.0"), releases()), true);
    CHECK (panel.getState() == UpdatePanel::State::idle);
    CHECK (! panel.isLit());

    // A quiet check finding a newer one: lit, nothing shown.
    panel.setSource (sourceAt ("0.26.0"));
    panel.showAnswer (answerFrom (sourceAt ("0.26.0"), releases()), true);
    CHECK (panel.getState() == UpdatePanel::State::idle);
    CHECK (panel.isLit());
    CHECK (litChanges == 1);
    CHECK (panel.getSettings().foundVersion() == "0.27.0");   // (a window opened later today is lit too)

    // Asked: the title, every newer version's notes and the three keys.
    panel.showAnswer (answerFrom (sourceAt ("0.26.0"), releases()), false);
    CHECK (panel.getState() == UpdatePanel::State::ready);
    CHECK (panel.getTitle() == "0.27.0 IS READY");
    CHECK (panel.getNotes().contains ("Bold news."));
    CHECK (panel.getNotes().contains ("Seven things."));
    CHECK (panel.getUpdateKey().isVisible());
    CHECK (panel.getDownloadKey().isVisible());
    CHECK (panel.getLaterKey().isVisible());
    CHECK (panel.getLaterKey().getButtonText() == "LATER");
    bool closed = false;
    panel.onClose = [&] { closed = true; };
    panel.getLaterKey().onClick();
    CHECK (closed);
    CHECK (panel.getState() == UpdatePanel::State::idle);
    CHECK (panel.isLit());   // (LATER: still there to install)

    // Up to date; failed.
    panel.setSource (sourceAt ("0.27.0"));
    panel.showAnswer (answerFrom (sourceAt ("0.27.0"), releases()), false);
    CHECK (panel.getState() == UpdatePanel::State::upToDate);
    CHECK (panel.getTitle() == "UP TO DATE: 0.27.0");
    CHECK (! panel.getUpdateKey().isVisible());
    CHECK (panel.getAgainKey().isVisible());
    CHECK (! panel.isLit());
    CHECK (panel.getSettings().foundVersion().isEmpty());
    Answer failed;
    failed.error = "Couldn't reach GitHub (no internet, or it's blocked)";
    panel.showAnswer (failed, false);
    CHECK (panel.getState() == UpdatePanel::State::failed);
    CHECK (panel.getSubtitle().contains ("COULDN'T REACH GITHUB"));
}

TEST_CASE ("0.26.0: UPDATE from a downloaded zip: unpacked, the install left waiting for the DAW to close", "[updates]")
{
    const juce::TemporaryFile temp;
    const auto folder = temp.getFile();
    REQUIRE (folder.createDirectory());
    const auto zip = makeReleaseZip (folder, "new");
    const auto loaded = folder.getChildFile ("VST3").getChildFile ("Paragon PR7-X.vst3");
    loaded.createDirectory();

    const auto settingsFile = folder.getChildFile ("test.settings");
    UpdatePanel panel (std::make_unique<PluginUpdates::Settings> (settingsFile));
    panel.setSize (1200, 600);
    panel.setSource (sourceAt ("0.26.0"));
    panel.showAnswer (answerFrom (sourceAt ("0.26.0"), releases()), false);
    REQUIRE (panel.isLit());
    panel.installFrom (zip, loaded, false);   // (the helper not started: the tests' process would be the "DAW")
    INFO (panel.getTitle() + " / " + panel.getSubtitle());
    CHECK (panel.getState() == UpdatePanel::State::waiting);
    CHECK (panel.getSubtitle().startsWith ("THE UPDATE INSTALLS WHEN YOU CLOSE "));
    CHECK (! panel.isLit());
    CHECK (panel.getSettings().pendingVersion() == "0.27.0");
    CHECK (panel.getSettings().pendingProcess() == currentProcessId());
    CHECK (zip.getSiblingFile ("ParagonPR7-X-v0.27.0-Linux-VST3").getChildFile ("Paragon PR7-X.vst3").isDirectory());

    // Checked again in the same DAW: the install still waits, not offered again.
    panel.showAnswer (answerFrom (sourceAt ("0.26.0"), releases()), false);
    CHECK (panel.getState() == UpdatePanel::State::waiting);
    panel.showAnswer (answerFrom (sourceAt ("0.26.0"), releases()), true);
    CHECK (! panel.isLit());
    // A window opened again in the same DAW: nothing to say yet.
    CHECK (! panel.showJustInstalled());

    // Not found where it's installed: the folder's there to copy by hand.
    panel.installFrom (zip, juce::File(), false);
    CHECK (panel.getState() == UpdatePanel::State::notWritable);
    CHECK (panel.getFolderKey().isVisible());

   #if ! JUCE_WINDOWS
    if (geteuid() != 0)   // (root writes anywhere)
    {
        const auto locked = folder.getChildFile ("locked");
        locked.getChildFile ("Paragon PR7-X.vst3").createDirectory();
        locked.setReadOnly (true, false);
        panel.installFrom (zip, locked.getChildFile ("Paragon PR7-X.vst3"), false);
        CHECK (panel.getState() == UpdatePanel::State::notWritable);
        CHECK (panel.getSubtitle().contains ("ADMINISTRATOR RIGHTS"));
        locked.setReadOnly (false, false);
    }
   #endif
}

TEST_CASE ("0.26.0: after the next load, UPDATED TO once; a copy that didn't happen says so", "[updates]")
{
    const juce::TemporaryFile temp (".settings");
    PluginUpdates::Settings settings (temp.getFile());

    {
        UpdatePanel first (std::make_unique<PluginUpdates::Settings> (temp.getFile()));
        first.setSource (sourceAt ("0.26.0"));
        CHECK (! first.showJustInstalled());   // (the first time: nothing to compare with)
    }
    // Installed by hand, or by UPDATE in a DAW since closed: the version went up.
    {
        UpdatePanel next (std::make_unique<PluginUpdates::Settings> (temp.getFile()));
        next.setSource (sourceAt ("0.27.0"));
        CHECK (next.showJustInstalled());
        CHECK (next.getState() == UpdatePanel::State::installed);
        CHECK (next.getTitle() == "UPDATED TO 0.27.0");
    }
    {
        UpdatePanel again (std::make_unique<PluginUpdates::Settings> (temp.getFile()));
        again.setSource (sourceAt ("0.27.0"));
        CHECK (! again.showJustInstalled());   // (once)
    }
    // UPDATE in a DAW that has since closed (another process), and the version is the one installed.
    settings.setPending ("0.28.0", currentProcessId() + 1);
    {
        UpdatePanel after (std::make_unique<PluginUpdates::Settings> (temp.getFile()));
        after.setSource (sourceAt ("0.28.0"));
        CHECK (after.showJustInstalled());
        CHECK (after.getTitle() == "UPDATED TO 0.28.0");
        CHECK (settings.pendingVersion().isEmpty());
    }
    // ... or still the old one: the copy didn't happen.
    settings.setPending ("0.29.0", currentProcessId() + 1);
    {
        UpdatePanel failed (std::make_unique<PluginUpdates::Settings> (temp.getFile()));
        failed.setSource (sourceAt ("0.28.0"));
        CHECK (failed.showJustInstalled());
        CHECK (failed.getState() == UpdatePanel::State::notInstalled);
        CHECK (failed.getSubtitle().contains ("UPDATE LOG.TXT"));
    }
}

TEST_CASE ("0.26.0: SETTINGS has CHECK FOR UPDATES and its daily toggle; a newer version lights them and the header", "[updates]")
{
    ParagonX1AudioProcessor processor;
    std::unique_ptr<juce::AudioProcessorEditor> editor (processor.createEditor());
    auto* settings = findFirst<SettingsPage> (*editor);
    REQUIRE (settings != nullptr);
    CHECK (settings->getCheckUpdatesKey().getButtonText() == "CHECK FOR UPDATES");
    CHECK (settings->getCheckUpdatesKey().isVisible());
    CHECK (settings->getAutoUpdatesToggle().isVisible());
    auto& panel = settings->getUpdatePanel();
    CHECK (! panel.isVisible());
    CHECK (! panel.isBusy());   // (no quiet check in the tests: no plug-in wrapper)
    auto* tab = findFirst<IconButton> (*editor, "settingsTab");
    REQUIRE (tab != nullptr);
    CHECK (! tab->hasBadge());

    panel.setSource (sourceAt ("0.26.0"));
    panel.showAnswer (answerFrom (sourceAt ("0.26.0"), releases()), true);
    CHECK (settings->getCheckUpdatesKey().getButtonText() == "UPDATE READY");
    CHECK (tab->hasBadge());
    CHECK (! panel.isVisible());   // (a quiet check shows nothing)
}

TEST_CASE ("0.26.0: GitHub really asked (needs the internet)", "[.updates-live]")
{
    const auto answer = checkReleases (sourceAt ("0.1.0"));
    INFO (answer.error);
    REQUIRE (answer.reached);
    CHECK (answer.newer);
    CHECK (compareVersions (answer.newest, "0.25.0") >= 0);
    REQUIRE (answer.asset.has_value());
    CHECK (answer.asset->size > 1000000);
    std::printf ("Newest: %s, %d newer releases, this computer's zip: %s (%lld bytes)\n",
                 answer.newest.toRawUTF8(), (int) answer.since.size(), answer.asset->name.toRawUTF8(), (long long) answer.asset->size);

    // The real zip downloaded (with progress) and unpacked: the bundle the helper would copy is in it.
    const juce::TemporaryFile temp;
    double last = -2.0;
    juce::String error;
    const auto zip = downloadAsset (*answer.asset, temp.getFile(), sourceAt ("0.1.0"), error, nullptr, [&last] (double p) { last = p; });
    INFO (error);
    REQUIRE (zip.existsAsFile());
    CHECK (zip.getSize() == answer.asset->size);
    CHECK (last == 1.0);
    CHECK (! zip.getSiblingFile (zip.getFileName() + ".part").exists());
    const auto unpacked = temp.getFile().getChildFile ("unpacked");
    REQUIRE (extractZip (zip, unpacked, error));
    CHECK (PluginUpdates::bundleIn (unpacked).isDirectory());
}

//==============================================================================
// GitHub's web pages when its API says no (Updates.cpp, the family's copy): the API answers 60 requests an hour
// per internet address, shared by every family app on the computer and PR7-U, which asks for all of them at once.
TEST_CASE ("Updates: the web pages stand in when GitHub's API says no", "[updates]")
{
    using namespace paragon::updates;
    const juce::String repo = "ARYEZ/Paragon-Example";

    // The latest release's page names its tag; a repository without one shows its releases list instead.
    REQUIRE (tagFromReleasePage ("<head><meta property=\"og:url\" content=\"/ARYEZ/Paragon-Example/releases/tag/v1.4.0\" />")
             == "v1.4.0");
    REQUIRE (tagFromReleasePage ("<meta property=\"og:url\" content=\"/ARYEZ/Paragon-Example/releases\" />").isEmpty());
    REQUIRE (tagFromReleasePage ("<html>nothing</html>").isEmpty());

    // The files list: every download link once (sizes aren't on the page).
    const auto files = assetsFromFilesList (
        "<a href=\"/ARYEZ/Paragon-Example/releases/download/v1.4.0/Example-v1.4.0-Windows-VST3.zip\" rel=\"nofollow\">"
        "<a href=\"/ARYEZ/Paragon-Example/releases/download/v1.4.0/Example-v1.4.0-Windows-VST3.zip\">"
        "<a href=\"/ARYEZ/Paragon-Example/archive/refs/tags/v1.4.0.zip\">"
        "<a href=\"/ARYEZ/Paragon-Example/releases/download/v1.4.0/Example-v1.4.0-Linux-VST3.zip\">");
    REQUIRE (files.size() == 2);
    CHECK (files[0].name == "Example-v1.4.0-Windows-VST3.zip");
    CHECK (files[0].url == "https://github.com/ARYEZ/Paragon-Example/releases/download/v1.4.0/Example-v1.4.0-Windows-VST3.zip");
    CHECK (files[0].size == 0);

    // The tag's CHANGELOG.md: each version's notes; nothing newer than the tag; the files on the tag's release.
    const juce::String changelog = "# Changelog\n\n## 1.5.0\n\n- Not out yet\n\n## 1.4.0\n\n- **New** sound\n- A fix\n\n"
                                   "## 1.3.2\n\n- Older\n\n## 1.2.0\n\n- Oldest\n";
    const auto releases = releasesFromChangelog (changelog, "v1.4.0", files, repo);
    REQUIRE (releases.size() == 3);
    CHECK (releases[0].version == "1.4.0");
    CHECK (releases[0].notes == "- **New** sound\n- A fix");
    CHECK (releases[0].page == "https://github.com/ARYEZ/Paragon-Example/releases/tag/v1.4.0");
    CHECK (releases[0].assets.size() == 2);
    CHECK (releases[1].version == "1.3.2");
    CHECK (releases[1].assets.empty());

    // The answer from them is the API's: every newer version's notes, the zip for this computer.
    UpdateSource source;
    source.repository = repo;
    source.product = "Paragon Example";
    source.currentVersion = "1.3.0";
    source.windowsAsset = "-Windows-VST3.zip";
    source.linuxAsset = "-Linux-VST3.zip";
    const auto answer = answerFrom (source, releases, Platform::windows);
    CHECK (answer.reached);
    CHECK (answer.newer);
    CHECK (answer.newest == "1.4.0");
    CHECK (answer.since.size() == 2);
    REQUIRE (answer.asset.has_value());
    CHECK (answer.asset->name == "Example-v1.4.0-Windows-VST3.zip");
    CHECK (answer.notesText().contains ("1.3.2"));

    // A CHANGELOG without the tag's section (or none at all): the release is still offered, without notes.
    const auto bare = releasesFromChangelog ({}, "v2.0.0", files, repo);
    REQUIRE (bare.size() == 1);
    CHECK (bare[0].version == "2.0.0");
    CHECK (bare[0].assets.size() == 2);

    CHECK (source.latestPageUrl() == "https://github.com/ARYEZ/Paragon-Example/releases/latest");
    CHECK (source.filesListUrl ("v1.4.0") == "https://github.com/ARYEZ/Paragon-Example/releases/expanded_assets/v1.4.0");
    CHECK (source.changelogUrl ("v1.4.0") == "https://raw.githubusercontent.com/ARYEZ/Paragon-Example/v1.4.0/CHANGELOG.md");
}

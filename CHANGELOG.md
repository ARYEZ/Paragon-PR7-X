# Changelog

Each version's notes appear on its GitHub Release page.

## 0.27.0

- **Bigger lettering on the rack, four units at a time,** as you asked: the text was way too small apart from the unit names.
  - **Why it was small:** since MARS and BINARY joined in 0.22.0, six units were sharing the height meant for four, so each was drawn at about 65% of its full size, and the small print shrank with it to 5 or 6 pixels.
  - **Now four units show at a time, each at its full size** (everything on it about 1.5 times larger), and the printed lettering is 1.6 times larger again on top of that: the knob names and values, the key labels, the line under each name and the meter numbers. Together that's about 2.4 times the old size. A label that would no longer fit its space (AUTO GAIN, STEREO IMAGE MONO MAKER) is set just small enough to fit.
  - **The screens' lettering is 1.4 times larger** (THRESH, RATIO, CORRELATION, LOOK-AHEAD...), and more on ECHELON's and DOMINION's screens, where it started smallest.
  - **The top of the unit too:** UNDO / REDO / BYPASS / ORACLE, SAVE and SAVE AS, the display's BANK / PRESET line and UTILITY PROCESSOR are all larger.
- **Scrolling to the other two:**
  - **The mouse wheel over the rack** moves it one unit per notch. Over a knob, the wheel still turns the knob.
  - **The bar at the right of the rows** shows which four you're seeing (the lit part). Drag it, or click above or below the lit part.
  - **Clicking a unit in the SIGNAL CHAIN** scrolls the rack to it, and still opens its page; when you close the page, that unit is in view.
  - It scrolls a whole unit at a time, so the units always sit squarely on their rows.
- **Nothing about the sound changed.**

## 0.26.2

- **The header shows the PR7-X mark alone**, at the left where the word PARAGON was: PARAGON is off every family app's header (the owner's choice). The plug-in's name (how DAWs find it) and the pedal's badge are unchanged.

## 0.26.1

- **CHECK FOR UPDATES works when GitHub is asked too often.** GitHub answers its update address only 60 times an hour per internet connection, and every Paragon app and plug-in on the computer (and PR7-U, which asks for all of them at once) counts against the same 60, so the check stopped at "GitHub answered 403 (asked too often)". When GitHub's API says no, the newest release is now read from GitHub's web pages instead (its page, its files list, and every newer version's notes from its CHANGELOG.md), which that limit doesn't cover (`Updates.cpp`, the family's copy).

## 0.26.0

- **CHECK FOR UPDATES,** as you asked for every PR7 plug-in, the same as the studio got in 0.296.0 to 0.299.1. It's on the SETTINGS page, under ABOUT.
  - **Click it** and PR7-X asks GitHub whether there's a newer release. It says UP TO DATE, or "0.27.0 IS READY" with the notes of every version since yours, and three choices: **UPDATE**, **DOWNLOAD ONLY** or **LATER**.
  - **A quiet check:** when you open a PR7-X window, at most once a day, it asks by itself. If there's a newer version it only lights the key (UPDATE READY) and puts a small dot on SETTINGS in the header; it never pops anything up. Untick CHECK ONCE A DAY to turn it off.
  - **UPDATE** downloads the zip into Documents\Paragon\Paragon PR7-X\Updates (with a progress bar and CANCEL; a failed or cut-off download is deleted) and unpacks it. Windows won't let a plug-in replace itself while your DAW has it loaded, so a small helper waits for your DAW to close, then copies the new Paragon PR7-X.vst3 over the old one. The page says "THE UPDATE INSTALLS WHEN YOU CLOSE <your DAW>". On Windows a small black window sits open until then: leave it open, because it does the copy and then closes by itself. Nothing is restarted.
  - **If the VST3 folder needs administrator rights** (C:\Program Files\Common Files\VST3 usually does), the helper can't write there. PR7-X says so and opens the unpacked folder, so you can copy Paragon PR7-X.vst3 across yourself after closing the DAW. Windows will ask you to confirm.
  - **The next time you open PR7-X** after the version went up, it says "UPDATED TO x.y.z" once. If the copy didn't happen, it says so and points to "update log.txt" in the Updates folder.
  - **DOWNLOAD ONLY** saves the zip and leaves installing to you, as before.
- **No more macOS build,** as you asked: each release now has just the Windows and Linux zips. It also means a release no longer waits on GitHub's Mac machines, which held up this one.
- **How it's built:** the update code is the studio's own, copied unchanged, so a fix there carries straight over. Only PR7-X's details are its own: this repository, its zip names, its folder, and finding where the loaded plug-in is installed.
- **What I couldn't check here:** the actual swap inside a real DAW on Windows. The steps are tested on Linux: asking GitHub, downloading the real 0.25.0 zip, unpacking it, and a helper that waits for a stand-in "DAW" process to end and then copies a bundle over. The Windows script is checked as text only. The first real update you do, from 0.26.0 to the next version, is the true test. If anything goes wrong, "update log.txt" in Documents\Paragon\Paragon PR7-X\Updates says what happened.

## 0.25.0

- **DOMINION has a second engine, REFINED, fitted to soothe 3 from your 28 renders,** as you asked: "as perfectly as possible", added as a new mode, with look-ahead.
  - **How it was matched:** you put our test signal through soothe 3 at 28 settings. I measured each render (how deep and how wide it cuts, where, how fast, at which levels, and in stereo), rendered DOMINION the same way, and had the computer adjust REFINED's numbers until the two measured alike. Across the 27 comparable renders the cuts now agree within about **0.5 to 1 dB on average** (HARD at full depth within about 2 dB). It's still our own design that behaves like soothe, not soothe's code: that isn't published.
  - **What changed against CLASSIC,** at the defaults (soothe 3 / REFINED / CLASSIC):

    | | soothe 3 | REFINED | CLASSIC |
    |---|---|---|---|
    | Narrow resonance at 3.5 kHz | -3.1 dB | -2.5 dB | -7.7 dB |
    | Resonance at 150 Hz | none | none | -2.4 dB |
    | Snare ring at 220 Hz | -0.3 dB | -0.1 dB | -6.5 dB |
    | Reacts in | 57 ms | 63 ms | 11 ms |
    | Lets go in | 36 ms | 31 ms | 28 ms |

    REFINED is much gentler, leaves the lows and low mids alone the way soothe does, and is slower to grab, so the start of each note comes through.
  - **The knobs read like soothe's:** DEPTH as soothe's (5 is soothe's 5; up to 10 as soothe, beyond it further), and DETAIL, ATTACK and RELEASE at 10% per soothe step (50% is soothe's 5.0). Measured examples: DEPTH 2.5 does next to nothing and 10 cuts about 12 dB, as soothe; high DETAIL cuts only the strongest resonance, deeper; low DETAIL cuts shallow and broad; HARD depends on the level and gets heavy fast at high DEPTH.
  - **LOOK-AHEAD** (on by default): like soothe's normal quality, REFINED hears about 15 ms ahead and the sound comes out 52 ms late (2,304 samples, the same as soothe), which PR7-X tells your DAW so it lines everything up. Switch it off for no delay, like soothe's low-latency mode.
  - **New preset "Refined Default":** soothe 3's own starting point (RELEASE 30%, L/R, and its curve: a 100 Hz low cut, +2.5 at 4 kHz, a 16 kHz high cut).
  - **CLASSIC is untouched:** every saved project, rig and preset opens in CLASSIC and sounds exactly as before. Compared sample by sample, not one sample differs.
  - **Where it's on the page:** ENGINE (CLASSIC / REFINED) and LOOK-AHEAD sit beside MODE on DOMINION's page; its rack unit's screen says REFINED.
- **What I couldn't check:** the sound by ear, and soothe at sample rates other than 44.1 kHz. A few small differences remain: at the very top (8 kHz and up) REFINED's cuts are a little wider, and at full DEPTH it cuts the strongest peak about 1.5 dB more and plain noise a little less. The knob ranges assume soothe's knobs run 0 to 10. If you send me the numbers soothe showed at each end, I can check them.
- **Also in this release:** 0.24.1 (AURORA 10% less bright), so nothing is lost.

## 0.24.1

- **AURORA is 10% less bright**, the same change you chose for PR7-B (0.24.3). Full pearl white was too much to look at for long. Now the pearl is drawn at 90% of its old brightness: still clearly a white pearl unit, without the glare. Pure white becomes 230 out of 255.
  - All of the pearl: the rim, the face and the six panels the rack units sit on, shine and highlights included.
  - The lettering, the printed red, the badge, the neon rings, the keys, the knobs and the screens keep their own colours, so they stand out a little more against the softer pearl.
  - **OBSIDIAN is unchanged:** compared pixel by pixel with 0.24.0, not one pixel differs.
  - Nothing in the sound changes.

## 0.24.0

- **Two finishes now, with your names:**
  - **OBSIDIAN** (was Pearl Black) is the black pearl unit, and it's now the **default**.
  - **AURORA** (was Pearl White + Neon) is the white pearl unit.
  - Both have black keys and knobs in neon pink-to-orange rings. Neither look has changed: compared pixel by pixel with 0.23.0, not one pixel differs.
- **Pearl White is gone,** as you asked. If you had it chosen, PR7-X opens in Obsidian. A new install opens in Obsidian too.
- SETTINGS > FINISH has the two buttons, OBSIDIAN and AURORA. Your choice is still saved on your computer, so every PR7-X you open uses it.

## 0.23.0

- **Pearl Black and Pearl White + Neon get the new look from PR7-G 0.59.0, your design:** black keys and knobs in neon rings.
  - **Every key and knob is black,** as on Pearl White: the six POWER footswitches, the rack units' keys, UNDO, REDO, BYPASS, ORACLE, SAVE, SAVE AS and EDIT, and all the knobs. No more pink-to-orange keys and knobs.
  - **The pink-to-red-to-orange gradient moves to the rings round them.** The POWER footswitches' bezels and the small keys' surrounds keep the chrome's lighting: lit along the top, darker at the front. The knobs' glowing rings run through the gradient, a little brighter, since they're lights.
  - **The small keys' labels stay in the unit's ink:** white on Pearl Black, dark on Pearl White + Neon.
  - **Pearl White doesn't change at all.** I compared it pixel by pixel before and after, and not one pixel differs.
- **One part of PR7-G's change doesn't apply here:** the expression pedal's ribbed tread. PR7-X hasn't had an expression pedal since 0.12.0.
- SETTINGS > FINISH and the finish buttons' tooltips describe the new look.

## 0.22.3

- **DOMINION and MARS are much lighter on the processor, with the same sound,** as you asked. Measured as a share of one processor core on this server (yours will differ, but the drop should be similar):

  | | Before | Now |
  |---|---|---|
  | DOMINION | 12.7% | 4.9% |
  | MARS, 1 band at 4x (its default) | 4.2% | 2.9% |
  | MARS, 4 bands at 8x (its heaviest) | 25.7% | 16.5% |
  | Master Gentle Polish | 23.4% | 12.8% |
  | Modern Metal Master | 32.6% | 18.6% |
  | Master Loud Club | 36.1% | 22.4% |

- **What changed:** the same sums, in a faster order.
  - **DOMINION** listens through 120 filters per channel. They used to run one after another down each block; now each sample goes through all of them side by side, which the processor does several at a time.
  - Its cutting bells (still one after another on every sample) now work like an assembly line: all of them busy at once, each on a different sample.
  - Its smoothing curves are worked out once instead of every 32 samples, and its two channels' sums are solved side by side.
  - **MARS** splits the sound into bands with pairs of filters whose first halves are identical twins. It now works out that first half once, not twice.
  - It no longer runs its modulation's listeners, which nothing uses (modulation is off in PR7-X), and its small filters are built straight into its main loop.
  - It skips a tone control set to 0 dB, which does nothing.
- **How I know the sound didn't change:** before changing anything, I rendered 229 settings through the plugin and kept the exact output: every MARS style at every quality, every slope and band count, all the presets of both, DOMINION's modes, depth curves, delta and band listening, switching on and off, a mono track, and all 32 master rigs. After the changes:
  - **DOMINION's output is identical to the last bit** in every case.
  - **MARS** is identical to the last bit, except where a tone control is at 0 dB. There it can differ by at most 0.00000015 (-136 dB), the very last digit the plugin works to, far below hearing and below even a 24-bit file's noise.
  - That's because a 0 dB tone filter should pass the sound through unchanged, but when it ran, its maths rounded the last digit. Skipping it gives the ideal result, and it's the biggest single saving in MARS. If you'd rather have it bit-for-bit the same as before, I can put that filter back, at the cost of about a quarter of MARS's saving.
- Nothing else changed: no new settings, and your projects, rigs and presets work as before.

## 0.22.2

- **Much lighter on the computer with the window open.** With PR7-X's window open and nothing happening, it used about **85% of a processor core** just to draw itself, so a DAW's CPU meter jumped as soon as you opened it. The sound itself costs only about 2% at the defaults. The same was found and fixed in PR7-G, PR7-B and PR7-V.
  - **What was wrong:** the six rack units each redrew themselves completely 30 times a second, screens, shadows and all, even when nothing on them had changed. Each big page (ECHELON's, DOMINION's, CONSTRICTOR's, MARS's, BINARY's, GUILLOTINE's) did the same with its display and meters, so even a page sitting in silence took 28-47%. The level meters also redrew every tick while sound played, though their LED dots had barely moved.
  - **What changed:** everything now redraws only what changed. A setting redraws its rack unit. A moving reading redraws just that part: the LED ladder, a key's light or the unit's screen. When nothing moves, nothing is redrawn. Each page's display redraws only when what it shows has moved (the spectrum, the cuts, a band's gain, the glow, the history, the scope), and the meters only when a dot lights or goes out. The screens' soft shadows are worked out once and kept.
  - **Measured** (whole plugin, as a share of one processor core, software drawing on Linux):

    | | Before, silent | After, silent | Before, playing | After, playing |
    |---|---|---|---|---|
    | Main view (the six rack units) | 85% | 6% | 86% | 8% |
    | ECHELON's page | 42% | 6% | 53% | 41% |
    | DOMINION's page | 37% | 13% | 47% | 41% |
    | CONSTRICTOR's page | 28% | 7% | 35% | 7% |
    | MARS's page | 47% | 8% | 55% | 44% |
    | BINARY's page | 35% | 5% | 42% | 36% |
    | GUILLOTINE's page | 36% | 8% | 44% | 31% |
    | ORACLE's page | 6% | 6% | 13% | 6% |

    Each page was measured with its unit on. Part of DOMINION's figure (about 10%) and GUILLOTINE's (about 5%) is their sound processing, not the window.
  - **Pages with a live picture still cost more while music plays** (ECHELON's spectrum, DOMINION's cuts, MARS's glow, BINARY's scope, GUILLOTINE's history): those pictures really do change 30 times a second.
  - **Your numbers will differ:** on Windows the window draws differently, so they won't be the same as these Linux ones. The drop should be similar, since the same needless redrawing is gone.
- **Nothing looks different.** Compared pixel by pixel with 0.22.1, the main view, the rack units at work and every page match within 2 parts in 255 (rounding you can't see).

## 0.22.1

- **Every master rig is now the whole rack, as you asked:** MARS and BINARY belong in a full mastering chain, so all 32 master rigs (bank G) run all six units: ECHELON, DOMINION, CONSTRICTOR, MARS, BINARY and GUILLOTINE. No other rig uses MARS or BINARY.
  - **MARS** adds a little colour, with a mastering preset chosen for each rig: Tape Warmth on the classic ones (Gentle Polish, Hard Rock, Grunge, Streaming, CD), Three-Band Master on the dense ones (modern metal, metalcore, industrial, Loud Club), Transformer Weight for weight, Tube Glow for the open and gentle ones, Clean Lows, Warm Top where the low end must stay clean (Djent, Vinyl), and Air Exciter on Master Width.
  - **BINARY** folds everything below 120 Hz to mono (150 Hz on the vinyl master, which needs mono lows to cut cleanly), so the low end stays tight and centred. The stereo width is left as it was.
  - **DOMINION** ("Master Polish", very gentle) is now on every master, and **CONSTRICTOR** ("Master Four Bands") on the masters that didn't have one. The genre and signature masters keep their own CONSTRICTOR presets.
- **Same loudness as before.** The added units take a little level (CONSTRICTOR's bands about 2 dB on a dense mix, MARS up to about 1 dB), so each master's **RIG LEVEL** makes it up before GUILLOTINE. GUILLOTINE is driven as hard as before, and every master rig is within 0.5 dB of its old loudness on a mix-like test signal (tested).
- **Three things to know:**
  - These master rigs sound different from before: more polished, with the mono low end. These are my own choices, set by measurement, not tuned by ear, so please listen.
  - The plain and target masters now have CONSTRICTOR's look-ahead, which delays the sound by 20 ms. Your DAW makes up for it automatically.
  - **The full rack costs more processing power:** a master rig now uses about 22 to 36% of one CPU core on this server, up from 5 to 10%. It's mostly DOMINION (about 11%) and MARS at its best quality, 8x (6 to 15%; Three-Band Master is the heaviest). That's fine for one master bus. If your computer struggles, MARS's **4x** key roughly halves its share, with barely any difference at these gentle settings.

## 0.22.0

- **Two new rack units, as you asked (Option A: six rows):** the chain is now ECHELON, DOMINION, CONSTRICTOR, **MARS**, **BINARY**, GUILLOTINE. The six units share the height the four had, each a little shorter, and the signal chain under them has six blocks.
- **MARS (saturation)** is PR7-V's MARS brought over unchanged, the one inspired by Saturn 2: up to four bands, 21 styles, DYNAMICS, FEEDBACK, tone, MIX and LEVEL per band, oversampling up to 8x, and no delay. It passes the same sound tests here that it passes in PR7-V.
  - **One thing differs from PR7-V:** PR7-V's MARS is mono. Here there's one engine per side, so left and right stay apart. Each side's DYNAMICS follows that side's own level (they aren't linked), and a sound only on the left stays only on the left (tested).
  - Its rack unit: POWER, a DRIVE ladder (how hard the bands are hit), a screen with each band's style and a glow as it's driven, **1x / 4x / 8x** quality keys, INPUT and MIX, and its preset. **EDIT** opens its page: the bands on a display (drag a crossover to move it, drag up and down in a band for its DRIVE) and the picked band's controls underneath.
  - **25 presets** (mastering, mix bus, drums, bass, guitars, synths and keys, vocals, creative), and yours in "Mars Presets". Each preset's OUTPUT is set so switching it in keeps the level within 2 dB, so louder doesn't fool you. They're our own starting points, set by numbers, not tuned by ear.
  - Its modulation (PR7-V's LFOs, envelopes and slots) isn't here yet: saturation first, as you chose.
- **BINARY (stereo tools)** is PR7-C's MONO MAKER and WIDTH, with a correlation meter. Its rack unit: POWER, a correlation ladder, a screen with the width and the correlation, keys for **MONO LOW**, **WIDTH** and **MONO** (listen in mono), and the MONO BELOW and WIDTH knobs. **EDIT** opens its page, with a scope of the stereo image and the correlation meter, explained in plain words.
- Both are **off by default**, so your projects and rigs sound exactly as before. The factory rigs don't use them yet.

## 0.21.0

- **The rigs are filed in seven banks, as you asked:** **A** drums, **B** bass, **C** guitars, **D** synths and keys, **E** vocals, **F** mix, **G** master. The PRESETS browser lists them by name ("A Drums" to "G Master"), and so does the bank picker when you save a rig.
  - Every factory rig kept its number and moved to its bank. So the genres are still at x11 to x19 and the signature sounds at x31 to x38, now in every bank including bass (e.g. B11 is the modern metal bass, which was C21). Per-source rigs are still at x51 on, fixes at x71 on, and the mastering targets at G51 on.
  - **Init** (everything off) stays where it was, first among the vocals, now **E01**.
  - **Your own saved rigs move with their contents:** old A (vocals) to E, old B (drums) to A, old D (mix) to F, old E (master) to G. Old C held bass, guitars and keys together, so each of those goes by its tags: "Bass" or "808" to B, "Keys", "Synth", "Piano", "Pad", "Organ" or "Strings" to D, anything else to C (guitars). If one lands in the wrong bank, pick the right one in the browser and press SAVE DETAILS.
- **The signal chain is centred** under the unit. With four blocks it sat all the way to the left; now it's in the middle, with the line running out to the guitar and OUTPUT on either side.

## 0.20.0

- **PR7-E is now Paragon PR7-X,** as you asked: on the unit's badge (an X drawn in the same slanted, speed-cut lettering as the rest of the mark), the header, the rack units' "PR7-X SERIES" lines, the ABOUT text, and the plugin's name in your DAW.
- **It's still the same plugin to your DAW.** Only the name changed: its plugin ID stays as it was, so projects saved with PR7-E should open with PR7-X, with all their settings and automation. I couldn't try this in a DAW here, so please open one project to check.
- **Your things come with it.** The first time PR7-X starts, it copies PR7-E's rigs, presets (CONSTRICTOR, DOMINION, GUILLOTINE), EQ Match references, favourites and finish into its own "Paragon PR7-X" folder and settings. PR7-E's originals stay where they were, as a backup.
- **When you install:** the download is now `Paragon PR7-X.vst3`. **Delete the old `Paragon PR7-E.vst3`** from `C:\Program Files\Common Files\VST3`. Both are the same plugin, so with both installed your DAW would list it twice and might load the old one. Then rescan your plugins.
- The release zips are now named ParagonPR7-X. The GitHub project keeps its address (Paragon-PR7-E) unless you rename it on GitHub. If you do, GitHub forwards the old links.
- Also fixed: SETTINGS still said "Press stomp 1 (ORACLE)". ORACLE has been a key beside BYPASS since 0.18.0.

## 0.19.1

- **The LIMITER is now GUILLOTINE,** as you asked: on its rack unit, its page, the signal chain, its PRESET menu, the tooltips and rig notes, and the parameter names your DAW shows ("Guillotine Gain" and so on). Only the name changed: projects, automation, rigs and presets work as before, and it sounds the same. Its rack unit still says what it is, TRUE PEAK LIMITER, under the name.

## 0.19.0

- **Many more presets, as you asked:** 169 factory rigs (85 before), 123 CONSTRICTOR presets (62), 80 DOMINION presets (41), and the LIMITER has presets now (27).
- **Signature sounds,** inspired by the eight records you named. Each is named for the sound, never the artist or record: real names can't go on the plugin.

  | Name on the plugin | Inspired by |
  |---|---|
  | Ethereal Djent | Spiritbox, *Eternal Blue* |
  | Dark Synth Metal | Bad Omens, *The Death of Peace of Mind* |
  | Raw 90s Nu Metal | Korn, *Korn* (1994) |
  | Clean Prog Djent | Periphery, *Periphery III: Select Difficulty* |
  | Cinematic Post-Hardcore | Crown the Empire, *The Resistance: Rise of the Runaways* |
  | Swedish Melodic Death | Soilwork, *Stabbing the Drama* |
  | Early 2000s Metalcore | Killswitch Engage, *The End of Heartache* |
  | Polished Nu Metal | Linkin Park, *Hybrid Theory* |

  - Each sound has six rigs, like the genres: vocal A31 to A38, drums B31 to B38, guitars C31 to C38, bass C41 to C48, mix D31 to D38, master E31 to E38.
  - Each also has CONSTRICTOR, DOMINION and LIMITER presets of the same name, under SIGNATURE SOUNDS in their PRESET menus, so you can use one part on a track without loading the whole rig.
  - **What they're based on:** what's published about how each record was made and how it sounds. For example: very low seven-strings in drop F# (Ethereal Djent); a slap bass's click (Raw 90s Nu Metal); live drums tightly gated with no samples (Clean Prog Djent); an orchestra as loud as the band (Cinematic Post-Hardcore); a clicky kick and mid-forward guitars (Swedish Melodic Death).
  - **How loud each master is:** from the record's measured dynamic range (the DR database), from very loud (DR 4, Dark Synth Metal) to open (DR 8, Raw 90s Nu Metal).
  - **Where they're guesses:** sources were thin for Crown the Empire (no loudness figure, no gear details) and for some tunings, so those parts are guesses. None of this was tuned by ear; they're starting points that get you close, not copies.
- **More starting points:**
  - **Per source (x51 on):** scream vocal, breathy pop vocal, choir and group vocals, podcast voice; toms, room mics, snare bottom, electronic drums; high-gain rhythm, lead and clean guitar, distorted bass, synth lead, strings and orchestra, organ and electric piano.
  - **Fixes (x71 on), one job each:** thin, nasal or harsh vocal; boxy snare, ringing toms, cymbal wash; honky guitar, guitar fizz, muddy bass; boomy, honky or sibilant mix.
  - **Mastering targets (E51 on):** streaming, loud club, CD, hi-res, gentle and dynamic, vinyl, podcast, and broadcast (EBU R128 and the US A/85).
  - **New CONSTRICTOR and DOMINION presets** for each of these, e.g. Rap Vocal Tight, Scream Control, Toms Punch, Room Crush, 808 Steady, De-Ess, Honk Control, Cymbal Wash.
- **LIMITER presets:** a PRESET button on its page, and its rack unit's small screen shows the preset (STYLE is on its main screen).
  - **Mastering:** streaming -14 LUFS, loud club -9, CD 16-bit (dithered), hi-res 24-bit, gentle and dynamic, vinyl safe, podcast -16, broadcast -23 and -24.
  - **Mix bus:** safety net, glue, punchy, transparent loud.
  - **Tracks:** vocal peak catcher, drum bus smash, drum transients kept, bass steady, 808 clip and catch.
  - **The signature sounds' masters.**
  - **Loudness targets:** a mastering preset also sets the page's loudness TARGET. Turn GAIN until INTEGRATED reaches it: how loud a preset makes your mix depends on how loud the mix already is.
  - **Your own:** saved like CONSTRICTOR's.
- **Tidier menus:** CONSTRICTOR's and DOMINION's PRESET menus would now be taller than most screens. Their plain categories (Vocals, Drums, Instruments, Mix & Master, Fixes, Creative) are now submenus under STARTING POINTS, as the genres are.
- Your saved rigs and presets are untouched. Nothing about the sound of existing rigs changed, apart from their notes (COMP now reads CONSTRICTOR).

## 0.18.1

- **The LIMITER is cleaner on bass.** You said it still didn't sound right, so I measured it the way a mastering engineer would, and found a real fault in my design:
  - **What was wrong:** driven into the ceiling, it turned the level down for each bass peak, let go a little in the gap before the next one, then pulled down again. On a low note that's a wobble 100 times a second. It distorted the bass (0.4% on a steady 50 Hz note in MODERN, driven 8 dB) and, worse, shook everything over it: a 1 kHz tone over the bass picked up "sidebands" only 37 to 46 dB under it. That sounds gritty or rough in the mids whenever the bass is loud.
  - **DYNAMIC did it even when there was nothing to limit:** it mistook each cycle of a bass note for a small hit and lifted it.
  - **What changed:** under limiting that goes on, it now holds at the level the music needs instead of letting go between the peaks, and eases back only as the music gets quieter (about 300 ms). After a single hit it still lets go quickly, so 0.16.1's fix for pumping stays. DYNAMIC now lifts only real hits (a jump of more than about 1.5 dB).
  - **Measured, before and after:** steady bass distortion 0.4% to 0.01% (MODERN); the tone over the bass 37-50 dB clean to 67-78 dB clean in every style (MODERN -43 to -71 dB); DYNAMIC with nothing to limit -37 dB to none. AGGRESSIVE's clipper still distorts, on purpose.
  - **The trade-off:** a dense mix comes out 0.2 to 0.35 dB quieter at the same GAIN, as some of the old loudness was that wobble. Turn GAIN up about 0.3 dB to get it back, now clean. Drums on their own are exactly as loud as before (DYNAMIC 0.3 dB quieter).
- Also checked, and fine: under the ceiling it changes nothing at all; the same result at any buffer size (64 to 2048) and sample rate (44.1 to 96 kHz); left and right stay apart; the delay it reports to your DAW is right.
- I can't listen here: these are measurements. If it still doesn't sound right, tell me what you hear (gritty, pumping, dull, flat, too quiet, clicks) and in which style, and I'll measure that.

## 0.18.0

- **The four rows are now four rack units,** after the photo you sent (a Yamaha SPX90, a Lexicon PCM70 and a Roland SDE-3000 in a rack), drawn in the PR7's own parts: its footswitches, keys, knobs, LED bars and orange screen, in whichever finish you've chosen. In the signal chain's order: **row 1 ECHELON, row 2 DOMINION, row 3 CONSTRICTOR, row 4 the LIMITER.** Each unit, left to right:
  - **POWER:** the unit's footswitch, switching it on or off, as the stomps did. Clicking the word POWER, the unit's name or **EDIT** opens its big page.
  - **A ladder of LED bars** that lights as it works: ECHELON's shows how far its dynamic bands are moving, DOMINION's how deep it's cutting, CONSTRICTOR's its gain reduction, the LIMITER's the output level. They hold a peak and fall back like a meter's lights.
  - **The screen:** ECHELON draws its curve with each band as a dot in the gradient, and its band count; DOMINION draws what it's cutting across the spectrum, with its DEPTH; CONSTRICTOR shows its gain reduction in big digits, with threshold, ratio, character and bands; the LIMITER shows the true peak (held two seconds) and the integrated loudness, with its style, look-ahead and oversampling, and a bar for how much it's turning down.
  - **Three keys,** each with its light: ECHELON AUTO GAIN, ANALYSER, MATCH (opens EQ Match); DOMINION HARD (off is SOFT), M/S, DELTA; CONSTRICTOR VCA, OPTO, FET (its character); the LIMITER TRUE PEAK, UNITY, DELTA.
  - **Two knobs:** ECHELON OUTPUT and GAIN SCALE; DOMINION DEPTH and DETAIL; CONSTRICTOR THRESHOLD and RATIO; the LIMITER GAIN and OUTPUT.
  - **A small screen under EDIT:** ECHELON's auto gain, DOMINION's and CONSTRICTOR's preset (with a `*` once its settings have changed, as on their pages), the LIMITER's style.
- **ORACLE is now a small key beside BYPASS** (it was stomp 1): it opens ORACLE's page, where you switch it on, and its light shows when it's listening.
- **The rig pads and BANK are gone,** as agreed: change rigs with the arrows beside the screen, the header's **<** **>**, or the **PRESETS** tab.
- INSERTS and AUTO EQ aren't on the unit for now. They'll get their place when they're built.
- Nothing about the sound has changed, and projects and rigs load as before.

## 0.17.0

- **A four-row unit,** as you asked: the unit now reaches down to the signal chain, with the seven stomps on top and **three rows of rigs** under them, nineteen at a time, then **BANK ▼** and **BANK ▲** at the end of row 4. The signal chain stays as it was.
  - **BANK** now steps a whole bank at a time (a bank with more than nineteen rigs, like C with its guitar and bass genre rigs, goes on over a second page). So all of bank A's factory rigs, its own and the genre vocals, are on screen at once: A01 to A07 on row 2, the genre vocals from A11 on rows 3 and 4. Empty pads show no number.
  - **The three panels under the unit are gone** (the rig browser, the selected rig and ECHELON's overview), to make room. Nothing is lost: the **PRESETS** tab has the full rig browser, **SAVE** and **SAVE AS** are on the unit under the display, and each stomp's name opens its own page. ECHELON in the signal chain now opens ECHELON's page too, as the other blocks do.
  - The rows are a little shorter than before (the pads keep their look) so all four fit, and the INPUT and OUTPUT strips run the unit's full height.

## 0.16.1

- **The LIMITER pumps much less.** You were right: it pumped in every style. Two parts of my design caused it, and both are fixed:
  - Its slower stage followed every peak, so each kick turned the whole mix down for its RELEASE time (250 ms). It now follows the average level (over 100 ms), so a single hit hardly moves it, and each style gives it less of the work.
  - Its fast stage slowed its recovery after "long" limiting, but counted a run of kicks, or a mix limited all the time, as long limiting, so each kick's extra dip lingered. It now keeps track of how much the music usually needs turning down and comes straight back to that after a hit, slowing down only around it (where slow recovery means less distortion).
  - Measured on kicks over a loud mix that's limited all the time (GAIN +8 dB), 80 to 120 ms after a kick: MODERN's extra dip below the mix's own level went from 2.1 dB to 0.4 dB, CLEAR's from 3.3 to 0.4, SAFE's from 3.2 to 0.5. A new test keeps it that way. During the kick itself the mix still dips: when a kick hits the ceiling, a limiter that keeps the stereo image turns everything down with it (AGGRESSIVE dips least, as its clipper takes the kick's top). PUNCHY and GLUE still pump a little, on purpose.
  - TRUE PEAK's last stage now sits 0.12 dB under the ceiling (was 0.1), to stay within 0.2 dB in its hardest case.
- **New names:** the EQ is now **ECHELON** and the compressor **CONSTRICTOR**, on the stomps, the signal chain, their pages, and the parameter names your DAW shows. Projects, rigs, automation and presets are unaffected: only the names you see changed.
- **ECHELON's page in the gradient,** as DOMINION's, CONSTRICTOR's and the LIMITER's: its name in the red to pink to orange gradient, each band coloured by where it sits on that gradient (red in the lows, pink in the middle, orange in the highs), the whole curve in white, and the left, right, mid and side curves in the same family.

## 0.16.0

- **The LIMITER (stomp 7), inspired by FabFilter Pro-L 2**, as you asked. Our own design from its manual: FabFilter doesn't publish how Pro-L 2 limits, so this follows what the manual says each control does. Click LIMITER's name (or LIMITER in the signal chain) for its new page.
  - **GAIN into a ceiling:** the tall GAIN slider drives the sound into the **OUTPUT** ceiling, which nothing passes.
  - **Look-ahead:** the old limiter reacted to each peak only as it arrived, so when pushed it squared off the front of the peaks. The new one sees each peak coming (**LOOKAHEAD**, 0 to 5 ms; 1 ms by default) and glides the level down so it's exactly right when the peak arrives. In the tests, 5 ms of look-ahead halves the distortion on a bass note limited 5 dB. A slower stage follows the average level (**ATTACK**, **RELEASE**), and **LINK PEAKS** and **LINK RELEASE** set how much the left and right share each stage, as on Pro-L 2.
  - **Eight styles** with plain names: **CLEAR** (stays out of the way), **PUNCHY** (a little pumping, for punch), **DYNAMIC** (lifts the hits before limiting, so they keep their attack), **ALL-ROUND**, **AGGRESSIVE** (soft-clips the top first: loud and edgy), **MODERN** (the default: lets go quickly after a lone peak), **GLUE** (starts working 6 dB under the ceiling, like a bus compressor) and **SAFE** (never distorts). Our own versions of what each of Pro-L 2's styles is described as doing; the tests check that they differ the way their names say. BRICK, SOFT and AUTO, the earlier limiter, are still there for your older projects.
  - **TRUE PEAK:** keeps the peaks a converter or a streaming encoder rebuilds between the samples under the ceiling too, so -1 dBTP for Spotify really is -1. In the tests it holds within 0.1 dB (0.2 dB in the hardest case: AGGRESSIVE with no look-ahead or oversampling, where oversampling helps).
  - **OVERSAMPLING** 2x, 4x or 8x (less distortion, at more CPU), **UNITY** (hear it at the level it came in, so louder doesn't fool you), **DELTA** (hear only what it takes away), **DC FILTER**, **TRIM**, and **DITHER** (24 to 16 bits, with three kinds of NOISE SHAPING) for a final CD-style master.
  - **Meters:** the page scrolls the last few seconds (the level going in, in grey; what comes out, in the gradient; the gain reduction in red from the top, its biggest dips labelled; the loudness as a thin line; the ceiling dashed). Beside it, the true peak and gain reduction held since RESET (click them to reset too), and **loudness** to EBU R128: momentary, short term, integrated and range, against a **TARGET** (-14 LUFS for streaming, -9, -16, -23 or -24). In the tests the loudness meter reads EBU's own test signals to within 0.1 LU.
  - **Delay:** look-ahead, true peak and oversampling make the sound a little late (1 ms by default, about 3.3 ms with TRUE PEAK; shown on the page). Your DAW makes up for it on playback, but not when you monitor live through it; set LOOKAHEAD to 0 with TRUE PEAK and OVERSAMPLING off for no delay at all.
  - **Your projects and rigs sound the same:** the old THRESHOLD and MAKE UP become GAIN and OUTPUT, which gives exactly the same result. The mastering factory rigs (including the genre masters) now use MODERN with TRUE PEAK at -1 dBTP.
  - **CPU:** at its heaviest (TRUE PEAK, 8x, 5 ms look-ahead) it uses about 8% of one core here.
  - Not checked here: how it sounds on your music (I can't listen). Not built: presets, a side chain input, surround, and Pro-L 2's other display modes and K-meter scales.

## 0.15.0

- **Genre rigs and presets for nine heavy styles:** modern metal, metalcore, djent, nu metal, argent metal, hard rock, grunge, symphonic metal and industrial. Our own reading of how each style is usually mixed, not any producer's settings (none are published as mixing presets), and not tuned by ear: starting points to adjust on your tracks.
  - **A rig for each part of a song**, at the genre's number in every bank, so they're easy to find: **x11** modern metal, **x12** metalcore, **x13** djent, **x14** nu metal, **x15** argent metal, **x16** hard rock, **x17** grunge, **x18** symphonic metal, **x19** industrial. **A** the vocal, **B** the drum bus, **C11-C19** the guitars, **C21-C29** the bass, **D** the mix bus, **E** the master (finished by the LIMITER at -1 dB, as the other mastering rigs are). So A13 is the djent vocal and E13 the djent master.
  - **What makes them differ**, for example: hard rock's guitars are mid-forward (body at 1 kHz) where nu metal's are scooped (700 Hz down); djent's and argent metal's guitars keep their low strings (low cut at 70 and 60 Hz) and turn down the palm-mute boom only when it blooms; symphonic metal's guitars and drums leave room for an orchestra and a soprano (lows cut higher, a dip at 2.5 kHz), and its mix is wider on top; argent metal's mix and bass carry a big sub, and its choir sits darker behind the guitars; grunge is darker and mid-heavy; industrial is hard, mid-forward and pumping.
  - **Matching COMP and DOMINION presets:** each genre rig's COMP and DOMINION settings are presets of the same name, so you can put just a genre's compressor or resonance control on a track without loading the whole rig. In COMP's PRESET menu, under **GENRES**, each genre has its vocal, drums, bass, mix bus and master; in DOMINION's, its vocal, guitars and mix. Each genre is a submenu, so the menus stay short.
  - **Long rig names fit on the pads:** a name like SYMPHONIC METAL GUITARS is set a little smaller to fit whole, rather than cut off.
  - **The rig row** starts a new page of five at each ten, so BANK ▲ goes from a bank's own rigs straight to its genre rigs (A11-A15, then A16-A19). Rigs you save still go in the first free slot (A08 on), on the page before them.
  - In the tests: every genre rig stays within the factory limits (at most +4.5 dB anywhere; masters within ±2 dB and holding -1 dB), plays noise cleanly, holds exactly its presets' settings, and does what its notes say (the curves checked at the frequencies named, and the guitars' boom band acting only on loud chugs). Every new COMP preset keeps typical material clean and near its level. Not checked here: how they sound on your music (I can't listen). Compressor thresholds assume tracks peaking around -10 dBFS, so move THRESHOLD if yours are louder or quieter.

## 0.14.0

- **COMP's own presets**, as DOMINION has: a **PRESET** button at the top of COMP's page (beside BACK TO PEDAL), apart from PR7-E's rigs. Loading one sets all of COMP's settings (the full band and whether it's in use, the bands, LOOK-AHEAD and MIX); it leaves whether COMP is on, and everything else in the rig, alone. One undo takes it back.
  - **Factory presets**, by category: *Vocals* (Vocal Leveler, Vocal Smooth & Bright, Vocal Body), *Drums* (Drum Bus Glue, Kick Tight, Snare Punch, Room Gate), *Instruments* (Bass Even, Guitar Fizz Control, Piano & Keys Even), *Mix & Master* (Mix Bus Glue, Master Four Bands, Low End Control, De-Harsh, Air Lift) and *Creative* (Upward Squash), plus Default. Our own starting points from common mixing moves, not anyone's presets. Compressor thresholds depend on how loud your material is, so set THRESHOLD by ear (a few dB of gain reduction is usually plenty). In the tests, every one keeps typical material clean and close to its level.
  - **Your own:** *Save as...* keeps COMP's settings under "Your presets"; *Delete* removes one of yours; *Show the presets folder* opens "Comp Presets", beside your rigs (small `.pr7comp` files).
  - The button shows the preset's name, with a `*` once you've changed something.
- DOMINION's presets now share the same code (nothing changes for you: same menu, same files).

## 0.13.0

- **COMP gets bands: multiband compression and expansion, inspired by FabFilter Pro-MB.** Up to six bands, each a compressor for its own part of the spectrum: tighten only the lows, calm only the harsh top, glue the mids, bring up quiet detail or push down noise in one band only. Our own design from Pro-MB's manual (Pro-MB's own method isn't published). Click COMP's name (or COMP in the signal chain) for its new page.
  - **Bands placed anywhere:** double-click the graph to add one (an octave wide; near either end it reaches the end). Drag its dot sideways to move it and up or down to set how far it can go (RANGE); drag either edge to widen or narrow it; mouse wheel over a band for its THRESHOLD; right-click for its menu; double-click its dot to switch it off.
  - **Four kinds of dynamics**, from MODE and RANGE, as on Pro-MB: **COMPRESS** with RANGE below 0 turns loud parts down (ordinary compression); above 0 it brings quiet parts up (upward compression: body and detail without touching the peaks). **EXPAND** with RANGE below 0 turns quiet parts down (a gate, for spill and noise); above 0 it brings loud parts up (upward expansion: more punch on hits). RATIO sets how strongly, KNEE how gradually, RANGE how far at most.
  - **Each band:** THRESHOLD, RANGE, RATIO, KNEE, ATTACK, RELEASE, CHARACTER (COMP's VCA, OPTO or FET, our addition: Pro-MB has none), STEREO (both channels with LINK, or the middle or the sides only), its own OUTPUT, the SLOPE of its edges, LISTEN to hear only its part, and LOOK-AHEAD.
  - **Transparent when idle:** a band isn't a crossover splitting the sound. It's a pair of the EQ's shelves that only exist while the band is changing the level: a band that isn't working leaves the sound exactly as it was (measured: to within a millionth), with no delay.
  - **LOOK-AHEAD** (top of the page): each band can hear up to 20 ms ahead, so it's ready before a peak arrives. While it's on, COMP is 20 ms late, which your DAW makes up for on playback (not when you monitor live through it); off, there's no delay at all.
  - **MIX** from 0 to 200% of the bands' effect.
  - **The full-band compressor** (PR7-C's, as before) now sits on the page's right, after the bands, with FULL BAND to switch it. It's on by default, so your rigs and projects sound exactly as they did.
  - In the tests: each kind does what it says only in its band (a tone below and one above stay within 0.3 dB), the band is flat inside and half way at its edges, a sides-only band leaves the middle alone, and six steep bands with look-ahead use about 4% of one core. Not checked here: how it sounds on your material (I can't listen); the bands' timing and detectors are COMP's, our own numbers.
  - Not in this version: FET's grit per band (the full band keeps it), COMP presets (next), and an analyser on the graph.

## 0.12.0

- **The unit laid out like a DigiTech GSP21's foot controller**, as you asked. The screen is centred along the top; the seven stomps sit in one row, and under them, as on the GSP in its five-preset mode, five rigs and **BANK ▼** / **BANK ▲**. Each switch has its number and light above it and its name under it, as on the GSP.
  - **The rig row:** a pad loads its rig, and its light shows which one is loaded. The numbers are the rigs' slots (A01, A02...) and the names are under the pads. BANK steps through the rigs five at a time, within a bank and then on to the next, without loading one, so you can look before you switch, as on the GSP. Load a rig any other way (the arrows, the browser, a project) and the row turns to its five.
  - Our own finish and colours, the GSP's arrangement; no DigiTech branding.
- **No expression pedal.** In PR7-E it could only be a volume pedal, and your DAW's fader and automation do that better, so the pedal, its EXPRESSION ASSIGN panel and its MIDI setting in SETTINGS are gone, and the unit takes the full width. Old projects and rigs still load: one saved with the volume pedal pulled back now plays at full level instead of quiet (the pedal no longer does anything), so check the level of such a project once.
- **Fewer small keys:** UNDO, REDO and BYPASS stay. TUNER (stomp 1, ORACLE, does it), RESET and TAP went, and so did the BPM and TAP in the header: nothing in PR7-E has used a tempo since the delay went in 0.3.0.
- **The dock's middle panel** (the EQ's curve, or COMP's or the LIMITER's knobs) is wider, into the space the pedal's panel had.
- **The signal chain in the gradient:** EQ red, DOMINION deep pink, COMP hot pink, LIMITER orange, following the red to pink to orange of the menus and of DOMINION's and ORACLE's pages, instead of four unrelated colours.
- CI: pluginval's own Linux shutdown crash (which stopped 0.10.2) gets one more try; any other failure, or a second crash, still fails the build.

## 0.11.0

- **ORACLE (stomp 1): melody to MIDI.** The tuner grows into ORACLE: it listens to a part as your DAW plays it, writes down its notes, lets you fix them, and hands them over as a MIDI file you drag onto a track. Inspired by what Melodyne and VariAudio do with a single line; our own design (theirs isn't published). One voice or instrument at a time, as the tuner was.
  - **Listening:** switch ORACLE on (stomp 1, or ON on its page) and play the part. Every 10 ms it reads the pitch and the level, and notes where it is in the song from the DAW (position, tempo, time signature). Only while the DAW plays; play a passage again and that take replaces what it heard there (one UNDO brings the old notes back).
  - **Finding the notes:** a note ends at a silence, at a move to another note that stays, or at a fresh attack on the same note (repeated notes). Vibrato and scoops don't split a note: it judges the pitch smoothed over about 150 ms, and a note's pitch is the middle of what was sung. Velocity comes from how loud each note was. In the tests (a sung phrase with legato changes, a gap, wide vibrato and repeated notes, played through the plugin as a DAW would) every note starts and ends within about 4 to 16 ms of where it was played; a bass line's low notes (from 41 Hz) work too. **SENSITIVITY** sets how readily it splits notes, **MIN NOTE** the shortest note it keeps; changing either finds every note again (one undo).
  - **Fixing them:** click ORACLE's name for its page, a piano roll with the notes over a thin line of the pitch it heard, the song's bars along the top. Drag a note up or down for its pitch, drag its left or right end for where it starts and ends, Alt-drag to move it in time; double-click a note to split it, or empty space to add one; J joins, Delete removes, the arrow keys move a semitone (Shift: an octave). ORACLE has its own UNDO and REDO (Ctrl+Z, Ctrl+Shift+Z). The bottom strip says where the selected note is (bar and beat), how long, its velocity and how far from the note it was sung, or how in tune all the notes were on average.
  - **Into the DAW:** drag the **DRAG MIDI** tile onto a MIDI track, at bar 1: the file starts at bar 1 with the song's tempo and time signature, so it lines up. **QUANTIZE** (off, 1/32 to 1/4, with triplets) snaps the file's notes to the grid; the notes on the page stay as sung. Clicking the tile shows the file in its folder instead, for a DAW that won't take a drag. Not checked here: the drag itself in Reaper, Studio One and Cubase (it needs a DAW on Windows), so tell me if one of them doesn't take it or puts it in the wrong place.
  - **Kept with the project:** the notes, what was heard and the settings are saved in your DAW session.
  - The tuner is part of ORACLE: the pedal's screen still shows the note and cents, and ORACLE's page shows the note now. The dock's old TUNER panel (the 30-second trace) is replaced by ORACLE's page.
  - Not built yet: correcting the pitch of the audio itself (Melodyne's other half; a separate, bigger step), chords and full mixes, and MIDI sent live from the plugin.

## 0.10.3

- **DOMINION's own presets.** A **PRESET** button on DOMINION's page (top right, before BACK TO PEDAL) opens a menu of presets for DOMINION alone, apart from PR7-E's rigs. Loading one changes only DOMINION's settings (mode, depth, detail, timing, tilts, stereo, output and its depth-curve bands); it leaves the EQ, COMP, the LIMITER, everything else in the rig, and whether DOMINION is switched on, alone. One undo takes it back.
  - **Factory presets**, by category: *Vocals* (Vocal De-Harsh, Vocal Sibilance, Vocal Mud & Boom), *Drums* (Overheads Ring, Snare Ring, Kick Boom), *Instruments* (Acoustic Guitar, Electric Guitar Fizz, Bass Smoother, Piano & Keys), *Mix & Master* (Mix Bus Gentle, Master Polish) and *Creative* (Hard Carve), plus Default. Our own starting points: the depth curve steers each one to where that kind of problem usually lives (sibilance at 4 kHz and up, boom under 250 Hz on a kick...). They're settings chosen on paper and checked in the tests, not tuned by ear on your material, so treat them as places to start.
  - **Your own:** *Save as...* keeps DOMINION's settings as a preset under "Your presets"; *Delete* removes one of yours; *Show the presets folder* opens "Dominion Presets", beside your rigs (small `.pr7dom` files you can copy to another computer).
  - The button shows the preset's name, with a `*` once you've changed something.
- **DOMINION's band dots and title in the gradient.** The depth-curve band dots (and the dot by the selected band's name) take the red to pink to orange gradient at their frequency, red in the lows to orange in the highs, as the cuts do; the DOMINION title on its page is filled with the gradient too. They were violet.
- **0.10.2 wasn't published:** its Linux build crashed in one of the plugin checks (pluginval's parameter fuzzing), and the same check with the same random seed passes here every time. Its change (the cuts in the gradient) is in this release. A new test now does the same kind of fuzzing inside our own test suite (random settings on half the parameters, changed as audio plays, mono and stereo, 1,500 rounds) and the output stays clean. A build with memory and undefined-behaviour checking switched on (which stops at the first bad memory access) also passes CI's whole check, with CI's own random seed. So the crash isn't something wrong with our code that we could find; it may be in the checker itself or in the CI machine. If it comes back, we'll look again.

## 0.10.2

- **DOMINION's cuts in the menus' colours.** On its graph, what DOMINION is cutting is now drawn in the same red to pink to orange gradient as the menus' highlight (left to right across the spectrum: red in the lows, pink in the middle, orange in the highs) instead of violet. With stereo or mid/side unlinked, the second channel's cuts show fainter behind.

## 0.10.1

- **Menus in the PR7 family's colours.** Every drop-down and right-click menu (DOMINION's band shapes, the EQ's, MODE, CHARACTER, the rig menus...) is now black with white text, as on PR7-C, and the item under the mouse lights up with a red to pink to orange gradient. They were the plain grey menus before.

## 0.10.0

- **DOMINION (stomp 5): dynamic resonance suppression, inspired by oeksound soothe 3.** It finds the parts of the sound that ring, whistle or build up as the track plays, and turns just those down, moment by moment, then lets go. Our own design from soothe's manual (soothe's algorithm isn't published, and the numbers in ours are our choices). Press stomp 5 to switch it on; click its name (or DOMINION in the signal chain) for its page.
  - **How it listens:** a bank of filters 1/12 octave apart, 20 Hz to 20 kHz, each measuring its part of the spectrum. In the tests, a ringing tone 12 dB above pink noise is turned down by about 10 dB at the default settings while the noise around it moves less than 0.2 dB.
  - **MODE:** **Soft** finds what sticks out above the sound around it, so it works the same whatever the level (vocals with loud and quiet phrases). **Hard** works on what's loud (over a level set by DEPTH): firmer, level-dependent, and a sound-design tool when pushed.
  - **DEPTH** (how much), **DETAIL** (broad build-ups like boom and mud, up to narrow ringing), **ATTACK** and **RELEASE** (frequency-dependent: quicker up high, slower down low).
  - **The graph** shows what it's cutting right now, across the spectrum. Over it, the **depth curve**: up to 8 bands (Low Cut, Low Shelf, High Shelf, High Cut, Bell, Band Pass, Band Reject, Tilt) that make it work harder where you raise the curve and leave alone where you lower it. Double-click to add a band (a cut at either end), drag its dot, mouse wheel for Q, double-click a dot to switch it off. Band passes work in parallel: only their parts are processed.
  - **Each band's controls:** SHAPE, FREQ, DEPTH, Q, SLOPE, FOCUS, and **LISTEN** (hold it to hear only what DOMINION takes away in that band's part of the spectrum).
  - **STEREO:** L/R or M/S, **LINK** (100%: both channels listened to together and cut alike; 0%: each on its own) and **FOCUS** (more on one channel).
  - **TILT:** DETAIL, ATTACK and RELEASE for the lows and the highs separately (e.g. a slower attack in the bass to keep its punch).
  - **SCALE:** **MAX CUT** (the most it may cut anywhere) and **WET TRIM**. **OUTPUT:** **DELTA** (hear only what it takes away), **MIX** and **OUT**.
- **Zero latency**, like soothe's low-latency mode: no look-ahead, so it reacts a moment later than it could with one (the trade-off for no delay). Not included: soothe's higher-quality modes (they add delay), sidechain, and multichannel.
- **In the chain:** after the EQ, before COMP. It uses about 11% of one core in stereo.
- **Factory rigs with DOMINION:** Lead Vocal, Overheads, Acoustic Guitar and Mix Harshness Control (gentle settings, with a low cut on the depth curve so the low end is left alone).

## 0.9.0

- **The COMP stomp (2): PR7-C's compressor, ported.** Stomp 2 was the open slot; it's now a full channel compressor, the same as on PR7-C (its code and tests), so it behaves the same. Press stomp 2 to switch it on; click its name for its knobs in the dock.
  - **CHARACTER:** **VCA**, clean and precise (follows loudness, near-hard knee); **OPTO**, smooth, a wide soft knee, gentler attack and a release that stretches the longer it works; **FET**, fast and aggressive (catches every transient), with a touch of grit that grows as it works harder.
  - **THRESHOLD** (-50 to 0 dB), **RATIO** (Soft, then 1.5:1 up to infinite; **Soft** is a curve whose ratio rises with level: about 3:1 at 8 dB over, 6:1 at 20 dB over), **ATTACK** (0.1 to 30 ms), **RELEASE** (50 ms to 3 s), **AUTO** release (quick after a short peak, slower after long compression, so it doesn't pump), **MAKE UP** (up to 20 dB) and **LINK** (both sides together, so the stereo picture stays put).
  - The panel's **GAIN REDUCTION** meter shows how much it's turning down.
- **It comes after the EQ**, so what the EQ cuts doesn't drive it (and a boost does); then OUTPUT and the LIMITER. The signal chain at the bottom now shows EQ, COMP, LIMITER. It listens to the sound itself: PR7-C's sidechain filters aren't part of PR7-E.
- **Factory rigs with COMP:** Lead Vocal (OPTO), Rap Vocal (VCA), Drum Bus (VCA, slow attack, AUTO release) and Mix Bus Polish (VCA, 1.5:1). Their thresholds suit recordings peaking around -10 dBFS: move THRESHOLD for louder or quieter tracks.
- No delay: still zero latency.

## 0.8.0

- **The LIMITER stomp (7): PR7-C's limiter and output trim, ported.** The same limiter as on PR7-C, code and tests, so it behaves the same. Press stomp 7 to switch it on; click its name for its knobs in the dock.
  - **THRESHOLD** (-20 to 0 dB, -1 to start): the ceiling. **MAKE UP** (0 to 12 dB) turns up the limited sound, raising the ceiling with it. **MIX** blends in the unlimited sound (below 100%, some of the original peaks come back). **LINK** turns both sides down together, so the stereo picture stays put.
  - **MODE:** **Brick**, a hard ceiling; **Soft**, which eases in from 3 dB below the threshold and lets go more gently; **Auto**, Brick's ceiling, letting go quickly after short peaks and slowly under steady limiting.
  - **OUTPUT TRIM** (+-12 dB) after it, as on PR7-C: it moves the ceiling with it. It only applies while the stomp is on.
  - The panel's **GAIN REDUCTION** meter shows how much it's turning down, and the stomp shows the ceiling (threshold + make up + trim).
- **It's last in the chain**, after OUTPUT, RIG LEVEL and the volume pedal, so nothing after it can push a peak past the ceiling. Turning OUTPUT up drives into it, as into a mastering limiter.
- **No look-ahead, so no delay** (the same trade-off as on PR7-C): when it limits hard, the very start of each peak is squared off a little. It limits the samples, not the peaks between them, so a converter can still see a peak a fraction of a dB over (the reason for -1 dB rather than 0).
- **The mastering factory rigs** (bank E) now end with it: Brick, a -1 dB ceiling, as a safety net against overs rather than to make them louder.
- The signal chain at the bottom now shows EQ, then LIMITER.

## 0.7.0

- **EQ Match: make your track's tone like a reference's.** Click **MATCH** at the top of the EQ page. It listens to your track and to a reference, compares their overall tone (how much low end, middle and top each has, averaged over time), and proposes EQ bands that make your track sound like the reference. Inspired by Pro-Q 4's EQ Match, as its manual describes it; how ours analyses and picks bands is our own design.
  - **YOUR TRACK:** opening MATCH starts listening (RECORDING). Play the part you want to match for a few seconds or more (longer is steadier). CLEAR starts again. Pauses and silence don't count.
  - **REFERENCE**, three ways: **RECORD INPUT** (move to another part of your song and play it, e.g. last week's vocal take to match today's punch-ins), **LOAD FILE...** (a song: WAV, AIFF, FLAC, Ogg or MP3), or **SAVED...** (a reference saved before). SAVED also saves your track or the reference for another time; they're kept beside your rigs, in "Match References".
  - **On the display:** a thick line where the EQ would need to be to match, and a dashed line for the bands it proposes. **DETAIL** chooses a few broad bands (the overall tone) or more, finer ones. **AMOUNT** chooses how much of the difference to make up: 100% all of it, 50% halfway.
  - **ADD BANDS** adds them as ordinary bands, to change or delete like any others (and switches the EQ on if it was off). One undo takes them all back.
  - It matches tone, not loudness, and it allows for the bands you already have. It doesn't follow the reference where either one has next to nothing (a reference with no deep bass doesn't cut yours away), and no band it proposes goes past 12 dB.
- **In the tests:** noise matched to a file of the same noise through a known EQ comes out within 0.7 dB of the reference's tone, from 50 Hz to 15 kHz.
- **Not included:** listening to another track live (that would need a sidechain, left out for now) and dragging a file onto the plugin.

## 0.6.0

- **Factory rigs: 30 starting points for the EQ**, in the PRESETS tab, filed by what they're for (search their tags, e.g. "vocal" or "dynamic"). Each says what it does in its notes.
  - **Bank A, vocals and voice:** Lead Vocal, Vocal De-Esser, Rap Vocal, Backing Vocals, Spoken Voice (podcasts, voice-overs), Vocal Mud Control. Init stays at A01.
  - **Bank B, drums:** Kick Punch, Kick Boom Control, Snare Crack, Hi-Hat Tame, Overheads, Drum Bus.
  - **Bank C, bass, guitars and keys:** Bass DI, 808 Control, Electric Guitar, Acoustic Guitar, Piano, Pad, Make Room.
  - **Bank D, the full mix:** Mix Bus Polish, Mix Mud Control, Mix Harshness Control, Mix Wider Top, Mix Warmer, Mix Brighter.
  - **Bank E, mastering:** Master Gentle Polish, Master Low-End Control, Master De-Harsh, Master Width, Master Warm Tilt, Master Bright Tilt.
- **What they are:** common mixing moves (cutting rumble and mud, adding presence and air, keeping the bass centred), not copies of anyone's presets. Problems that come and go (sibilance, boomy notes, harsh moments) use dynamic bands with AUTO, so they only act when the problem is there. No rig boosts more than 4.5 dB anywhere; the mastering rigs move 2 dB at most. Every track is different: load one, then adjust by ear (and save your version with SAVE).
- **Not yet:** the mastering rigs are EQ only. A limiter comes with stomp 7.
- Your own rigs in bank A now file from A08 (Init and the vocal rigs take A01 to A07). Rigs you've already saved keep their places; a factory rig shows first if one shares a slot.

## 0.5.0

- **Dynamic EQ.** Any bell, shelf or tilt band can now be **dynamic**: its gain moves only when its own part of the sound gets loud, like a compressor working on just that part of the spectrum. Inspired by Pro-Q 4's dynamic EQ, as its manual describes it; how ours listens and reacts is our own design (FabFilter doesn't publish theirs).
  - **DYN RANGE** (beside GAIN): how far the band moves, from -30 to +30 dB. **Below 0 it cuts** when its part gets loud: tame a harsh note, sibilance, a boomy bass note, only when they happen. **Above 0 it boosts**: bring out a snare's crack or a pick's attack. 0 is an ordinary band. A band can have both: say +6 dB of gain that falls back to level when its part gets loud.
  - **It listens to its own part of the spectrum** (the same part SOLO plays), on the channel it works on: a loud bass note doesn't set off a 5 kHz de-esser, and a left-only band listens to the left.
  - **AUTO** (on by default): the threshold sits 6 dB above the band's usual level over the last few seconds, so it acts on what stands out, whatever the track's level. Switch AUTO off to set **THRESHOLD** yourself.
  - **ATTACK** and **RELEASE**: at 50% they're set from the band's frequency (low bands need longer to measure a note: 2 ms high up, up to 50 ms in the lows; release 15 times that). Lower is faster, higher slower, from a quarter to four times.
  - **On the display:** a dynamic band shows a dashed curve where its whole range would take it, a handle there to drag, and a white ring where its gain is right now; the curves move as it works. **Alt+double-click** makes a dynamic band, **Alt + mouse wheel** sets the range, and the right-click menu has **Make dynamic / Make static**. While a band is dynamic its controls get a second row: AUTO, THRESHOLD, ATTACK, RELEASE, and a meter of what it hears (against its threshold) and how far it's moving.
  - Moving it to and from dynamic glides, without clicks. Cutting a held low note adds no audible distortion (the harmonics measure 87 dB down at the fastest attack).
- **Not yet:** a sidechain input (a band listening to another track) isn't included. AUTO GAIN works from the bands' set gains, not their dynamic moves. EQ Match comes next.

## 0.4.0

- **The EQ stomp: a new EQ, inspired by FabFilter Pro-Q 4.** It replaces the 9-band graphic EQ. Our own design, from Pro-Q's manual and published filter methods (not FabFilter's code). Click stomp 4's name (or OPEN EQ in the dock) for its page.
  - **Up to 24 bands**, each a **Bell, Low Shelf, Low Cut, High Shelf, High Cut, Notch, Band Pass, Tilt Shelf, Flat Tilt or All Pass**, with **slopes from 6 to 96 dB/oct** for the cuts and shelves.
  - **Stereo, Left, Right, Mid or Side, per band:** for example, lift only the sides' top end, or cut the middle's low mud.
  - **Analog-matched, zero latency.** Most digital EQs squash curves near the top: a +12 dB bell at 15 kHz comes out up to 7.5 dB off its analog shape. These stay within about 1 dB, and exact at each band's own frequency (within 0.3 dB at 96 kHz). Bands can sit above 20 kHz, up to 30 kHz, where only their slope reaches the audible range.
  - **The page:** a big display with the curve, each band's shape, and a spectrum of what goes in (shaded) and comes out (a line). Double-click to add a band (a bell, or a cut at either end); drag its dot for frequency and gain; mouse wheel for Q (or the slope of a cut); Alt-click to switch it off; right-click for its menu; Delete to remove it. Below, the selected band's controls, and **SOLO** (hold it to hear only what that band works on).
  - **OUTPUT, GAIN SCALE** (0% to 200% of every band's gain) and **AUTO GAIN** (turns the level down by about as much as the curve turns it up, so you can judge the EQ by ear, not by loudness; an estimate from the curve, as in Pro-Q).
  - **No clicks or zipper noise:** moving a band glides, and changing what a band is (its shape, slope or placement, or switching it) crossfades.
  - The dock shows the EQ's curve in place of the graphic EQ.
- **Projects from 0.3.0** with the graphic EQ on come back with the new EQ on and flat (the graphic EQ's settings are gone).
- **Not yet:** dynamic EQ and EQ Match come next. Not planned: linear phase and the character modes.

## 0.3.0

- **Stereo stays stereo.** Until now PR7-E played a stereo track's left channel on both sides, even with everything switched off: the effects that came from PR7-B were built for a mono instrument. Now both channels pass through exactly as they came in, apart from what the stomps do to them, and BYPASS keeps both channels too. A mono track still plays on both speakers.
- **PR7-B's old effects are gone:** pitch, comp / gate, filter / pitch, glitch, modulation (AEON), delay, reverb and lo-fi. PR7-E is a utility processor: input, its seven stomps, output.
  - The signal chain at the bottom now shows just the EQ, and grows as the stomps are built.
  - The graphic EQ (stomp 4, for now) and PRESENCE work on each channel separately.
  - The expression pedal can be a **VOLUME** pedal. The effects it could also control are gone, and a project or rig that had the pedal on one of them now loads with the pedal unassigned (rather than as a volume pedal sitting at the heel, which would be silent).
- **Next:** the new EQ, inspired by FabFilter Pro-Q 4, on a big EQ page of its own, replacing the graphic EQ.

## 0.2.0

- **The TUNER stomp checks the pitch of recorded parts.** Built for checking a vocal or a bass line as it plays back, rather than for tuning an instrument. One part at a time, up to 1,500 Hz (a bass's lowest notes to a high vocal).
- **Its panel:** click TUNER's name (stomp 1) and the dock shows:
  - **The current note**, how many cents off it is, and its frequency.
  - **A trace of the last 30 seconds:** the pitch drawn against the notes, so you can see where a note goes flat, slides in, wavers or drifts. Each note is coloured by where it centres: green within 5 cents, orange within 15, red beyond.
  - **The average:** how far the notes in the trace sit from the nearest note, e.g. "+12 cents, sharp", and over how many seconds of notes. It answers "is this part in tune overall?" A part sitting halfway between two notes reads as 50 cents out, not as "in tune".
  - **RESET** empties the trace and starts the average again, e.g. just before the passage you want to check.
- **It listens to both channels.** A stereo track is heard as left and right together, so a part panned anywhere is measured. (It used to hear only the left channel.)
- **It never changes the sound.** The tuner's MUTE is gone, from SETTINGS too: when checking a recording you want to hear it. On the unit, the MUTE key is now **RESET**. A project saved with 0.1.0 with the tuner on and muting now plays out loud.
- **It keeps listening with the plugin window closed:** play the passage, then open the window and the trace is there. It follows the audio's own time, so when the DAW stops, the trace stops too, instead of filling with the last note.
- The reference pitch (A4 = 440 Hz unless you change it in SETTINGS) applies to everything above: a recording tuned to A = 432 Hz reads 32 cents flat against 440, or in tune against 432.

## 0.1.0

- **The utility processor, based on Paragon PR7-B 0.11.0.** The first release of Paragon PR7-E, the PR7 family's utility processor.
- **Its own plugin.** Paragon PR7-E has its own name, ID and plugin code, so your DAW sees it as a separate plugin: it installs alongside PR7-G, PR7-B, PR7-V and PR7-C instead of replacing any of them. It keeps its own rigs (in a "Paragon PR7-E" folder) and remembers its own finish. DAWs file it under Tools.
- **The -E mark.** The logo reads PR7-E, in the same slanted, speed-cut lettering as its siblings, and the badge says UTILITY PROCESSOR.
- **Seven stomps, three over four.** The top row is **1 Tuner, 2 Open, 3 Inserts**; the bottom row **4 EQ, 5 Resonance, 6 Auto EQ, 7 Limiter**, laid out like PR7-V, with each top stomp sitting between two below it.
  - **TUNER** works now: it's the tuner PR7-B had.
  - **EQ** switches the 9-band graphic EQ for now, until the planned EQ (inspired by FabFilter Pro-Q 4) takes its place.
  - **OPEN, INSERTS, RESONANCE, AUTO EQ and LIMITER** are still being planned. Their lights stay off and pressing them does nothing yet. Their names are placeholders too.
- **No bass blocks.** The NAM amp, the cabinet IR loader, the AMP, CABINET and RIG panels, and the OD / DISTORTION stomp (OBSIDIAN and GOTHAM) are gone, along with PR7-B's bass factory rigs. One factory rig, **Init** (everything off), is the starting point until PR7-E has its own.
  - Nothing in the chain looks ahead any more, so PR7-E adds no latency, and it uses about a quarter of the CPU PR7-B did.
- **Still here from PR7-B:** pitch, comp / gate, filter / pitch, graphic EQ, glitch, modulation (with AEON), delay, reverb and lo-fi, in the signal chain at the bottom (click a block for its knobs), plus the expression pedal, tap tempo, undo and rigs.

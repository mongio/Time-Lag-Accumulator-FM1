# Timelag Accumulator (formerly Mariotronics) release notes

## 1.27 (FM-1_908), official

The 1.27 beta 3, tried on the FM-1, as the official version: the Timelag Accumulator name and start-up, the engines in pairs (PAULINE & TERRY, ELIANE & KARLHEINZ, PIERRE & PIERRE), the disc lathes of PIERRE & PIERRE, no stuck notes on a voice change. Nothing else changes; FRIPP and all 64 factory programs play as in 1.26.

## 1.27 beta 3 (FM-1_907), test build

* **No more stuck notes** when the voice changes while keys are held: a key pressed on another voice and released on STRINGS (SOUNDMKR) stayed on as if in HOLD. Now a release reaches both the voices and the string machine.
* **Editor:** Identify and install said "Mariotronics 1.25 beta 2" before the identity; it now names this build. Preset and sample backups are saved as Timelag-….mtbank / Timelag-samples.mtsamples (same format, older files still load).

## 1.27 beta 2 (FM-1_906), test build

* **PIERRE & PIERRE has its own home screen**, no longer the A77s it shared with PAULINE & TERRY: the two disc lathes of the Club d'Essai (1948). On the left the disc being cut: the recorded loop runs round it as a ring of sound, with the red cutting head while you record (GRAVURE). On the right the disc that plays (LECTURE): the arm follows the voice, drifting inward on PHONO., jumping on PORTE, resting off the disc when nothing plays; on SILLON the closed groove is drawn in gold where Start puts it. The labels turn with the tape.

## 1.27 beta 1 (FM-1_905), test build: Timelag Accumulator, the engines in pairs

FRIPP's factory programs play sample for sample as in 1.26.1, and so do all 64 factory programs (the STOCKHAUSEN ones included, now inside ELIANE & KARLHEINZ).

* **New name: Timelag Accumulator.** Bluetooth name "Timelag"; build files timelag-1.27-b1.fwsc and Timelag_1.27-b1.html.
* **New start-up:** "Mario Texture's" small and **TIMELAG** large on top, the two tape machines in the middle, and **ACCUMULATOR** at the bottom, one letter after another dropping into place. The small MTXT badge appears at the bottom centre.
* **Engines in pairs** (ALGORITHM): FRIPP, ENO, PAULINE & TERRY, ELIANE & KARLHEINZ, PIERRE & PIERRE. "Fripp & Eno" is the name of the tape system. A page too narrow for the full name shows "ELIANE & K.".
* **PAULINE & TERRY** (ex RILEY): Riley's eleven voices plus two by Pauline Oliveros:
  * **ACCORD.**: free reeds with a musette rank a few cents sharp and a 16 ft rank an octave below, and the slow push and pull of the bellows. TIMBRE: 16 Ft, Bellows, Musette, Air.
  * **CISTERN**, after Deep Listening (the Fort Worden cistern): the partials bloom one after another, with the slow beating of their echoes. TIMBRE: Depth, Bloom, Shimmer, Air.
* **ELIANE & KARLHEINZ** (ex RADIGUE + STOCKHAUSEN): voices 1-4 are Radigue's drones (Beating, Sub, Veil, Fifth); voices 5-9 are Stockhausen's (Field, Tam-tam, Bells, Studie II, Wood), with RING MOD and the receiver as before. Each half keeps its own TIMBRE and ENV while you turn between them. Saved STOCKHAUSEN programs (1.26 and earlier) open on Field or on their own voice; factory programs P53-P60 sound as before.
* **PIERRE & PIERRE** (new, Schaeffer and Henry, musique concrète): the keyboard plays **the recorded loop itself**. Record a sound first (EXT. SIGNAL with the USB microphone, or anything played), then:
  * **PHONO.** (Schaeffer's phonogène): the tape from Start at the key's speed, C4 = as recorded, an octave up twice as fast. Drift = the machine's wow.
  * **SILLON** (sillon fermé, the closed groove): a loop of 20 to about 470 ms from Start (Groove), round and round.
  * **PORTE** (after Henry's *Variations pour une porte et un soupir*): the tape, jumping to another place now and then (Jumps: every 2 s down to about 0.1 s).
  * TIMBRE: Start (0-8, ninths of the loop), Drift / Groove / Jumps, Reverse (4 and up play backwards), Muffle (0 = open). The TIMBRE page draws the loop with Start, the groove and where each voice is playing; with no loop it says to record a sound first.
* Not yet tried on an FM-1: the new voices, the start-up, the engine pairs. Memory: image 556416 of 581564 B, RAM 98208 of 98304 B, pool 344004 of 344064 B.


## 1.26.1 (FM-1_904): the official 1.26

* **TAPE ECHO steadier:** with two or three heads the repeats were fed back too strongly (three heads ran away already at Intensity 4) and an 8-bit rounding let the loop drift off centre; the wow on the heads was a 4 Hz warble. Now the heads' sum is fed back scaled by the square root of how many play (one head runs away past 8, three past 5.5), the loop has no DC, and the wow is a slow 0.5 Hz.
* The Soundmaker voice is called SOUNDMKR on the display (RILEY, the last voice).

## 1.26 (FM-1_903): Mario Texture's Time Lag Accumulator

After the test builds 1.26 beta 1 and 2 (and Mariotronics 1.25 beta 1 to 6, which were never published: their notes are below). FRIPP's factory programs play sample for sample as in 1.24.

* **STRINGS** (RILEY, voice 9): the string machine of the Farfisa Soundmaker, as in V.C.O. Reboot. Twelve top-octave counters divide one 2 MHz clock, so every key you hold sounds (up to 12, not four voices) and octaves stay locked; each key a band-limited saw at 8 ft and 4 ft with the Soundmaker's slow attack and release (ENV A and R); then the low-pass (Bright), the TDA1022 ensemble (three taps on a 512-stage line, 0.6 Hz and 6 Hz) and the PA876 brilliance filter near 3 kHz, at 22050 Hz like the original. TIMBRE: 8 Ft, 4 Ft, Bright, Ensemble (4 = as it left the factory). The sustain pedal (and the SMK-25's pad 5) holds it.
* Everything from the 1.26 betas: the new name and start-up, TAPE ECHO, the PT9 phaser, the SMK-25 pads.

## 1.26 beta 2 (FM-1_902), test build

* **TAPE ECHO, longer and with real feedback:** Repeat is now the tape's speed, as on the Space Echo: the heads stay put and the tape runs slower or faster, so slow is longer and darker (head 1 from 67 to 312 ms, head 3 up to about 0.9 s) and turning Repeat while the echoes play bends them. Intensity is fed back from the heads' sum: about 4 gives a few repeats, 6 a long tail, past 7 it runs away and saturates. Intensity starts at 5.
* **PHASER = the PT9 exactly as in V.C.O. Reboot:** mono, run at 22050 Hz like there, Speed 0.06 + 5.9 u² Hz, Depth = Width, and the Mix knob is the PT9's Feedback (the pedal is fully on, as in V.C.O.). Beta 1 had it in stereo, at 44.1 kHz, with a fixed feedback and the Mix.

## 1.26 beta 1 (FM-1_901), test build: Mario Texture's Time Lag Accumulator

FRIPP's factory programs play sample for sample as before (the echo is off and they use no phaser).

* **New name:** Mario Texture's (small) / TIME LAG ACCUMULATOR (large), on the start-up screen, the system page, the editor and the Bluetooth name ("Time Lag"). File and repository names stay as they are for now.
* **New start-up animation**, drawn by the code (the old picture is gone, 13 KB freed): Terry Riley's two machines, the tape from the RECORD head to the PLAY head and the wire back; each pass lays one more wave on the tape and the trace above it thickens. Amber and copper.
* **TAPE ECHO** (FX, after ENSEMBLE, before PLATE), after the Roland Space Echo and the Davoli echoes: a loop of tape (8 bit at 6300 Hz, dark and grainy like the real ones), three playback heads at T, 2T, 3T. Mode: the heads (1, 2, 3, 12, 23, 13, 123) PRE (on the instrument, recorded by the looper) or POST (before the plate); Repeat rate (head 1 from about 150 to 50 ms); Intensity (past 8 it runs away and saturates, as on the RE-201); Level. Knobs 0-10 in half steps. Saved with each program. The looper keeps its 8 seconds: the memory came from the scope (now 8 bit) and what was free.
* **Phaser = the Ibanez PT9 of V.C.O. Reboot:** eight all-pass stages around 520 Hz, up to three octaves each way, soft-clipped feedback, now in stereo.
* **SMK-25 pads 5 and 6** (bottom row, left): SUSTAIN (latched, like holding the pedal) and EXT. SIGNAL mute. REC and PLAY are on the SMK's own transport buttons.
* Preset backups made with the editor do not carry the echo yet (it starts off after a restore).

## 1.25 beta 6 (FM-1_900), test build

* **SMK-25 PLAY and STOP:** Mario's SMK-25 sends value 0 (B0 5E 00, B0 5D 00) for each press; beta 5 waited for 127. Now a 0 counts as a press too, unless it is the release of a 127 just sent.

## 1.25 beta 5 (FM-1_899), test build

* **SMK-25 transport:** PLAY (CC 94) starts the tape, STOP (CC 93) stops it, << and >> (CC 91, 92) the preset before / after; REC as before. Seen on Mario's SMK-25: STOP sends B0 5D.

## 1.25 beta 4 (FM-1_898), test build

Only the SMK-25 profile changes; the sound is as in beta 3.

* **SMK-25 PLAY and STOP no longer move the knobs:** the buttons send CCs (127 and 0) a few numbers below the knobs, and in beta 3 the first one pressed became knob 1 and pushed the real knobs out of the profile. Now only a turned knob sets where the knobs start. A button the profile does not know shows its number ("SMK-25 BUTTON CC xx") and changes nothing; it can be learnt (MIDI LEARN, then PLAY on the FM-1).

## 1.25 beta 3 (FM-1_897), test build

FRIPP's factory programs play sample for sample as in 1.25 beta 2.

* **LEARN on the transport:** with MIDI LEARN on, press a button on the MIDI keyboard, then REC, PLAY or SEQ on the FM-1: the button now drives the tape (REC held = erase, as on the FM-1; SEQ = reverse). Momentary and toggle buttons both work.
* **BLE MIDI page:** next to IN, the last message received in hex (for example "B0 73 7F"), to see what a button sends.
* **CHOIR, BOWED, GLASS hold while the key is held:** the note no longer ends at a fixed time; ENV decides (Reverse keeps its own end). SAMPLED follows its sample.
* **SAMPLED sustain loop:** NOTE FX K2 is now **Loop** (OFF/ON), SAMPLED only: the end of the sample repeats with a crossfade while the key or the pedal is held. The old NOTE FX Tone moves onto TIMBRE Hammer in older programs (the factory pianos keep a close colour).
* **TIMBRE Octave** is an octaver: a sub octave (above 6) and an octave-up edge, clearly heard.
* **BODY page for pianos** (PIANO, BRIGHT, SAMPLED; replaces MOTION there): Warmth, Body, Size (FLAT, SMALL, MEDIUM, LARGE: a box resonance at 230, 150 or 100 Hz), Swell.
* **Controls checked one by one:** MOTION on CHOIR, BOWED and GLASS sweeps a darker filter (about 4 dB, was under 1); Choir Air and DUSK Air (breath) are now heard.
* Not in this build: playing a WAV from a USB SD card (postponed: the tape stays 8 s).

## 1.25 beta 2 (FM-1_896), test build

FRIPP's factory programs play sample for sample as in 1.24 and 1.25 beta 1. The other engines change where asked: velocity, ENO's piano controls, RILEY's new voices.

* **INSTRUMENT, the same four knobs on every engine:** Voice, **Tone** (below 0 darker, down to about 700 Hz; above 0 brighter, up to +9.5 dB; after the instrument's own effects), **Transp.** (the same value as SCALES Transpose) and **Key Vel** (the fixed velocity of the FM-1's keys, 1–127, saved with each program; older programs take the old KEYS velocity). The engine is changed with ALGORITHM only. FRIPP keeps each program's own pickup drive (it was almost inaudible as a knob).
* **LOOP** (SEQ, after TAPE SPEED): Mode (FIXED: the loop is as long as TAPE Delay or the MIDI clock's beats; FREE: the second REC sets it), Decay (the loop fades while it plays, 0.5 dB a pass per step), Length and Feedback (TAPE Delay and FDBK, shown here too).
* **KEYS** (GLO): MIDI Vel (DYN: the MIDI keyboard's own dynamics; or a fixed velocity) and Curve (SOFT, LINEAR, HARD) for the MIDI keyboard. Hold time is gone: hold HOME for one second for HOLD.
* **Velocity is heard:** TOUCH Vel>Lvl reaches about 24 dB between the softest and the loudest note (it was about 7), Vel>Tone closes a low-pass on soft notes much more; 10 is still "as before". The factory programs of ENO, RILEY, RADIGUE and STOCKHAUSEN now start with velocity on, strongest on pianos, Rhodes, glass and bells (about 20–24 dB between velocity 40 and 127), lighter on pads, organs and drones. In FRIPP, TOUCH away from 10 acts after the pickup and the amp.
* **ENO's piano controls work:** NOTE FX Tone goes from a dark felt to bright, Hammer reaches further, Damper makes the release shorter or longer, Reson. above 4 opens the soundboard (up to about +7 dB of body).
* **HEAD 2** (the second playback head, with Reverse) on every engine, last in EDIT.
* **RILEY, four new voices** (INSTRUMENT K1, after the four organs): SOPRANO (the soprano saxophone of Poppy Nogood: Bright, Air, Growl, Vibrato), ROCKSICHORD (the electric harpsichord of A Rainbow in Curved Air: Bright, Decay, Buzz, Chorus), PULSE (the repeated C of In C on a mallet: Hard, Decay, Octave, Wood), TANPURA (a buzzing drone after Pran Nath: Jivari, Decay, Fifth, Shimmer).
* **EXT. SIGNAL Path TAPE ONLY:** the input goes to the tape and is not heard live, so a microphone does not feed back (you hear it a pass later, from the tape).
* **Editor:** the firmware button and the downloaded file names follow the build's version.
* Not in this build: playing a WAV from a USB SD card (next beta).

## 1.25 beta 1 (FM-1_895), test build

The sound is unchanged: every engine and preset plays sample for sample as in 1.24.

* **MIDI LEARN** (GLO, after MIDI): K1 on, then move a control on the MIDI keyboard (CC, key or pitch bend) and turn the FM-1 knob it should drive, on any page (ALGORITHM for the engine), in either order. 16 links, global, kept at power-off. A learnt key is a button (a choice steps on, a level jumps between its ends) and plays no note. K2 shows the links, K3 This one / All and OCT+ clears. A learnt control comes before the fixed CCs, CC IN and the receive channel.
* **M-VAVE SMK-25 profile** (the 8-pad SMK-25, "V2" on its label), MIDI LEARN K4: Auto (a Bluetooth controller with "SMK" in its name), SMK-25 (every input), Off. Knobs 1–4 the page's knobs, 5–8 INSTRUMENT level, PLATE Mix, TAPE Feedback, TAPE Send; pad bank A REC, PLAY/STOP, REVERSE, ERASE (held), HOLD, ARP, engine back and forward; pad bank B the pages TAPE, INSTRUMENT, PHRASING, PLATE, ENV, LFO, MATRIX, LEVELS; strips bend and vibrato, pedal hold; transport on the tape and the presets.
* **BLE MIDI page, clearer** (as in GRANA): Radio OFF / ON / AUTO (on at power-on); Device lists the remembered controller, those found, SCAN and FORGET, with a line saying what OCT+ does; the controller is remembered and reconnected by itself (and looked for by name after three failures); the screen shows the state, the name, why an attempt failed and the messages received. A small Bluetooth mark by the battery on every page, blue when connected.
* The reel pictures use 256 colours (44 KB of flash freed for the new code; at most one RGB565 step off).

## 1.24 (FM-1_894)

After the test build 1.24 beta 1. FRIPP's Sing and Hollow sound as before.

* **FRIPP has five voices** (INSTRUMENT K1): SING and HOLLOW as before, REVERSE (grows from silence, no pick at the start, a short bright pick and a fast close at the end, like a reversed tape), DRY (the picked string, little drive, no singing sustain) and BITE (short, brighter, with grit). GUITAR acts on all of them.
* **SEQ is the tape button:** a short press opens TAPE SPEED, then TAPE CHARACTER, TAPE CHARACTER 2, OFF-TAPE and ERASE HEAD (the pages that were on GLO); hold SEQ for half a second to reverse the tape. TAPE SPEED shows FWD or REV and the reminder. GLO keeps EXT. SIGNAL, MIDI, BLE MIDI and KEYS.
* **LEVELS** (HOME twice): the instrument (AMP Vol), the plate, EXT. SIGNAL's gain and the OFF-TAPE echo on one page.
* **ERASE ALL:** with the tape stopped, holding REC erases it and the tape stays stopped (PLAY goes dark: the looper is empty). With the tape moving, recording goes on, on the empty tape.

## 1.23 (FM-1_892)

Two test builds (1.23 beta 1–2) lead to this release. FRIPP sounds as before unless you use its new GUITAR page or the modulation wheel.

* **STOCKHAUSEN has five voices** (INSTRUMENT K1): FIELD as before, TAM-TAM (dense inharmonic partials, very long, scraped; after Mikrophonie I), BELLS (after Kontakte), STUDIE II (pure tone mixtures in steps of the 25th root of 5, one clean onset) and WOOD (free-bar partials, short; after Zyklus). TIMBRE and RING MOD act on all of them; saved programs stay on FIELD. The Wi-Fi receiver keeps listening in STOCKHAUSEN: the traffic plays the voices.
* **FRIPP GUITAR** (EDIT twice in FRIPP): Drift puts every note a little off pitch, a different amount each time (up to ±25 cents), so layered passes beat; Settle starts the note a little sharp and lets it settle; Bend sets the pitch bend range (FRIPP now follows pitch bend); Wheel sets how much vibrato the modulation wheel adds.
* **Modulation wheel** adds vibrato in every engine, also with the vibrato off.
* **TAPE CHARACTER 2** (GLO twice): LF Loss (each pass loses some bass), Head Bump (the playback head's low resonance), Hiss and Dropout. All at zero: the tape as before.
* **ERASE HEAD:** in ALL, holding REC erases the tape and recording goes on, on the empty tape. In RANGE the arm stays on until K2 turns it off.
* **FILTER:** Band-pass (BP and BP POST); Resonance narrows the band.
* **Engine levels:** ENO, RILEY, RADIGUE and STOCKHAUSEN raised (+9.9, +5.9, +3.3, +12.5 dB) with a soft knee above -2.7 dBFS; the factory programs P17–P64 get their own volume so that their peaks sit near FRIPP's. Your own programs in those engines play louder.
* **EDIT always starts on INSTRUMENT.** STOCKHAUSEN: INSTRUMENT, TIMBRE, RING MOD (its Drive and loop Mode are reachable again). GUITAR does not stay on screen when leaving FRIPP.
* **PLAY light:** dark while nothing is recorded.
* **Fixes to 1.22's matrix:** Timbre acts on the piano voices at the strike, and Color on STOCKHAUSEN, as the Wi-Fi routes did.

## 1.22 (FM-1_889)

Five test builds (1.22 beta 1–5) lead to this release. FRIPP sounds as before.

* **SAMPLED** (ENO, where the Rhodes was): plays the sample bank loaded from the editor, a Rhodes for instance. PIANO always keeps the firmware's piano; with no bank loaded SAMPLED plays it too. The FM Rhodes is gone; programs that used it play SAMPLED.
* **Editor, Samples:** each slot takes its sampled note from the file name (A2, C#3, Db4, 60…) and it can be changed; layout 6 notes × 2 velocities or 12 notes × 1. Read from FM-1 reads the recordings back; **Save bank…** and **Load bank…** keep the whole bank (recordings, notes, layout, file names) in a .mtsamples file.
* **TOUCH**, the second ENV page, in every engine: Velocity → tone, Velocity → level, Tremolo and its rate (1–10 Hz).
* **One place per modulation** (every engine but FRIPP): vibrato on LFO; tremolo on TOUCH; MOTION only where it is not a tremolo (body for the piano and SAMPLED, shimmer for the glass voices, chorus for the choir). **MATRIX** takes in LFO 2 and ROUTING: six slots, amounts -63..63, new targets Bend (±7 semitones), Arp density, Gate and Scale note, MATRIX LFO A up to 20 Hz. The LFO button: LFO, MATRIX, MATRIX LFO, SOURCE. Earlier programs move their LFO 2, Wi-Fi routes and MOTION tremolo into free MATRIX slots; no factory program loses one. FRIPP keeps LFO 2 and ROUTING.
* **PHRASING** (every engine but FRIPP): Bend sets the range of MIDI pitch bend (new, off to 12 semitones); Glide LEGATO slides only between joined notes, ALWAYS also from the last note.
* **Pedal** (NOTE FX K4, or CC 64) holds every ENO voice, like a sustain pedal.
* **EQ removed** (the factory programs all had it flat). **Phaser:** six stages, a sweep of about three octaves, more feedback.
* **No crackle from the fourth note:** above 90 % CPU the load governor fades the oldest voice in about 3 ms instead of cutting it, and a stolen voice fades under the new note. The audio code no longer uses the hardware divider for constant divisions (331 became 98 in the sample loop), with exactly the same sound.
* **PLAY's green LED:** green while the tape moves, yellow (green and red) when stopped. REC stays red.

## 1.21 (FM-1_883)

Three test builds (1.21 beta 1–3) lead to this release. FRIPP sounds as before.

* **EXT. SIGNAL: sound from the USB port** (GLO, after OFF-TAPE), into the instrument before the tape, so the looper, the effects and the modulations work on it. K1 Source: OFF, PHONE (the FM-1 reconnects as a USB audio output: a phone or computer plays into it, 44.1 kHz) or USB MIC (the FM-1 becomes a USB host for a class compliant microphone or recorder such as the Zoom H2n, 44.1/48 kHz, 16/24 bit, directly or behind one powered hub; the FM-1 does not power its port, and the editor and USB MIDI are away meanwhile). K2 Gain, K3 Path (FX and DIRECT are recorded; FX ONLY passes the POST effects and the plate, THRU is heard clean, neither is recorded), K4 Gate. The page shows what the port does and the input level. Source always starts OFF. The USB code comes from MARIO MIC LAB 0.3.0 and Felucca-BSP (MPL-2.0, see LICENSING.md).
* **SELECT follows the buttons:** clockwise HOME, SAVE, ARP, then FX, SEL, ENV, LFO, EDIT, GLO; anticlockwise the other way; within a button its pages in press order.
* **Rhodes rebuilt.** 1.20 made the octave partial seven times louder than the fundamental (it sounded an octave up, like an organ) and read every note at the softest touch. Now the fundamental leads; Pickup sets the bark, which grows with velocity, fades faster than the tone and thins out up the keyboard; Tine sets the bell partial and the hammer tick.
* **Choir rebuilt:** five vowels on Wave, a second voice a few cents flat, breath on Air. Glass Strike and Alloy, Bowed Glass Bow and Glass, and the ENO tone control all reach further.
* **MATRIX in every engine but FRIPP** (LFO, after LFO 2), with Timbre, Ensemble depth and rate, Off-Tape level and Arp rate as new targets; Pitch, Level and Color act on ENO, RILEY and STOCKHAUSEN voices too.
* **Wi-Fi as a note source:** ROUTING targets Gate (radio traffic plays notes) and Scale Note (up to an octave, quantized to the scale).
* **Lighter audio rendering:** constant calculations out of the sample loop, fewer divisions, silent piano resonances skipped; the load governor sheds the oldest voice above 90 %.
* **Display:** PLAY green, STOP yellow, REC and DUB red; the startup animation is a second shorter. To make room the instrument illustrations use 16 colours, dithered.
* **Editor:** POWER ON inside the display, texts brought up to date, piano samples and installation expect the new identity.

## 1.20 (FM-1_879)

Seven test builds (1.20 beta 1–7) lead to this release. FRIPP sounds as before.

* **Stability.** Turning on Wi-Fi starts the radio's Bluetooth side; its interrupts now stay off while Bluetooth is off. They could corrupt the stack and restart the FM-1 with a red screen. Global settings (wow, flutter, speed, keys…) are appended to flash instead of erasing a sector on every save: no more crackle, dimmed key lights or freezes while turning global controls.
* **CPU meter and load governor.** The MIDI page shows the version and the audio load. Above 85 % the oldest voice is released; above 95 % the ensemble pauses. Heavy patches click instead of freezing.
* **Crash report.** If the FM-1 ever faults, the report (registers, stack trail, page, engine, voice, Wi-Fi) stays on screen after the restart until a key is pressed.
* **ENO:** Bright Piano removed (programs that used it play the Piano); a new Rhodes (exponential tine decay, inharmonic attack, pickup bark that grows with velocity); three dark pads, ABYSS, NOCTURNE and UMBRA. Voice order on K1: Piano, Rhodes, Glass, Choir, Bowed Glass, Evening Glass, Dusk Choir, Tidal Haze, Abyss, Nocturne, Umbra.
* **RADIGUE modulation matrix** (LFO, after LFO 2): four routings from LFO A, LFO B (smooth random), Wi-Fi or note age to Beat, Color, Sub, Drift, Pitch, Level, Filter, Plate or Tape; MATRIX LFO sets both rates (0.005–2 Hz), Spread across the four voices and shape. Saved in programs.
* **PRE/POST.** ENSEMBLE Type: ensemble, chorus, phaser, flanger before or after the tape. FILTER Type: LP, HP or off, PRE or POST; EQ and filter move together. POST effects are heard but not recorded.
* **Engine changes keep the post-loop chain:** plate, tape delay, feedback and return, the second head, and ensemble, EQ and filter when set to POST.
* **OFF-TAPE** is now a global tape setting, in the GLO cycle after ERASE.
* **Factory bank across the engines:** P01–P16 FRIPP, P17–P32 ENO, P33–P40 RILEY, P41–P52 RADIGUE with the matrix, P53–P60 STOCKHAUSEN, P61–P64 studies. Programs you saved are unchanged.
* **Piano samples:** the FM-1 shows RECEIVING SAMPLES with progress and the result; keys and saves wait during the transfer, and the editor resends a piece whose answer is lost.
* **Display:** a Revox A77 style TAPE SPEED knob drawn on the panel; the version at start-up.

## 1.19 (FM-1_878)

The test builds ENO Studio Lab 5–7 lead to this release; the name is no longer used.

* **Four knobs on every page.** SCALES: Transpose, Tune. BLE MIDI: Keys Out, Thru (USB/TRS and Bluetooth forwarded both ways). OFF-TAPE: Tone, Pan, Time (20–180 ms). KEYS (was LIGHTS): Hold Key, Velocity, Hold time. HEAD 2: Level, Length, Reverse. ERASE: Depth, Soft. SPEED: Glide, Fine. TIMBRE: four controls for every voice. MOTION: Shape, Delay.
* **Engines** (FRIPP unchanged; every new control starts off, so existing programs sound as before). ENO Glass, Choir, Rhodes and Bowed Glass: Octave and Sympathetic. RILEY: Percussion (third harmonic and key click) and Leslie (slow chorale 1–4, fast tremolo 5–8). RADIGUE: Sub (an octave below) and Drift (the beating wanders). STOCKHAUSEN: a RING MOD page (EDIT from TIMBRE) with Ring, Ratio, Excite (strike, bow, scrape) and Drift.
* **LFO 2** (LFO, second press): 0.02–20 Hz, seven shapes, eleven targets, signed depth. It adds to the vibrato and to the Wi-Fi routes.
* **ENSEMBLE** (in the FX cycle after FILTER): string ensemble, chorus, phaser and flanger in stereo, before the tape. Wi-Fi and LFO 2 can move its rate and depth.
* **Keyboard HOLD** as in GRANA: a held note pressed again restarts (RESTART, default) or ends (RELEASE). The long press is set on KEYS (0.5–2.0 s, 1.0 s default).
* **Arpeggio** down to one step every 20 seconds (twelve slower rates below 3 Hz).
* **Piano samples** in the editor: twelve slots (six notes, soft and hard), each Factory, Sustain or your own audio file. Clear messages; another firmware's samples are erased only after confirmation. The earlier sustain bank keeps working.
* **Display:** new MIDI and KEYS icons drawn on the screen itself, and views for LFO 2, ENSEMBLE and RING MOD.
* Preset backups are staged in the tape memory while restoring (the loop is erased); backups from Lab 6 and Lab 7 are converted by the editor.

## Earlier test builds (ENO Studio Lab)

### Lab 7 (1.18-eno7, FM-1_877)

* **Display.** Roboto Condensed throughout. Labels are never squeezed: the status row places page, engine, preset and transport by measured width and moves to the small face when needed. The battery sits on a dark tab at the top right of the screen. FIELD RECEIVER has a moving-needle meter with ballistics and a bar for each Wi-Fi channel; the ARP view lights the playing step and lets it fade.
* **ARP FEEL** (ENO, RILEY, RADIGUE: press ARP a second time). Swing from straight (default) to 75 % on the first of each pair; Accent OFF, 3+3+2, 4 or 2; Human loosens timing and touch; Repeat plays each step up to four times. ENO no longer forces the swing of PHASE and ORBIT. FRIPP is unchanged.
* **Wi-Fi modulation.** ROUTING has two routes, each with a target and a signed amount. Targets: the engine's own timbre, Color, Level (down to silence), Pitch (up to a fifth), Filter (opens a low-pass even with FILTER off), Tape (wow and flutter), Plate (send and decay), Arp Rate (up to four times faster or slower) and Density (negative: rests; positive: repeats).
* ARP FEEL and both routes are stored with each program and in preset backups. Programs and backups from earlier versions load with the defaults; the editor pads older backup files.
* The startup artwork is stored with PackBits: 25 KB of flash freed, same picture.

### Lab 6 (1.18-eno6, FM-1_876)

* **Audio from RAM.** The per-sample audio path (voices, effects, tape, plate) and its tables now run from RAM, as in VIRGO. From the flash it shared the XIP cache with the piano recordings, and dense piano polyphony could overrun the audio deadline. At the extremes of the velocity range the piano decodes only the layer it plays. The sound is bit-identical to Lab 5 in FRIPP, ENO, RILEY and RADIGUE.
* **STOCKHAUSEN in fixed point.** The modal resonator used float arithmetic, which the FM-1 build performs in software (about 60 library calls per voice per sample), and four held notes overran the audio deadline, heard as crackle and distortion. It now uses Q30 integer rotations. Excitation is limited by the energy already in the body, so dense Wi-Fi traffic or a long Ring no longer drives the modes into the output stage. The old instantaneous compressor that intermodulated the modes is removed.
* **Keyboard HOLD.** Hold HOME for 1 second. The keys held at that moment and every note played afterwards keep sounding until HOME is held again for 1 second. A key still held at release keeps its note until lifted. Notes are latched by pitch, so octave changes are safe.
* **Arpeggio.** In ENO, RILEY and RADIGUE, adding or lifting a note no longer restarts the pattern. FRIPP is unchanged.

Install the firmware from the offline editor. ENO Piano and Bright play recorded hammer attacks in six registers and two velocity layers. The optional **Install ENO piano sustain bank** button extends those recordings from 1.78 to 4.44 seconds at their original key. Both versions support reverse, the sustain pedal and the existing envelope, soundboard and damper controls. The simulator loads the extended version automatically.

The extension occupies 279,316 bytes of the shared 276 KiB sample area. Installation runs separately after the firmware update. An existing GRANA or VIRGO bank is preserved and ENO uses the internal recordings. An interrupted transfer can be repeated. The complete bank is checked before playback.

Piano audio adapted from **Salamander Grand Piano v3** by Alexander Holm, CC BY 3.0. Source: https://github.com/sfzinstruments/SalamanderGrandPiano/tree/3382bf9496bba2486f5ab0de55a264d1dfc38404 . Twelve recordings were trimmed, mixed to mono, resampled to 16 kHz and block-encoded for the FM-1. The license is included in assets/eno/LICENSE in the source archive.

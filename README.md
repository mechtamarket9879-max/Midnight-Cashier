# Midnight Cashier · Case 117

**A two-player mystery by Nurali and Mansur**

**Zcash Build Weekend 2026 · Games & Entertainment · English · Windows x64**

Seventeen banks in Paris have been hacked. Nothing is missing. Someone knew a pickup code before the customer paid. Forensic investigator Klara Weiss and financial analyst Luca le Crois San have one night to find out how.

## Team

### Nurali · Game design, characters and scene direction

Nurali shaped the five-chapter story and gave the two investigators different ways to read a crime scene. Klara inspects physical clues with her flashlight. Luca works the terminals and checks the digital records. Nurali tested the first prototype and designed the three-second standoff in Chapter IV, where each player's decision changes what happens to their partner.

At the bakery door, Nurali wanted players to see what Klara saw and then catch her reaction. The street stays in view as an illustrated panel slides across two thirds of the screen. A second panel cuts to her eyes.

### Mansur · Mystery concept, story development and comedy

Mansur proposed the investigation at the heart of the game and helped shape the twist that changes how players read the earlier clues. He also suggested Ratatouille, the little mouse who appears on the server room screen and has remarkably little to say under questioning.

To catch one of Mansur's jokes, play as Luca and turn on the TV in the vault before picking up the receipt. Remember Klara's comment about the Zcash commercial. The joke comes back at dawn.

### Our visual direction

We chose pixel art for exploration and illustrated close-ups for conversations. That lets both players follow the action on one screen, then catch a change in expression when a witness says something suspicious.

![Klara and Luca at the vault](screenshots/bank.png)

## The case

We built this for pairs of players who enjoy solving mysteries together, including people who have never used Zcash. One player reads a payment request from security footage while the other checks the register. Together they discover what a bystander could learn from a public QR code before any money changed hands.

## Play together

Launch `MidnightCashier-EN.exe` on a 64-bit Windows PC. The game includes the art, fonts and audio engine. The executable is unsigned. You can play offline with two people sharing a keyboard. No installation, wallet or funds are required.

Use A/D or the arrow keys to select a chapter. Start with **I · Pickup Code** for the full story. Press Enter or E to start.

| Action | Klara · Gold | Luca · Teal |
|---|---|---|
| Move | WASD | Arrow keys |
| Interact or confirm | E | Enter |
| Browse evidence | A / D | Left / Right |
| Show the full line or advance dialogue | E | Enter |

Walk into the circle of your color and press your action key. Each player has a different task. White markers are optional scenes for Luca. Try the TV before taking the receipt. Hold a direction to run.

**F11** toggles full screen. **M** toggles sound. **Esc** or **F1** opens the pause menu. While paused, **R** returns to the main menu without saving and **Q** quits. Switching away from the game pauses it.

After a failed attempt, press Enter or E to retry from the checkpoint. Progress stays in memory until you quit or return to the menu. All five chapters are available from the start. Selecting a later chapter generates fresh evidence for that run.

## Five chapters

1. **Pickup Code.** Examine box 117 and retrieve the receipt. Match the last two digits and the shares of both recipients. Remove the exposed memo and verify the edited request.
2. **Freshly Baked.** Look for missing reflections in the oven doors. Review the bakery cameras to find a passage.
3. **Train Zero.** Tune the receiver to three frequencies and route the train. Each lever also flips the switch to its right.
4. **A Step Back.** Scan the marks with the prism. Rotate the rings, then hold both action keys. Remember the conversation in the vault.
5. **Till Six.** Klara jumps and slides. Luca checks calls and opens the gate. An old clue matters again at the control room.

![Evidence comparison](screenshots/find.png)
![The bakery entrance](screenshots/door.png)

## What Zcash contributes

The first chapter generates three local [ZIP 321](https://zips.z.cash/zip-0321) payment requests with two testnet addresses, one transparent and one Sapling. Each pair of amounts totals 0.10 TAZ. The second recipient's `memo.1` contains a fictional pickup code. The game encodes it with Base64url, builds a URI and generates a scannable QR code. It reads the displayed code and the first share from that same URI. Only one of nine possible frame and receipt pairs matches both clues. The arrangement varies between runs.

The player sees how data can leak before payment. A person who can see the request can decode the memo without a key. The game does not inspect blockchain transactions. Klara removes the memo, which produces a new QR code. Luca verifies that the remaining URI matches the original byte for byte. An old photograph still contains the code, so the characters also replace it and arrange to share the new one separately.

In the fifth chapter, evidence from the original request helps identify one of three archived orders. Matching those details is a story clue. It does not authenticate the author. The parser handles only the game's own test fixtures. Neither player enters personal data or secrets. There are no external payment links to import, network calls, wallet keys, signatures, telemetry or money transfers.

## Build and check

Tested with Zig 0.13.0 on Windows x64 using PowerShell. All required assets are included. From the project root, with Zig on PATH, run

```powershell
.\build.ps1 -Test -Preview
.\build\MidnightCashier.exe
```

To specify Zig explicitly, add `-Zig 'C:\zig\zig.exe'`. The build produces the English executable with its default build name. The distributed copy has the suffix `-EN` to distinguish it from the Russian release.

- `-Test` starts the compiled Windows executable in hidden-window check mode and runs 36 input-driven campaigns via `tests/play.c`. The suite covers all 27 story sequences across multiple runs, including optional scenes, failed attempts, restarts and alternate choices.
- `-Preview` exports reference frames to the build directory.
- `tests/localization.c` checks the English dialogue against the in-game font and available text width.

### Quick test for judges

1. Start Chapter I. Inspect box 117 as Klara and collect the receipt as Luca. The two evidence panels should open.
2. Confirm the initial pair with E and Enter. It should fail. Browse the frames and receipts until the last two digits and both shares match. Confirm again to open the request editor.
3. Press Enter before editing. The game should flag the exposed code. Press E to remove the memo. The QR should change while both addresses and amounts stay the same.
4. Press Enter to verify the result. The investigation should resume and the first key should appear.

### Reproduce the demo

To run the additional text checks and reproduce the recorded highlights, install Python with imageio-ffmpeg, Pillow and zxing-cpp, then run

```powershell
zig cc -target x86_64-windows-gnu -O2 -fno-fast-math '-Wl,--stack,8388608' tests/localization.c src/pack.S src/qrcodegen.c -o build/localization.exe
.\build\localization.exe
zig cc -target x86_64-windows-gnu -O2 -fno-fast-math '-Wl,--stack,8388608' tests/reel.c src/pack.S src/qrcodegen.c -o build/reel.exe
python record.py
```

The video is written to `build/MidnightCashier-Story.mp4`. The driver sends game inputs and omits sections of dialogue and travel for time. The recorder captures the game's synthesized audio, checks the length and scans the QR codes before and after the edit in the encoded video.

## Project map

- `src/game.c` runs the campaign. `src/windows.c` manages the window, input and sound output.
- `base.inc` contains the request fixtures, software renderer and synthesizer. `zip321.inc` draws the analysis workstations.
- `puzzles.inc` and `chase.inc` implement the challenges in chapters II–V.
- `dialogue.inc`, `stage.inc`, `world.inc`, `text.inc` and `screen.inc` contain the English script, stage layouts, cutscenes and interface.
- `art` contains the game assets. `src/pack.S` embeds them into the executable.

## Project limitations

The game supports local co-op on Windows x64. Both players can see all clues. There is no online multiplayer or persistent save file. The QR editor works only with the game's generated test requests. It cannot revoke a previously shared QR code.

## Development history and tools

**Before Build Weekend** we had a prototype with two-player movement, one interactive room and QR-to-receipt matching.

**During Build Weekend** we expanded the prototype into five chapters with a new cast and locations, request editing and verification, co-op puzzles, branching choices, a chase and a final archive challenge.

**AI assistance.** We used ChatGPT and Codex to generate substantial portions of the game code and tests, create artwork, and help with dialogue, English localization and documentation.

**Libraries and fonts.** The project uses Project Nayuki's QR Code generator (MIT), stb_image, stb_truetype, stb_image_write, IBM Plex Sans and Oswald (SIL OFL 1.1). License texts are included in NOTICE.txt, the source headers and art/fonts.

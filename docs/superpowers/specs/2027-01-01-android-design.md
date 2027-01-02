# The game on Android

**Status:** approved by the user on 2027-01-02, with the four recommendations below. Plan of step 1: `docs/superpowers/plans/2027-01-02-arm-processor.md`.

## What it is for

Play the whole game on an Android phone, from your own ISO: with your finger or with a pad, at full speed on a current phone. It is the first
port; what it forces us to separate (the way threads change, the processor, the size of the window) serves iOS, PS Vita and 3DS too.

It is right when: one goes from the menus to a finished race and the game is saved; the sound does not break up; the picture is the PC's;
leaving the app and coming back loses nothing.

Not in this first version: the store, mods, high-resolution textures, multiplayer.

## What is already there

- The game no longer needs recompiled code. So there is nothing to compile on the phone: the app carries only our code, and the first start
  checks the ISO and prepares the executable, about a second on the PC.
- SDL2 (window, sound, pads, touch) and Vulkan exist on Android. The renderer asks for little: Vulkan 1.1, one depth format, no compressed textures.
- The code with instructions of PC processors is in one file, and has a plain version already.

## What has to be done

| | Today | On Android |
|---|---|---|
| Changing from one game thread to another | `ucontext`, which Android does not have | about 20 lines of ARM assembly in `host/platform/turns.cpp`; the same piece for iOS, Vita and 3DS with theirs |
| The game's memory | at the same addresses as on the console | the same, if the phone gives them; if not, `GT_POINTER_BASE`, which exists and is tested, somewhat slower |
| Arithmetic | PC processors | ARM joins a product and a sum in one step, has unsigned `char` and turns "not a number" into another integer: three compiler options or helpers, or the cars would not drive the same |
| A blend with two colours (`dualSrcBlend`) | every PC card has it | not every phone does; the renderer already has an approximate way, which has to be looked at on such a phone |
| Preparing the executable | `pspdecrypt`, a program apart | the same, inside the app's package as a program of its own, as its licence asks |
| Choosing the ISO | a file window | the system's file chooser |
| Buttons | keyboard or pad | pad, or buttons drawn on the screen that can be moved |
| Leaving the app | does not happen | the game stops, gives the picture back, and takes it again on return |

## Decisions, with what I recommend

1. **How to build it.** (a) SDL2's own Android project plus our CMake: the least new code, and what is learnt by others applies. (b) An app in Kotlin with the game
   as a library: a nicer home screen, a second interface to maintain. (c) A page of our own over the system without SDL: no. **I recommend (a)**, with the
   home screen that the PC has.
2. **Oldest phone.** Android 10 and Vulkan 1.1 on 64-bit ARM. It takes in nearly every phone since 2019. Older ones are tried afterwards, if you have one to try.
3. **Steering.** By buttons and by tilting the phone, to be chosen in the settings; buttons by default.
4. **How it is given.** An `.apk` beside the PC's file in the GitHub releases. Nothing of the game inside, as on the PC.

## Order, each step with its check

1. **Arithmetic and threads on ARM, without a phone.** Cross-compile, run the unit tests and a whole route in an ARM emulator on the PC, and compare it with the PC's: the same calls,
   lists and saved game. It finds the faults of the processor before there is a screen to confuse them.
2. **The picture on a phone.** The app opens, asks for the ISO, and reaches the menus. Compared with the PC's pictures on both makes of graphics chip (Mali in the Pixel, Adreno in the
   Samsung).
3. **Playing.** Touch, tilt, pad, sound, leaving and returning, saving.
4. **Speed.** 20 minutes of Seoul on each phone: no picture over 33.4 ms, and the temperature does not slow it down. The same `speed_check.sh` as on the PC.
5. **The package**, tried by you before it is public.

Steps 1 and 2 need the Android compiler (NDK, about 2 GB, from Google, pinned in `tools/setup.sh`). From step 2 on you connect a phone by cable, with USB debugging on, or install what
I send you.

## What could go wrong

- **The graphics drivers of phones**, the most likely by far: that is why step 2 is on both makes.
- The thread change touches what every other piece stands on: step 1 compares whole routes, not only tests.
- Phones with memory pages of 16 KB (required by new versions of Android): the package is built for them from the first day.

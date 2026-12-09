HFX — HUSTLE N FLOW EFFECT
OFFICIAL RELEASE BUILD TARGET: VERSION 1.0.0
WINDOWS x64 ONLY / VST3 ONLY

WHAT THIS PACKAGE CONTAINS
This ZIP contains the HFX JUCE source project, Windows build scripts, installer
script, release documentation and GitHub Actions workflow. It does not contain
a precompiled VST3 binary or a ready-made Setup.exe. A Windows MSVC build is
required to produce the plugin binary before the installer can package it.

BUILD THE PLUGIN ON WINDOWS
1. Install Visual Studio 2022 Community.
2. In Visual Studio Installer, select "Desktop development with C++".
   Ensure MSVC v143, Windows 10/11 SDK and C++ CMake tools are selected.
3. Install CMake for Windows and Inno Setup 6.
4. Extract this ZIP.
5. Double-click BUILD_HFX_WINDOWS.bat. This downloads JUCE 8.0.6 and builds
   the HFX VST3 plugin. Internet access is required for the first build.
6. After the plugin build succeeds, double-click BUILD_HFX_INSTALLER.bat.
7. The installer target is:
   installer_output\HFX_Setup_1.0.0_x64.exe
8. Run the installer, restart your DAW and rescan VST3 plug-ins.
   In Ableton Live 11, open Preferences > Plug-Ins and rescan VST3.

GITHUB BUILD OPTION
The included .github/workflows/windows-vst3.yml workflow builds the VST3 and
installer on a Windows GitHub runner. Push the project to the main branch or
run the workflow manually from the repository's Actions tab. Download the
HFX-Setup-Windows-x64 artifact after a successful run; it contains the
HFX_Setup_1.0.0_x64.exe installer.

WHAT IS IMPLEMENTED
- Seven-tab interface; Drum Bus is shown only for supported percussive beat stems.
- Parametric EQ, compressor, saturation, Pan & Width, Limiter, Utility and Drum Bus.
- Beat/Vocal track modes and factory starting presets.
- Four-second RMS/peak/crest-factor Auto-Mix recommendations.
- Live spectrum display and stereo peak/RMS metering.
- APVTS host automation and session-state serialization.
- Original HFX dark/charcoal interface with orange accents. The 1.0.0 visual
  polish refines rendering only; component positions and dimensions are retained.

AUDIO ENGINE NOTES AND LIMITATIONS
This is the first public release candidate, not a certified mastering processor.
AutoMix is rule-based, not a trained AI model. Metering is dBFS peak/RMS, not
BS.1770 LUFS. The output limiter is not an oversampled true-peak lookahead
limiter. The EQ is not a full dynamic multi-band EQ. Always compare processed
and bypassed audio, gain-match, and keep backups.

HOST SUPPORT
Windows VST3 hosts are the target platform. Ableton Live 11 and Bitwig are
important validation targets for this release. Compatibility with any host
must be confirmed by testing; this source package alone does not certify it.
No AU, AAX, macOS, Linux or standalone build is included.

RELEASE CHECKLIST
Before public sale, confirm a successful Windows build and installer, install
and uninstall behaviour, DAW scanning, all module controls, factory presets,
AutoMix, per-instance preset memory, project save/reopen, and audio stability.
The source ZIP is not itself a compiled installer and has not been certified
by this documentation.

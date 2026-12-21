#include "PluginEditor.h"

namespace
{
    constexpr int panelModeCount = 9;
    const juce::StringArray vocalPresets = []
    {
        juce::StringArray a;
        const char* groups[4][10] = {
            {"Rap - Clean Punch", "Rap - Forward Lead", "Rap - Tight Modern", "Rap - Clear Articulation", "Rap - Low-Mid Control", "Rap - Bright Presence", "Rap - Smooth Top", "Rap - Dense Lead", "Rap - Natural Dynamic", "Rap - Studio Lead"},
            {"Melodic - Clean Lead", "Melodic - Smooth Tune", "Melodic - Bright Tune", "Melodic - Soft Presence", "Melodic - Tight Dynamics", "Melodic - Air Control", "Melodic - Warm Lead", "Melodic - Clear Hook", "Melodic - Balanced Lead", "Melodic - Modern Lead"},
            {"R&B - Silky Clean", "R&B - Warm Intimate", "R&B - Smooth Presence", "R&B - Breath Detail", "R&B - Rich Chest", "R&B - Soft Air", "R&B - Controlled Peaks", "R&B - Clean Studio", "R&B - Balanced Lead", "R&B - Polished Lead"},
            {"Pop - Radio Clean", "Pop - Clear Center", "Pop - Bright Presence", "Pop - Smooth Top", "Pop - Tight Lead", "Pop - Natural Body", "Pop - Clean Air", "Pop - Balanced Lead", "Pop - Dense Lead", "Pop - Modern Studio"}
        };
        for (const auto& group : groups) for (auto* name : group) a.add(name);
        return a;
    }();
    const juce::StringArray beatPresets = []
    {
        juce::StringArray a;
        const char* groups[8][10] = {
            {"Kick - Deep Trap", "Kick - Punch Attack", "Kick - Tight Short", "Kick - Warm Round", "Kick - Sub Focus", "Kick - Modern Knock", "Kick - Dry Studio", "Kick - Heavy Impact", "Kick - Clean Transient", "Kick - Balanced"},
            {"Snare - Clean Crack", "Snare - Tight Pop", "Snare - Body Punch", "Snare - Dark Punch", "Snare - Bright Snap", "Snare - Trap Rim", "Snare - Dry Knock", "Snare - Modern Snap", "Snare - Clean Studio", "Snare - Balanced"},
            {"Perc - Clean Groove", "Perc - Bright Tick", "Perc - Warm Hand", "Perc - Tight Transient", "Perc - Organic", "Perc - Afro Groove", "Perc - Dark Texture", "Perc - Punch Layer", "Perc - Clean Detail", "Perc - Balanced"},
            {"Closed Hat - Crisp Trap", "Closed Hat - Smooth Top", "Closed Hat - Tight Dry", "Closed Hat - Bright Roll", "Closed Hat - Dark Control", "Closed Hat - Soft Tick", "Closed Hat - Modern Drill", "Closed Hat - Clean Detail", "Closed Hat - Balanced", "Closed Hat - Studio"},
            {"Open Hat - Bright Air", "Open Hat - Smooth", "Open Hat - Wide Lift", "Open Hat - Tight", "Open Hat - Dark Control", "Open Hat - Clean Tail", "Open Hat - Modern Trap", "Open Hat - Soft Air", "Open Hat - Crisp", "Open Hat - Balanced"},
            {"EFX - Riser Clean", "EFX - Riser Bright", "EFX - Uplifter Tight", "EFX - Downlifter", "EFX - Impact Punch", "EFX - Sweep Wide", "EFX - Transition Clean", "EFX - Reverse FX", "EFX - Noise Sweep", "EFX - Filler Control"},
            {"808 - Clean Sub", "808 - Tight Mono", "808 - Deep Round", "808 - Controlled Harmonics", "808 - Punch Bass", "808 - Dark Heavy", "808 - Smooth Sustain", "808 - Clean Drill", "808 - Balanced Low End", "808 - Studio Sub"},
            {"Melody - Clean Keys", "Melody - Piano Clear", "Melody - Synth Smooth", "Melody - Pluck Detail", "Melody - Pad Control", "Melody - Bell Bright", "Melody - Guitar Clean", "Melody - Wide Synth", "Melody - Warm Keys", "Melody - Balanced Music"}
        };
        for (const auto& group : groups) for (auto* name : group) a.add(name);
        return a;
    }();

    // Pro Mode has its own preset identities. Each slot maps to a dedicated
    // multi-module processing profile rather than reusing Normal Mode presets.
    const juce::StringArray proVocalPresets = []
    {
        juce::StringArray a;
        const char* groups[2][10] = {
            {"Pro Rap - Forward Punch", "Pro Rap - Clean Articulation", "Pro Rap - Dense Control", "Pro Rap - Natural Dynamic", "Pro Rap - Bright Presence", "Pro Rap - Smooth Top", "Pro Rap - Tight Modern", "Pro Rap - Warm Body", "Pro Rap - Aggressive Lead", "Pro Rap - Balanced Studio"},
            {"Pro Layer - Soft Support", "Pro Layer - Wide Air", "Pro Layer - Tight Double", "Pro Layer - Warm Stack", "Pro Layer - Bright Detail", "Pro Layer - Dense Harmony", "Pro Layer - Smooth Blend", "Pro Layer - Clean Separation", "Pro Layer - Forward Layer", "Pro Layer - Balanced Stack"}
        };
        for (const auto& group : groups) for (auto* name : group) a.add(name);
        return a;
    }();
    const juce::StringArray proBeatPresets = []
    {
        juce::StringArray a;
        const char* groups[10][10] = {
            {"Pro Kick - Sub Foundation", "Pro Kick - Punch Transient", "Pro Kick - Tight Low End", "Pro Kick - Round Weight", "Pro Kick - Hard Attack", "Pro Kick - Clean Impact", "Pro Kick - Deep Controlled", "Pro Kick - Dry Knock", "Pro Kick - Dense Club", "Pro Kick - Balanced"},
            {"Pro Snare - Crack Forward", "Pro Snare - Body Control", "Pro Snare - Tight Snap", "Pro Snare - Warm Knock", "Pro Snare - Bright Cut", "Pro Snare - Dense Pop", "Pro Snare - Dry Studio", "Pro Snare - Wide Layer", "Pro Snare - Smooth Edge", "Pro Snare - Balanced"},
            {"Pro Perc - Transient Detail", "Pro Perc - Groove Pocket", "Pro Perc - Warm Organic", "Pro Perc - Bright Tick", "Pro Perc - Tight Control", "Pro Perc - Wide Texture", "Pro Perc - Dark Pocket", "Pro Perc - Punch Layer", "Pro Perc - Clean Space", "Pro Perc - Balanced"},
            {"Pro Closed Hat - Crisp Detail", "Pro Closed Hat - Smooth Top", "Pro Closed Hat - Tight Roll", "Pro Closed Hat - Bright Energy", "Pro Closed Hat - Dark Control", "Pro Closed Hat - Soft Tick", "Pro Closed Hat - Sharp Drill", "Pro Closed Hat - Air Detail", "Pro Closed Hat - Dry Center", "Pro Closed Hat - Balanced"},
            {"Pro Open Hat - Air Lift", "Pro Open Hat - Smooth Tail", "Pro Open Hat - Wide Shine", "Pro Open Hat - Tight Decay", "Pro Open Hat - Dark Control", "Pro Open Hat - Soft Air", "Pro Open Hat - Bright Trap", "Pro Open Hat - Clean Space", "Pro Open Hat - Crisp Edge", "Pro Open Hat - Balanced"},
            {"Pro EFX - Wide Atmosphere", "Pro EFX - Clean Sweep", "Pro EFX - Bright Rise", "Pro EFX - Tight Impact", "Pro EFX - Dark Transition", "Pro EFX - Huge Motion", "Pro EFX - Focused FX", "Pro EFX - Smooth Reverse", "Pro EFX - Crisp Noise", "Pro EFX - Balanced"},
            {"Pro 808 - Sub Control", "Pro 808 - Harmonic Cut", "Pro 808 - Punch Bass", "Pro 808 - Smooth Sustain", "Pro 808 - Aggressive Growl", "Pro 808 - Clean Mono", "Pro 808 - Deep Weight", "Pro 808 - Tight Drill", "Pro 808 - Dense Translation", "Pro 808 - Balanced"},
            {"Pro Melody - Clear Foundation", "Pro Melody - Wide Atmosphere", "Pro Melody - Pluck Definition", "Pro Melody - Warm Keys", "Pro Melody - Bright Lead", "Pro Melody - Dark Space", "Pro Melody - Forward Hook", "Pro Melody - Soft Pad", "Pro Melody - Stereo Detail", "Pro Melody - Balanced"},
            {"Pro Melody L2 - Soft Support", "Pro Melody L2 - Wide Air", "Pro Melody L2 - Tight Layer", "Pro Melody L2 - Warm Keys", "Pro Melody L2 - Bright Detail", "Pro Melody L2 - Smooth Pad", "Pro Melody L2 - Clean Space", "Pro Melody L2 - Stereo Blend", "Pro Melody L2 - Forward Texture", "Pro Melody L2 - Balanced"},
            {"Pro Melody L3 - Deep Atmosphere", "Pro Melody L3 - Wide Texture", "Pro Melody L3 - Soft Layer", "Pro Melody L3 - Warm Bed", "Pro Melody L3 - Bright Accent", "Pro Melody L3 - Dark Support", "Pro Melody L3 - Clear Motion", "Pro Melody L3 - Smooth Space", "Pro Melody L3 - Stereo Detail", "Pro Melody L3 - Balanced"}
        };
        for (const auto& group : groups) for (auto* name : group) a.add(name);
        return a;
    }();
}

void HFXSpectrumView::mouseDown(const juce::MouseEvent& e)
{
    if (displayMode != 0) return;
    const auto r = getLocalBounds().toFloat();
    float best = 1.0e9f;
    draggedBand = -1;
    for (int band = 0; band < 5; ++band)
    {
        const float bandFrequency = eqModule >= 0
            ? processor.proEqBandFrequency(eqModule, band) : processor.eqBandFrequency(band);
        const float bandGain = eqModule >= 0
            ? processor.proEqBandGain(eqModule, band) : processor.eqBandGain(band);
        const float t = std::log(bandFrequency / 20.0f) / std::log(20000.0f / 20.0f);
        const float x = r.getX() + t * r.getWidth();
        const float y = r.getCentreY() - bandGain * (r.getHeight() / 40.0f);
        const float d = e.position.getDistanceFrom({ x, y });
        if (d < best && d < 28.0f) { best = d; draggedBand = band; }
    }
    if (draggedBand >= 0)
    {
        if (onBandSelected) onBandSelected(draggedBand);
        updateEqFromPoint(e.position);
    }
}

void HFXSpectrumView::mouseDrag(const juce::MouseEvent& e)
{
    if (displayMode == 0 && draggedBand >= 0) updateEqFromPoint(e.position);
}

void HFXSpectrumView::updateEqFromPoint(juce::Point<float> point)
{
    const auto r = getLocalBounds().toFloat();
    const float t = juce::jlimit(0.0f, 1.0f, (point.x - r.getX()) / juce::jmax(1.0f, r.getWidth()));
    const float hz = 20.0f * std::pow(20000.0f / 20.0f, t);
    const float gain = juce::jlimit(-18.0f, 18.0f, (r.getCentreY() - point.y) * 40.0f / r.getHeight());
    if (eqModule >= 0)
        processor.setProEqBandFromGraph(eqModule, draggedBand, hz, gain);
    else
        processor.setEqBandFromGraph(draggedBand, hz, gain);
    repaint();
}

void HFXSpectrumView::paint(juce::Graphics& g)
{
    auto r = getLocalBounds().toFloat();
    g.setColour(HFXColours::panel2);
    g.fillRoundedRectangle(r, 8.0f);
    g.setColour(HFXColours::grid);
    for (int i = 1; i < 6; ++i)
        g.drawHorizontalLine((int)(r.getY() + r.getHeight() * i / 6.0f), r.getX(), r.getRight());
    for (int i = 1; i < 10; ++i)
        g.drawVerticalLine((int)(r.getX() + r.getWidth() * i / 10.0f), r.getY(), r.getBottom());

    if (displayMode == 0)
    {
        g.setColour(HFXColours::muted.withAlpha(0.78f));
        g.setFont(10.0f);
        const char* freqLabels[] { "20", "50", "100", "500", "1k", "5k", "10k", "20k" };
        const float freqValues[] { 20.0f, 50.0f, 100.0f, 500.0f, 1000.0f, 5000.0f, 10000.0f, 20000.0f };
        for (int i = 0; i < 8; ++i)
        {
            const float t = std::log(freqValues[i] / 20.0f) / std::log(20000.0f / 20.0f);
            const float x = r.getX() + r.getWidth() * t;
            g.drawText(freqLabels[i], (int)x - 18, (int)r.getBottom() - 16, 36, 12, juce::Justification::centred);
        }
        g.drawText("+18", 4, (int)r.getY() + 2, 28, 12, juce::Justification::left);
        g.drawText("0", 4, (int)r.getCentreY() - 6, 28, 12, juce::Justification::left);
        g.drawText("-18", 4, (int)r.getBottom() - 18, 28, 12, juce::Justification::left);
    }

    // Each processor gets its own visual language rather than reusing one spectrum graphic.
    if (displayMode == 0) // EQ: live spectrum + response curve
    {
        juce::Path spectrum, fill;
        constexpr int bins = 160;
        for (int i = 0; i < bins; ++i)
        {
            const float t = (float)i / (float)(bins - 1);
            const float hz = 20.0f * std::pow(20000.0f / 20.0f, t);
            const float v = processor.spectrumAtFrequency(hz);
            const float x = r.getX() + r.getWidth() * (float)i / (float)(bins - 1);
            const float y = r.getBottom() - v * r.getHeight() * 0.88f;
            if (i == 0) { spectrum.startNewSubPath(x, y); fill.startNewSubPath(x, r.getBottom()); fill.lineTo(x, y); }
            else { spectrum.lineTo(x, y); fill.lineTo(x, y); }
        }
        fill.lineTo(r.getRight(), r.getBottom()); fill.closeSubPath();
        g.setColour(HFXColours::orange.withAlpha(0.13f)); g.fillPath(fill);
        g.setColour(HFXColours::white.withAlpha(0.88f));
        g.strokePath(spectrum, juce::PathStrokeType(1.4f));
        juce::Path response;
        constexpr float minHz = 20.0f, maxHz = 20000.0f;
        for (int i = 0; i < 240; ++i)
        {
            const float t = (float)i / 239.0f;
            const float hz = minHz * std::pow(maxHz / minHz, t);
            const float db = eqModule >= 0
                ? processor.proEqResponseDbAt(eqModule, hz) : processor.eqResponseDbAt(hz);
            const float x = r.getX() + t * r.getWidth();
            const float y = r.getCentreY() - juce::jlimit(-18.0f, 18.0f, db) * (r.getHeight() / 40.0f);
            if (i == 0) response.startNewSubPath(x, y); else response.lineTo(x, y);
        }
        g.setColour(HFXColours::orange.withAlpha(0.95f));
        g.strokePath(response, juce::PathStrokeType(2.2f));
        for (int band = 0; band < 5; ++band)
        {
            const float bandHz = eqModule >= 0 ? processor.proEqBandFrequency(eqModule, band)
                                               : processor.eqBandFrequency(band);
            const float bandDb = eqModule >= 0 ? processor.proEqBandGain(eqModule, band)
                                               : processor.eqBandGain(band);
            const float t = std::log(bandHz / minHz) / std::log(maxHz / minHz);
            const float x = r.getX() + t * r.getWidth();
            const float y = r.getCentreY() - bandDb * (r.getHeight() / 40.0f);
            const bool selected = band == draggedBand;
            g.setColour(HFXColours::orange.withAlpha(selected ? 0.35f : 0.22f));
            g.fillEllipse(x - (selected ? 12.0f : 9.0f), y - (selected ? 12.0f : 9.0f),
                          selected ? 24.0f : 18.0f, selected ? 24.0f : 18.0f);
            g.setColour(HFXColours::orange); g.fillEllipse(x - 4.0f, y - 4.0f, 8.0f, 8.0f);
        }
    }
    else if (displayMode == 1) // Compressor: input/output transfer curve
    {
        const auto c = r.getCentre();
        juce::Path diagonal; diagonal.startNewSubPath(r.getX() + 16, r.getBottom() - 16); diagonal.lineTo(r.getRight() - 16, r.getY() + 16);
        g.setColour(HFXColours::muted.withAlpha(0.65f)); g.strokePath(diagonal, juce::PathStrokeType(1.2f));
        const float threshold = processor.compressorThresholdDb();
        const float ratio = juce::jmax(1.0f, processor.compressorRatio());
        juce::Path transfer;
        for (int i = 0; i <= 120; ++i)
        {
            const float inputDb = -60.0f + 60.0f * (float)i / 120.0f;
            const float over = inputDb - threshold;
            float outputDb = inputDb;
            if (over > 3.0f) outputDb = threshold + over / ratio;
            else if (over > -3.0f)
            {
                const float compressedOver = over + (1.0f / ratio - 1.0f) * (over + 3.0f) * (over + 3.0f) / 12.0f;
                outputDb = threshold + compressedOver;
            }
            const float x = r.getX() + (inputDb + 60.0f) / 60.0f * r.getWidth();
            const float y = r.getBottom() - ((juce::jlimit(-60.0f, 0.0f, outputDb) + 60.0f) / 60.0f) * r.getHeight();
            if (i == 0) transfer.startNewSubPath(x, y); else transfer.lineTo(x, y);
        }
        g.setColour(HFXColours::orange.withAlpha(0.9f));
        g.strokePath(transfer, juce::PathStrokeType(2.0f));
        const float thresholdNorm = juce::jlimit(0.0f, 1.0f, (threshold + 60.0f) / 60.0f);
        const float thresholdY = r.getBottom() - thresholdNorm * r.getHeight();
        g.setColour(HFXColours::orange.withAlpha(0.8f));
        g.drawHorizontalLine((int)thresholdY, r.getX() + 8.0f, r.getRight() - 8.0f);
        juce::Path liveWave;
        for (int i = 0; i < 256; ++i)
        {
            const float x = r.getX() + r.getWidth() * (float)i / 255.0f;
            const float sample = juce::jlimit(-1.0f, 1.0f, processor.waveformAt(i));
            const float y = r.getCentreY() - sample * r.getHeight() * 0.43f;
            if (i == 0) liveWave.startNewSubPath(x, y); else liveWave.lineTo(x, y);
        }
        g.setColour(HFXColours::white.withAlpha(0.92f));
        g.strokePath(liveWave, juce::PathStrokeType(1.5f));
        g.setColour(HFXColours::orange); g.setFont(12.0f);
        g.drawText("LIVE INPUT  |  THRESHOLD " + juce::String(threshold, 1) + " dB  |  RATIO " + juce::String(processor.compressorRatio(), 1) + ":1  |  GR " + juce::String(processor.compressorGainReductionDb(), 1) + " dB", r.toNearestInt().reduced(12, 8), juce::Justification::topLeft);
    }
    else if (displayMode == 2) // Saturator: transfer curve
    {
        juce::Path curve;
        const float mid = r.getCentreY();
        for (int i = 0; i <= 120; ++i)
        {
            const float xNorm = (float)i / 120.0f * 2.0f - 1.0f;
            const float yNorm = processor.saturationTransfer(xNorm);
            const float x = r.getCentreX() + xNorm * r.getWidth() * 0.46f;
            const float y = mid - yNorm * r.getHeight() * 0.43f;
            if (i == 0) curve.startNewSubPath(x, y); else curve.lineTo(x, y);
        }
        g.setColour(HFXColours::orange.withAlpha(0.2f)); g.strokePath(curve, juce::PathStrokeType(9.0f));
        g.setColour(HFXColours::orange); g.strokePath(curve, juce::PathStrokeType(2.5f));
        g.setColour(HFXColours::muted); g.drawText("SOFT CLIP / HARMONIC TRANSFER", r.toNearestInt().reduced(12, 8), juce::Justification::topLeft);
    }
    else if (displayMode == 3) // Polar stereo placement display
    {
        // Polar display: left/right occupy the lower arc; centre/mono is at the top.
        // The radius is derived from the measured Mid/Side sample magnitude.
        const float radius = juce::jmin(r.getWidth() * 0.43f, r.getHeight() * 0.78f);
        const float cx = r.getCentreX();
        const float baseY = r.getBottom() - 18.0f;
        const float pi = juce::MathConstants<float>::pi;

        g.setColour(HFXColours::muted);
        g.drawText(processor.isMonoInput()
                       ? "MONO INPUT  |  CENTERED SIGNAL ANALYSIS"
                       : "STEREO FIELD  |  POST-PROCESS L/R ENERGY",
                   r.toNearestInt().withHeight(18).reduced(8, 0), juce::Justification::centredTop);

        // Semi-circular polar grid.
        g.setColour(HFXColours::grid);
        for (float fraction : { 0.25f, 0.50f, 0.75f, 1.0f })
        {
            const float rr = radius * fraction;
            juce::Path arc;
            arc.addCentredArc(cx, baseY, rr, rr, 0.0f, pi, 2.0f * pi, true);
            g.strokePath(arc, juce::PathStrokeType(1.0f));
        }

        // Radial guides from the centre/top toward the left and right edges.
        for (int degrees : { 0, 30, 60, 90, 120, 150, 180 })
        {
            const float a = juce::degreesToRadians((float)degrees);
            const float x = cx + std::cos(a) * radius;
            const float y = baseY - std::sin(a) * radius;
            g.drawLine(cx, baseY, x, y, 0.8f);
        }

        g.setColour(HFXColours::muted);
        g.drawText("L", (int)(cx - radius - 16.0f), (int)(baseY - 3.0f), 18, 16,
                   juce::Justification::centredLeft);
        g.drawText("R", (int)(cx + radius - 2.0f), (int)(baseY - 3.0f), 18, 16,
                   juce::Justification::centredRight);

        // Frequency-dependent polar trace. Each FFT bin is assigned to its measured L/R position.
        juce::Path polarTrace, polarFill;
        bool traceStarted = false;
        for (int bin = 0; bin <= 180; ++bin)
        {
            const float level = processor.polarLevelAt(bin);
            const float angle = juce::MathConstants<float>::pi * (1.0f - (float)bin / 180.0f);
            const float x = cx + std::cos(angle) * level * radius;
            const float y = baseY - std::sin(angle) * level * radius;
            if (!traceStarted)
            {
                polarTrace.startNewSubPath(x, y);
                polarFill.startNewSubPath(cx, baseY);
                polarFill.lineTo(x, y);
                traceStarted = true;
            }
            else { polarTrace.lineTo(x, y); polarFill.lineTo(x, y); }
        }
        if (traceStarted)
        {
            polarFill.lineTo(cx, baseY);
            polarFill.closeSubPath();
            g.setColour(HFXColours::orange.withAlpha(0.16f)); g.fillPath(polarFill);
            g.setColour(HFXColours::orange.withAlpha(0.30f));
            g.strokePath(polarTrace, juce::PathStrokeType(5.0f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
            g.setColour(HFXColours::orange);
            g.strokePath(polarTrace, juce::PathStrokeType(1.8f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
        }

        const float corr = processor.stereoCorrelation();
        g.setColour(HFXColours::muted);
        g.drawText(processor.isMonoInput() ? "MONO  |  WIDTH UNAVAILABLE IN MONO BUS" : "CORRELATION " + juce::String(corr, 2),
                   r.toNearestInt().reduced(10, 22).withHeight(16),
                   juce::Justification::topRight);
    }
    else if (displayMode == 7) // De-Esser: live spectrum with selected detection frequency
    {
        juce::Path trace;
        constexpr int bins = 180;
        for (int i = 0; i < bins; ++i)
        {
            const float t = (float)i / (float)(bins - 1);
            const float hz = 20.0f * std::pow(20000.0f / 20.0f, t);
            const float level = processor.spectrumAtFrequency(hz);
            const float x = r.getX() + t * r.getWidth();
            const float y = r.getBottom() - juce::jlimit(0.0f, 1.0f, level) * r.getHeight() * 0.88f;
            if (i == 0) trace.startNewSubPath(x, y); else trace.lineTo(x, y);
        }
        g.setColour(HFXColours::white.withAlpha(0.9f));
        g.strokePath(trace, juce::PathStrokeType(1.6f));
        const float freq = juce::jlimit(20.0f, 20000.0f, processor.deEsserFrequencyHz());
        const float t = std::log(freq / 20.0f) / std::log(20000.0f / 20.0f);
        const float x = r.getX() + t * r.getWidth();
        g.setColour(HFXColours::orange.withAlpha(0.18f));
        g.fillEllipse(x - 20.0f, r.getY() + 8.0f, 40.0f, r.getHeight() - 30.0f);
        g.setColour(HFXColours::orange);
        g.drawVerticalLine((int)x, r.getY() + 8.0f, r.getBottom() - 20.0f);

        // Keep the graph focused on the live spectrum and selected detection band.
        // Threshold and Range are DSP controls, not decorative graph geometry.
        const float rangeDb = juce::jlimit(0.0f, 24.0f, processor.deEsserRangeDb());
        g.setFont(12.0f);
        g.drawText("TARGET " + juce::String((int)freq) + " Hz  |  THRESHOLD "
            + juce::String(processor.deEsserThresholdDb(), 1) + " dB  |  RANGE "
            + juce::String(rangeDb, 1) + " dB MAX REDUCTION",
            r.toNearestInt().reduced(12, 8), juce::Justification::topLeft);
    }
    else // Limiter: peak history and ceiling line
    {
        juce::Path trace;
        for (int i = 0; i < 256; ++i)
        {
            const float x = r.getX() + 10.0f + (r.getWidth() - 20.0f) * (float)i / 255.0f;
            const float sample = juce::jlimit(-1.0f, 1.0f, processor.waveformAt(i));
            const float y = r.getCentreY() - sample * (r.getHeight() - 24.0f) * 0.48f;
            if (i == 0) trace.startNewSubPath(x, y); else trace.lineTo(x, y);
        }
        g.setColour(HFXColours::white); g.strokePath(trace, juce::PathStrokeType(1.5f));
        const float ceiling = juce::Decibels::decibelsToGain(processor.limiterCeilingDb());
        const float ceilingY = r.getCentreY() - ceiling * (r.getHeight() - 24.0f) * 0.48f;
        g.setColour(HFXColours::orange); g.drawHorizontalLine((int)ceilingY, r.getX() + 8, r.getRight() - 8);
        g.setColour(HFXColours::orange); g.drawText("LIVE OUTPUT  |  CEILING " + juce::String(processor.limiterCeilingDb(), 1) + " dB  |  GR " + juce::String(processor.limiterGainReductionDb(), 1) + " dB", r.toNearestInt().reduced(12, 8), juce::Justification::topLeft);
    }

}


void HFXAutoMixOverlay::paint(juce::Graphics& g)
{
    g.setColour(juce::Colours::black.withAlpha(0.84f));
    g.fillRect(getLocalBounds());
    const float panelW = juce::jmin(460.0f, (float)getWidth() - 36.0f);
    const float panelH = 350.0f;
    const auto panel = juce::Rectangle<float>((getWidth() - panelW) * 0.5f,
                                               (getHeight() - panelH) * 0.5f, panelW, panelH);
    g.setColour(HFXColours::panel); g.fillRoundedRectangle(panel, 18.0f);
    g.setColour(HFXColours::orange); g.drawRoundedRectangle(panel, 18.0f, 2.0f);
    const float cx = panel.getCentreX(), cy = panel.getY() + 160.0f, radius = 72.0f;
    const float progress = juce::jlimit(0.0f, 1.0f, processor.autoMixProgress());
    g.setColour(HFXColours::grid);
    g.drawEllipse(cx-radius, cy-radius, radius*2.0f, radius*2.0f, 6.0f);
    juce::Path arc;
    arc.addCentredArc(cx, cy, radius+13.0f, radius+13.0f, 0.0f,
        -juce::MathConstants<float>::halfPi,
        -juce::MathConstants<float>::halfPi + juce::MathConstants<float>::twoPi*progress, true);
    g.setColour(HFXColours::orange);
    g.strokePath(arc, juce::PathStrokeType(5.0f));
    for (int i=0; i<64; ++i)
    {
        const float angle = juce::MathConstants<float>::twoPi*(float)i/64.0f
                          - juce::MathConstants<float>::halfPi;
        const int bin = juce::jlimit(1,1800,(int)std::round(std::pow(2.0f,(float)i/63.0f*10.8f)));
        const float level = juce::jlimit(0.0f,1.0f,processor.spectrumAt(bin));
        const float bar = 5.0f + level*23.0f;
        const juce::Point<float> a(cx+std::cos(angle)*(radius+22.0f), cy+std::sin(angle)*(radius+22.0f));
        const juce::Point<float> b(cx+std::cos(angle)*(radius+22.0f+bar), cy+std::sin(angle)*(radius+22.0f+bar));
        g.setColour(HFXColours::orange.withAlpha(0.35f+0.65f*level));
        g.drawLine({a,b}, (i%4==0)?3.0f:1.5f);
    }
    g.setColour(HFXColours::white); g.setFont(juce::Font(23.0f,juce::Font::bold));
    g.drawText("HFX AUTO-MIX",panel.withY(panel.getY()+22.0f).withHeight(30.0f),juce::Justification::centred);
    g.setColour(HFXColours::muted); g.setFont(11.0f);
    const juce::String message = progress>0.001f
        ? "ANALYZING TRACK  /  "+juce::String((int)std::round(progress*100.0f))+"%"
        : "PLAY YOUR TRACK IN THE DAW";
    g.drawText(message,panel.withY(panel.getBottom()-55.0f).withHeight(20.0f),juce::Justification::centred);
    g.setColour(HFXColours::orange);
    g.drawText("HFX GUIDELINE ANALYSIS",panel.withY(panel.getBottom()-30.0f).withHeight(16.0f),juce::Justification::centred);
}

HFXAudioProcessorEditor::HFXAudioProcessorEditor(HFXAudioProcessor& p)
    : AudioProcessorEditor(&p), processor(p), spectrumView(p), autoMixOverlay(p)
{
    setLookAndFeel(&laf);
    setSize(1120, 800);
    logo.setText("HFX", juce::dontSendNotification);
    logo.setFont(juce::Font(42.0f, juce::Font::bold));
    logo.setColour(juce::Label::textColourId, HFXColours::orange);
    addAndMakeVisible(logo);
    logo.setVisible(false); // logo is rendered with the multi-pass glow in paint()

    trackMode.addItem("VOCAL", 1);
    trackMode.addItem("BEAT", 2);
    trackMode.addItem("VOCAL PRO", 3);
    trackMode.addItem("BEAT PRO", 4);
    if (auto* modeValue = processor.state().getRawParameterValue("trackMode"))
        trackMode.setSelectedId((int) std::round(modeValue->load()) + 1, juce::dontSendNotification);
    else
        trackMode.setSelectedId(1, juce::dontSendNotification);
    addAndMakeVisible(trackMode);
    // Track mode is updated explicitly in the callback below. This avoids
    // the APVTS ComboBoxAttachment fighting the role/preset refresh sequence.
    modeAttachment.reset();

    addAndMakeVisible(stemRole);
    stemRole.onChange = [this]
    {
        // Role selection changes routing/UI only. Never replay a full role
        // snapshot into live parameters while the audio thread is processing.
        const int selectedRole = stemRole.getSelectedId();
        const bool beat = trackMode.getSelectedId() == 2 || trackMode.getSelectedId() == 4;
        processor.setSelectedUiRole(beat, selectedRole);
        const int dspRole = selectedRole >= 8 ? 8 : selectedRole;
        if (auto* roleParam = processor.state().getParameter("stemRole"))
            roleParam->setValueNotifyingHost(roleParam->convertTo0to1((float)(dspRole - 1)));
        activeRoleStateKey = getCurrentRoleStateKey();
        refreshPresetChoices();
        presetBox.setSelectedId(0, juce::dontSendNotification);
        updateTabVisibility();
        resized();
        repaint();
    };
    trackMode.onChange = [this]
    {
        // Mode selection changes the active DSP profile only. No snapshot replay
        // or bulk parameter reset is allowed during live audio processing.
        const int selectedMode = juce::jlimit(0, 3, trackMode.getSelectedId() - 1);
        if (auto* modeParam = processor.state().getParameter("trackMode"))
            modeParam->setValueNotifyingHost(modeParam->convertTo0to1((float) selectedMode));

        lastPresetMode = trackMode.getSelectedId();
        refreshRoleChoices();
        activeRoleStateKey = getCurrentRoleStateKey();
        refreshPresetChoices();
        presetBox.setSelectedId(0, juce::dontSendNotification);
        updateTabVisibility();
        resized();
        repaint();
    };
    // Keep the selector and the saved processor parameter synchronized.
    if (auto* modeParam = processor.state().getParameter("trackMode"))
    {
        const int initialMode = juce::jlimit(0, 3, trackMode.getSelectedId() - 1);
        modeParam->setValueNotifyingHost(modeParam->convertTo0to1((float) initialMode));
    }
    refreshRoleChoices();
    activeRoleStateKey = getCurrentRoleStateKey();
    refreshPresetChoices();
    restoreCurrentRoleState();
    lastPresetMode = trackMode.getSelectedId();

    presetBox.onChange = [this]
    {
        if (presetBox.getSelectedId() > 0)
        {
            applyPreset(presetBox.getSelectedId());
            saveCurrentRoleState();
            updateTabVisibility();
            resized();
            repaint();
        }
    };
    addAndMakeVisible(presetBox);

    autoMix.onClick = [this]
    {
        saveCurrentRoleState();
        autoMixTargetRoleKey = getCurrentRoleStateKey();
        autoMixWaitTicks = 0;
        autoMixAnimationFrame = 0;
        autoMixOverlayActive = true;
        // Keep the analysis attached to the track that started AutoMix.
        trackMode.setEnabled(false);
        stemRole.setEnabled(false);
        presetBox.setEnabled(false);
        autoMix.setEnabled(false);
        autoMixOverlay.setVisible(true);
        autoMixOverlay.toFront(false);
        processor.requestAutoMix();
        status.setText("AUTO-MIX LISTENING — PLAY AUDIO FOR 4 SECONDS", juce::dontSendNotification);
        repaint();
    };
    addAndMakeVisible(autoMix);
    bypass.setClickingTogglesState(true);
    addAndMakeVisible(bypass);
    bypassAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(processor.state(), "bypass", bypass);

    const juce::String tabNames[] { "EQ", "COMPRESSOR", "SATURATOR", "PAN & WIDTH", "LIMITER", "UTILITY", "DRUM BUS", "PRO 8", "PRO 9" };
    for (int i = 0; i < panelModeCount; ++i)
    {
        tabs[(size_t)i].setButtonText(tabNames[i]);
        tabs[(size_t)i].setClickingTogglesState(true);
        tabs[(size_t)i].onClick = [this, i] { selectTab(i); };
        addAndMakeVisible(tabs[(size_t)i]);
    }
    tabs[0].setToggleState(true, juce::dontSendNotification);

    addAndMakeVisible(spectrumView);
    eqSoloButton.setClickingTogglesState(true);
    eqSoloButton.onClick = [this]
    {
        const int mode = trackMode.getSelectedId();
        const bool vocalPro = mode == 3;
        const bool beatPro = mode == 4;
        if (vocalPro && activeTab == 6)
        {
            processor.setDeEssSolo(eqSoloButton.getToggleState());
            eqSoloButton.setButtonText(eqSoloButton.getToggleState()
                ? "SOLO FREQ ON" : "SOLO SELECTED FREQ");
            return;
        }
        int module = -1;
        if (vocalPro)
        {
            const int map[] { -1, 0, -1, 1, 2, 3, -1, 4, -1 };
            module = map[juce::jlimit(0, 8, activeTab)];
        }
        else if (beatPro)
        {
            const int map[] { -1, 0, -1, 1, 5, -1 };
            module = map[juce::jlimit(0, 5, activeTab)];
        }
        processor.setEqSolo(eqSoloButton.getToggleState(), selectedEqBand, module);
        eqSoloButton.setButtonText(eqSoloButton.getToggleState()
            ? "SOLO ON" : "SOLO SELECTED BAND");
    };
    eqSoloButton.setColour(juce::TextButton::buttonOnColourId, HFXColours::orange);
    addAndMakeVisible(eqSoloButton);
    spectrumView.onBandSelected = [this](int band)
    {
        selectedEqBand = juce::jlimit(0, 4, band);
        if (eqSoloButton.getToggleState())
        {
            const int mode = trackMode.getSelectedId();
            int module = -1;
            if (mode == 3)
            {
                const int map[] { -1, 0, -1, 1, 2, 3, -1, 4, -1 };
                module = map[juce::jlimit(0, 8, activeTab)];
            }
            else if (mode == 4)
            {
                const int map[] { -1, 0, -1, 1, 5, -1 };
                module = map[juce::jlimit(0, 5, activeTab)];
            }
            if (mode == 3 && activeTab == 6)
                processor.setDeEssSolo(true);
            else
                processor.setEqSolo(true, selectedEqBand, module);
        }
        rebuildAttachments();
        resized();
    };
    for (int i = 0; i < 10; ++i)
    {
        auto& slider = knobs[(size_t)i];
        slider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
        slider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 76, 20);
        slider.setLookAndFeel(&laf);
        addAndMakeVisible(slider);
        knobLabels[(size_t)i].setJustificationType(juce::Justification::centred);
        knobLabels[(size_t)i].setColour(juce::Label::textColourId, HFXColours::muted);
        knobLabels[(size_t)i].setFont(juce::Font(11.0f, juce::Font::bold));
        addAndMakeVisible(knobLabels[(size_t)i]);
    }
    status.setColour(juce::Label::textColourId, HFXColours::muted); addAndMakeVisible(status);
    leftMeterText.setColour(juce::Label::textColourId, HFXColours::orange);
    rightMeterText.setColour(juce::Label::textColourId, HFXColours::orange);
    rmsText.setColour(juce::Label::textColourId, HFXColours::muted);
    for (auto* meter : { &leftMeterText, &rightMeterText, &rmsText })
    {
        meter->setFont(juce::Font(9.5f, juce::Font::bold));
        meter->setJustificationType(juce::Justification::centredRight);
    }
    addAndMakeVisible(leftMeterText); addAndMakeVisible(rightMeterText); addAndMakeVisible(rmsText);
    addAndMakeVisible(autoMixOverlay);
    autoMixOverlay.setAlwaysOnTop(true);
    autoMixOverlay.setInterceptsMouseClicks(true, true);
    autoMixOverlay.setVisible(false);
    rebuildAttachments();
    updateTabVisibility();
    startTimerHz(30);
}

HFXAudioProcessorEditor::~HFXAudioProcessorEditor()
{
    // Commit the currently selected preset and its parameter state before the
    // host serializes the processor state on editor close.
    saveCurrentRoleState();
    stopTimer();
    for (auto& slider : knobs) slider.setLookAndFeel(nullptr);
    setLookAndFeel(nullptr);
}


int HFXAudioProcessorEditor::getCurrentRoleStateKey() const noexcept
{
    const int selectedRole = juce::jmax(1, stemRole.getSelectedId());
    const int mode = trackMode.getSelectedId();
    if (mode == 2) return 2 + juce::jlimit(0, 9, selectedRole - 1);
    if (mode == 3) return 12 + juce::jlimit(0, 1, selectedRole - 1);
    if (mode == 4) return 14 + juce::jlimit(0, 9, selectedRole - 1);
    return juce::jlimit(0, 1, selectedRole - 1);
}

void HFXAudioProcessorEditor::saveCurrentRoleState()
{
    if (activeRoleStateKey >= 0)
        processor.storeRoleSnapshot(activeRoleStateKey, presetBox.getSelectedId());
}

void HFXAudioProcessorEditor::restoreCurrentRoleState()
{
    // The host restores the APVTS parameter bank. Restore only the visible
    // preset selection here; do not re-apply the preset and overwrite user edits.
    const int savedPresetId = processor.getStoredRolePreset(activeRoleStateKey);
    // ComboBox item IDs are not always 1..itemCount. Beat categories and
    // Vocal Layer 2 use global preset IDs (11..100 / 11..20), so comparing
    // the ID with getNumItems() incorrectly blanked many restored titles.
    if (savedPresetId > 0 && presetBox.indexOfItemId(savedPresetId) >= 0)
        presetBox.setSelectedId(savedPresetId, juce::dontSendNotification);
    else
    {
        presetBox.setSelectedId(0, juce::dontSendNotification);
        if (stemRole.getSelectedId() > 0)
        {
            const int mode = trackMode.getSelectedId();
            const bool pro = mode == 3 || mode == 4;
            presetBox.setTextWhenNothingSelected(stemRole.getText() + (pro ? " PRO PRESETS" : " PRESETS"));
        }
    }
}

void HFXAudioProcessorEditor::refreshRoleChoices()
{
    const bool beat = trackMode.getSelectedId() == 2 || trackMode.getSelectedId() == 4;
    const int previousRole = stemRole.getSelectedId();
    const int savedUiRole = processor.getSelectedUiRole(beat);
    stemRole.onChange = nullptr;
    stemRole.clear(juce::dontSendNotification);

    if (beat)
    {
        stemRole.addItem("KICK", 1);
        stemRole.addItem("SNARE", 2);
        stemRole.addItem("PERCUSSION", 3);
        stemRole.addItem("CLOSED HAT", 4);
        stemRole.addItem("OPEN HAT", 5);
        stemRole.addItem("EFX", 6);
        stemRole.addItem("808 / BASS", 7);
        stemRole.addItem("MAIN MELODY", 8);
        stemRole.addItem("MELODY LAYER 2", 9);
        stemRole.addItem("MELODY LAYER 3", 10);
        stemRole.setSelectedId(savedUiRole > 0 ? savedUiRole : juce::jlimit(1, 10, previousRole > 0 ? previousRole : 1), juce::dontSendNotification);
    }
    else
    {
        stemRole.addItem("MAIN VOCAL", 1);
        stemRole.addItem("VOCAL LAYER 2", 2);
        stemRole.setSelectedId(savedUiRole > 0 ? savedUiRole : juce::jlimit(1, 2, previousRole > 0 ? previousRole : 1), juce::dontSendNotification);
    }

    processor.setSelectedUiRole(beat, stemRole.getSelectedId());
    const int dspRole = stemRole.getSelectedId() >= 8 ? 8 : stemRole.getSelectedId();
    if (auto* roleParam = processor.state().getParameter("stemRole"))
        roleParam->setValueNotifyingHost(roleParam->convertTo0to1((float)(dspRole - 1)));

    stemRole.onChange = [this]
    {
        // Role selection changes routing/UI only; it never replays a snapshot.
        const int selectedRole = stemRole.getSelectedId();
        const bool beatMode = trackMode.getSelectedId() == 2 || trackMode.getSelectedId() == 4;
        processor.setSelectedUiRole(beatMode, selectedRole);
        const int dspRole = selectedRole >= 8 ? 8 : selectedRole;
        if (auto* roleParam = processor.state().getParameter("stemRole"))
            roleParam->setValueNotifyingHost(roleParam->convertTo0to1((float)(dspRole - 1)));
        activeRoleStateKey = getCurrentRoleStateKey();
        refreshPresetChoices();
        presetBox.setSelectedId(0, juce::dontSendNotification);
        updateTabVisibility();
        resized();
        repaint();
    };
    stemRole.setVisible(true);
}

void HFXAudioProcessorEditor::refreshPresetChoices()
{
    const int mode = trackMode.getSelectedId();
    const bool beat = mode == 2 || mode == 4;
    const bool pro = mode == 3 || mode == 4;
    presetBox.onChange = nullptr;
    presetBox.clear(juce::dontSendNotification);
    const auto& choices = pro ? (beat ? proBeatPresets : proVocalPresets)
                              : (beat ? beatPresets : vocalPresets);

    if (beat)
    {
        const int selectedRole = stemRole.getSelectedId();
        const int category = pro ? juce::jlimit(0, 9, selectedRole - 1)
                                         : (selectedRole >= 8 ? 7 : juce::jlimit(0, 6, selectedRole - 1));
        const int first = category * 10;
        for (int i = 0; i < 10; ++i)
            presetBox.addItem(choices[first + i], first + i + 1);
        const juce::String presetTitle = stemRole.getText() + (pro ? " PRO PRESETS" : " PRESETS");
        presetBox.setTextWhenNothingSelected(presetTitle);
    }
    else if (pro)
    {
        // Main Vocal sees only IDs 1-10; Vocal Layer 2 sees only IDs 11-20.
        // This prevents a Layer preset name from loading a Main Vocal profile.
        const int first = juce::jlimit(0, 1, stemRole.getSelectedId() - 1) * 10;
        for (int i = 0; i < 10; ++i)
            presetBox.addItem(choices[first + i], first + i + 1);
        presetBox.setTextWhenNothingSelected(stemRole.getText() + " PRO PRESETS");
    }
    else
    {
        for (int i = 0; i < choices.size(); ++i)
            presetBox.addItem(choices[i], i + 1);
        presetBox.setTextWhenNothingSelected(stemRole.getText() + " PRESETS");
    }

    presetBox.onChange = [this]
    {
        if (presetBox.getSelectedId() > 0)
        {
            applyPreset(presetBox.getSelectedId());
            saveCurrentRoleState();
            updateTabVisibility();
            resized();
            repaint();
        }
    };
}

bool HFXAudioProcessorEditor::drumBusEligible() const noexcept
{
    return trackMode.getSelectedId() == 2 && stemRole.getSelectedId() >= 1
        && stemRole.getSelectedId() <= 6;
}

void HFXAudioProcessorEditor::updateTabVisibility()
{
    const int mode = trackMode.getSelectedId();
    const bool vocalPro = mode == 3;
    const bool beatPro = mode == 4;
    const bool drumOnly = drumBusEligible();
    const bool bassMelodyOnly = mode == 2 && (stemRole.getSelectedId() == 7 || stemRole.getSelectedId() >= 8);
    int visibleCount = vocalPro ? 9 : (beatPro ? 6 : 6);
    if (mode == 2) visibleCount = drumOnly ? 7 : (bassMelodyOnly ? 4 : 6);
    if (drumOnly) visibleCount = 7;
    for (int i = 0; i < panelModeCount; ++i)
    {
        bool visible = i < visibleCount;
        if (drumOnly) visible = (i == 0 || i == 3 || i == 6);
        tabs[(size_t)i].setVisible(visible);
    }
    if (activeTab >= visibleCount || (drumOnly && activeTab != 0 && activeTab != 3 && activeTab != 6))
        activeTab = 0;

    if (vocalPro)
    {
        const juce::String labels[] { "COMP", "TONE SHAPE", "PAN & WIDTH", "STATIC CLEAN", "SPIKE CLEAN", "TONAL CTRL", "DE-ESSER", "VOCAL DYN", "SATURATOR" };
        for (int i = 0; i < 9; ++i) tabs[(size_t)i].setButtonText(labels[i]);
    }
    else if (beatPro)
    {
        const juce::String labels[] { "COMP", "TONE SHAPE", "PAN & WIDTH", "STATIC CLEAN", "RESONANCE", "SATURATOR" };
        for (int i = 0; i < 6; ++i) tabs[(size_t)i].setButtonText(labels[i]);
    }
    else
    {
        const juce::String labels[] { "EQ", "COMPRESSOR", "SATURATOR", "PAN & WIDTH", "LIMITER", "UTILITY", "DRUM BUS", "PRO 8", "PRO 9" };
        for (int i = 0; i < 9; ++i) tabs[(size_t)i].setButtonText(labels[i]);
    }
    for (int i = 0; i < panelModeCount; ++i)
        tabs[(size_t)i].setToggleState(i == activeTab, juce::dontSendNotification);
    int displayMode = activeTab;
    int proEqModule = -1;
    if (vocalPro)
    {
        const int map[] { -1, 0, -1, 1, 2, 3, -1, 4, -1 };
        proEqModule = map[juce::jlimit(0, 8, activeTab)];
        const int displayMap[] { 1, 0, 3, 0, 0, 0, 7, 0, 2 };
        displayMode = displayMap[activeTab];
    }
    else if (beatPro)
    {
        const int map[] { -1, 0, -1, 1, 5, -1 };
        proEqModule = map[juce::jlimit(0, 5, activeTab)];
        const int displayMap[] { 1, 0, 3, 0, 0, 2 };
        displayMode = displayMap[activeTab];
    }
    spectrumView.setEqModule(proEqModule);
    if (proEqModule >= 0) displayMode = 0;
    spectrumView.setDisplayMode(displayMode);
    spectrumView.setVisible(!(mode <= 2 && (activeTab == 5 || activeTab == 6)));
    const bool vocalEqTab = vocalPro && (activeTab == 1 || activeTab == 3 || activeTab == 4 || activeTab == 5 || activeTab == 7);
    const bool beatEqTab = beatPro && (activeTab == 1 || activeTab == 3 || activeTab == 4);
    const bool deEssTab = vocalPro && activeTab == 6;
    eqSoloButton.setVisible(vocalEqTab || beatEqTab || deEssTab || (!vocalPro && !beatPro && activeTab == 0));
    eqSoloButton.setButtonText(deEssTab ? (processor.isDeEssSoloEnabled() ? "SOLO FREQ ON" : "SOLO SELECTED FREQ")
        : (processor.isEqSoloEnabled() ? "SOLO ON" : "SOLO SELECTED BAND"));
    trackMode.setVisible(true); stemRole.setVisible(true); presetBox.setVisible(true);
    autoMix.setVisible(true); bypass.setVisible(true); status.setVisible(true);
    leftMeterText.setVisible(true); rightMeterText.setVisible(true); rmsText.setVisible(true);
    rebuildAttachments();
    resized();
    repaint();
}

void HFXAudioProcessorEditor::selectTab(int index)
{
    const int mode = trackMode.getSelectedId();
    const int visibleCount = mode == 3 ? 9 : (mode == 4 ? 6 : (drumBusEligible() ? 7 : 6));
    activeTab = juce::jlimit(0, visibleCount - 1, index);
    if (eqSoloButton.getToggleState())
    {
        eqSoloButton.setToggleState(false, juce::dontSendNotification);
        processor.setEqSolo(false, selectedEqBand);
        processor.setDeEssSolo(false);
    }
    for (int i = 0; i < panelModeCount; ++i)
        tabs[(size_t)i].setToggleState(i == activeTab, juce::dontSendNotification);
    int displayMode = activeTab;
    int proEqModule = -1;
    if (mode == 3)
    {
        const int map[] { -1, 0, -1, 1, 2, 3, -1, 4, -1 };
        proEqModule = map[juce::jlimit(0, 8, activeTab)];
        const int displayMap[] { 1, 0, 3, 0, 0, 0, 7, 0, 2 };
        displayMode = displayMap[activeTab];
    }
    else if (mode == 4)
    {
        const int map[] { -1, 0, -1, 1, 5, -1 };
        proEqModule = map[juce::jlimit(0, 5, activeTab)];
        const int displayMap[] { 1, 0, 3, 0, 0, 2 };
        displayMode = displayMap[activeTab];
    }
    spectrumView.setEqModule(proEqModule);
    if (proEqModule >= 0) displayMode = 0;
    spectrumView.setDisplayMode(displayMode);
    spectrumView.setVisible(!(mode <= 2 && (activeTab == 5 || activeTab == 6)));
    const bool vocalEqTab = mode == 3 && (activeTab == 1 || activeTab == 3 || activeTab == 4 || activeTab == 5 || activeTab == 7);
    const bool beatEqTab = mode == 4 && (activeTab == 1 || activeTab == 3 || activeTab == 4);
    const bool deEssTab = mode == 3 && activeTab == 6;
    eqSoloButton.setVisible(vocalEqTab || beatEqTab || deEssTab || (mode <= 2 && activeTab == 0));
    eqSoloButton.setButtonText(deEssTab ? "SOLO SELECTED FREQ" : "SOLO SELECTED BAND");
    rebuildAttachments(); resized(); repaint();
}

void HFXAudioProcessorEditor::rebuildAttachments()
{
    for (auto& attachment : attachments) attachment.reset();
    const int mode = trackMode.getSelectedId();
    const bool vocalPro = mode == 3;
    const bool beatPro = mode == 4;
    int sourceTab = activeTab;
    int proEqModule = -1;

    if (vocalPro)
    {
        const int moduleMap[] { -1, 0, -1, 1, 2, 3, -1, 4, -1 };
        proEqModule = moduleMap[juce::jlimit(0, 8, activeTab)];
        const int controlMap[] { 1, 0, 3, 0, 0, 0, 7, 0, 2 };
        sourceTab = controlMap[juce::jlimit(0, 8, activeTab)];
    }
    else if (beatPro)
    {
        const int moduleMap[] { -1, 0, -1, 1, 5, -1 };
        proEqModule = moduleMap[juce::jlimit(0, 5, activeTab)];
        const int controlMap[] { 1, 0, 3, 0, 0, 2 };
        sourceTab = controlMap[juce::jlimit(0, 5, activeTab)];
    }

    for (int i = 0; i < 10; ++i)
    {
        const int visibleCount = (vocalPro && activeTab == 6) ? 3
            : (activeTab == 5 && !vocalPro && !beatPro ? 1
            : (activeTab == 6 && !vocalPro && !beatPro ? 3
            : ((sourceTab == 2 || sourceTab == 3) ? 3 : 4)));
        const bool used = i < visibleCount;
        knobLabels[(size_t)i].setVisible(used);
        knobs[(size_t)i].setVisible(used);
        if (!used) continue;

        knobs[(size_t)i].textFromValueFunction = [](double value) { return juce::String(value, 2); };
        knobs[(size_t)i].valueFromTextFunction = [](const juce::String& text) { return text.getDoubleValue(); };
        juce::String parameterId;

        if (proEqModule >= 0)
        {
            const juce::String prefix = "proEq" + juce::String(proEqModule)
                + "Band" + juce::String(selectedEqBand);
            if (i == 0) parameterId = prefix + "Freq";
            else if (i == 1) parameterId = prefix + "Gain";
            else if (i == 2) parameterId = prefix + "Q";
            else parameterId = prefix + "Dynamic";
        }
        else if (sourceTab == 0 || sourceTab == 8)
        {
            const juce::String suffix = juce::String(selectedEqBand);
            if (i == 0) parameterId = "eqBandFreq" + suffix;
            else if (i == 1) parameterId = "eqBandGain" + suffix;
            else if (i == 2) parameterId = "eqBandQ" + suffix;
            else parameterId = "eqBandDynamic" + suffix;
        }
        else
            parameterId = ids[(size_t)sourceTab][(size_t)i];

        const char* label = names[(size_t)sourceTab][(size_t)i];
        if (proEqModule >= 0)
        {
            const char* eqLabels[] { "FREQ", "GAIN", "Q", "DYNAMIC" };
            label = eqLabels[i];
        }
        if (vocalPro && activeTab == 6)
        {
            const char* deEssLabels[] { "FREQ", "THRESHOLD", "RANGE" };
            label = deEssLabels[i];
        }
        knobLabels[(size_t)i].setText(label, juce::dontSendNotification);
        attachments[(size_t)i] = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
            processor.state(), parameterId, knobs[(size_t)i]);

        if (vocalPro && activeTab == 6)
        {
            if (i == 0) knobs[0].textFromValueFunction = [](double value) { return juce::String((int)std::round(value)) + " Hz"; };
            else knobs[(size_t)i].textFromValueFunction = [i](double value) { return juce::String(value, 1) + " dB"; };
        }
        else if (proEqModule >= 0 && i == 0)
            knobs[0].textFromValueFunction = [](double value) { return juce::String((int)std::round(value)) + " Hz"; };
        else if (sourceTab == 3)
        {
            knobs[(size_t)i].textFromValueFunction = [](double value) { return juce::String((int)std::round(value * 100.0)) + "%"; };
            knobs[(size_t)i].valueFromTextFunction = [](const juce::String& text) { return text.getDoubleValue() / 100.0; };
        }
    }
}

void HFXAudioProcessorEditor::applyPreset(int id)
{
    // Keep preset compressor variation tables at function entry so every
    // mode branch can access them consistently on MSVC.
    static constexpr float hfxCompThresholdShift[10] {
        0.0f, -2.5f, 2.0f, -4.0f, 1.0f,
        -1.2f, 3.0f, -3.0f, 1.8f, -0.5f
    };
    const int currentMode = trackMode.getSelectedId();
    const bool beat = currentMode == 2 || currentMode == 4;
    const bool proMode = currentMode == 3 || currentMode == 4;
    const int safeId = juce::jlimit(1, proMode ? (beat ? 100 : 20) : (beat ? 80 : 40), id);
    const int category = (safeId - 1) / 10;
    const int variation = (safeId - 1) % 10;

    auto set = [this](const juce::String& key, float value)
    {
        if (auto* parameter = processor.state().getParameter(key))
            parameter->setValueNotifyingHost(parameter->convertTo0to1(value));
    };

    if (proMode)
    {
        // Pro Mode is anchored to the user's PRO MODE GUIDE screenshots.
        // Slot 0 is the photographed guide starting point; slots 1-9 are
        // restrained, deterministic voicings around that role-specific anchor.
        const bool proBeat = currentMode == 4;
        const int role = stemRole.getSelectedId();
        const int slot = variation;

        struct BandAnchor { float hz, gain, q, dynamicDb; int type; };

        auto writeModule = [&](int module, const BandAnchor bands[5], float freqScale,
                               float gainOffset, float qScale, bool subtractiveOnly)
        {
            // Professional variation policy: each module keeps its own job.
            // Broad Tone Shape may receive small tonal/frequency variations;
            // Static Clean varies only the depth of existing cuts; Spike Clean
            // and Resonance retain their exact narrow frequencies/Q; Tonal Ctrl
            // varies only active bell gain; Vocal Dynamic remains guide-locked.
            for (int b = 0; b < 5; ++b)
            {
                const auto& a = bands[b];
                const bool bell = (a.type == 3 || a.type == 4);
                float moduleFreqScale = 1.0f;
                float moduleGainOffset = 0.0f;
                float moduleQScale = 1.0f;

                if (module == 0) // Tone Shape: restrained broad tonal variations.
                {
                    moduleFreqScale = bell ? freqScale : 1.0f;
                    moduleGainOffset = bell ? gainOffset : 0.0f;
                    moduleQScale = bell ? qScale : 1.0f;
                }
                else if (module == 1) // Static Clean: preserve centers and Q; vary cut depth only.
                {
                    moduleGainOffset = (a.gain < 0.0f) ? gainOffset : 0.0f;
                }
                else if (module == 2 || module == 5) // Spike Clean / Resonance: protect narrow targets.
                {
                    moduleGainOffset = (a.gain < 0.0f) ? gainOffset * 0.20f : 0.0f;
                }
                else if (module == 3) // Tonal Control: small gain-only finishing variations.
                {
                    moduleGainOffset = bell ? gainOffset * 0.50f : 0.0f;
                }
                // module 4 (Vocal Dynamic) intentionally remains fully guide-locked.

                const float f = juce::jlimit(20.0f, 20000.0f, a.hz * moduleFreqScale);
                float g = a.gain;
                if (b > 0 && a.gain != 0.0f)
                {
                    g += moduleGainOffset;
                    if (subtractiveOnly && a.gain < 0.0f)
                        g = juce::jmin(0.0f, g);
                }
                const float q = juce::jlimit(0.2f, 8.0f, a.q * moduleQScale);
                const juce::String prefix = "proEq" + juce::String(module) + "Band" + juce::String(b);
                set(prefix + "Freq", f);
                set(prefix + "Gain", juce::jlimit(-18.0f, 18.0f, g));
                set(prefix + "Q", q);
                set(prefix + "Dynamic", a.dynamicDb);
                set(prefix + "Type", (float)a.type);
            }
        };

        // Ten deliberate Pro voicings. EQ character is now independently applied
        // to every active EQ module below; the dynamics/saturation profiles
        // provide additional contrast. All offsets remain bounded around the guide.
        const float freqScale[10] { 1.00f, 0.98f, 1.02f, 1.00f, 1.04f, 0.97f, 0.96f, 1.01f, 1.05f, 1.00f };
        const float toneGainOffset[10] { 0.0f, -0.7f, 0.8f, -0.2f, 1.1f, -0.9f, -0.4f, 0.9f, 1.5f, 0.0f };
        const float cleanDepth[10] { 0.0f, 0.7f, -0.4f, 0.2f, -0.2f, 0.9f, 1.0f, -0.3f, 0.5f, 0.0f };
        const float qScale[10] { 1.00f, 1.03f, 0.97f, 1.00f, 0.95f, 1.05f, 1.08f, 0.96f, 1.02f, 1.00f };
        const float thresholdShift[10] { -1.0f, 1.5f, -2.5f, 2.0f, -0.5f, 1.0f, -1.5f, 0.5f, -3.0f, 0.0f };
        const float ratioOffset[10] { 0.8f, -0.8f, 1.4f, -1.0f, 0.2f, -0.5f, 0.9f, -0.6f, 1.8f, 0.0f };
        const float attackScale[10] { 0.72f, 1.35f, 0.62f, 1.75f, 0.82f, 1.45f, 0.58f, 1.25f, 0.52f, 1.0f };
        const float releaseScale[10] { 0.78f, 1.35f, 0.68f, 1.55f, 0.82f, 1.30f, 0.72f, 1.40f, 0.62f, 1.0f };
        const float driveOffset[10] { 1.2f, -0.8f, 2.0f, -1.0f, 0.8f, -1.4f, 0.2f, 1.0f, 2.8f, 0.0f };
        const float mixOffset[10] { 0.08f, -0.08f, 0.12f, -0.10f, 0.06f, -0.12f, 0.02f, 0.08f, 0.15f, 0.0f };
        // Character-specific EQ contours: low body, mid focus, upper presence.
        const float characterBody[10]     { 0.8f, -0.6f, 1.4f, 0.2f, -0.4f, 0.3f, -1.0f, 1.6f, 0.5f, 0.0f };
        const float characterFocus[10]    { 1.1f, 0.4f, -0.5f, -0.2f, 0.7f, -0.8f, 0.5f, -0.5f, 1.6f, 0.0f };
        const float characterPresence[10] { 0.5f, 0.2f, -0.4f, 0.0f, 1.5f, -1.1f, 0.2f, -0.6f, 1.3f, 0.0f };
        // Apply a named, module-aware Pro EQ voicing. Each module has a
        // distinct responsibility; preset variation is applied independently
        // to every active band instead of changing Tone Shape alone.
        const float proBandCharacter[5][10] = {
            // Band 1: low body / foundation
            { 0.8f, -0.6f, 1.4f, 0.2f, -0.4f, 0.3f, -1.0f, 1.6f, 0.5f, 0.0f },
            // Band 2: low-mid weight / boxiness
            { 0.4f, -0.8f, 1.0f, 0.1f, -0.3f, 0.2f, -0.9f, 1.1f, 0.8f, 0.0f },
            // Band 3: mid focus / clarity
            { 1.1f, 0.4f, -0.5f, -0.2f, 0.7f, -0.8f, 0.5f, -0.5f, 1.6f, 0.0f },
            // Band 4: upper presence
            { 0.5f, 0.2f, -0.4f, 0.0f, 1.5f, -1.1f, 0.2f, -0.6f, 1.3f, 0.0f },
            // Band 5: air / high detail
            { 0.3f, 0.1f, -0.2f, 0.0f, 1.0f, -0.8f, 0.1f, -0.3f, 0.8f, 0.0f }
        };
        const float proFreqCharacter[10] {
            1.000f, 0.985f, 1.015f, 1.000f, 1.025f,
            0.975f, 0.965f, 1.010f, 1.030f, 1.000f
        };
        const float proQCharacter[10] {
            1.000f, 1.045f, 0.960f, 1.000f, 0.930f,
            1.055f, 1.085f, 0.965f, 1.100f, 1.000f
        };
        auto applyProEqCharacter = [&](int module, const BandAnchor bands[5], int presetSlot)
        {
            // Module IDs: 0 Tone Shape, 1 Static Clean, 2 Spike Clean,
            // 3 Tonal Control, 4 Vocal Dynamic, 5 Beat Resonance.
            const float moduleGainScale[6] { 1.00f, 0.48f, 0.42f, 1.15f, 0.58f, 0.55f };
            const float moduleFreqScale[6] { 1.00f, 0.70f, 1.15f, 0.85f, 0.65f, 1.10f };
            const float moduleQScale[6] { 0.85f, 0.90f, 1.15f, 0.90f, 0.85f, 1.20f };

            for (int band = 0; band < 5; ++band)
            {
                const auto& anchor = bands[band];
                const bool filterEdge = (anchor.type == 0 || anchor.type == 7);
                const bool bellOrShelf = (anchor.type >= 3 && anchor.type <= 6);
                const bool active = std::abs(anchor.gain) > 0.001f || std::abs(anchor.dynamicDb) > 0.001f;
                const juce::String prefix = "proEq" + juce::String(module) + "Band" + juce::String(band);

                float frequency = anchor.hz;
                float gain = anchor.gain;
                float q = anchor.q;
                float dynamicDb = anchor.dynamicDb;
                const float character = proBandCharacter[band][presetSlot];

                // Keep HP/LP boundaries fixed. Bell bands can receive small
                // musical voicing offsets even when the guide anchor is flat;
                // otherwise most named presets would remain sonically identical.
                if (!filterEdge && band > 0 && (active || bellOrShelf))
                    frequency *= 1.0f + (proFreqCharacter[presetSlot] - 1.0f) * moduleFreqScale[module];

                if (module == 0 || module == 3) // Tone Shape / Tonal Control: positive and negative tone shaping.
                {
                    if (bellOrShelf && band > 0)
                        gain += character * moduleGainScale[module];
                }
                else if (module == 1) // Static Clean: preserve cuts; only add a restrained cut on flat bell bands.
                {
                    if (anchor.gain < -0.001f)
                        gain -= character * moduleGainScale[module];
                    else if (std::abs(anchor.gain) <= 0.001f && band >= 1 && band <= 3)
                        gain -= std::abs(character) * 0.22f;
                }
                else if (module == 2 || module == 5) // Spike Clean / Resonance: make narrow cuts effective and preset-specific.
                {
                    if (anchor.gain < -0.001f)
                        gain -= character * moduleGainScale[module];
                    else if (std::abs(anchor.gain) <= 0.001f && band >= 1 && band <= 3)
                        gain -= (0.35f + std::abs(character) * 0.35f);
                    q *= 1.0f + (proQCharacter[presetSlot] - 1.0f) * moduleQScale[module];
                }
                else if (module == 4) // Vocal Dynamic: vary active dynamic bands; preserve fixed Band 5 guide point.
                {
                    if (band < 4 && (active || bellOrShelf))
                    {
                        gain += character * moduleGainScale[module] * 0.65f;
                        if (std::abs(dynamicDb) > 0.001f)
                            dynamicDb *= juce::jlimit(0.80f, 1.20f, 1.0f + character * 0.035f);
                    }
                }

                set(prefix + "Freq", juce::jlimit(20.0f, 20000.0f, frequency));
                set(prefix + "Gain", juce::jlimit(-18.0f, 18.0f, gain));
                set(prefix + "Q", juce::jlimit(0.20f, 8.0f, q));
                set(prefix + "Dynamic", juce::jlimit(-18.0f, 18.0f, dynamicDb));
                set(prefix + "Type", (float)anchor.type);
            }
        };

        // Legacy preset offset arrays removed; the Pro character profiles above are authoritative.

        if (proBeat)
        {
            // Beat role IDs: 1 Kick, 2 Snare, 3 Perc, 4 Closed Hat, 5 Open Hat,
            // 6 EFX, 7 808/Bass, 8 Main Melody, 9 Melody Layer 2, 10 Melody Layer 3.
            const int beatRole = juce::jlimit(0, 9, role - 1);
            float compThreshold[10] { -10.0f, -8.5f, -10.0f, -10.1f, -10.5f, -10.8f, -9.5f, -10.1f, -10.6f, -10.0f };
            float compRatio[10]     { 4.0f, 4.5f, 3.0f, 2.5f, 3.0f, 3.5f, 3.2f, 2.5f, 3.0f, 3.5f };
            float compAttack[10]    { 30.0f, 22.0f, 10.0f, 5.0f, 8.0f, 15.0f, 28.0f, 20.0f, 15.0f, 10.0f };
            float compRelease[10]   { 80.0f, 90.0f, 70.0f, 50.0f, 120.0f, 150.0f, 115.0f, 120.0f, 110.0f, 100.0f };
            // Pro stem audit refinements: reduce excessive kick saturation,
            // add controlled snare density, and improve 808 upper harmonics.
            // These are deliberately moderate so the external mastering chain
            // still has clean headroom and the 808 sub fundamental is preserved.
            float satDrive[10]     { 7.5f, 5.8f, 6.0f, 4.0f, 5.0f, 3.0f, 6.5f, 5.5f, 4.5f, 5.0f };
            float satTone[10]      { 0.0f, 0.20f, 0.10f, 0.0f, 0.25f, 0.0f, 0.45f, 0.10f, 0.35f, 0.40f };
            float satMix[10]       { 0.38f, 0.42f, 0.50f, 0.35f, 0.30f, 0.35f, 0.45f, 0.50f, 0.20f, 0.30f };
            float roleWidth[10]    { 1.00f, 0.40f, 0.10f, 0.10f, 0.10f, 1.00f, 1.00f, 1.00f, 1.00f, 1.00f };
            float rolePanL[10]     { 0.0f, 0.0f, -0.20f, -0.20f, 0.0f, -0.40f, 0.0f, 0.0f, -0.20f, -0.30f };
            float rolePanR[10]     { 0.0f, 0.0f, 0.20f, 0.0f, 0.20f, 0.40f, 0.0f, 0.0f, 0.20f, 0.30f };

            // Module 0: Tone Shape. The HP/LP edges are applied here only.
            BandAnchor tone[5] {
                { 55.0f, -18.0f, 0.707f, 0.0f, 0 },
                { 250.0f, 0.0f, 0.707f, 0.0f, 3 },
                { 1000.0f, 0.0f, 0.707f, 0.0f, 3 },
                { 5000.0f, 0.0f, 0.707f, 0.0f, 3 },
                { 18000.0f, 0.0f, 0.707f, 0.0f, 7 }
            };
            // Module 1: Static Clean. Neutral bands remain neutral; active bands
            // are taken from the supplied role guide's corrective/tonal curves.
            BandAnchor clean[5] {
                { 80.0f, 0.0f, 0.707f, 0.0f, 3 },
                { 250.0f, 0.0f, 0.707f, 0.0f, 3 },
                { 1000.0f, 0.0f, 0.707f, 0.0f, 3 },
                { 5000.0f, 0.0f, 0.707f, 0.0f, 3 },
                { 12000.0f, 0.0f, 0.707f, 0.0f, 5 }
            };
            // Module 5: Resonance. Narrower bands are used only where the guide
            // identifies a ring/harshness point; inactive bands stay neutral.
            BandAnchor resonance[5] {
                { 80.0f, 0.0f, 0.707f, 0.0f, 3 },
                { 250.0f, 0.0f, 0.707f, 0.0f, 3 },
                { 1000.0f, 0.0f, 0.707f, 0.0f, 3 },
                { 5000.0f, 0.0f, 0.707f, 0.0f, 3 },
                { 12000.0f, 0.0f, 0.707f, 0.0f, 5 }
            };

            // Role-specific guide anchors. These values are deliberately explicit
            // so no stem inherits another stem's EQ/dynamics by accident.
            switch (beatRole)
            {
                case 0: // Kick
                    tone[0] = { 30.0f, -18.0f, 0.707f, 0.0f, 0 };
                    tone[1] = { 30.0f, 8.0f, 1.02f, 0.0f, 3 };
                    tone[2] = { 975.0f, 0.0f, 0.71f, 0.0f, 3 };
                    tone[3] = { 2977.0f, -0.1f, 0.71f, 0.0f, 3 };
                    tone[4] = { 4369.0f, -18.0f, 0.71f, 0.0f, 7 };
                    clean[0] = { 57.0f, 0.3f, 0.71f, 0.0f, 3 };
                    clean[1] = { 50.0f, 13.4f, 0.42f, 0.0f, 3 };
                    clean[2] = { 995.0f, -0.2f, 0.71f, 0.0f, 3 };
                    clean[3] = { 3594.0f, 4.4f, 0.71f, 0.0f, 3 };
                    resonance[0] = { 59.0f, 0.0f, 0.71f, 0.0f, 3 };
                    resonance[1] = { 148.0f, 2.4f, 0.99f, 0.0f, 3 };
                    resonance[2] = { 405.0f, 1.7f, 1.64f, 0.0f, 3 };
                    resonance[3] = { 7689.0f, 0.0f, 0.71f, 0.0f, 3 };
                    break;
                case 1: // Snare
                    // Tone Shape is a full five-band musical EQ, not just an
                    // HPF with four neutral bands. Match Normal Mode behavior:
                    // negative Gain cuts; positive Gain boosts.
                    // Preserve the snare's fundamental/body: use a gentle 12 dB/oct
                    // low cut below the useful range and a restrained low shelf.
                    // The previous 48 dB/oct @55 Hz plus -17.9 dB shelf at 44 Hz
                    // removed too much low-end energy when users boosted nearby bands.
                    tone[0] = { 30.0f, -18.0f, 0.71f, 0.0f, 1 };  // Gentle 12 dB/oct HPF
                    tone[1] = { 65.0f, -2.5f, 0.90f, 0.0f, 2 };   // Gentle low-shelf trim
                    tone[2] = { 450.0f, -1.5f, 1.10f, 0.0f, 3 };  // Controlled boxiness
                    tone[3] = { 4500.0f, 2.0f, 0.85f, 0.0f, 3 };  // Crack
                    tone[4] = { 10000.0f, 1.0f, 0.71f, 0.0f, 5 }; // High shelf / air
                    clean[0] = { 79.0f, 0.0f, 0.71f, 0.0f, 3 };
                    clean[1] = { 158.0f, 3.0f, 0.68f, 0.0f, 3 };
                    clean[2] = { 791.0f, 1.5f, 0.71f, 0.0f, 3 };
                    clean[3] = { 4989.0f, 6.8f, 0.71f, 0.0f, 3 }; // Requested Band 4 gain
                    clean[4] = { 11934.0f, -0.1f, 0.71f, 0.0f, 5 };
                    resonance[1] = { 402.0f, -1.9f, 1.08f, 0.0f, 3 };
                    resonance[2] = { 2553.0f, -1.9f, 0.71f, 0.0f, 3 };
                    break;
                case 2: // Percussion
                    tone[0] = { 111.0f, -18.0f, 0.71f, 0.0f, 0 };
                    tone[1] = { 422.0f, 8.5f, 0.71f, 0.0f, 3 };
                    tone[3] = { 6974.0f, 4.4f, 0.71f, 0.0f, 3 };
                    tone[4] = { 19723.0f, -16.2f, 0.71f, 0.0f, 5 };
                    clean[1] = { 315.0f, 4.8f, 0.71f, 0.0f, 3 };
                    clean[2] = { 5130.0f, 7.9f, 0.71f, 0.0f, 3 };
                    resonance[1] = { 598.0f, -2.0f, 0.71f, 0.0f, 3 };
                    break;
                case 3: // Closed Hat
                    tone[0] = { 222.0f, -18.0f, 0.71f, 0.0f, 0 };
                    tone[1] = { 254.0f, 0.4f, 0.71f, 0.0f, 3 };
                    tone[4] = { 20000.0f, -18.0f, 0.71f, 0.0f, 7 };
                    clean[1] = { 380.0f, 6.9f, 0.71f, 0.0f, 3 };
                    clean[3] = { 6281.0f, 6.6f, 0.71f, 0.0f, 3 };
                    resonance[3] = { 3774.0f, -3.5f, 0.71f, 0.0f, 3 };
                    break;
                case 4: // Open Hat
                    tone[0] = { 637.0f, -18.0f, 0.71f, 0.0f, 0 };
                    tone[2] = { 988.0f, 0.1f, 0.71f, 0.0f, 3 };
                    tone[4] = { 20000.0f, 17.9f, 0.71f, 0.0f, 5 };
                    clean[3] = { 3423.0f, 5.0f, 0.71f, 0.0f, 3 };
                    resonance[3] = { 4249.0f, -3.1f, 0.71f, 0.0f, 3 };
                    break;
                case 5: // EFX
                    tone[0] = { 646.0f, -18.0f, 0.71f, 0.0f, 0 };
                    tone[1] = { 243.0f, 0.0f, 0.71f, 0.0f, 3 };
                    tone[2] = { 1067.0f, 0.5f, 0.71f, 0.0f, 3 };
                    clean[2] = { 4220.0f, 2.5f, 0.71f, 0.0f, 3 };
                    clean[3] = { 10823.0f, 3.1f, 0.71f, 0.0f, 3 };
                    resonance[2] = { 1764.0f, -3.1f, 0.71f, 0.0f, 3 };
                    break;
                case 6: // 808 / Bass
                    tone[0] = { 26.0f, -18.0f, 0.71f, 0.0f, 0 };
                    tone[1] = { 37.0f, 0.9f, 0.71f, 0.0f, 3 };
                    tone[4] = { 7272.0f, -18.0f, 0.71f, 0.0f, 7 };
                    clean[1] = { 53.0f, 10.3f, 0.71f, 6.0f, 3 };
                    clean[2] = { 194.0f, 2.9f, 0.71f, 0.0f, 3 };
                    clean[3] = { 1316.0f, 7.8f, 0.71f, 0.0f, 3 };
                    resonance[1] = { 236.0f, 2.5f, 0.71f, 0.0f, 3 };
                    resonance[2] = { 995.0f, 0.0f, 0.71f, 0.0f, 3 };
                    break;
                case 7: // Main Melody
                    tone[0] = { 263.0f, -18.0f, 0.71f, 0.0f, 0 };
                    clean[1] = { 1668.0f, 0.0f, 0.71f, 0.0f, 3 };
                    clean[2] = { 5349.0f, 4.3f, 0.71f, 0.0f, 3 };
                    resonance[1] = { 884.0f, 7.5f, 6.04f, 0.0f, 3 };
                    resonance[2] = { 3696.0f, -3.5f, 4.36f, 0.0f, 3 };
                    break;
                case 8: // Melody Layer 2
                    tone[0] = { 637.0f, -18.0f, 0.71f, 0.0f, 0 };
                    tone[1] = { 248.0f, -0.4f, 0.71f, 0.0f, 3 };
                    clean[2] = { 1634.0f, 1.4f, 0.71f, 0.0f, 3 };
                    clean[3] = { 4047.0f, 4.6f, 0.71f, 0.0f, 3 };
                    resonance[1] = { 1227.0f, 0.7f, 5.52f, 0.0f, 3 };
                    resonance[2] = { 2381.0f, -5.1f, 3.21f, 0.0f, 3 };
                    break;
                default: // Melody Layer 3
                    tone[0] = { 1236.0f, -18.0f, 0.71f, 0.0f, 0 };
                    clean[0] = { 80.0f, -0.2f, 0.71f, 0.0f, 3 };
                    clean[2] = { 1589.0f, 2.4f, 0.71f, 0.0f, 3 };
                    clean[3] = { 4190.0f, 3.8f, 0.71f, 0.0f, 3 };
                    resonance[1] = { 1298.0f, 5.1f, 3.83f, 0.0f, 3 };
                    resonance[2] = { 2738.0f, 5.5f, 3.55f, 0.0f, 3 };
                    break;
            }

            const BandAnchor guideTone[10][5] {
                {
                    { 31.0f, -18.0f, 0.710f, 0.0f, 0 },
                    { 30.0f, 8.0f, 1.020f, 0.0f, 3 },
                    { 975.0f, 0.0f, 0.710f, 0.0f, 3 },
                    { 2977.0f, -0.100f, 0.710f, 0.0f, 3 },
                    { 4369.0f, -18.0f, 0.710f, 0.0f, 7 },
                },
                {
                    // Snare Pro Tone Shape uses the exact same guide values as
                    // Normal Beat EQ (snareF/snareG/snareQ/snareT).
                    { 33.0f, -18.0f, 0.710f, 0.0f, 0 },
                    { 44.0f, -17.9f, 0.710f, 0.0f, 2 },
                    { 995.0f, 0.0f, 0.710f, 0.0f, 3 },
                    { 4885.0f, 0.0f, 0.710f, 0.0f, 3 },
                    { 12018.0f, 0.0f, 0.710f, 0.0f, 5 },
                },
                {
                    { 111.0f, -18.0f, 0.710f, 0.0f, 0 },
                    { 422.0f, 8.500f, 0.710f, 0.0f, 3 },
                    { 1045.0f, 0.0f, 0.710f, 0.0f, 3 },
                    { 6974.0f, 4.400f, 0.710f, 0.0f, 3 },
                    { 19723.0f, -16.200f, 0.710f, 0.0f, 5 },
                },
                {
                    { 222.0f, -18.0f, 0.710f, 0.0f, 0 },
                    { 254.0f, 0.400f, 0.710f, 0.0f, 3 },
                    { 975.0f, 0.0f, 0.710f, 0.0f, 3 },
                    { 4852.0f, 0.0f, 0.710f, 0.0f, 3 },
                    { 20000.0f, -18.0f, 0.710f, 0.0f, 7 },
                },
                {
                    { 637.0f, -18.0f, 0.710f, 0.0f, 0 },
                    { 247.0f, 0.0f, 0.710f, 0.0f, 3 },
                    { 988.0f, 0.100f, 0.710f, 0.0f, 3 },
                    { 5130.0f, 0.0f, 0.710f, 0.0f, 3 },
                    { 20000.0f, 17.900f, 0.710f, 0.0f, 5 },
                },
                {
                    { 646.0f, -18.0f, 0.710f, 0.0f, 0 },
                    { 243.0f, 0.0f, 0.710f, 0.0f, 3 },
                    { 1067.0f, 0.500f, 0.710f, 0.0f, 3 },
                    { 5024.0f, 0.0f, 0.710f, 0.0f, 3 },
                    { 14509.0f, 0.0f, 0.710f, 0.0f, 5 },
                },
                {
                    { 26.0f, -18.0f, 0.710f, 0.0f, 0 },
                    { 37.0f, 0.900f, 0.710f, 0.0f, 3 },
                    { 1016.0f, 0.0f, 0.710f, 0.0f, 3 },
                    { 4852.0f, 0.0f, 0.710f, 0.0f, 3 },
                    { 7272.0f, -18.0f, 0.710f, 0.0f, 7 },
                },
                {
                    { 263.0f, -18.0f, 0.710f, 0.0f, 0 },
                    { 248.0f, 0.0f, 0.710f, 0.0f, 3 },
                    { 1002.0f, 0.0f, 0.710f, 0.0f, 3 },
                    { 4989.0f, 0.0f, 0.710f, 0.0f, 3 },
                    { 19450.0f, 0.0f, 0.710f, 0.0f, 5 },
                },
                {
                    { 637.0f, -18.0f, 0.710f, 0.0f, 0 },
                    { 248.0f, -0.400f, 0.710f, 0.0f, 3 },
                    { 988.0f, 0.0f, 0.710f, 0.0f, 3 },
                    { 5024.0f, 0.0f, 0.710f, 0.0f, 3 },
                    { 11934.0f, 0.0f, 0.710f, 0.0f, 5 },
                },
                {
                    { 1236.0f, -18.0f, 0.710f, 0.0f, 0 },
                    { 252.0f, 0.0f, 0.710f, 0.0f, 3 },
                    { 988.0f, 0.0f, 0.710f, 0.0f, 3 },
                    { 4920.0f, 0.0f, 0.710f, 0.0f, 3 },
                    { 11286.0f, 0.0f, 0.710f, 0.0f, 5 },
                },
            };
            const BandAnchor guideClean[10][5] {
                {
                    { 57.0f, 0.300f, 0.710f, 0.0f, 3 },
                    { 50.0f, 13.400f, 0.420f, 0.0f, 3 },
                    { 995.0f, -0.200f, 0.710f, 0.0f, 3 },
                    { 3594.0f, 4.400f, 0.710f, 0.0f, 3 },
                    { 12018.0f, 0.0f, 0.710f, 0.0f, 5 },
                },
                {
                    { 79.0f, 0.0f, 0.710f, 0.0f, 3 },
                    { 158.0f, 10.0f, 0.680f, 0.0f, 3 },
                    { 791.0f, 2.800f, 0.710f, 0.0f, 3 },
                    { 4989.0f, 13.300f, 0.710f, 0.0f, 3 },
                    { 11934.0f, 0.100f, 0.710f, 0.0f, 5 },
                },
                {
                    { 80.0f, 0.0f, 0.710f, 0.0f, 3 },
                    { 315.0f, 4.800f, 0.710f, 0.0f, 3 },
                    { 5130.0f, 7.900f, 0.710f, 0.0f, 3 },
                    { 5059.0f, 0.0f, 0.710f, 0.0f, 3 },
                    { 11851.0f, 0.0f, 0.710f, 0.0f, 5 },
                },
                {
                    { 80.0f, 0.0f, 0.710f, 0.0f, 3 },
                    { 380.0f, 6.900f, 0.710f, 0.0f, 3 },
                    { 968.0f, 0.0f, 0.710f, 0.0f, 3 },
                    { 6281.0f, 6.600f, 0.710f, 0.0f, 3 },
                    { 11687.0f, 0.0f, 0.710f, 0.0f, 5 },
                },
                {
                    { 80.0f, 0.0f, 0.710f, 0.0f, 3 },
                    { 247.0f, 0.0f, 0.710f, 0.0f, 3 },
                    { 896.0f, 0.0f, 0.710f, 0.0f, 3 },
                    { 3423.0f, 5.0f, 0.710f, 0.0f, 3 },
                    { 12018.0f, 0.0f, 0.710f, 0.0f, 5 },
                },
                {
                    { 80.0f, 0.0f, 0.710f, 0.0f, 3 },
                    { 245.0f, 0.0f, 0.710f, 0.0f, 3 },
                    { 4220.0f, 2.500f, 0.710f, 0.0f, 3 },
                    { 10823.0f, 3.100f, 0.710f, 0.0f, 3 },
                    { 11687.0f, 0.0f, 0.710f, 0.0f, 5 },
                },
                {
                    { 78.0f, 0.0f, 0.710f, 0.0f, 3 },
                    { 53.0f, 10.300f, 0.710f, 6.0f, 3 },
                    { 194.0f, 2.900f, 0.710f, 0.0f, 3 },
                    { 1316.0f, 7.800f, 0.710f, 0.0f, 3 },
                    { 11606.0f, 0.0f, 0.710f, 0.0f, 5 },
                },
                {
                    { 77.0f, 0.0f, 0.710f, 0.0f, 3 },
                    { 1668.0f, 0.0f, 0.710f, 0.0f, 3 },
                    { 5349.0f, 4.300f, 0.710f, 0.0f, 3 },
                    { 4954.0f, 0.0f, 0.710f, 0.0f, 3 },
                    { 11606.0f, 0.0f, 0.710f, 0.0f, 5 },
                },
                {
                    { 81.0f, 0.0f, 0.710f, 0.0f, 3 },
                    { 243.0f, 0.0f, 0.710f, 0.0f, 3 },
                    { 1634.0f, 1.400f, 0.710f, 0.0f, 3 },
                    { 4047.0f, 4.600f, 0.710f, 0.0f, 3 },
                    { 11851.0f, 0.100f, 0.710f, 0.0f, 5 },
                },
                {
                    { 80.0f, -0.200f, 0.710f, 0.0f, 3 },
                    { 250.0f, 0.0f, 0.710f, 0.0f, 3 },
                    { 1589.0f, 2.400f, 0.710f, 0.0f, 3 },
                    { 4190.0f, 3.800f, 0.710f, 0.0f, 3 },
                    { 11445.0f, 0.0f, 0.710f, 0.0f, 5 },
                },
            };
            const BandAnchor guideResonance[10][5] {
                {
                    { 59.0f, 0.0f, 0.710f, 0.0f, 3 },
                    { 148.0f, 2.400f, 0.990f, 0.0f, 3 },
                    { 405.0f, 1.700f, 1.640f, 0.0f, 3 },
                    { 7689.0f, 0.0f, 0.710f, 0.0f, 3 },
                    { 11606.0f, 0.0f, 0.710f, 0.0f, 5 },
                },
                {
                    { 81.0f, 0.0f, 0.710f, 0.0f, 3 },
                    { 402.0f, -1.900f, 1.080f, 0.0f, 3 },
                    { 2553.0f, -1.900f, 0.710f, 0.0f, 3 },
                    { 7272.0f, 0.400f, 0.710f, 0.0f, 3 },
                    { 12358.0f, 0.0f, 0.710f, 0.0f, 5 },
                },
                {
                    { 80.0f, 0.0f, 0.710f, 0.0f, 3 },
                    { 598.0f, -2.0f, 0.710f, 0.0f, 3 },
                    { 1024.0f, 0.0f, 0.710f, 0.0f, 3 },
                    { 5094.0f, 0.0f, 0.710f, 0.0f, 3 },
                    { 11687.0f, 0.0f, 0.710f, 0.0f, 5 },
                },
                {
                    { 80.0f, 0.0f, 0.710f, 0.0f, 3 },
                    { 250.0f, 0.0f, 0.710f, 0.0f, 3 },
                    { 995.0f, 0.0f, 0.710f, 0.0f, 3 },
                    { 3774.0f, -3.500f, 0.710f, 0.0f, 3 },
                    { 11606.0f, 0.0f, 0.710f, 0.0f, 5 },
                },
                {
                    { 81.0f, 0.0f, 0.710f, 0.0f, 3 },
                    { 250.0f, 0.0f, 0.710f, 0.0f, 3 },
                    { 1009.0f, 0.0f, 0.710f, 0.0f, 3 },
                    { 4249.0f, -3.100f, 0.710f, 0.0f, 3 },
                    { 11769.0f, 0.0f, 0.710f, 0.0f, 5 },
                },
                {
                    { 80.0f, 0.0f, 0.710f, 0.0f, 3 },
                    { 255.0f, 0.0f, 0.710f, 0.0f, 3 },
                    { 1764.0f, -3.100f, 0.710f, 0.0f, 3 },
                    { 4954.0f, 0.0f, 0.710f, 0.0f, 3 },
                    { 12358.0f, 0.0f, 0.710f, 0.0f, 5 },
                },
                {
                    { 80.0f, 0.0f, 0.710f, 0.0f, 3 },
                    { 236.0f, 2.500f, 0.710f, 0.0f, 3 },
                    { 995.0f, 0.0f, 0.710f, 0.0f, 3 },
                    { 4818.0f, 0.0f, 0.710f, 0.0f, 3 },
                    { 11525.0f, 0.0f, 0.710f, 0.0f, 5 },
                },
                {
                    { 80.0f, 0.0f, 0.710f, 0.0f, 3 },
                    { 884.0f, 7.500f, 6.040f, 0.0f, 3 },
                    { 3696.0f, -3.500f, 4.360f, 0.0f, 3 },
                    { 4989.0f, 0.0f, 0.710f, 0.0f, 3 },
                    { 11934.0f, 0.0f, 0.710f, 0.0f, 5 },
                },
                {
                    { 81.0f, 0.0f, 0.710f, 0.0f, 3 },
                    { 1227.0f, 7.700f, 5.520f, 0.0f, 3 },
                    { 2381.0f, -5.100f, 3.210f, 0.0f, 3 },
                    { 4818.0f, 0.0f, 0.710f, 0.0f, 3 },
                    { 11851.0f, 0.0f, 0.710f, 0.0f, 5 },
                },
                {
                    { 80.0f, 0.0f, 0.710f, 0.0f, 3 },
                    { 1298.0f, 5.100f, 3.830f, 0.0f, 3 },
                    { 2738.0f, 5.500f, 3.550f, 0.0f, 3 },
                    { 4885.0f, 0.0f, 0.710f, 0.0f, 3 },
                    { 11769.0f, 0.0f, 0.710f, 0.0f, 5 },
                },
            };
            for (int band = 0; band < 5; ++band)
            {
                tone[band] = guideTone[beatRole][band];
                clean[band] = guideClean[beatRole][band];
                resonance[band] = guideResonance[beatRole][band];
            }

            // Make the photographed guide anchor slot 0 exact. Other slots vary
            // tone, cleanup depth and resonance frequency without changing roles.
            const float moduleFreq = freqScale[slot];
            // Snare Tone Shape is intentionally byte-for-byte equivalent in
            // parameter intent to the Normal Beat EQ guide: no preset offsets,
            // character offsets, frequency scaling or Q scaling may overwrite it.
            const bool snareRole = (beatRole == 1);
            writeModule(0, tone,
                snareRole ? 1.0f : moduleFreq,
                snareRole ? 0.0f : toneGainOffset[slot],
                snareRole ? 1.0f : qScale[slot], false);
            writeModule(1, clean, moduleFreq, cleanDepth[slot], qScale[slot], true);
            writeModule(5, resonance, moduleFreq, cleanDepth[slot] * 0.35f, qScale[slot], false);
            if (!snareRole)
                applyProEqCharacter(0, tone, slot);
            applyProEqCharacter(1, clean, slot);
            applyProEqCharacter(5, resonance, slot);

            // Role-aware Beat Pro mix shaping. These are starting curves:
            // kick = transient/body with low-mid cleanup; melodies = vocal
            // pocket and reduced masking. Preset-slot offsets remain audible.
            const float slotTone = characterFocus[slot] * 0.12f;
            if (beatRole == 0) // Kick: punch, weight and less boxiness.
            {
                set("proEq0Band1Freq", 72.0f);
                set("proEq0Band1Gain", 1.2f + slotTone);
                set("proEq0Band2Freq", 105.0f);
                set("proEq0Band2Gain", 0.5f + characterBody[slot] * 0.10f);
                set("proEq0Band3Freq", 320.0f);
                set("proEq0Band3Gain", -1.4f - std::abs(characterFocus[slot]) * 0.10f);
                set("proEq1Band2Freq", 280.0f);
                set("proEq1Band2Gain", -1.0f - std::abs(characterBody[slot]) * 0.10f);
                set("proEq1Band2Q", 1.10f);
                set("transient", juce::jlimit(0.0f, 1.0f, 0.24f + slot * 0.02f));
            }
            else if (beatRole == 1) // Snare: Tone Shape remains identical to the Normal EQ guide.
            {
                // Do not overwrite the Tone Shape guide anchors here. The old
                // 190/220 Hz overrides fought the HPF/low-shelf guide and made
                // the module behave unlike the Normal Beat EQ.
                set("proEq1Band2Freq", 700.0f);
                set("proEq1Band2Gain", -1.0f - std::abs(characterFocus[slot]) * 0.08f);
                set("proEq1Band2Q", 1.10f);
                set("proEq5Band3Freq", 5200.0f);
                set("proEq5Band3Gain", -0.8f - std::abs(characterPresence[slot]) * 0.08f);
                set("proEq5Band3Q", 1.35f);
            }
            else if (beatRole == 6) // 808/Bass: solid fundamental and audible harmonics without masking kick.
            {
                set("proEq0Band1Freq", 55.0f);
                set("proEq0Band1Gain", 0.8f + slotTone * 0.20f);
                set("proEq0Band2Freq", 110.0f);
                set("proEq0Band2Gain", 0.4f + characterBody[slot] * 0.08f);
                set("proEq0Band3Freq", 260.0f);
                set("proEq0Band3Gain", -1.2f - std::abs(characterFocus[slot]) * 0.08f);
                set("proEq1Band2Freq", 220.0f);
                set("proEq1Band2Gain", -1.0f - std::abs(characterFocus[slot]) * 0.06f);
                set("proEq1Band2Q", 1.05f);
            }
            else if (beatRole == 7) // Main Melody: open a center vocal pocket, retain definition.
            {
                set("proEq0Band1Freq", 280.0f);
                set("proEq0Band1Gain", -0.8f + slotTone * 0.30f);
                set("proEq0Band2Freq", 1800.0f);
                set("proEq0Band2Gain", 0.5f + characterPresence[slot] * 0.20f);
                set("proEq1Band2Freq", 3200.0f);
                set("proEq1Band2Gain", -1.4f - std::abs(characterFocus[slot]) * 0.12f);
                set("proEq1Band2Q", 1.15f);
                set("proEq5Band3Freq", 4200.0f);
                set("proEq5Band3Gain", -0.8f - std::abs(characterPresence[slot]) * 0.10f);
                set("proEq5Band3Q", 1.40f);
            }
            else if (beatRole == 8) // Melody Layer 2: slightly deeper vocal pocket.
            {
                set("proEq0Band1Freq", 350.0f);
                set("proEq0Band1Gain", -1.0f + slotTone * 0.25f);
                set("proEq0Band2Freq", 2200.0f);
                set("proEq0Band2Gain", 0.2f + characterPresence[slot] * 0.15f);
                set("proEq1Band2Freq", 2800.0f);
                set("proEq1Band2Gain", -1.7f - std::abs(characterFocus[slot]) * 0.12f);
                set("proEq1Band2Q", 1.20f);
                set("proEq5Band3Freq", 3600.0f);
                set("proEq5Band3Gain", -1.0f - std::abs(characterPresence[slot]) * 0.10f);
                set("proEq5Band3Q", 1.45f);
            }
            else if (beatRole == 9) // Melody Layer 3: deeper support-layer carve, softer presence.
            {
                set("proEq0Band1Freq", 420.0f);
                set("proEq0Band1Gain", -1.2f + slotTone * 0.20f);
                set("proEq0Band2Freq", 2500.0f);
                set("proEq0Band2Gain", 0.0f + characterPresence[slot] * 0.10f);
                set("proEq1Band2Freq", 3000.0f);
                set("proEq1Band2Gain", -2.0f - std::abs(characterFocus[slot]) * 0.12f);
                set("proEq1Band2Q", 1.25f);
                set("proEq5Band3Freq", 3900.0f);
                set("proEq5Band3Gain", -1.2f - std::abs(characterPresence[slot]) * 0.10f);
                set("proEq5Band3Q", 1.50f);
            }

            // User-confirmed fixed guide corrections. These selected bands stay
            // identical across all ten Beat Pro voicings (no variation offsets).
            auto setBeatProBand = [&](int module, int band, float hz, float gainDb,
                                      float q, float dynamicDb, int filterType = -1)
            {
                const auto prefix = "proEq" + juce::String(module) + "Band" + juce::String(band);
                set(prefix + "Freq", hz);
                set(prefix + "Gain", gainDb);
                if (q >= 0.0f) set(prefix + "Q", q);
                if (dynamicDb >= 0.0f) set(prefix + "Dynamic", dynamicDb);
                if (filterType >= 0) set(prefix + "Type", (float)filterType);
            };
            switch (beatRole)
            {
                case 0: // Kick — Resonance Bands 2 and 3.
                    setBeatProBand(5, 1, 148.0f, -2.4f, 0.99f, 0.0f);
                    setBeatProBand(5, 2, 405.0f, -1.7f, 1.64f, 0.0f);
                    break;
                case 2: // Percussion — Tone Shape Band 2.
                    setBeatProBand(0, 1, 422.0f, -8.5f, -1.0f, -1.0f);
                    break;
                case 4: // Open Hat — Tone Shape Band 5.
                    setBeatProBand(0, 4, 20000.0f, -18.0f, 0.71f, 0.0f);
                    break;
                case 6: // 808 / Bass — Resonance Band 2.
                    setBeatProBand(5, 1, 236.0f, -2.5f, -1.0f, -1.0f);
                    break;
                case 7: // Main Melody — Static Clean Band 2; Resonance Band 2.
                    setBeatProBand(1, 1, 1668.0f, 3.1f, -1.0f, -1.0f);
                    setBeatProBand(5, 1, 884.0f, -7.5f, 6.04f, 0.0f);
                    break;
                case 8: // Melody Layer 2 — Resonance Band 2.
                    setBeatProBand(5, 1, 1227.0f, -7.7f, 5.52f, 0.0f);
                    break;
                case 9: // Melody Layer 3 — Resonance Bands 2 and 3.
                    setBeatProBand(5, 1, 1298.0f, -5.1f, 3.83f, 0.0f);
                    setBeatProBand(5, 2, 2738.0f, -5.5f, 3.55f, 0.0f);
                    break;
                default:
                    break;
            }

            // PRO MODE FIX GUIDE 2 — authoritative melody role curves.
            // Slot 0 exactly matches the supplied screenshots. Slots 1–9 retain
            // the same role identity but receive controlled, audible variations.
            if (beatRole >= 7 && beatRole <= 9)
            {
                const BandAnchor melodyGuide[3][3][5] =
                {
                    { // Main Melody: Tone Shape, Static Clean, Resonance
                        { {100.0f,-18.0f,0.71f,0.0f,0}, {272.0f,0.0f,0.71f,0.0f,3}, {1814.0f,0.0f,0.71f,0.0f,3}, {4989.0f,0.0f,0.71f,0.0f,3}, {17887.0f,0.0f,0.71f,0.0f,5} },
                        { {80.0f,0.0f,0.71f,0.0f,3}, {1657.0f,3.3f,0.71f,0.0f,3}, {3148.0f,-1.4f,1.15f,0.0f,3}, {4989.0f,0.0f,0.71f,0.0f,3}, {11687.0f,0.0f,0.71f,0.0f,5} },
                        { {80.0f,0.0f,0.71f,0.0f,3}, {830.0f,-18.0f,6.04f,0.0f,3}, {1739.0f,-18.0f,4.36f,0.0f,3}, {4161.0f,-0.7f,1.40f,0.0f,3}, {11687.0f,0.0f,0.71f,0.0f,5} }
                    },
                    { // Melody Layer 2
                        { {206.0f,-18.0f,0.71f,0.0f,0}, {350.0f,-0.6f,0.71f,0.0f,3}, {2145.0f,0.0f,0.71f,0.0f,3}, {4989.0f,0.0f,0.71f,0.0f,3}, {11769.0f,0.0f,0.71f,0.0f,5} },
                        { {79.0f,0.0f,0.71f,0.0f,3}, {250.0f,0.0f,0.71f,0.0f,3}, {1090.0f,0.0f,1.20f,0.0f,3}, {3963.0f,4.6f,0.71f,0.0f,3}, {6877.0f,3.4f,0.71f,0.0f,5} },
                        { {82.0f,0.0f,0.71f,0.0f,3}, {1253.0f,-18.0f,6.14f,0.0f,3}, {4047.0f,-18.0f,6.24f,0.0f,3}, {6877.0f,0.0f,1.45f,0.0f,3}, {12272.0f,0.0f,0.71f,0.0f,5} }
                    },
                    { // Melody Layer 3
                        { {558.0f,-18.0f,0.71f,0.0f,0}, {737.0f,-5.1f,0.71f,0.0f,3}, {2483.0f,0.1f,0.71f,0.0f,3}, {4920.0f,0.0f,0.71f,0.0f,3}, {10823.0f,0.0f,0.71f,0.0f,5} },
                        { {80.0f,0.0f,0.71f,0.0f,3}, {247.0f,0.0f,0.71f,0.0f,3}, {995.0f,0.0f,1.25f,0.0f,3}, {4103.0f,4.0f,0.71f,0.0f,3}, {10975.0f,0.0f,0.71f,0.0f,5} },
                        { {80.0f,0.0f,0.75f,0.0f,3}, {1244.0f,-18.0f,7.57f,0.0f,3}, {2348.0f,-3.9f,8.00f,0.0f,3}, {3908.0f,-1.1f,1.50f,0.0f,3}, {11445.0f,-0.1f,0.75f,0.0f,5} }
                    }
                };
                const int melodyIndex = beatRole - 7;
                const float toneDelta[10]  { 0.0f,-0.9f,0.8f,-0.5f,1.0f,-1.1f,0.5f,-0.7f,1.2f,0.0f };
                const float cleanDelta[10] { 0.0f,-0.5f,0.6f,-0.8f,0.9f,-0.3f,0.5f,-0.6f,0.8f,0.0f };
                const float resDelta[10]   { 0.0f,-0.6f,0.5f,-0.8f,0.7f,-0.4f,0.4f,-0.5f,0.9f,0.0f };
                const float freqDelta[10]  { 1.0f,0.965f,1.045f,0.94f,1.06f,0.98f,1.025f,0.955f,1.05f,1.0f };
                const float qDelta[10]     { 1.0f,1.08f,0.92f,1.15f,0.88f,1.04f,0.96f,1.12f,0.90f,1.0f };
                for (int moduleIndex = 0; moduleIndex < 3; ++moduleIndex)
                    for (int band = 0; band < 5; ++band)
                    {
                        const auto& a = melodyGuide[melodyIndex][moduleIndex][band];
                        const bool edge = (a.type == 0 || a.type == 1 || a.type == 6 || a.type == 7);
                        float hz = a.hz;
                        float gain = a.gain;
                        float q = a.q;
                        if (slot > 0)
                        {
                            if (!edge && band > 0) hz *= freqDelta[slot];
                            const float delta = moduleIndex == 0 ? toneDelta[slot]
                                : (moduleIndex == 1 ? cleanDelta[slot] : resDelta[slot]);
                            if (band > 0 && (std::abs(a.gain) > 0.05f || (moduleIndex == 1 && a.gain == 0.0f)))
                                gain += delta * (moduleIndex == 2 && a.gain < -6.0f ? 0.45f : 1.0f);
                            q = juce::jlimit(0.2f, 8.0f, q * qDelta[slot]);
                        }
                        const int module = (moduleIndex == 0 ? 0 : (moduleIndex == 1 ? 1 : 5));
                        setBeatProBand(module, band + 1, hz, gain, q, a.dynamicDb, a.type);
                    }

            }

            set("threshold", juce::jlimit(-40.0f, -6.0f, compThreshold[beatRole] + thresholdShift[slot]));
            set("ratio", juce::jlimit(1.0f, 8.0f, compRatio[beatRole] + ratioOffset[slot]));
            set("attack", juce::jlimit(1.0f, 60.0f, compAttack[beatRole] * attackScale[slot]));
            set("release", juce::jlimit(20.0f, 250.0f, compRelease[beatRole] * releaseScale[slot]));
            // Transient enhancement is deliberately strongest on snare and
            // restrained on sub-bass to avoid clicks and exaggerated low end.
            if (beatRole == 1) set("transient", juce::jlimit(0.0f, 1.0f, 0.22f + slot * 0.012f));
            else if (beatRole == 6) set("transient", juce::jlimit(0.0f, 1.0f, 0.08f + slot * 0.006f));
            else if (beatRole == 0) set("transient", juce::jlimit(0.0f, 1.0f, 0.26f + slot * 0.012f));
            set("drive", juce::jlimit(0.0f, 24.0f, satDrive[beatRole] + driveOffset[slot]));
            set("tone", juce::jlimit(-1.0f, 1.0f, satTone[beatRole] + toneGainOffset[slot] * 0.05f));
            set("satMix", juce::jlimit(0.0f, 1.0f, satMix[beatRole] + mixOffset[slot]));
            // Restore the Melody Pro Fix Guide 2 saturator voicings after the
            // generic role array so the pictured first preset is exact.
            if (proBeat && beatRole >= 7 && beatRole <= 9)
            {
                const int melodyIndex = beatRole - 7;
                const float baseDrive[3] { 6.7f, 3.7f, 4.2f };
                const float baseTone[3]  { 0.10f, 0.35f, 0.37f };
                const float baseMix[3]   { 0.58f, 0.28f, 0.22f };
                const float driveDelta[10] { 0.0f,-0.8f,1.2f,-0.5f,1.8f,-1.0f,0.5f,-0.3f,1.0f,0.0f };
                const float mixDelta[10]   { 0.0f,-0.08f,0.10f,-0.06f,0.12f,-0.10f,0.04f,-0.04f,0.08f,0.0f };
                set("drive", juce::jlimit(0.0f, 24.0f, baseDrive[melodyIndex] + driveDelta[slot]));
                set("tone", baseTone[melodyIndex] + (slot == 0 ? 0.0f : toneGainOffset[slot] * 0.04f));
                set("satMix", juce::jlimit(0.0f, 1.0f, baseMix[melodyIndex] + mixDelta[slot]));
            }
            // Kick, Percussion, Closed Hat and Open Hat Pro presets must retain
            // the requested 100% width in every variation. Snare keeps its
            // existing narrower 40% treatment; other roles retain variation.
            const bool forceFullWidth = (beatRole == 0 || beatRole == 2
                || beatRole == 3 || beatRole == 4);
            float presetWidth = forceFullWidth ? 1.0f
                : roleWidth[beatRole] + (slot == 1 ? -0.04f : (slot == 4 ? 0.04f : 0.0f));
            // Snare Pro is intentionally narrower: fixed 40% stereo width
            // across every Snare Pro preset, independent of preset variation.
            if (proBeat && beatRole == 1)
                presetWidth = 0.40f;
            set("width", juce::jlimit(0.0f, 2.0f, presetWidth));
            set("leftPan", rolePanL[beatRole]);
            set("rightPan", rolePanR[beatRole]);
            set("inputGain", 0.0f); set("utilityGain", 0.0f); set("ceiling", -1.0f); set("limitRelease", 250.0f);
            set("drumDrive", 0.0f); set("drumBoom", 0.0f); set("drumDamp", 9200.0f);

            // User-approved SNARE PRO FIX reference: apply exact values LAST so
            // preset-slot variation and generic role shaping cannot overwrite
            // them. Only the specifically requested EQ bands are touched.
            if (proBeat && beatRole == 1)
            {
                // Tone Shape: Band 1 only. Preserve Bands 2, 3, 4 and 5.
                setBeatProBand(0, 1, 55.0f, -18.0f, 0.71f, 0.0f);

                // SNARE PRO FIX 2 — Static Clean: exact five-band reference.
                // All values are locked across every Snare Pro preset.
                setBeatProBand(1, 1, 80.0f, 0.0f, 0.71f, 0.0f);
                setBeatProBand(1, 2, 319.0f, 12.4f, 0.71f, 0.0f);
                setBeatProBand(1, 3, 1009.0f, 0.0f, 0.68f, 0.0f);
                setBeatProBand(1, 4, 5024.0f, 7.9f, 0.71f, 0.0f);
                setBeatProBand(1, 5, 12102.0f, 0.0f, 0.71f, 0.0f);

                // SNARE PRO FIX 2 — Resonance: exact five-band reference.
                setBeatProBand(5, 1, 79.0f, 0.0f, 0.71f, 0.0f);
                setBeatProBand(5, 2, 241.0f, 0.0f, 0.71f, 0.0f);
                setBeatProBand(5, 3, 535.0f, -1.2f, 1.08f, 0.0f);
                setBeatProBand(5, 4, 2432.0f, -1.4f, 0.71f, 0.0f);
                setBeatProBand(5, 5, 6413.0f, 0.0f, 0.71f, 0.0f);

                // Compressor reference.
                set("threshold", -6.0f);
                set("ratio", 4.0f);
                set("attack", 15.0f);
                set("release", 100.0f);

                // Saturator reference.
                set("drive", 7.0f);
                set("tone", 0.20f);
                set("satMix", 1.00f);

                // Pan & Width reference.
                set("width", 0.40f);
                set("leftPan", 0.0f);
                set("rightPan", 0.0f);
            }

            // KICK PRO + 808/BASS PRO FIX GUIDE.
            // Apply the supplied reference values last, after all generic role
            // and preset-slot shaping, so every preset slot matches the guide.
            // Only Kick (role 0) and 808/Bass (role 6) are affected.
            if (proBeat && (beatRole == 0 || beatRole == 6))
            {
                const bool kickRole = (beatRole == 0);
                if (kickRole)
                {
                    // KICK PRO — Tone Shape (Band 1 HPF, Band 5 high-cut).
                    setBeatProBand(0, 1, 30.0f, -18.0f, 0.71f, 0.0f, 0);
                    setBeatProBand(0, 2, 30.0f, 15.9f, 0.20f, 0.0f, 3);
                    setBeatProBand(0, 3, 103.0f, 0.6f, 0.71f, 0.0f, 3);
                    setBeatProBand(0, 4, 315.0f, -0.7f, 0.71f, 0.0f, 3);
                    setBeatProBand(0, 5, 2332.0f, -18.0f, 0.71f, 0.0f, 7);

                    // KICK PRO — Static Clean.
                    setBeatProBand(1, 1, 24.0f, 0.0f, 0.71f, 0.0f, 3);
                    setBeatProBand(1, 2, 39.0f, 12.9f, 0.42f, 0.0f, 3);
                    setBeatProBand(1, 3, 317.0f, -0.1f, 1.10f, 0.0f, 3);
                    setBeatProBand(1, 4, 1219.0f, 0.0f, 0.71f, 0.0f, 3);
                    setBeatProBand(1, 5, 12358.0f, 0.0f, 0.71f, 0.0f, 3);

                    // KICK PRO — Resonance.
                    setBeatProBand(5, 1, 59.0f, -0.1f, 0.65f, 0.0f, 3);
                    setBeatProBand(5, 2, 149.0f, -2.6f, 0.99f, 0.0f, 3);
                    setBeatProBand(5, 3, 405.0f, -2.1f, 1.64f, 0.0f, 3);
                    setBeatProBand(5, 4, 1262.0f, -12.9f, 0.65f, 0.0f, 3);
                    setBeatProBand(5, 5, 11769.0f, 0.0f, 0.65f, 0.0f, 3);

                    // KICK PRO — Saturator.
                    set("drive", 10.0f);
                    set("tone", 0.0f);
                    set("satMix", 1.0f);
                }
                else
                {
                    // 808/BASS PRO — Tone Shape (Band 1 HPF, Band 5 high-cut).
                    setBeatProBand(0, 1, 35.0f, -18.0f, 0.96f, 0.0f, 0);
                    setBeatProBand(0, 2, 77.0f, -1.1f, 0.20f, 0.0f, 3);
                    setBeatProBand(0, 3, 578.0f, 0.1f, 0.71f, 0.0f, 3);
                    setBeatProBand(0, 4, 5349.0f, 0.1f, 1.33f, 0.0f, 3);
                    setBeatProBand(0, 5, 12976.0f, -18.0f, 0.71f, 0.0f, 7);

                    // 808/BASS PRO — Static Clean.
                    setBeatProBand(1, 1, 40.0f, 0.0f, 0.71f, 0.0f, 3);
                    setBeatProBand(1, 2, 62.0f, 12.9f, 0.71f, 4.2f, 3);
                    setBeatProBand(1, 3, 254.0f, 2.0f, 0.71f, 0.0f, 3);
                    setBeatProBand(1, 4, 513.0f, 4.9f, 0.71f, 0.0f, 3);
                    setBeatProBand(1, 5, 11934.0f, 0.0f, 0.71f, 0.0f, 3);

                    // 808/BASS PRO — Resonance.
                    setBeatProBand(5, 1, 79.0f, 0.0f, 0.71f, 0.0f, 3);
                    setBeatProBand(5, 2, 250.0f, 0.0f, 0.71f, 0.0f, 3);
                    setBeatProBand(5, 3, 995.0f, 0.0f, 0.71f, 0.0f, 3);
                    setBeatProBand(5, 4, 6237.0f, -13.5f, 1.24f, 0.0f, 3);
                    setBeatProBand(5, 5, 12102.0f, -0.1f, 0.71f, 0.0f, 3);

                    // 808/BASS PRO — Saturator.
                    set("drive", 3.0f);
                    set("tone", 0.0f);
                    set("satMix", 0.35f);
                }
            }

            // Distinct audible voicings for the three core drum/bass roles.
            // Slot 0 remains the exact guide reference. Slots 1-9 add restrained,
            // musical differences so users can hear and choose the character.
            if (proBeat && (beatRole == 0 || beatRole == 1 || beatRole == 6))
            {
                const int s = juce::jlimit(0, 9, slot);
                if (s > 0)
                {
                    if (beatRole == 0) // Kick: sub, punch, tight, round, attack, clean, deep, dry, club.
                    {
                        const float lowGain[10]  { 0.0f, -1.8f, 0.8f, 1.5f, -0.8f, 0.3f, 1.2f, -1.0f, 2.0f, 0.0f };
                        const float punchGain[10]{ 0.0f,  1.8f, 0.2f, 0.8f,  2.2f, 0.0f, 0.6f, -0.8f, 1.4f, 0.5f };
                        const float lowFreq[10]  { 0.0f,  4.0f,-5.0f, 3.0f,  0.0f,-2.0f, 5.0f,-3.0f, 2.0f, 0.0f };
                        const float atk[10]      { 0.0f, -2.0f, 3.0f, 4.0f, -5.0f, 1.0f, 0.0f, 5.0f,-3.0f, 0.0f };
                        const float drive[10]    { 0.0f,  1.0f,-1.5f,-0.5f, 2.0f,-1.0f, 0.5f,-2.0f, 2.5f, 0.0f };
                        set("proEq1Band2Gain", 12.9f + lowGain[s]);
                        set("proEq1Band2Freq", juce::jlimit(30.0f, 100.0f, 39.0f + lowFreq[s]));
                        set("proEq0Band3Gain", 0.6f + punchGain[s]);
                        set("proEq0Band3Freq", juce::jlimit(70.0f, 180.0f, 103.0f + lowFreq[s] * 2.0f));
                        set("attack", juce::jlimit(1.0f, 60.0f, 15.0f + atk[s]));
                        set("transient", juce::jlimit(0.0f, 1.0f, 0.26f + (float)s * 0.035f));
                        set("drive", juce::jlimit(0.0f, 24.0f, 10.0f + drive[s]));
                        set("satMix", juce::jlimit(0.0f, 1.0f, 1.0f - (s == 3 ? 0.20f : (s == 7 ? 0.35f : 0.0f))));
                    }
                    else if (beatRole == 1) // Snare: crack, body, tight snap, warm, bright, dense, dry, smooth.
                    {
                        const float body[10]    { 0.0f, -1.5f, 2.0f, -0.5f, 0.0f, 1.2f, -1.0f, 0.5f, -0.8f, 0.0f };
                        const float crack[10]   { 0.0f,  1.0f,-0.5f, 0.0f, 2.0f, 0.8f,-1.0f, 0.5f,-0.5f, 0.0f };
                        const float res3[10]    { 0.0f, -0.3f, 0.4f,-0.2f, 0.0f,-0.5f, 0.2f,-0.1f, 0.3f, 0.0f };
                        const float atk[10]     { 0.0f, -2.0f, 1.0f, 3.0f,-3.0f, 0.0f, 4.0f,-1.0f, 2.0f, 0.0f };
                        const float drive[10]   { 0.0f, -1.0f, 0.5f,-0.5f, 1.5f, 1.0f,-1.5f,-0.5f, 0.8f, 0.0f };
                        set("proEq1Band2Gain", 12.4f + body[s]);
                        set("proEq1Band4Gain", 7.9f + crack[s]);
                        set("proEq5Band3Gain", -1.2f + res3[s]);
                        set("attack", juce::jlimit(1.0f, 60.0f, 15.0f + atk[s]));
                        set("transient", juce::jlimit(0.0f, 1.0f, 0.22f + (float)s * 0.025f));
                        set("drive", juce::jlimit(0.0f, 24.0f, 7.0f + drive[s]));
                        set("satMix", juce::jlimit(0.0f, 1.0f, 1.0f - (s == 6 ? 0.30f : (s == 8 ? 0.15f : 0.0f))));
                    }
                    else // 808/Bass: clean sub, harmonics, punch, sustain, growl, mono, deep, drill, dense.
                    {
                        const float subGain[10]  { 0.0f, -1.5f, 0.5f, 1.0f, -0.5f, 0.0f, 2.0f, -1.0f, 0.8f, 0.0f };
                        const float harmGain[10] { 0.0f,  2.0f, 4.0f, 0.5f,  3.5f,-1.0f, 1.0f, 2.5f, 4.5f, 0.0f };
                        const float harmFreq[10] { 0.0f, 150.0f,220.0f,-80.0f,300.0f,-120.0f,80.0f,180.0f,400.0f,0.0f };
                        const float drive[10]   { 0.0f, -0.8f, 2.0f,-1.0f, 3.0f,-1.5f, 0.5f, 1.5f, 3.5f,0.0f };
                        const float mix[10]     { 0.0f, -0.10f,0.15f,-0.10f,0.20f,-0.15f,0.0f,0.10f,0.20f,0.0f };
                        set("proEq1Band2Gain", 12.9f + subGain[s]);
                        set("proEq1Band3Gain", 2.0f + harmGain[s]);
                        set("proEq1Band4Freq", juce::jlimit(250.0f, 1200.0f, 513.0f + harmFreq[s]));
                        set("drive", juce::jlimit(0.0f, 24.0f, 3.0f + drive[s]));
                        set("satMix", juce::jlimit(0.0f, 1.0f, 0.35f + mix[s]));
                        set("transient", juce::jlimit(0.0f, 1.0f, 0.08f + (float)s * 0.012f));
                    }
                }
            }
        }
        else
        {
            // Vocal Pro guide anchors. Main lead is firm/centered; Layer 2 is
            // gentler, slightly offset and less saturated to sit behind the lead.
            const bool layerTwo = role == 2;
            const int vocalRole = layerTwo ? 1 : 0;
            const float compThreshold[2] { -12.0f, -17.0f };
            const float compRatio[2] { 3.5f, 3.2f };
            const float compAttack[2] { 20.0f, 14.0f };
            const float compRelease[2] { 110.0f, 95.0f };
            // Slightly firmer lead density; keep Layer 2 softer behind the lead.
            const float satDrive[2] { 3.4f, 2.5f };
            const float satTone[2] { 0.30f, 0.25f };
            const float satMix[2] { 0.36f, 0.35f };
            const float width[2] { 1.0f, 0.80f };
            const float panL[2] { 0.0f, -0.20f };
            const float panR[2] { 0.0f, 0.20f };

            BandAnchor tone[5] {
                { layerTwo ? 331.0f : 111.0f, -18.0f, 0.71f, 0.0f, 0 },
                { layerTwo ? 517.0f : 250.0f, layerTwo ? 8.9f : 1.4f, layerTwo ? 0.49f : 0.71f, 0.0f, 3 },
                { layerTwo ? 2000.0f : 632.0f, layerTwo ? -3.6f : -2.2f, layerTwo ? 8.0f : 0.71f, 0.0f, layerTwo ? 4 : 3 },
                { layerTwo ? 5000.0f : 3854.0f, layerTwo ? -3.0f : 1.8f, layerTwo ? 8.0f : 0.71f, 0.0f, layerTwo ? 4 : 3 },
                { layerTwo ? 17763.0f : 12102.0f, layerTwo ? 17.9f : 1.5f, 0.71f, 0.0f, 5 }
            };
            BandAnchor clean[5] {
                { 79.0f, 0.0f, 0.71f, 0.0f, 3 },
                { layerTwo ? 304.0f : 152.0f, layerTwo ? -4.0f : -3.5f, 4.02f, 0.0f, 3 },
                { layerTwo ? 807.0f : 396.0f, -4.4f, 4.47f, 0.0f, 3 },
                { layerTwo ? 4920.0f : 4885.0f, 0.0f, 0.71f, 0.0f, 3 },
                { layerTwo ? 11525.0f : 11934.0f, 0.0f, 0.71f, 0.0f, 5 }
            };
            BandAnchor spike[5] {
                { 79.0f, 0.0f, 0.71f, 0.0f, 3 },
                { layerTwo ? 2000.0f : 1986.0f, 0.0f, 2.93f, 6.0f, 3 },
                { layerTwo ? 4852.0f : 4989.0f, 0.0f, 2.93f, 6.0f, 3 },
                { 7962.0f, 0.0f, 2.93f, 6.0f, 3 },
                { 11934.0f, 0.0f, 0.71f, 0.0f, 5 }
            };
            BandAnchor tonal[5] {
                { 80.0f, 0.0f, 0.71f, 0.0f, 3 },
                { 315.0f, -4.0f, 4.08f, 0.0f, 3 },
                { 1236.0f, 0.0f, 0.71f, 0.0f, 3 },
                { layerTwo ? 3544.0f : 4920.0f, layerTwo ? 2.6f : 2.7f, 0.71f, 0.0f, 3 },
                { 11934.0f, 0.0f, 0.71f, 0.0f, 5 }
            };
            BandAnchor vocalDyn[5] {
                { 80.0f, 0.0f, 0.71f, 0.0f, 3 },
                { 252.0f, 0.0f, 0.71f, 0.0f, 3 },
                { 1016.0f, 0.0f, 0.71f, 0.0f, 3 },
                { layerTwo ? 4920.0f : 2956.0f, 0.0f, 0.71f, layerTwo ? 0.0f : 6.8f, 3 },
                { 6688.0f, 0.0f, 0.71f, layerTwo ? 6.9f : 0.0f, 3 }
            };

            const BandAnchor guideVocal[2][5][5] = {
                { // Main Vocal Pro — exact PRO MODE FIX GUIDE 2 values.
                        { {158.0f,-18.0f,0.71f,0.0f,0}, {370.0f,0.0f,0.71f,0.0f,3}, {1307.0f,0.0f,0.71f,0.0f,3}, {4920.0f,0.0f,0.71f,0.0f,3}, {11851.0f,0.0f,0.71f,0.0f,5} },
                        { {80.0f,0.0f,0.71f,0.0f,3}, {283.0f,-2.2f,7.17f,0.0f,3}, {558.0f,-2.2f,6.26f,0.0f,3}, {4852.0f,0.0f,0.71f,0.0f,3}, {11687.0f,0.0f,0.71f,0.0f,5} },
                        { {82.0f,0.0f,0.71f,0.0f,3}, {245.0f,0.0f,0.71f,0.0f,3}, {5387.0f,-3.1f,8.00f,12.0f,3}, {8303.0f,-4.2f,8.00f,12.0f,3}, {11934.0f,0.0f,0.71f,0.0f,5} },
                        { {79.0f,0.0f,0.71f,0.0f,3}, {193.0f,4.4f,0.46f,0.0f,3}, {1262.0f,-2.7f,1.12f,0.0f,3}, {4132.0f,0.1f,0.71f,0.0f,3}, {9219.0f,6.3f,1.68f,0.0f,3} },
                        { {80.0f,0.0f,0.71f,0.0f,3}, {245.0f,0.0f,0.71f,0.0f,3}, {1002.0f,0.1f,0.71f,0.0f,3}, {2956.0f,6.6f,0.71f,0.0f,3}, {5425.0f,8.1f,0.71f,0.0f,5} }
                    },
                {
                    {
                        { 331.0f, -18.0f, 0.710f, 0.0f, 0 },
                        { 238.0f, 0.0f, 0.710f, 0.0f, 3 },
                        { 1524.0f, -3.600f, 0.710f, 0.0f, 3 },
                        { 5024.0f, -0.200f, 0.710f, 0.0f, 3 },
                        { 17763.0f, 17.900f, 0.710f, 0.0f, 5 },
                    },
                    {
                        { 79.0f, 0.0f, 0.710f, 0.0f, 3 },
                        { 304.0f, -4.0f, 4.020f, 0.0f, 3 },
                        { 807.0f, -4.400f, 4.470f, 0.0f, 3 },
                        { 4920.0f, 0.0f, 0.710f, 0.0f, 3 },
                        { 11525.0f, 0.0f, 0.710f, 0.0f, 5 },
                    },
                    {
                        { 81.0f, 0.0f, 0.710f, 0.0f, 3 },
                        { 2000.0f, 0.0f, 2.930f, 6.0f, 3 },
                        { 4852.0f, 0.0f, 2.930f, 6.0f, 3 },
                        { 7962.0f, 0.0f, 2.930f, 6.0f, 3 },
                        { 11934.0f, 0.0f, 0.710f, 0.0f, 5 },
                    },
                    {
                        { 81.0f, 0.0f, 0.710f, 0.0f, 3 },
                        { 319.0f, -4.0f, 4.080f, 0.0f, 3 },
                        { 619.0f, -3.900f, 4.080f, 0.0f, 3 },
                        { 3544.0f, -2.600f, 0.710f, 0.0f, 3 },
                        { 8419.0f, 1.0f, 0.710f, 0.0f, 5 },
                    },
                    {
                        { 81.0f, 0.0f, 0.710f, 0.0f, 3 },
                        { 255.0f, 0.0f, 0.710f, 0.0f, 3 },
                        { 988.0f, 0.0f, 0.710f, 0.0f, 3 },
                        { 4920.0f, 0.0f, 0.710f, 0.0f, 3 },
                        { 6688.0f, 0.0f, 0.710f, 6.900f, 3 },
                    },
                },
            };

            for (int band = 0; band < 5; ++band)
            {
                tone[band] = guideVocal[vocalRole][0][band];
                clean[band] = guideVocal[vocalRole][1][band];
                spike[band] = guideVocal[vocalRole][2][band];
                tonal[band] = guideVocal[vocalRole][3][band];
                vocalDyn[band] = guideVocal[vocalRole][4][band];
            }

            writeModule(0, tone, freqScale[slot], toneGainOffset[slot], qScale[slot], false);
            writeModule(1, clean, freqScale[slot], cleanDepth[slot], qScale[slot], true);
            writeModule(2, spike, freqScale[slot], 0.0f, qScale[slot], true);
            writeModule(3, tonal, freqScale[slot], toneGainOffset[slot] * 0.5f, qScale[slot], false);
            writeModule(4, vocalDyn, freqScale[slot], 0.0f, qScale[slot], true);
            if (slot > 0)
            {
                applyProEqCharacter(0, tone, slot);
                applyProEqCharacter(1, clean, slot);
                applyProEqCharacter(2, spike, slot);
                applyProEqCharacter(3, tonal, slot);
                applyProEqCharacter(4, vocalDyn, slot);
            }

            // User-confirmed fixed guide corrections. These selected bands stay
            // identical across all ten Vocal Pro voicings (no variation offsets).
            auto setProBand = [&](int module, int band, float hz, float gainDb,
                                  float q, float dynamicDb)
            {
                const auto prefix = "proEq" + juce::String(module) + "Band" + juce::String(band);
                set(prefix + "Freq", hz);
                set(prefix + "Gain", gainDb);
                if (q >= 0.0f) set(prefix + "Q", q);
                if (dynamicDb >= 0.0f) set(prefix + "Dynamic", dynamicDb);
            };
            if (layerTwo)
            {
                // Keep the existing Vocal Layer 2 guide correction unchanged.
                setProBand(0, 4, 17763.0f, -17.9f, 0.71f, 0.0f);
                set("proEq0Band4Type", 5.0f);
            }
            else
            {
                // MAIN VOCAL PRO — SPIKE CLEAN dynamic bands from PRO MODE FIX GUIDE 2.
                // These final assignments intentionally happen after all preset
                // voicing/character offsets so none of the ten presets can lose
                // or overwrite the dynamic amount.
                // Band numbering is 1–5 in the DSP/APVTS. The previous
                // patch incorrectly wrote the two high-frequency dynamic
                // values into bands 2 and 3 (an off-by-one mapping error).
                // Restore the exact five-node guide shown in the screenshots.
                setProBand(2, 1, 82.0f,     0.0f, 0.71f, 0.0f);
                setProBand(2, 2, 250.0f,    0.0f, 0.71f, 0.0f);
                setProBand(2, 3, 5059.0f,   0.0f, 8.00f, 24.0f);
                setProBand(2, 4, 8187.0f,   0.0f, 8.00f, 24.0f);
                setProBand(2, 5, 11606.0f,  0.0f, 0.71f, 0.0f);
            }

            set("threshold", juce::jlimit(-40.0f, -6.0f, compThreshold[vocalRole] + thresholdShift[slot]));
            set("ratio", juce::jlimit(1.0f, 8.0f, compRatio[vocalRole] + ratioOffset[slot]));
            set("attack", juce::jlimit(1.0f, 60.0f, compAttack[vocalRole] * attackScale[slot]));
            set("release", juce::jlimit(20.0f, 250.0f, compRelease[vocalRole] * releaseScale[slot]));
            set("drive", juce::jlimit(0.0f, 24.0f, satDrive[vocalRole] + driveOffset[slot]));
            set("tone", juce::jlimit(-1.0f, 1.0f, satTone[vocalRole] + toneGainOffset[slot] * 0.05f));
            set("satMix", juce::jlimit(0.0f, 1.0f, satMix[vocalRole] + mixOffset[slot]));
            set("width", juce::jlimit(0.0f, 2.0f, width[vocalRole] + (layerTwo && slot == 1 ? 0.08f : (layerTwo && slot == 2 ? -0.06f : 0.0f))));
            set("leftPan", panL[vocalRole]); set("rightPan", panR[vocalRole]);
            set("deEssFreq", (layerTwo ? 6500.0f : 6500.0f) * freqScale[slot]);
            set("deEssThreshold", (layerTwo ? -24.0f : -19.4f) + (slot == 0 && !layerTwo ? 0.0f : thresholdShift[slot]));
            set("deEssRange", juce::jlimit(0.0f, 24.0f, (layerTwo ? 6.0f : 24.0f) + (slot == 1 ? -1.0f : (slot == 4 ? 0.0f : (slot == 0 ? 0.0f : -2.0f)))));
            set("inputGain", 0.0f);
            set("utilityGain", layerTwo ? 0.0f : 0.5f);
            set("ceiling", -1.0f); set("limitRelease", 250.0f);
            set("drumDrive", 0.0f); set("drumBoom", 0.0f); set("drumDamp", 9200.0f);
        }

        const auto& proNames = proBeat ? proBeatPresets : proVocalPresets;
        processor.storeRoleSnapshot(getCurrentRoleStateKey(), safeId);
        status.setText(proNames[safeId - 1] + " LOADED — PRO MODE GUIDE", juce::dontSendNotification);
        return;
    }

    // Fixed variation map: variation 0 is the exact guide anchor. The other
    // nine are intentional, repeatable voicings around that anchor.
    const float freqScale[10] { 1.00f, 0.82f, 1.18f, 0.70f, 1.35f, 0.91f, 1.10f, 0.77f, 1.27f, 0.96f };
    const float gainShift[10] { 0.0f, -1.4f, 1.2f, -2.2f, 2.0f, -0.7f, 0.7f, -1.7f, 1.6f, 0.4f };
    const float qScale[10] { 1.0f, 0.88f, 1.12f, 0.78f, 1.22f, 0.92f, 1.08f, 0.84f, 1.16f, 0.97f };

    float freq[5] { 120.0f, 250.0f, 1200.0f, 6000.0f, 18000.0f };
    float gain[5] { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f };
    float q[5] { 0.707f, 0.707f, 0.707f, 0.707f, 0.707f };
    int type[5] { 0, 3, 3, 3, 5 };

    float threshold = -10.1f, ratio = 4.0f, attack = 12.0f, release = 90.0f;
    float drive = 2.0f, tone = 0.0f, satMix = 1.0f;
    float width = 1.0f, panL = 0.0f, panR = 0.0f;
    float input = 11.0f, ceiling = -1.0f, limiterRelease = 300.0f, transient = 0.0f;
    float utility = 6.0f;
    float drumDrive = 3.0f, drumDamp = 9200.0f, drumBoom = 0.0f;

    if (!beat)
    {
        // VOCAL guide anchor: 199 Hz / +5.4 dB / Q 0.71, 4:1 compression,
        // 12 ms attack, 90 ms release, +11 dB limiter input and +6 dB Utility.
        freq[0] = 145.0f; type[0] = 0;                 // steep low cut from the guide curve
        freq[1] = 199.0f; gain[1] = 5.4f; q[1] = 0.71f; type[1] = 3;
        freq[2] = 1400.0f; gain[2] = -3.0f; q[2] = 1.0f; type[2] = 3;
        freq[3] = 10000.0f; gain[3] = 5.0f; q[3] = 0.71f; type[3] = 5;
        freq[4] = 19000.0f; gain[4] = 0.0f; type[4] = 5;

        threshold = -10.1f; ratio = 4.0f; attack = 12.0f; release = 90.0f;
        drive = 2.0f; tone = 0.0f; satMix = 1.0f;
        width = 1.0f; panL = 0.0f; panR = 0.0f;
        input = 11.0f; ceiling = -1.0f; limiterRelease = 300.0f; transient = 0.0f;
        utility = 6.0f;

        // Every fifth preset uses the Vocal Layer 2 guide as a brighter,
        // denser alternate voicing while preserving the vocal mix direction.
        const bool layerTwoVoicing = stemRole.getSelectedId() == 2;
        if (layerTwoVoicing)
        {
            freq[0] = 200.0f;
            freq[1] = 517.0f; gain[1] = 8.9f; q[1] = 0.49f;
            freq[2] = 2000.0f; gain[2] = -3.5f; q[2] = 8.0f; type[2] = 4;
            freq[3] = 5000.0f; gain[3] = -3.0f; q[3] = 8.0f; type[3] = 4;
        }
        if (variation != 0 && variation != 5)
        {
            const int v = layerTwoVoicing ? variation - 5 : variation;
            freq[1] *= freqScale[v];
            gain[1] = juce::jlimit(-18.0f, 18.0f, gain[1] + gainShift[v]);
            q[1] = juce::jlimit(0.2f, 8.0f, q[1] * qScale[v]);
            gain[2] += (float)((v % 4) - 1) * 0.8f;
            gain[3] += (float)((v % 3) - 1) * 0.7f;
            threshold += (float)((v % 5) - 2) * 1.4f;
            ratio = (v % 3 == 0) ? 3.0f : (v % 3 == 1 ? 4.0f : 5.0f);
            attack = (v % 2 == 0) ? 8.0f : 18.0f;
            release = (v % 3 == 0) ? 70.0f : (v % 3 == 1 ? 110.0f : 150.0f);
            drive = 1.0f + 0.7f * (float)v;
            satMix = (v % 2 == 0) ? 1.0f : 0.70f;
        }
    }
    else if (category <= 5)
    {
        // Percussive stems: EQ + Pan & Width + Drum Bus only.
        // Compressor, Saturator, Limiter and Utility are bypassed by the
        // processor for these six roles; their values are set neutral here.
        threshold = 0.0f; ratio = 1.0f; attack = 12.0f; release = 90.0f;
        drive = 0.0f; satMix = 0.0f; input = 0.0f; utility = 0.0f;
        ceiling = 0.0f; limiterRelease = 80.0f;

        switch (category)
        {
            case 0: // KICK guide: 43 Hz / +10.5 dB / Q 0.74; centered; Boom 10%.
                freq[0] = 30.0f; type[0] = 0;
                freq[1] = 43.0f; gain[1] = 10.5f; q[1] = 0.74f; type[1] = 2;
                freq[2] = 260.0f; gain[2] = -2.5f; q[2] = 1.0f;
                freq[3] = 3500.0f; gain[3] = 0.0f;
                freq[4] = 5000.0f; type[4] = 7;
                width = 1.0f; panL = 0.0f; panR = 0.0f;
                drumDrive = 3.0f; drumDamp = 9200.0f; drumBoom = 10.0f;
                break;

            case 1: // SNARE guide: 1 kHz / 0 dB / Q 0.71; width 40%.
                freq[0] = 80.0f; type[0] = 1;
                freq[1] = 1000.0f; gain[1] = 0.0f; q[1] = 0.71f;
                freq[2] = 250.0f; gain[2] = -1.0f;
                freq[3] = 5000.0f; gain[3] = 0.0f;
                freq[4] = 18000.0f; type[4] = 5;
                width = 0.40f; panL = 0.0f; panR = 0.0f;
                drumDrive = 3.0f; drumDamp = 9200.0f; drumBoom = 0.0f;
                break;

            case 2: // PERCUSSION guide: 245 Hz / -18 dB / Q 0.71; 10% width, L/R 20%.
                freq[0] = 100.0f; type[0] = 0;
                freq[1] = 245.0f; gain[1] = -18.0f; q[1] = 0.71f;
                freq[2] = 2200.0f; gain[2] = 1.0f;
                freq[3] = 6200.0f; gain[3] = 1.0f;
                freq[4] = 18000.0f; type[4] = 5;
                width = 0.10f;
                panL = -0.20f; panR = 0.20f;
                drumDrive = 3.0f; drumDamp = 9200.0f; drumBoom = 0.0f;
                break;

            case 3: // CLOSED HAT guide: 1 kHz / 0 dB / Q 0.71; 20% left, 10% width.
                freq[0] = 300.0f; type[0] = 0;
                freq[1] = 1000.0f; gain[1] = 0.0f; q[1] = 0.71f;
                freq[2] = 4300.0f; gain[2] = 1.0f;
                freq[3] = 9000.0f; gain[3] = 1.5f; type[3] = 5;
                freq[4] = 19000.0f; type[4] = 5;
                width = 0.10f; panL = -0.20f; panR = 0.0f;
                drumDrive = 3.0f; drumDamp = 9200.0f; drumBoom = 0.0f;
                break;

            case 4: // OPEN HAT guide: 391 Hz / -17.7 dB / Q 0.71; 20% right, 10% width.
                freq[0] = 180.0f; type[0] = 0;
                freq[1] = 391.0f; gain[1] = -17.7f; q[1] = 0.71f;
                freq[2] = 4200.0f; gain[2] = 0.8f;
                freq[3] = 8500.0f; gain[3] = 1.5f; type[3] = 5;
                freq[4] = 19000.0f; type[4] = 5;
                width = 0.10f; panL = 0.0f; panR = 0.20f;
                drumDrive = 3.0f; drumDamp = 9200.0f; drumBoom = 0.0f;
                break;

            default: // EFX guide: 531 Hz / -18 dB / Q 1.77; full width, L/R 40%.
                freq[0] = 120.0f; type[0] = 0;
                freq[1] = 531.0f; gain[1] = -18.0f; q[1] = 1.77f;
                freq[2] = 1500.0f; gain[2] = 0.8f;
                freq[3] = 5800.0f; gain[3] = 1.5f; type[3] = 5;
                freq[4] = 19000.0f; type[4] = 5;
                width = 1.0f; panL = -0.40f; panR = 0.40f;
                drumDrive = 3.0f; drumDamp = 9200.0f; drumBoom = 0.0f;
                break;
        }

        // Drum Bus variations are intentionally audible. The guide is the
        // exact first preset; remaining presets alter drive/damping/boom and
        // EQ voicing while retaining the same stem-specific EQ and stereo intent.
        const float drumDriveVariation[10] { 3.0f, 4.5f, 6.0f, 2.0f, 8.0f, 5.0f, 10.0f, 7.0f, 12.0f, 1.0f };
        const float drumDampVariation[10] { 9200.0f, 7200.0f, 11000.0f, 5500.0f, 14500.0f, 8200.0f, 17000.0f, 6500.0f, 12500.0f, 10000.0f };
        const float drumBoomVariation[10] { 0.0f, 5.0f, 10.0f, 0.0f, 15.0f, 3.0f, 20.0f, 0.0f, 12.0f, 6.0f };
        if (category == 0)
            drumBoom = 10.0f + (drumBoomVariation[variation] - 10.0f); // Kick varies around the guide's 10%.
        else
            drumBoom = 0.0f; // The guide keeps non-kick drum stems free of extra sub-boom.

        drumDrive = drumDriveVariation[variation];
        drumDamp = drumDampVariation[variation];

        // Move the guide's selected EQ band for each named preset and add a
        // complementary low-mid/high-mid contour. The guide anchor is variation 0.
        freq[1] *= freqScale[variation];
        gain[1] = juce::jlimit(-18.0f, 18.0f, gain[1] + gainShift[variation]);
        q[1] = juce::jlimit(0.2f, 8.0f, q[1] * qScale[variation]);
        freq[2] *= (0.82f + 0.04f * (float)variation);
        gain[2] += (float)((variation % 5) - 2) * 0.8f;
        freq[3] *= (0.88f + 0.03f * (float)variation);
        if (type[3] == 5) gain[3] += (float)((variation % 4) - 1) * 0.6f;
        if (category == 2 || category == 5)
        {
            if (variation % 2 == 0) { panL = -0.20f; panR = 0.20f; }
            else { panL = -0.20f; panR = 0.20f; }
        }
    }
    else if (category == 6)
    {
        // 808 / BASS guide anchor: 61 Hz / +9.8 dB / Q 0.71.
        // Compressor -10.1 dB, 4:1, 12 ms / 90 ms; Saturator 3 / 0 / 0.50.
        freq[0] = 30.0f; type[0] = 0;
        freq[1] = 61.0f; gain[1] = 9.8f; q[1] = 0.71f; type[1] = 2;
        freq[2] = 160.0f; gain[2] = -2.0f; q[2] = 1.0f;
        freq[3] = 650.0f; gain[3] = -1.5f;
        freq[4] = 5000.0f; type[4] = 7;
        threshold = -10.1f; ratio = 4.0f; attack = 12.0f; release = 90.0f;
        drive = 3.0f; tone = 0.0f; satMix = 0.50f;
        width = 1.0f; panL = 0.0f; panR = 0.0f;
        input = 0.0f; ceiling = -1.0f; limiterRelease = 300.0f; utility = 0.0f;
        freq[1] *= freqScale[variation];
        gain[1] = juce::jlimit(-18.0f, 18.0f, gain[1] + gainShift[variation]);
        q[1] = juce::jlimit(0.2f, 8.0f, q[1] * qScale[variation]);
        gain[2] += (float)((variation % 5) - 2) * 0.7f;
        threshold += (float)((variation % 5) - 2) * 1.4f;
        ratio = (variation % 3 == 0) ? 3.0f : (variation % 3 == 1 ? 4.0f : 5.0f);
        attack = (variation % 2 == 0) ? 6.0f : 18.0f;
        release = (variation % 3 == 0) ? 70.0f : (variation % 3 == 1 ? 110.0f : 160.0f);
        drive = 4.0f + (2.0f * (float)variation / 9.0f);
        const float bassSatMix[10] {
            0.32f, 0.36f, 0.40f, 0.34f, 0.44f,
            0.38f, 0.42f, 0.35f, 0.46f, 0.40f
        };
        satMix = bassSatMix[variation];
    }
    else // MELODY
    {
        // Melody has three guide-layer anchors. Ten presets cycle through the
        // three reference profiles and make controlled tonal/dynamic variations.
        const int layer = juce::jlimit(0, 2, stemRole.getSelectedId() - 8);
        if (layer == 0)
        {
            freq[0] = 120.0f; type[0] = 0;
            freq[1] = 824.0f; gain[1] = 7.9f; q[1] = 8.0f;
            width = 0.30f; panL = 0.0f; panR = 0.0f;
            threshold = -15.1f;
        }
        else if (layer == 1)
        {
            freq[0] = 120.0f; type[0] = 0;
            freq[1] = 1024.0f; gain[1] = -3.6f; q[1] = 8.0f;
            width = 0.45f; panL = -0.30f; panR = 0.30f;
            threshold = -15.1f;
        }
        else
        {
            freq[0] = 120.0f; type[0] = 0;
            freq[1] = 219.0f; gain[1] = -18.0f; q[1] = 0.71f;
            width = 0.55f; panL = -0.40f; panR = 0.40f;
            threshold = -15.8f;
        }
        if (layer == 0)
        {
            freq[2] = 1600.0f; gain[2] = -4.0f; q[2] = 8.0f; type[2] = 4;
            freq[3] = 6500.0f; gain[3] = 0.0f; q[3] = 0.8f; type[3] = 5;
        }
        else if (layer == 1)
        {
            freq[2] = 1000.0f; gain[2] = -4.0f; q[2] = 8.0f; type[2] = 4;
            freq[3] = 2300.0f; gain[3] = -3.0f; q[3] = 8.0f; type[3] = 4;
        }
        else
        {
            freq[0] = 500.0f;
            freq[2] = 1700.0f; gain[2] = -3.5f; q[2] = 8.0f; type[2] = 4;
            freq[3] = 3000.0f; gain[3] = -3.0f; q[3] = 8.0f; type[3] = 4;
        }
        freq[4] = 19000.0f; type[4] = 5;
        ratio = 4.0f; attack = 12.0f; release = 90.0f;
        drive = 2.0f; tone = 0.0f; satMix = 0.50f;
        input = 0.0f; ceiling = -1.0f; limiterRelease = 300.0f; utility = 0.0f;

        // Keep the first instance of each layer exactly on its guide values;
        // subsequent instances are intentionally different but stay in-family.
        const float layerFreqScale[10] { 1.0f, 0.88f, 1.12f, 0.76f, 1.28f, 0.94f, 1.06f, 0.82f, 1.20f, 0.98f };
        if (variation >= 3)
        {
            freq[1] *= layerFreqScale[variation];
            gain[1] = juce::jlimit(-18.0f, 18.0f, gain[1] + gainShift[variation]);
            q[1] = juce::jlimit(0.2f, 8.0f, q[1] * qScale[variation]);
            gain[2] += (float)((variation % 5) - 2) * 0.7f;
            threshold += (float)((variation % 5) - 2) * 1.2f;
            ratio = (variation % 3 == 0) ? 2.5f : (variation % 3 == 1 ? 4.0f : 5.0f);
            attack = (variation % 2 == 0) ? 8.0f : 20.0f;
            release = (variation % 3 == 0) ? 70.0f : (variation % 3 == 1 ? 110.0f : 160.0f);
            drive = 1.0f + 0.55f * (float)variation;
            satMix = (variation % 2 == 0) ? 0.50f : 0.80f;
        }
    }


    // FINAL EQ GUIDE OVERRIDE:
    // These are the exact FREQ / GAIN / Q / DYNAMIC values shown in
    // EQ GUIDE HFX. This block runs after all preset variation logic so
    // EQ values are never randomized or shifted away from the guide.
    auto applyEqGuide = [&](const float f[5], const float g[5], const float quality[5], const int filterType[5])
    {
        for (int band = 0; band < 5; ++band)
        {
            freq[band] = f[band];
            gain[band] = g[band];
            q[band] = quality[band];
            type[band] = filterType[band];
        }
    };

    const float vocalMainF[5] { 33.0f, 56.0f, 196.0f, 1298.0f, 10452.0f };
    const float vocalMainG[5] { -18.0f, -18.0f, 5.5f, -3.9f, 5.5f };
    const float vocalMainQ[5] { 0.20f, 0.71f, 0.71f, 0.71f, 2.27f };
    const int vocalMainT[5] { 0, 2, 3, 3, 5 };

    const float vocalLayer2F[5] { 25.0f, 133.0f, 509.0f, 1852.0f, 5130.0f };
    const float vocalLayer2G[5] { -17.7f, -18.0f, 8.8f, -4.0f, -3.0f };
    const float vocalLayer2Q[5] { 0.71f, 0.20f, 0.49f, 8.00f, 8.00f };
    const int vocalLayer2T[5] { 0, 2, 3, 4, 4 };

    const float kickF[5] { 22.0f, 27.0f, 42.0f, 5349.0f, 17395.0f };
    const float kickG[5] { -18.0f, -18.0f, 10.9f, -18.0f, -18.0f };
    const float kickQ[5] { 0.71f, 0.71f, 0.74f, 0.52f, 0.20f };
    const int kickT[5] { 0, 2, 3, 3, 7 };

    const float snareF[5] { 33.0f, 44.0f, 995.0f, 4885.0f, 12018.0f };
    const float snareG[5] { -18.0f, -17.9f, 0.0f, 0.0f, 0.0f };
    const float snareQ[5] { 0.71f, 0.71f, 0.71f, 0.71f, 0.71f };
    const int snareT[5] { 0, 2, 3, 3, 5 };

    const float percF[5] { 27.0f, 64.0f, 240.0f, 4920.0f, 11687.0f };
    const float percG[5] { -18.0f, -18.0f, -18.0f, 0.0f, 0.0f };
    const float percQ[5] { 0.71f, 0.71f, 0.71f, 0.71f, 0.71f };
    const int percT[5] { 0, 2, 3, 3, 5 };

    const float closedHatF[5] { 28.0f, 65.0f, 988.0f, 5024.0f, 11851.0f };
    const float closedHatG[5] { -18.0f, -18.0f, 0.0f, 0.0f, 0.0f };
    const float closedHatQ[5] { 0.71f, 0.71f, 0.71f, 0.71f, 0.71f };
    const int closedHatT[5] { 0, 2, 3, 5, 5 };

    const float openHatF[5] { 39.0f, 72.0f, 383.0f, 5059.0f, 11769.0f };
    const float openHatG[5] { -18.0f, -18.0f, -17.9f, 0.0f, 0.0f };
    const float openHatQ[5] { 0.20f, 0.71f, 0.71f, 0.71f, 0.71f };
    const int openHatT[5] { 0, 2, 3, 5, 5 };

    const float efxF[5] { 29.0f, 72.0f, 913.0f, 4989.0f, 12018.0f };
    const float efxG[5] { -17.7f, -18.0f, -17.7f, 0.0f, 0.0f };
    const float efxQ[5] { 0.20f, 0.20f, 1.77f, 0.71f, 0.71f };
    const int efxT[5] { 0, 2, 3, 3, 5 };

    const float bassF[5] { 23.0f, 28.0f, 61.0f, 5387.0f, 18522.0f };
    const float bassG[5] { -18.0f, -18.0f, 9.8f, -16.4f, -17.9f };
    const float bassQ[5] { 0.71f, 0.71f, 0.71f, 0.83f, 0.20f };
    const int bassT[5] { 0, 2, 3, 3, 7 };

    const float melody1F[5] { 24.0f, 82.0f, 824.0f, 1482.0f, 11934.0f };
    const float melody1G[5] { -18.0f, -18.0f, -8.4f, -4.5f, 0.0f };
    const float melody1Q[5] { 0.71f, 0.71f, 8.00f, 8.00f, 0.71f };
    const int melody1T[5] { 0, 2, 3, 3, 5 };

    const float melody2F[5] { 28.0f, 196.0f, 1016.0f, 1986.0f, 11687.0f };
    const float melody2G[5] { -18.0f, -17.7f, -3.6f, -3.7f, 0.0f };
    const float melody2Q[5] { 0.20f, 0.77f, 8.00f, 8.00f, 0.71f };
    const int melody2T[5] { 0, 2, 4, 4, 5 };

    const float melody3F[5] { 32.0f, 146.0f, 319.0f, 1703.0f, 2936.0f };
    const float melody3G[5] { -18.0f, -18.0f, -17.7f, -3.4f, -3.5f };
    const float melody3Q[5] { 0.20f, 0.71f, 0.71f, 6.98f, 8.00f };
    const int melody3T[5] { 0, 2, 3, 4, 4 };

    if (!beat)
    {
        // Each vocal preset uses the exact main-vocal EQ guide; presets 6-10
        // use the exact Vocal Layer 2 EQ guide.
        if (stemRole.getSelectedId() == 2)
            applyEqGuide(vocalLayer2F, vocalLayer2G, vocalLayer2Q, vocalLayer2T);
        else
            applyEqGuide(vocalMainF, vocalMainG, vocalMainQ, vocalMainT);
    }
    else
    {
        switch (category)
        {
            case 0: applyEqGuide(kickF, kickG, kickQ, kickT); break;
            case 1: applyEqGuide(snareF, snareG, snareQ, snareT); break;
            case 2: applyEqGuide(percF, percG, percQ, percT); break;
            case 3: applyEqGuide(closedHatF, closedHatG, closedHatQ, closedHatT); break;
            case 4: applyEqGuide(openHatF, openHatG, openHatQ, openHatT); break;
            case 5: applyEqGuide(efxF, efxG, efxQ, efxT); break;
            case 6: applyEqGuide(bassF, bassG, bassQ, bassT); break;
            default:
            {
                // Melody presets cycle through the three exact layer EQ guides.
                const int melodyLayer = juce::jlimit(0, 2, stemRole.getSelectedId() - 8);
                if (melodyLayer == 0) applyEqGuide(melody1F, melody1G, melody1Q, melody1T);
                else if (melodyLayer == 1) applyEqGuide(melody2F, melody2G, melody2Q, melody2T);
                else applyEqGuide(melody3F, melody3G, melody3Q, melody3T);
                break;
            }
        }
    }
    // PRESET VOICING ENGINE
    // The EQ guide is the tonal starting point, not a single frozen preset.
    // Each preset number has a repeatable voicing so users can audition,
    // compare and recall distinct mixes instead of getting the same setup.
    // These are curated variations (not runtime randomness) for DAW recall.
    const float presetFreqScale[10] {
        1.00f, 0.88f, 1.13f, 0.94f, 1.19f,
        0.82f, 1.07f, 0.91f, 1.16f, 0.98f
    };
    const float presetGainShift[10] {
        0.0f, -1.8f, 1.6f, -0.9f, 2.2f,
        -2.4f, 1.0f, -1.3f, 1.9f, -0.4f
    };
    const float presetQScale[10] {
        1.00f, 0.86f, 1.14f, 0.93f, 1.22f,
        0.80f, 1.08f, 0.90f, 1.17f, 0.97f
    };
    const float compRatioSet[10] {
        2.0f, 2.2f, 1.8f, 2.5f, 2.1f,
        1.9f, 2.4f, 2.0f, 2.3f, 2.1f
    };
    const float compAttackSet[10] {
        12.0f, 5.0f, 20.0f, 8.0f, 30.0f,
        3.0f, 16.0f, 10.0f, 25.0f, 6.0f
    };
    const float compReleaseSet[10] {
        90.0f, 60.0f, 140.0f, 80.0f, 180.0f,
        45.0f, 110.0f, 70.0f, 160.0f, 100.0f
    };
    const float satDriveSet[10] {
        2.0f, 1.0f, 3.2f, 1.5f, 4.0f,
        0.8f, 2.7f, 1.8f, 3.6f, 2.3f
    };
    const float satMixSet[10] {
        0.25f, 0.18f, 0.38f, 0.30f, 0.45f,
        0.15f, 0.33f, 0.22f, 0.40f, 0.28f
    };
    const float widthSet[10] {
        1.00f, 0.75f, 1.15f, 0.90f, 1.30f,
        0.65f, 1.08f, 0.82f, 1.22f, 0.95f
    };
    const float drumDriveSet[10] {
        2.0f, 4.5f, 1.0f, 6.0f, 3.2f,
        0.5f, 5.0f, 2.6f, 7.0f, 3.8f
    };
    const float drumDampSet[10] {
        11000.0f, 7800.0f, 12500.0f, 6200.0f, 9500.0f,
        14500.0f, 8500.0f, 10500.0f, 7000.0f, 11800.0f
    };
    const float drumBoomSet[10] {
        0.0f, 8.0f, 3.0f, 12.0f, 5.0f,
        0.0f, 10.0f, 2.0f, 15.0f, 6.0f
    };

    const int v = variation;
    // Keep filter topology and the guide's broad tonal direction, while
    // varying every preset's curve enough to make the choices audible.
    for (int band = 0; band < 5; ++band)
    {
        const float bandWeight = (band == 0 || band == 4) ? 0.35f : 1.0f;
        const float frequencyFactor = 1.0f + (presetFreqScale[v] - 1.0f) * bandWeight;
        freq[band] = juce::jlimit(20.0f, 20000.0f, freq[band] * frequencyFactor);
        if (band >= 1 && band <= 3)
            gain[band] = juce::jlimit(-18.0f, 12.0f,
                gain[band] + presetGainShift[v] * (band == 2 ? 1.0f : 0.55f));
        q[band] = juce::jlimit(0.20f, 8.0f, q[band] * presetQScale[v]);
    }

    if (!beat)
    {
        // Vocal: use gentle 1.8:1–2.5:1 compression for a clearer, more forward vocal,
        // moderate saturation, centered image and controlled final level.
        threshold = juce::jmax(-30.0f, juce::jmin(-5.0f, threshold + hfxCompThresholdShift[v]));
        ratio = compRatioSet[v];
        attack = compAttackSet[v];
        release = compReleaseSet[v];
        drive = satDriveSet[v];
        satMix = satMixSet[v];
        width = juce::jlimit(0.70f, 1.20f, widthSet[v]);
        panL = panR = 0.0f;
        input = juce::jlimit(3.0f, 11.0f, 8.0f + (float)((v % 4) - 1) * 0.8f);
        ceiling = -1.0f;
        limiterRelease = (v % 2 == 0) ? 250.0f : 350.0f;
        utility = 3.0f + (float)(v % 4) * 0.7f;
    }
    else if (category <= 5)
    {
        // Drum/percussion stems use the Drum Bus path only. No compressor,
        // saturator, limiter or utility is introduced for these six roles.
        drumDrive = drumDriveSet[v];
        drumDamp = drumDampSet[v];
        drumBoom = drumBoomSet[v];
        threshold = 0.0f; ratio = 1.0f;
        drive = 0.0f; satMix = 0.0f;
        input = 0.0f; utility = 0.0f; ceiling = 0.0f;
        // Keep the guide's role placement but make the stereo treatment
        // selectable across variants without collapsing mono compatibility.
        if (category == 0 || category == 1)
        {
            width = (category == 0) ? 1.0f : 0.40f;
            panL = panR = 0.0f;
        }
        else if (category == 2)
        {
            width = (v % 2 == 0) ? 0.10f : 0.18f;
            panL = -0.20f; panR = 0.20f;
        }
        else if (category == 3)
        {
            width = 0.10f; panL = -0.20f; panR = 0.0f;
        }
        else if (category == 4)
        {
            width = 0.10f; panL = 0.0f; panR = 0.20f;
        }
        else
        {
            width = (v % 2 == 0) ? 1.0f : 0.85f;
            panL = -0.40f; panR = 0.40f;
        }
    }
    else
    {
        // 808/Bass and Melody use their dedicated compressor and saturation
        // chains, with the guide role's width/pan intent preserved.
        threshold = juce::jmax(-28.0f, juce::jmin(-6.0f, threshold + hfxCompThresholdShift[v]));
        ratio = compRatioSet[v];
        attack = compAttackSet[v];
        release = compReleaseSet[v];
        drive = (category == 6) ? (5.0f + 0.65f * (float)v) : satDriveSet[v];
        satMix = (category == 6) ? (0.70f + 0.03f * (float)(v % 6)) : satMixSet[v];
        input = 0.0f; utility = 0.0f; ceiling = -1.0f;
        limiterRelease = 300.0f;
        if (category == 6)
        {
            width = 1.0f; panL = 0.0f; panR = 0.0f;
        }
        else
        {
            width = juce::jlimit(0.20f, 0.75f, 0.30f + 0.04f * (float)(v % 8));
            const float panAmount = 0.10f + 0.04f * (float)(v % 5);
            panL = (v % 2 == 0) ? -panAmount : 0.0f;
            panR = (v % 2 == 0) ? 0.0f : panAmount;
        }
    }

    for (int band = 0; band < 5; ++band)
        set("eqBandDynamic" + juce::String(band), 0.0f);

    // 808/Bass: third EQ band dynamically ducks by a preset-specific amount
    // (3.0–6.0 dB) to create transient room for the kick.
    const float bassBand3Dynamic[10] {
        3.0f, 3.3f, 3.7f, 4.0f, 4.3f,
        4.7f, 5.0f, 5.3f, 5.7f, 6.0f
    };

    // AUDIBLE PRESET CHARACTER ENGINE
    // The guide EQ above is the role-specific reference. This final stage
    // applies a stronger, repeatable sound profile AFTER the guide is loaded,
    // so the preset's character cannot be overwritten by the guide block.
    const auto& names = beat ? beatPresets : vocalPresets;
    const juce::String presetName = names[safeId - 1].toLowerCase();
    const int characterSlot = variation;

    // Ten distinct, recallable tonal signatures. These are deliberately
    // stronger than the previous subtle offsets, but remain bounded.
    const float lowMidDb[10] { -1.5f, -3.0f, 1.8f, -4.0f, 0.8f, -1.0f, 2.2f, -2.5f, 1.2f, 0.0f };
    const float presenceDb[10] { 0.0f, 1.5f, 3.5f, -1.5f, 2.0f, 4.0f, -2.0f, 0.8f, 2.8f, -0.5f };
    const float airDb[10] { 0.0f, 1.0f, 2.5f, -1.5f, 1.5f, 3.5f, -2.5f, 0.5f, 2.0f, -0.8f };
    const float compRatio[10] { 3.0f, 4.0f, 5.0f, 2.5f, 4.5f, 6.0f, 3.5f, 5.5f, 2.8f, 4.2f };
    const float compAttack[10] { 25.0f, 12.0f, 5.0f, 30.0f, 8.0f, 3.0f, 18.0f, 6.0f, 40.0f, 15.0f };
    const float compRelease[10] { 150.0f, 90.0f, 60.0f, 180.0f, 75.0f, 45.0f, 120.0f, 55.0f, 220.0f, 100.0f };
    const float satDrive[10] { 1.0f, 2.0f, 3.5f, 0.8f, 2.8f, 4.0f, 1.4f, 3.0f, 1.8f, 2.4f };
    const float satWet[10] { 0.18f, 0.30f, 0.48f, 0.12f, 0.40f, 0.55f, 0.22f, 0.45f, 0.25f, 0.35f };

    // Name semantics take priority over the generic slot signature.
    const bool bright = presetName.contains("bright") || presetName.contains("presence")
        || presetName.contains("crisp") || presetName.contains("snap")
        || presetName.contains("air") || presetName.contains("tick");
    const bool warm = presetName.contains("warm") || presetName.contains("silky")
        || presetName.contains("smooth") || presetName.contains("round")
        || presetName.contains("soft") || presetName.contains("dark");
    const bool punch = presetName.contains("punch") || presetName.contains("knock")
        || presetName.contains("impact") || presetName.contains("attack")
        || presetName.contains("deep") || presetName.contains("sub");
    const bool tight = presetName.contains("tight") || presetName.contains("dry")
        || presetName.contains("short") || presetName.contains("control");
    const bool clean = presetName.contains("clean") || presetName.contains("balanced")
        || presetName.contains("studio") || presetName.contains("natural")
        || presetName.contains("detail") || presetName.contains("articulation");

    float lowMidMove = lowMidDb[characterSlot];
    float presenceMove = presenceDb[characterSlot];
    float airMove = airDb[characterSlot];
    if (bright) { presenceMove += 2.5f; airMove += 2.0f; }
    if (warm) { lowMidMove += 2.0f; presenceMove -= 1.5f; airMove -= 2.0f; }
    if (punch) { lowMidMove += 1.8f; presenceMove += 1.0f; }
    if (tight) { lowMidMove -= 2.0f; presenceMove += 0.5f; }
    if (clean) { lowMidMove -= 1.5f; presenceMove += 0.8f; airMove += 0.5f; }

    // EQ is always shaped in the musical role's useful bands.
    // Bell bands 2/3/4 are used for body, presence and air respectively.
    gain[2] = juce::jlimit(-18.0f, 12.0f, gain[2] + lowMidMove);
    gain[3] = juce::jlimit(-18.0f, 12.0f, gain[3] + presenceMove);
    gain[4] = juce::jlimit(-18.0f, 12.0f, gain[4] + airMove);
    q[2] = juce::jlimit(0.35f, 6.0f, q[2] * ((characterSlot % 2 == 0) ? 0.90f : 1.18f));
    q[3] = juce::jlimit(0.35f, 6.0f, q[3] * ((bright || characterSlot % 3 == 0) ? 1.25f : 0.85f));

    // Make the non-EQ processors contribute a clear but controlled identity.
    // Keep the user's requested fixed gain staging; only tone/dynamics change.
    if (!beat || category >= 6)
    {
        ratio = compRatio[characterSlot];
        attack = compAttack[characterSlot];
        release = compRelease[characterSlot];
        if (category != 6 || !beat)
        {
            drive = satDrive[characterSlot];
            satMix = satWet[characterSlot];
        }
    }

    // Drum stems have no compressor/limiter/utility chain. Drum Bus controls
    // carry the character instead, with intentionally wider variation.
    if (beat && category <= 5)
    {
        const float drumDriveChoices[10] { 1.0f, 3.0f, 5.0f, 7.0f, 2.0f, 6.0f, 9.0f, 4.0f, 8.0f, 1.5f };
        const float drumDampChoices[10] { 15000.0f, 11500.0f, 8500.0f, 6500.0f, 13000.0f, 9500.0f, 5500.0f, 10500.0f, 7500.0f, 14000.0f };
        const float drumBoomChoices[10] { 0.0f, 4.0f, 8.0f, 12.0f, 2.0f, 6.0f, 15.0f, 3.0f, 10.0f, 5.0f };
        drumDrive = drumDriveChoices[characterSlot];
        drumDamp = drumDampChoices[characterSlot];
        drumBoom = (category == 0) ? drumBoomChoices[characterSlot] : 0.0f;
        threshold = 0.0f; ratio = 1.0f;
        drive = 0.0f; satMix = 0.0f;
        input = 0.0f; utility = 0.0f; ceiling = 0.0f;
    }

    // Fixed gain values requested by the user. HFX labels compressor
    // threshold as its compressor level control.
    if (!beat)
    {
        threshold = -10.1f;
        input = 11.0f;
        ceiling = -1.0f;
        utility = 6.0f;
    }
    else if (category >= 6)
    {
        threshold = -10.1f;
        input = 0.0f;
        utility = 0.0f;
        ceiling = -1.0f;
    }

    // Fixed stereo placement requested for the vocal and melody roles.
    // Apply this last so generic preset voicing cannot change the targets.
    if (!beat)
    {
        if (stemRole.getSelectedId() == 1) // Main Vocal
        {
            width = 1.0f; panL = 0.0f; panR = 0.0f;
        }
        else // Vocal Layer 2
        {
            width = 0.80f; panL = -0.20f; panR = 0.20f;
        }
    }
    else if (category >= 7) // Melody layers
    {
        const int melodyRole = stemRole.getSelectedId();
        width = 1.0f;
        if (melodyRole == 8)       { panL = 0.0f;   panR = 0.0f; }
        else if (melodyRole == 9)  { panL = -0.20f; panR = 0.20f; }
        else                       { panL = -0.30f; panR = 0.30f; }
    }

    for (int band = 0; band < 5; ++band)
    {
        set("eqBandFreq" + juce::String(band), freq[band]);
        set("eqBandGain" + juce::String(band), gain[band]);
        set("eqBandQ" + juce::String(band), q[band]);
        set("eqBandType" + juce::String(band), (float)type[band]);
        set("eqBandDynamic" + juce::String(band), 0.0f);
    }
    if (beat && category == 6)
        set("eqBandDynamic2", bassBand3Dynamic[variation]);

    set("threshold", threshold); set("ratio", ratio);
    set("attack", attack); set("release", release);
    set("drive", drive); set("tone", tone); set("satMix", satMix);
    set("width", width); set("leftPan", panL); set("rightPan", panR);
    set("inputGain", input); set("ceiling", ceiling);
    set("limitRelease", limiterRelease); set("transient", transient);
    set("utilityGain", utility);
    set("drumDrive", drumDrive); set("drumDamp", drumDamp); set("drumBoom", drumBoom);
    set("pan", 0.0f); set("monoFreq", 120.0f); set("haasMs", 0.0f);

    processor.storeRoleSnapshot(getCurrentRoleStateKey(), safeId);
    status.setText(names[safeId - 1] + " LOADED — GUIDE-BASED STARTING MIX",
                   juce::dontSendNotification);
}

void HFXAudioProcessorEditor::timerCallback()
{
    const int currentMode = trackMode.getSelectedId();
    if (currentMode != lastPresetMode)
    {
        // Host automation may change Track Mode without a ComboBox callback.
        // Refresh selectors only; never restore a snapshot from the timer.
        lastPresetMode = currentMode;
        refreshRoleChoices();
        activeRoleStateKey = getCurrentRoleStateKey();
        refreshPresetChoices();
        presetBox.setSelectedId(0, juce::dontSendNotification);
        updateTabVisibility();
        resized();
    }
    spectrumView.repaint();
    leftMeterText.setText("L PEAK  " + juce::String(processor.leftPeakDb(), 1) + " dBFS", juce::dontSendNotification);
    rightMeterText.setText("R PEAK  " + juce::String(processor.rightPeakDb(), 1) + " dBFS", juce::dontSendNotification);
    rmsText.setText("OUTPUT  " + juce::String(processor.outputRmsDb(), 1) + " dBFS", juce::dontSendNotification);
    if (autoMixOverlayActive)
    {
        ++autoMixAnimationFrame;
        autoMixOverlay.repaint();
        if (!processor.autoMixReady())
        {
            const float progress = processor.autoMixProgress();
            const int percent = (int)std::round(progress * 100.0f);
            status.setText(progress > 0.001f
                ? "ANALYZING TRACK — " + juce::String(percent) + "%"
                : "WAITING FOR AUDIO — PRESS PLAY IN YOUR DAW", juce::dontSendNotification);
        }
    }
    repaint();
    if (processor.autoMixReady())
    {
        autoMixOverlayActive = false;
        autoMixOverlay.setVisible(false);
        trackMode.setEnabled(true);
        stemRole.setEnabled(true);
        presetBox.setEnabled(true);
        autoMix.setEnabled(true);
        const auto result = processor.takeAutoMixResult();
        const int selectedMode = trackMode.getSelectedId();
        const bool beatMode = selectedMode == 2 || selectedMode == 4;
        const bool proMode = selectedMode == 3 || selectedMode == 4;
        int category = 0;
        if (beatMode)
            category = proMode ? juce::jlimit(0, 9, stemRole.getSelectedId() - 1)
                               : (stemRole.getSelectedId() >= 8 ? 7 : juce::jlimit(0, 7, stemRole.getSelectedId() - 1));
        else if (proMode)
            category = juce::jlimit(0, 1, stemRole.getSelectedId() - 1);
        else if (presetBox.getSelectedId() > 0)
            category = juce::jlimit(0, 3, (presetBox.getSelectedId() - 1) / 10);
        juce::StringArray preferredWords;
        if (result.eqLow < -1.0f) preferredWords.addArray({ "Tight", "Control", "Clean" });
        else if (result.eqLow > 1.0f) preferredWords.addArray({ "Warm", "Deep", "Body" });
        else if (result.eqHigh < -1.0f) preferredWords.addArray({ "Smooth", "Soft", "Dark" });
        else if (result.eqHigh > 1.0f) preferredWords.addArray({ "Bright", "Presence", "Air", "Crisp" });
        else if (result.crestDb > 14.0f) preferredWords.addArray({ "Punch", "Impact", "Attack", "Crack" });
        else preferredWords.addArray({ "Balanced", "Clean", "Studio" });

        const auto& presetNames = proMode
            ? (beatMode ? proBeatPresets : proVocalPresets)
            : (beatMode ? beatPresets : vocalPresets);
        const int firstPreset = category * 10;
        int suggestedPresetId = firstPreset + 10; // safe balanced fallback within this role
        bool foundPresetMatch = false;
        for (int word = 0; word < preferredWords.size() && !foundPresetMatch; ++word)
            for (int slot = 0; slot < 10; ++slot)
            {
                const int candidate = firstPreset + slot;
                if (candidate >= presetNames.size()) continue;
                if (presetNames[candidate].containsIgnoreCase(preferredWords[word]))
                {
                    suggestedPresetId = candidate + 1;
                    foundPresetMatch = true;
                    break;
                }
            }
        if (!foundPresetMatch)
            suggestedPresetId = firstPreset + 10;
        // Use the normal preset loader so the exact role-specific EQ guide,
        // filter types, Q values and protected gain settings remain the baseline.
        presetBox.setSelectedId(suggestedPresetId, juce::dontSendNotification);
        applyPreset(suggestedPresetId);

        // Apply the measured recommendations on top of the role's guide preset.
        // The analysis is deliberately conservative and remains a starting point,
        // not a claim of fully automatic professional mixing.
        auto setAutoMixParameter = [this](const juce::String& parameterId, float value)
        {
            if (auto* parameter = processor.state().getParameter(parameterId))
                parameter->setValueNotifyingHost(parameter->convertTo0to1(value));
        };

        for (int band = 0; band < 5; ++band)
        {
            const float offsets[5] {
                result.eqLow, result.eqLowMid, result.eqMid,
                result.eqHighMid, result.eqHigh
            };
            if (proMode)
            {
                // Pro AutoMix trims the Pro Tone Shape module (and the final
                // presence-control module) because Pro bypasses the Normal EQ bank.
                const juce::String toneId = "proEq0Band" + juce::String(band) + "Gain";
                if (auto* rawValue = processor.state().getRawParameterValue(toneId))
                {
                    const float current = rawValue->load(std::memory_order_relaxed);
                    setAutoMixParameter(toneId, juce::jlimit(-18.0f, 18.0f, current + offsets[band] * 0.55f));
                }
                if (!beatMode)
                {
                    // Vocal Pro's Tonal Control is a finishing EQ stage.
                    // Beat Pro Resonance is deliberately excluded from broad
                    // AutoMix offsets because it is reserved for narrow ring control.
                    const juce::String finalId = "proEq3Band" + juce::String(band) + "Gain";
                    if (auto* rawValue = processor.state().getRawParameterValue(finalId))
                    {
                        const float current = rawValue->load(std::memory_order_relaxed);
                        setAutoMixParameter(finalId, juce::jlimit(-18.0f, 18.0f, current + offsets[band] * 0.35f));
                    }
                }
            }
            else
            {
                const juce::String id = "eqBandGain" + juce::String(band);
                if (auto* rawValue = processor.state().getRawParameterValue(id))
                {
                    const float current = rawValue->load(std::memory_order_relaxed);
                    const float adjusted = juce::jlimit(-18.0f, 18.0f, current + offsets[band]);
                    setAutoMixParameter(id, adjusted);
                }
            }
        }

        if (beatMode && !proMode && stemRole.getSelectedId() <= 6)
        {
            // Percussive roles use the dedicated Drum Bus path, not the vocal
            // compressor/saturator/limiter chain.
            setAutoMixParameter("drumDrive", juce::jlimit(0.0f, 12.0f, result.drive * 2.0f));
            setAutoMixParameter("drumDamp",
                juce::jlimit(3500.0f, 16000.0f, 9200.0f - result.eqHigh * 900.0f));
            setAutoMixParameter("drumBoom",
                juce::jlimit(0.0f, 18.0f, 6.0f + result.eqLow * 2.0f));
            setAutoMixParameter("width", result.width);
        }
        else
        {
            setAutoMixParameter("threshold", result.threshold);
            setAutoMixParameter("drive", result.drive);
            if (!proMode)
                setAutoMixParameter("width", result.width);
            // Pro Mode retains the preset's role-specific width/pan target.
            setAutoMixParameter("inputGain", result.inputGain);
        }

        // Save both the preset identity and the final AutoMix-adjusted parameter
        // state to the currently selected track's independent snapshot.
        processor.storeRoleSnapshot(
            autoMixTargetRoleKey >= 0 ? autoMixTargetRoleKey : getCurrentRoleStateKey(),
            suggestedPresetId);
        autoMixTargetRoleKey = -1;

        const int suggestedNameIndex = juce::jlimit(0, presetNames.size() - 1, suggestedPresetId - 1);
        const juce::String suggestedName = presetNames[suggestedNameIndex];
        status.setText("AUTOMIX APPLIED & SAVED: " + suggestedName
            + "  |  RMS " + juce::String(result.rmsDb, 1) + " dBFS  |  CREST " + juce::String(result.crestDb, 1) + " dB",
            juce::dontSendNotification);
    }
}

void HFXAudioProcessorEditor::paint(juce::Graphics& g)
{
    g.fillAll(HFXColours::bg);
    auto main = getLocalBounds().toFloat().reduced(16.0f);
    g.setColour(HFXColours::panel); g.fillRoundedRectangle(main.withTrimmedTop(90.0f), 12.0f);
    g.setColour(HFXColours::grid); g.drawRoundedRectangle(main.withTrimmedTop(90.0f), 12.0f, 1.0f);

    const juce::String titles[] { "EQ  /  PRECISION FREQUENCY SHAPING", "COMPRESSOR  /  DYNAMIC CONTROL", "SATURATOR  /  HARMONIC COLOR", "PAN & WIDTH  /  STEREO FIELD", "LIMITER  /  PEAK CONTROL", "UTILITY  /  OUTPUT GAIN", "DRUM BUS  /  DRIVE, DAMP & BOOM", "DE-ESSER  /  FREQUENCY SELECTIVE CONTROL", "DYNAMIC EQ  /  TONAL CONTROL" };
    juce::String activeTitle = titles[juce::jlimit(0, 8, activeTab)];
    if (trackMode.getSelectedId() == 3)
    {
        const juce::String proTitles[] { "COMPRESSOR  /  PEAK & GLUE", "EQ  /  TONE SHAPE", "PAN & WIDTH  /  STEREO & MONO", "EQ  /  STATIC CLEAN", "EQ  /  SPIKE CLEAN", "EQ  /  TONAL CONTROL", "DE-ESSER  /  SIBILANCE CONTROL", "EQ  /  VOCAL DYNAMIC", "SATURATOR  /  WARMTH & GRIT" };
        activeTitle = proTitles[juce::jlimit(0, 8, activeTab)];
    }
    else if (trackMode.getSelectedId() == 4)
    {
        const juce::String proTitles[] { "COMPRESSOR  /  PUNCH & CONTROL", "EQ  /  TONE SHAPE", "PAN & WIDTH  /  STEREO & MONO", "EQ  /  STATIC CLEAN", "EQ  /  RESONANCE", "SATURATOR  /  WARMTH & GRIT" };
        activeTitle = proTitles[juce::jlimit(0, 5, activeTab)];
    }
    g.setColour(HFXColours::orange); g.setFont(juce::Font(12.0f, juce::Font::bold));
    g.drawText(activeTitle, 32, 155, 760, 22, juce::Justification::left);

    // Soft multi-pass text glow for the HFX / HF identity.
    g.setFont(juce::Font(42.0f, juce::Font::bold));
    for (int pass = 12; pass >= 1; --pass)
    {
        g.setColour(HFXColours::orange.withAlpha(0.035f * (float)(13 - pass)));
        g.drawText("HFX", 22 - pass, 13 - pass, 120 + pass * 2, 58 + pass * 2, juce::Justification::left);
    }
    for (int pass = 12; pass >= 1; --pass)
    { g.setColour(HFXColours::orange.withAlpha(0.035f * (float)(13 - pass))); g.setFont(juce::Font(34.0f, juce::Font::bold)); g.drawText("HF", 28 - pass, getHeight() - 105 - pass, 62 + pass * 2, 48 + pass * 2, juce::Justification::centred); }
    g.setColour(HFXColours::orange); g.setFont(juce::Font(34.0f, juce::Font::bold)); g.drawText("HF", 28, getHeight() - 105, 62, 48, juce::Justification::centred);


    const int mx = getWidth() - 76;
    g.setColour(HFXColours::panel2); g.fillRoundedRectangle((float)mx, 205.0f, 18.0f, 280.0f, 5.0f); g.fillRoundedRectangle((float)mx + 26.0f, 205.0f, 18.0f, 280.0f, 5.0f);
    const float left = juce::jlimit(0.0f, 1.0f, (processor.leftPeakDb() + 60.0f) / 60.0f);
    const float right = juce::jlimit(0.0f, 1.0f, (processor.rightPeakDb() + 60.0f) / 60.0f);
    g.setColour(HFXColours::orange); g.fillRoundedRectangle((float)mx + 2.0f, 483.0f - left * 276.0f, 14.0f, left * 276.0f, 3.0f); g.fillRoundedRectangle((float)mx + 28.0f, 483.0f - right * 276.0f, 14.0f, right * 276.0f, 3.0f);
    g.setColour(HFXColours::muted); g.setFont(10.0f); g.drawText("L", mx, 490, 18, 14, juce::Justification::centred); g.drawText("R", mx + 26, 490, 18, 14, juce::Justification::centred);


}

void HFXAudioProcessorEditor::resized()
{
    autoMixOverlay.setBounds(getLocalBounds());
    logo.setBounds(4, 2, 160, 65);
    // Three independent selector boxes: MODE, ROLE/LAYER, and PRESET.
    // Separate bounds fix the old overlapping controls that blocked mode switching.
    trackMode.setBounds(285, 18, 150, 34);
    stemRole.setBounds(445, 18, 235, 34);
    presetBox.setBounds(690, 18, 270, 34);
    trackMode.setVisible(true);
    stemRole.setVisible(true);
    presetBox.setVisible(true);
    autoMix.setBounds(getWidth() - 148, 18, 128, 36);
    const int tabY = 91, tabHeight = 38, tabGap = 5;
    const int tabCount = trackMode.getSelectedId() == 3 ? 9 : (trackMode.getSelectedId() == 4 ? 6 : 7);
    const int tabWidth = (getWidth() - 40 - tabGap * (tabCount - 1)) / tabCount;
    for (int i = 0; i < panelModeCount; ++i)
    {
        if (i < tabCount) tabs[(size_t)i].setBounds(20 + i * (tabWidth + tabGap), tabY, tabWidth, tabHeight);
        else tabs[(size_t)i].setBounds(0, 0, 0, 0);
    }

    const int graphHeight = 320;
    spectrumView.setBounds(30, 185, getWidth() - 130, graphHeight);
    spectrumView.setVisible(!((activeTab == 5 || activeTab == 6) && trackMode.getSelectedId() <= 2));
    const int graphBottom = 185 + graphHeight;
    const int utilityY = ((activeTab == 5 || activeTab == 6) && trackMode.getSelectedId() <= 2) ? getHeight() - 112 : graphBottom + 8;
    // Utility tab: lift Bypass slightly so it clears the lower-left HFX mark.
    // Keep the original position on every other tab and preserve all control sizing.
    const int bypassY = ((activeTab == 5 || activeTab == 6) && trackMode.getSelectedId() <= 2) ? utilityY - 26 : utilityY;
    bypass.setBounds(30, bypassY, 82, 22);
    eqSoloButton.setBounds(120, utilityY, 166, 22);
    const int modeForSolo = trackMode.getSelectedId();
    const bool vocalEqSoloTab = modeForSolo == 3 && (activeTab == 1 || activeTab == 3 || activeTab == 4 || activeTab == 5 || activeTab == 7);
    const bool beatEqSoloTab = modeForSolo == 4 && (activeTab == 1 || activeTab == 3 || activeTab == 4);
    const bool deEssSoloTab = modeForSolo == 3 && activeTab == 6;
    eqSoloButton.setVisible(vocalEqSoloTab || beatEqSoloTab || deEssSoloTab || (modeForSolo <= 2 && activeTab == 0));
    status.setBounds(275, utilityY, juce::jmax(180, getWidth() - 565), 22);
    const int meterX = getWidth() - 282;
    leftMeterText.setBounds(meterX, utilityY, 252, 14);
    rightMeterText.setBounds(meterX, utilityY + 14, 252, 14);
    rmsText.setBounds(meterX, utilityY + 28, 252, 14);

    const int available = getWidth() - 210;
    const int cell = available / 4;
    const int startX = 105;
    for (int i = 0; i < 10; ++i)
    {
        const bool used = i < ((trackMode.getSelectedId() == 3 && activeTab == 6) ? 3 : (activeTab == 5 && trackMode.getSelectedId() <= 2 ? 1 : (activeTab == 6 && trackMode.getSelectedId() <= 2 ? 3 : ((trackMode.getSelectedId() == 4 && activeTab == 5) ? 3 : 4))));
        if (!used)
        {
            knobLabels[(size_t)i].setBounds(0, 0, 0, 0);
            knobs[(size_t)i].setBounds(0, 0, 0, 0);
            continue;
        }
        const bool specialUtility = activeTab == 5 && trackMode.getSelectedId() <= 2;
        const int x = specialUtility ? (getWidth() - 300) / 2 : startX + i * cell;
        const int y = specialUtility ? 280 : ((activeTab == 6 && trackMode.getSelectedId() <= 2) ? 350 : graphBottom + 48);
        knobLabels[(size_t)i].setBounds(x, y, specialUtility ? 300 : cell - 8, specialUtility ? 24 : 16);
        knobs[(size_t)i].setBounds(specialUtility ? (getWidth() - 190) / 2 : x + (cell - 84) / 2,
                                   y + (specialUtility ? 30 : 14),
                                   specialUtility ? 190 : 84, specialUtility ? 190 : 84);
    }
}

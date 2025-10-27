#ifndef CONFIGPARAMS_H
#define CONFIGPARAMS_H

/**
 * @brief Run-time configuration parameters for the CTSI executable.
 *
 * This struct collects both user-tunable and fixed parameters that control:
 * - Input files (E-field, weighting potentials, events, detector/preamp specs)
 * - RNG and simulation loop sizing
 * - Pixel geometry and trigger thresholds
 * - Grid spacings for field/phi lookups
 * - Event coordinate scaling/offset
 * - Output format and safety checks
 *
 * All string buffers are fixed-size (256). Paths longer than 255 chars will be truncated.
 */
struct configParamStruct{
    // ---------------- File inputs ----------------
    /** @brief Path to electric field file (3D E-field grid). */
    char eFieldFile[256];

    /** @brief How phi (weighting potential) is provided (e.g., "file", "analytic"). */
    char phiSource[256];

    /** @brief Anode weighting potential grid file (sensitivity to space charge). */
    char anodeWeightPotentialFile[256];

    /** @brief Cathode weighting potential grid file (sensitivity to space charge). */
    char cathodeWeightPotentialFile[256];

    /** @brief Photon interaction (event) list file (e.g., GRAY/GATE/GEANT). */
    char eventInputFile[256];

    /** @brief Detector specification text file (editable geometry/material params). */
    char detectorSpecFile[256];

    /** @brief Preamp specification text file (sampling interval, coefficients). */
    char preampSpecFile[256];

    /** @brief Base name for list-mode output (per-event waveforms/metadata). */
    char listmodeOutputName[256];

    // ---------------- Simulation controls ----------------
    /** @brief Random seed (deterministic if fixed, non-deterministic if varied). */
    int  RANDOM_SEED;

    /** @brief Number of charge elements (macro-carriers) per event. */
    int  NUM_CHARGE_ELEMS;

    /** @brief Hard cap on simulation steps per event to avoid infinite loops. */
    int  MAX_NUM_SIM_STEPS;

    /** @brief Small-pixel distance (characteristic pixel size parameter, same units as geometry). */
    double SML_PIXEL_DIST;

    // ---------------- Trigger / noise ----------------
    /** @brief Anode trigger threshold (same units as preamp output). */
    double ANODE_TRIG_THRESH;

    /** @brief Cathode trigger threshold (same units as preamp output). */
    double CATHODE_TRIG_THRESH;

    /** @brief Preamp noise FWHM (full width at half maximum). */
    double FWHM_PREAMP_NOISE;

    // ---------------- Grid spacings (lookup resolution) ----------------
    /** @brief E-field grid spacing in x (units of geometry; must match eFieldFile). */
    double E_FIELD_GRID_SPACE_X;
    /** @brief E-field grid spacing in y. */
    double E_FIELD_GRID_SPACE_Y;
    /** @brief E-field grid spacing in z. */
    double E_FIELD_GRID_SPACE_Z;

    /** @brief Anode phi grid spacing in x. */
    double AN_PHI_GRID_SPACE_X;
    /** @brief Anode phi grid spacing in y. */
    double AN_PHI_GRID_SPACE_Y;
    /** @brief Anode phi grid spacing in z. */
    double AN_PHI_GRID_SPACE_Z;

    /** @brief Cathode phi grid spacing in x. */
    double CA_PHI_GRID_SPACE_X;
    /** @brief Cathode phi grid spacing in y. */
    double CA_PHI_GRID_SPACE_Y;
    /** @brief Cathode phi grid spacing in z. */
    double CA_PHI_GRID_SPACE_Z;

    // ---------------- Event coordinate transform ----------------
    // Note: scaling is applied before offsetting.
    /** @brief Scale factor applied to event x positions (pre-offset). */
    double EVENT_POS_SCALE_X;
    /** @brief Scale factor applied to event y positions. */
    double EVENT_POS_SCALE_Y;
    /** @brief Scale factor applied to event z positions. */
    double EVENT_POS_SCALE_Z;

    /** @brief Offset added to event x positions (post-scale). */
    double EVENT_POS_OFFSET_X;
    /** @brief Offset added to event y positions. */
    double EVENT_POS_OFFSET_Y;
    /** @brief Offset added to event z positions. */
    double EVENT_POS_OFFSET_Z;

    // ---------------- Output & safety ----------------
    /** @brief Output mode/format selector (e.g., "listmode", "waveforms", "summary"). */
    char  OUTPUT_MODE[256];

    /** @brief If true, perform extra data-consistency checks during run (slower, safer). */
    bool  CAUTION;
};

#endif // CONFIGPARAMS_H


Field-by-field explanation (plain English)

File inputs

eFieldFile: 3D electric field grid used to move charges. If this is wrong/mismatched with geometry, your drift is garbage.

phiSource: Where weighting potentials come from (e.g., literal file vs. analytic). Your code will branch on this.

anodeWeightPotentialFile, cathodeWeightPotentialFile: 3D weighting potential grids to compute induced signal (Ramo’s theorem).

eventInputFile: List of interaction sites/energies from a Monte Carlo (GRAY/GATE/GEANT). This seeds the simulation.

detectorSpecFile: Editable detector parameters (thickness, bias, pixel pitch, material). Treat this as your “knobs.”

preampSpecFile: Sampling interval and preamp coefficients. If this is off, triggers and noise modeling won’t match reality.

listmodeOutputName: Base name for per-event outputs (waveforms/metadata). Usually gets suffixed automatically.

Simulation controls

RANDOM_SEED: Fix it to reproduce runs; vary it for ensembles.

NUM_CHARGE_ELEMS: Macro-particles to discretize charge clouds. Higher → smoother physics, slower runtime.

MAX_NUM_SIM_STEPS: Hard stop per event. Saves you from bad fields / stuck carriers.

Pixel/threshold/noise

SML_PIXEL_DIST: Characteristic small-pixel length (used in some approximations or checks).

ANODE_TRIG_THRESH, CATHODE_TRIG_THRESH: Trigger levels for deciding whether a channel “fires.”

FWHM_PREAMP_NOISE: Sets noise magnitude; typically converted to σ internally.

Grid spacings

E_FIELD_GRID_SPACE_*: Physical spacing of E-field samples. Must be consistent with eFieldFile or interpolation will be wrong.

AN_PHI_GRID_SPACE_*, CA_PHI_GRID_SPACE_*: Spacing of anode/cathode weighting potential grids. Must match their files.

Event transform (applied to incoming event coordinates)

First scale (EVENT_POS_SCALE_*), then offset (EVENT_POS_OFFSET_*).
Example: x' = x * EVENT_POS_SCALE_X + EVENT_POS_OFFSET_X.
This lets you convert between MC coordinate frames and detector frame without re-exporting events.

Output & safety

OUTPUT_MODE: String flag the code uses to choose an output format/pipeline.

CAUTION: When true, turn on extra validations (file shape checks, unit sanity, bounds). Expect slower runs but fewer silent failures.

Usage notes / gotchas (read this)

All paths are fixed 256-byte C arrays. Long/Unicode paths can get truncated. If you can, migrate to std::string.

Units must be consistent across E-field, phi grids, and detector geometry. If your drift looks wrong, check grid spacing + units first.

If events come in a different frame (e.g., mm vs cm, origin at a different corner), fix it with the scale/offset fields—don’t hack the reader.

If runs “hang,” it’s usually a bad field region; MAX_NUM_SIM_STEPS prevents infinite loops. If you hit the cap often, your field or step size is off.

Trigger thresholds and preamp noise must live in the same units as whatever your preamp model outputs. Don’t guess—trace the units.

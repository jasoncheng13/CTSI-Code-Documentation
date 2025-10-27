/// \file CTSI.cpp
/// \brief Implements the CTSI orchestrator:
/// - Holds run-time config (configParamStruct)
/// - Imports detector specs, fields, weighting potentials, preamp specs, and events
/// - Runs Simulation::engine(...)
/// - Handles list-mode / pseudo-RENA output and optional interactive dump

// Includes remain unchanged...
// #include "CTSI.h" ...
// using namespace std;
// #define NUM_CONFIG_PARAMS_TO_IMPORT 32

/// \brief Constructor.
/// Initializes config defaults, allocates Detector/Simulation/Preamplification,
/// clears event list, and primes output flags.
/// - Sets all file paths to empty strings
/// - Sets sane numeric defaults (e.g., NUM_CHARGE_ELEMS=1, MAX_NUM_SIM_STEPS=1000)
/// - OUTPUT_MODE = "m" (matrix) by default
CTSI::CTSI()
{ /* ... paste your existing constructor body here unchanged ... */ }

/// \brief Destructor (heart of CTSI lifetime management).
/// Cleans up owned components (Detector, Simulation, Preamplification) and
/// closes any open output streams.
CTSI::~CTSI()
{ /* ... paste your existing destructor body here unchanged ... */ }

/// \brief Indent pretty-printer for console logs.
/// \param indent Number of 5-space groups to print.
void CTSI::dispIndent(int indent)
{ /* ... unchanged ... */ }

/// \brief Static trampoline for indent callback used by submodules.
/// \param ctsiObjectPtr Opaque CTSI*
/// \param indent Forwarded indent level
void CTSI::dispIndentCallBack(void* ctsiObjectPtr, int indent)
{ /* ... unchanged ... */ }

/// \brief Returns current configuration snapshot.
/// \return A copy of configParamStruct.
struct configParamStruct CTSI::getConfigParams()
{ /* ... unchanged ... */ }

/// \brief Accessor for the Detector instance.
/// \return Pointer to owned Detector.
Detector* CTSI::getDetector()
{ /* ... unchanged ... */ }

/// \brief Accessor for the event list (photon interaction chains).
/// \return Reference to internal list<Event>.
list<Event>& CTSI::getEventArray()
{ /* ... unchanged ... */ }

/// \brief Parse `ctsi.cfg` into configParamStruct (strict line-order format).
/// \details Expects **exactly 32** lines in a fixed order (see docs/CTSI-importConfigParams.md).
/// Prints each imported caption/value for traceability and aborts if any mismatch.
/// \param indent Indent level for log output.
/// \return 0 on success, 1 on failure (also prints a help template on failure).
int CTSI::importConfigParams(int indent)
{ /* ... unchanged ... */ }

/// \brief Import detector geometry/material specification via Detector.
/// \param indent Indent level.
/// \return 0 on success; nonzero on failure.
int CTSI::importDetectorSpec(int indent)
{ /* ... unchanged ... */ }

/// \brief Import electric field grid into Detector (with config-aware interpolation setup).
/// \param indent Indent level.
/// \return 0 on success; nonzero on failure.
int CTSI::importEField(int indent)
{ /* ... unchanged ... */ }

/// \brief Import events from GRAY/GATE/GEANT-like text into a list of Event.
/// \details Groups lines by (eventID, dir). Applies coordinate transform:
/// x' = x*EVENT_POS_SCALE_X + EVENT_POS_OFFSET_X (and similarly y', z').
/// \param indent Indent level.
/// \return 0 on success; 1 if input file cannot be opened.
int CTSI::importEvents(int indent)
{ /* ... unchanged ... */ }

/// \brief Import anode and cathode weighting potentials (Ramo weighting phi) via Detector.
/// \param indent Indent level.
/// \return 0 on success; nonzero on failure.
int CTSI::importPhi(int indent)
{ /* ... unchanged ... */ }

/// \brief Import preamplifier discrete filter/specs.
/// \param indent Indent level.
/// \return 0 on success; nonzero on failure.
int CTSI::importPreampSpec(int indent)
{ /* ... unchanged ... */ }

/// \brief Write per-event results in the requested format and (optionally) dump
/// interactive detail for MATLAB.
/// \param indent Indent level for console logs.
/// \param runMode 'i' = interactive dump, 'r' = regular run
/// \param eventCount Original event index (from import list)
/// \param anodeID / cathodeID Triggered channel IDs
/// \param anEnergy / caEnergy Induced charge or pulse amplitude
/// \param anTriggerTime / caTriggerTime Trigger times
/// \param noisyAnEnergy / noisyCaEnergy Values with injected preamp noise
/// \param anVsTime / caVsTime Induced electrode waveforms (native time grid)
/// \param anVsTimeReg / caVsTimeReg Resampled waveforms (regular grid)
/// \param anVsTimePreamp / caVsTimePreamp Preamp-filtered waveforms
/// \param timeVec / timeVecPreamp Time axes for native / preamp domains
/// \param eventTrailsIn Carrier trajectory logs (per interaction / charge element)
/// \param eventAnPhiIn / eventCaPhiIn Weighting potential logs
/// \param trailSizeE / trailSizeH Step counts per trail
/// \param noMoreEvents If true, finalize and close the list-mode output file.
/// \throws int on unrecognized OUTPUT_MODE.
void CTSI::output(/* same signature */)
{ /* ... unchanged ... */ }

/// \brief Static trampoline forwarding to member output().
void CTSI::outputCallBack(/* same signature */)
{ /* ... unchanged ... */ }

/// \brief Print minimal CLI help and how to get a config template.
/// Run with an empty `ctsi.cfg` to print the required format.
void CTSI::printHelp()
{ /* ... unchanged ... */ }

/// \brief Kick off the simulation engine with current config and imported assets.
/// \param indent Indent level.
/// \param runMode 'r' (regular) or 'i' (interactive).
/// \return Engine return code (0 = success).
int CTSI::simulateCtsi(int indent, char* runMode)
{ /* ... unchanged ... */ }

# `CTSI::importConfigParams` — config file format and mapping

`CTSI::importConfigParams(int indent)` parses `ctsi.cfg` in **strict line order**.  
It expects **32 lines**, each with a `Caption  Value` pair. If any caption is empty or a value is invalid, it aborts and prints the template.

## Line-by-line map

| Line | Caption in file (example)            | Parsed into `configParamStruct` field            | Notes |
|-----:|--------------------------------------|--------------------------------------------------|------|
| 1    | `1_E_field`                          | `eFieldFile`                                     | Path to E-field grid file |
| 2    | `2_Weighting_potential_source`       | `phiSource`                                      | `n` = numeric (file), `a` = analytic |
| 3    | `3_Anode_weighting_potential`        | `anodeWeightPotentialFile`                       | Path to anode phi grid |
| 4    | `4_Cathode_weighting_potential`      | `cathodeWeightPotentialFile`                     | Path to cathode phi grid |
| 5    | `5_GRAY_output`                      | `eventInputFile`                                 | GRAY/GATE/GEANT text list |
| 6    | `6_Detector_specification`           | `detectorSpecFile`                               | Editable detector params |
| 7    | `7_Preamplifier_specification`       | `preampSpecFile`                                 | Sampling interval, coefficients |
| 8    | `8_List-mode_output_name`            | `listmodeOutputName`                             | Output filename (no extension constraints) |
| 9    | `9_Random_seed`                      | `RANDOM_SEED`                                    | Integer seed |
| 10   | `10_Number_of_charge_elements`       | `NUM_CHARGE_ELEMS`                               | Macro-carriers per interaction |
| 11   | `11_Max_num_sim_steps`               | `MAX_NUM_SIM_STEPS`                              | Hard cap per event |
| 12   | `12_Small_pixel_distance`            | `SML_PIXEL_DIST`                                 | Characteristic small-pixel length |
| 13   | `13_Anode_trigger_Threshold`         | `ANODE_TRIG_THRESH`                              | Same units as preamp output |
| 14   | `14_Cathode_trigger_Threshold`       | `CATHODE_TRIG_THRESH`                            | Same units as preamp output |
| 15   | `15_FWHM_preamplifier_noise`         | `FWHM_PREAMP_NOISE`                              | FWHM of noise |
| 16   | `16_E_field_x_grid_space`            | `E_FIELD_GRID_SPACE_X`                           | Must match E-field file |
| 17   | `17_E_field_y_grid_space`            | `E_FIELD_GRID_SPACE_Y`                           | — |
| 18   | `18_E_field_z_grid_space`            | `E_FIELD_GRID_SPACE_Z`                           | — |
| 19   | `19_Anode_phi_x_grid_space`          | `AN_PHI_GRID_SPACE_X`                            | Must match anode phi file |
| 20   | `20_Anode_phi_y_grid_space`          | `AN_PHI_GRID_SPACE_Y`                            | — |
| 21   | `21_Anode_phi_z_grid_space`          | `AN_PHI_GRID_SPACE_Z`                            | — |
| 22   | `22_Cathode_phi_x_grid_space`        | `CA_PHI_GRID_SPACE_X`                            | Must match cathode phi file |
| 23   | `23_Cathode_phi_y_grid_space`        | `CA_PHI_GRID_SPACE_Y`                            | — |
| 24   | `24_Cathode_phi_z_grid_space`        | `CA_PHI_GRID_SPACE_Z`                            | — |
| 25   | `25_Event_x_pos_scale_factor`        | `EVENT_POS_SCALE_X`                              | Scale then offset |
| 26   | `26_Event_y_pos_scale_factor`        | `EVENT_POS_SCALE_Y`                              | — |
| 27   | `27_Event_z_pos_scale_factor`        | `EVENT_POS_SCALE_Z`                              | — |
| 28   | `28_Event_x_pos_offset`              | `EVENT_POS_OFFSET_X`                             | Applied after scale |
| 29   | `29_Event_y_pos_offset`              | `EVENT_POS_OFFSET_Y`                             | — |
| 30   | `30_Event_z_pos_offset`              | `EVENT_POS_OFFSET_Z`                             | — |
| 31   | `31_Output_mode`                     | `OUTPUT_MODE`                                     | `m`=matrix, `r`=pseudo RENA-3 |
| 32   | `32_Caution`                         | `CAUTION` (true/false)                           | Extra safety checks (slower)

### Example `ctsi.cfg`
See `examples/ctsi.cfg` for a working minimal file.

### Common pitfalls
- **Wrong order** → parser aborts. Keep the exact 1–32 sequence.
- **Units mismatch** → garbage drift/induction. Verify grid spacings vs file metadata.
- **Phi source**: only `a` or `n` is accepted. Anything else throws.
- **Long paths**: code currently uses `char[256]` buffers; avoid >255-char paths.

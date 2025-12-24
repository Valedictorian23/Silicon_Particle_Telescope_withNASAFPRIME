# SiliconTelescope::SiliconTelescope

F′ component that autonomously detects charged particles in space using a stacked silicon detector array.

## Usage Examples
Add usage examples here

### Diagrams
Particle enters → Layer 1 (ΔE)
                 Layer 2 (ΔE)
                 Layer 3 (Stopping Layer, residual energy)
Outputs: ADC, Timestamp, Hit Flag


### Typical Usage
1. Component continuously reads detector layers.
2. Incident particle interactions are processed to detect valid particle events.
3. ΔE–E energy reconstruction is performed.
4. Particle type is classified (Proton, Alpha, Heavy Ion).
5. Telemetry, events, and alarms are generated for the spacecraft.
6. Commands allow dynamic configuration of thresholds and counters.

## Class Diagram
+-----------------------+
| SiliconTelescope      |
|-----------------------|
| + m_eventCount        |
| + m_threshold         |
| + m_enableTelemetry   |
| + m_stormThreshold    |
|-----------------------|
| + Run_handler()       |
| + classifyParticle()  |
| + tlmWrite_*()        |
| + log_*()             |
| + cmdHandler_*()      |
+-----------------------+

## Port Descriptions
| Name | Direction | Description |
|----|----|----|
| SchedIn | Input | Scheduler-triggered port that causes the component to execute its Run handler |
| CmdIn | Input | Receives commands such as threshold updates and counter resets |
| CmdResponseOut | Output | Sends command execution status back to the command dispatcher |
| TlmOut | Output | Outputs telemetry including energy measurements and event counts |
| TimeGet | Input | Provides timestamps for particle detection events |



## Component States

| Name | Description |
|----|----|
| Off | Instrument is powered down or disabled; no detection or telemetry occurs |
| Idle | Instrument enabled and waiting for valid particle events |
| Detecting | Detector hits present; energy reconstruction and classification in progress |
| Alarm | Event rate exceeds threshold; radiation storm warning active |


## Sequence Diagrams

### Periodic Detection Cycle
Scheduler triggers the SiliconTelescope via the SchedIn port. The component retrieves the current time, reads detector ADC values, applies thresholds, and updates housekeeping telemetry when no valid particle is detected.

Scheduler → SiliconTelescope : SchedIn
SiliconTelescope → TimeService : TimeGet
TimeService → SiliconTelescope : Time
SiliconTelescope → SiliconTelescope : Read ADC layers
SiliconTelescope → SiliconTelescope : Check thresholds
SiliconTelescope → Telemetry : Update housekeeping telemetry


### Particle Detection
Upon a valid detector hit, the component performs ΔE–E energy reconstruction, classifies the particle type, updates telemetry channels, and emits a ParticleDetected event.

Scheduler → SiliconTelescope : SchedIn
SiliconTelescope → TimeService : TimeGet
TimeService → SiliconTelescope : Time
SiliconTelescope → SiliconTelescope : Read ADC layers
SiliconTelescope → SiliconTelescope : ΔE–E energy calculation
SiliconTelescope → SiliconTelescope : classifyParticle()
SiliconTelescope → Telemetry : Send energy & particle class
SiliconTelescope → EventLogger : ParticleDetected

### Radiation Storm Alarm
If the detected particle rate exceeds the configured threshold, the component transitions to the Alarm state and emits a RadiationStormWarning event. 

Scheduler → SiliconTelescope : SchedIn
SiliconTelescope → SiliconTelescope : Update event rate
SiliconTelescope → EventLogger : RadiationStormWarning
SiliconTelescope → Telemetry : Update alarm telemetry


### Enable / Disable Instrument
The component responds to ground commands that enable or disable the instrument, transitioning between Off and Idle states and reporting command status.

Ground → CmdDispatcher : EnableInstrument
CmdDispatcher → SiliconTelescope : CmdIn
SiliconTelescope → SiliconTelescope : Change state (Off → Idle)
SiliconTelescope → CmdDispatcher : CmdResponseOut (OK)


## Parameters

| Name | Description |
|----|----|
| EnableInstrument | Enables or disables the instrument (0 = Off, 1 = On) |
| EnergyThreshold | Minimum energy required to register a valid particle hit |
| StormRateThreshold | Event rate threshold for triggering radiation storm alarms |
| EnableTelemetry | Enables or disables telemetry output |
| EnableEvents | Enables or disables event generation |

## Commands

| Name | Description |
|----|----|
| EnableInstrument | Enables the silicon particle telescope and transitions to Idle state |
| DisableInstrument | Disables the instrument and transitions to Off state |
| ResetCounters | Resets particle event counters and rate tracking |
| ForceAlarmClear | Clears alarm state and resumes normal detection |

## Events

| Name | Description |
|----|----|
| ParticleDetected | Generated when a valid charged particle is detected and classified |
| RadiationStormWarning | Generated when particle event rate exceeds configured threshold |
| InstrumentDisabled | Generated when the instrument is disabled or powered off |
| InstrumentEnabled | Generated when the instrument is enabled or powered on and idle


## Telemetry

| Name | Type | Description |
|----|----|----|
| EventCount | U32 | Total particle events detected |
| EnergyLayer1 | F32 | Energy measured in detector Layer 1 |
| EnergyLayer2 | F32 | Energy measured in detector Layer 2 |
| EnergyLayer3 | F32 | Residual energy in Layer 3 |
| ParticleClass | U8 | Classified particle type (proton/alpha/heavy ion) |
| InstrumentState | U8 | Current instrument state (Off, Idle, Detecting, Alarm) |
| Rate | F32 | Particle event rate (events/sec) |
| AlarmFlag | U8 | Indicates whether component is in Alarm state |


## Unit Tests

| Name | Description | Output | Coverage |
|----|----|----|----|
| ADC Reading | Verify ADC values are read correctly | Layer energies | Full read path |
| Particle Classification | Verify ΔE–E logic classifies correctly | ParticleClass | Classification logic |
| Rate & Alarm | Verify alarm triggers when rate exceeds threshold | AlarmFlag | Alarm state |
| Telemetry Output | Verify telemetry channels update | TlmOut | All telemetry |
| Command Handling | Verify commands enable/disable instrument | CmdResponseOut + state | CmdIn handling |


## Requirements

| Name | Description | Validation |
|----|----|----|
| R1: Particle Detection | Component shall detect charged particles passing through the silicon layers | Inject test signals into ADCs; verify detection in telemetry |
| R2: Particle Classification | Component shall classify detected particles as proton, alpha, or heavy ion | Compare classification against known calibration source |
| R3: Energy Measurement | Component shall measure energy in each detector layer | Feed known energy pulses; verify telemetry values |
| R4: Alarm on High Rate | Component shall generate a RadiationStormWarning if particle rate exceeds threshold | Simulate high particle rate; verify event is emitted |
| R5: Scheduler Execution | Component shall execute Run_handler on each SchedIn trigger | Observe telemetry updates every scheduler cycle |
| R6: Telemetry Reporting | Component shall report EventCount, energy layers, particle class, state, rate, and alarm flag | Verify GDS receives correct telemetry |
| R7: Enable/Disable | Component shall transition between Off and Idle when enabled or disabled | Send EnableInstrument/DisableInstrument commands and verify state change |
| R8: Command Response | Component shall respond to all commands with success/failure | Send commands and verify CmdResponseOut |


## Change Log
| Date | Description | Author
|---|---|
|12/20/2025| Initial Draft | Daniel Simmons
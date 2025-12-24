module SiliconTelescope {
    @ F′ component that autonomously detects charged particles in space using a stacked silicon detector array.
    active component SiliconTelescope {

        # One async command/port is required for active components
        # This should be overridden by the developers with a useful command/port
        @ TODO
        async command TODO opcode 0

        ##############################################################################
        #### Uncomment the following examples to start customizing your component ####
        ##############################################################################

        # @ Example async command
        # async command COMMAND_NAME(param_name: U32)

        # @ Example telemetry counter
        # telemetry ExampleCounter: U64

        # @ Example event
        # event ExampleStateEvent(example_state: Fw.On) severity activity high id 0 format "State set to {}"

        # @ Example port: receiving calls from the rate group
        # sync input port run: Svc.Sched

        # @ Example parameter
        # param PARAMETER_NAME: U32

        ##############################################################################
        #### Commands ################################################################
        ##############################################################################
        @ Command to Enable the SiliconTelescope component
        async command EnableInstrument
        
        @ Command to Disable the SiliconTelescope component
        async command DisableInstrument
        
        @ Command to Reset the Particle Counter in the SiliconTelescope component
        async command ResetCounters
        
        @ Command to Clear the alarm in the SiliconTelescope component (Radiation Storm Warning)
        async command ForceAlarmClear

        ##############################################################################
        #### Events ##################################################################
        ##############################################################################

        @ Event for when the SiliconTelescope component is enabled
        event InstrumentEnabled severity activity low format "SiliconTelescope IDLE"

        @ Event for when the SiliconTelescope component is disabled
        event InstrumentDisabled severity activity low format "SiliconTelescope OFF"
        
        @ Event for when a particle is detected by the SiliconTelescope component
        event ParticleDetectedEvent(particle:U8) severity activity low format "Particle Detected {}"
        
        @ Event for when the SiliconTelescope component detects a radiation storm
        event RadiationStormWarning(rate:F32) severity activity high format "Radiation Storm Warning Rate: {}"

        @ Event for when the SiliconTelescope component's counters are reset
        event CountersResetEvent severity activity low format "SiliconTelescope component counters reset"

        @ Event for when the SiliconTelescope component's alarm is cleared
        event AlarmClearedEvent severity activity high format "SiliconTelescope component alarm cleared"

        ###############################################################################
        # Standard AC Ports: Required for Channels, Events, Commands, and Parameters  #
        ###############################################################################
        
        sync input port schedIn: Svc.Sched

        sync input port run: Svc.Sched

        @ Port for requesting the current time
        time get port timeCaller

         @ Port for sending command registrations
        command reg port cmdRegOut

        @ Port for receiving commands
        command recv port cmdIn

        @ Port for sending command responses
        command resp port cmdResponseOut

        @ Port for sending textual representation of events
        text event port logTextOut
        
        param EnableInstrument: U8 default 0
        @ Enables or disables the instrument
        @ 0 = Off, 1 = On

        param EnergyThreshold: F32 default 1.0 
        @ Minimum energy required to register a valid particle hit

        param StormRateThreshold: F32 default 50.0 
        @ Event rate threshold for triggering radiation storm alarms

        param EnableTelemetry: U8 default 1
        @ Enables or disables telemetry output
        @ 0 = Disabled, 1 = Enabled

        param EnableEvents: U8 default 1
        @ Enables or disables event generation
        @ 0 = Disabled, 1 = Enabled

        @ Port to return the value of a parameter
        param get port prmGetOut

        @Port to set the value of a parameter
        param set port prmSetOut

        @ Port for sending events to downlink
        event port logOut
        
        @ Port for sending telemetry channels to downlink
        telemetry port tlmOut

        @ Total number of detected particle events
        telemetry EventCount: U32

        @ Energy deposited in silicon detector layer 1 (ΔE)
        telemetry EnergyLayer1: F32 

        @ Energy deposited in silicon detector layer 2 (ΔE)
        telemetry EnergyLayer2: F32 

        @ Residual energy measured in silicon detector layer 3 (E)
        telemetry EnergyLayer3: F32 

        @ Classified particle type
        @ 0 = Unknown, 1 = Proton, 2 = Alpha, 3 = Heavy Ion
        telemetry ParticleClass: U8

        @ Current operational state of the instrument
        @ 0 = Off, 1 = Idle, 2 = Detecting, 3 = Alarm
        telemetry InstrumentState: U8

        @ Particle detection rate in events per second
        telemetry EventRate: F32 

        @ Alarm status flag
        @ 0 = Normal, 1 = Radiation alarm active
        telemetry AlarmFlag: U8

        telemetry SampleTime: U32

    }
}
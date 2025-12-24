// ======================================================================
// \title  SiliconTelescope.cpp
// \author valedictorian101
// \brief  cpp file for SiliconTelescope component implementation class
// ======================================================================

#include "Siliconparticletelescope/Components/SiliconTelescope/SiliconTelescope.hpp"

namespace SiliconTelescope {

// ----------------------------------------------------------------------
// Component construction and destruction
// ----------------------------------------------------------------------

SiliconTelescope ::SiliconTelescope(const char* const compName) : SiliconTelescopeComponentBase(compName) {}

SiliconTelescope ::~SiliconTelescope() {}

// ----------------------------------------------------------------------
// Handler implementations for typed input ports
// ----------------------------------------------------------------------

void SiliconTelescope ::schedIn_handler(FwIndexType portNum, U32 context) {
    if (this->instrumentState == DETECTING) {
    return;
}


    /*----------------------------------------------------------
     * 1. Read ADC layers
     *----------------------------------------------------------*/
    F32 e1 = this->readAdcLayer1();
    F32 e2 = this->readAdcLayer2();
    F32 e3 = this->readAdcLayer3();

    /*----------------------------------------------------------
     * 2. Timestamp immediately after ADC read
     *----------------------------------------------------------*/
    Fw::Time sampleTime = this->getTime();

    /*----------------------------------------------------------
     * 3. Store values
     *----------------------------------------------------------*/
    this->energyLayer1 = e1;
    this->energyLayer2 = e2;
    this->energyLayer3 = e3;

    /*----------------------------------------------------------
     * 4. Particle classification
     *----------------------------------------------------------*/
    this->particleClass = this->classifyParticle(e1, e2, e3);

    /*----------------------------------------------------------
     * 5. Update event count & rate
     *----------------------------------------------------------*/
    this->eventCount++;
    this->eventRate = this->computeEventRate();

    
    /*----------------------------------------------------------
     * 6. Radiation storm alarm logic
     *----------------------------------------------------------*/
    if (this->eventRate > this->energyThreshold) {
        this->instrumentState = ALARM;
        this->alarmFlag = ALARM_SET;

        this->log_ACTIVITY_HI_RadiationStormWarning(static_cast<F32>(this->eventRate));
    } else {
        this->alarmFlag = CLEAR;
    }

    /*----------------------------------------------------------
     * 7. Telemetry output
     *----------------------------------------------------------*/
    this->tlmWrite_SampleTime(
    static_cast<U32>(sampleTime.getSeconds()), // or other numeric meaning
    sampleTime
);

    this->tlmWrite_EnergyLayer1(e1);
    this->tlmWrite_EnergyLayer2(e2);
    this->tlmWrite_EnergyLayer3(e3);

    this->tlmWrite_ParticleClass(
        static_cast<U8>(this->particleClass)
    );

    this->tlmWrite_EventCount(this->eventCount);
    this->tlmWrite_EventRate(this->eventRate);

    this->tlmWrite_InstrumentState(
        static_cast<U8>(this->instrumentState)
    );

    this->tlmWrite_AlarmFlag(
        static_cast<U8>(this->alarmFlag)
    );

    /*----------------------------------------------------------
     * 8. Event logging
     *----------------------------------------------------------*/
    this->log_ACTIVITY_LO_ParticleDetectedEvent(static_cast<U8>(this->particleClass));


        

}

void SiliconTelescope::run_handler(FwIndexType portNum, U32 context) {

    // ======================================================
    // 1️⃣ Read back parameters from prmGetOut
    // ======================================================
    Fw::ParamValid validEnableInstrument = Fw::ParamValid::INVALID;
    U8 enableInstrument = this->paramGet_EnableInstrument(validEnableInstrument);

    Fw::ParamValid validEnergyThreshold = Fw::ParamValid::INVALID;
    F32 energyThreshold = this->paramGet_EnergyThreshold(validEnergyThreshold);

    Fw::ParamValid validStormRate = Fw::ParamValid::INVALID;
    F32 stormRateThreshold = this->paramGet_StormRateThreshold(validStormRate);

    Fw::ParamValid validEnableTelemetry = Fw::ParamValid::INVALID;
    U8 enableTelemetry = this->paramGet_EnableTelemetry(validEnableTelemetry);

    Fw::ParamValid validEnableEvents = Fw::ParamValid::INVALID;
    U8 enableEvents = this->paramGet_EnableEvents(validEnableEvents);
    // Ensure all parameters are valid
    FW_ASSERT(
        validEnableInstrument == Fw::ParamValid::VALID &&
        validEnergyThreshold == Fw::ParamValid::VALID &&
        validStormRate == Fw::ParamValid::VALID &&
        validEnableTelemetry == Fw::ParamValid::VALID &&
        validEnableEvents == Fw::ParamValid::VALID,
        static_cast<FwAssertArgType>(portNum)
    );

    // ======================================================
    // 2️⃣ Check if the instrument is enabled
    // ======================================================
    if (enableInstrument == 0) {
        // Instrument is off, nothing to do
        return;
    }

    // ======================================================
    // 3️⃣ Read or measure event data
    // ======================================================
    F32 measuredEnergy = this->energyLayer1 + this->energyLayer2 + this->energyLayer3; 
    if (measuredEnergy < energyThreshold) {
        // Energy too low, ignore
        return;
    }

    F32 currentRate = this->eventRate; // hypothetical function
    if (currentRate > stormRateThreshold && enableEvents) {
        // Radiation storm detected
        this->log_ACTIVITY_HI_RadiationStormWarning(currentRate); // emit event
    }

    // ======================================================
    // 4️⃣ Send telemetry if enabled
    // ======================================================
    if (enableTelemetry) {
        this->tlmWrite_EnergyLayer1(this->energyLayer1);
        this->tlmWrite_EnergyLayer2(this->energyLayer2);
        this->tlmWrite_EnergyLayer3(this->energyLayer3);
        this->tlmWrite_EventRate(currentRate);
   // emit telemetry
    }

    // ======================================================
    // 5️⃣ Update instrument state
    // ======================================================
    this->instrumentState = DETECTING;


} // end SiliconTelescope::run_handler
// ----------------------------------------------------------------------
// Handler implementations for commands
// ----------------------------------------------------------------------

void SiliconTelescope ::TODO_cmdHandler(FwOpcodeType opCode, U32 cmdSeq) {
    
    this->cmdResponse_out(opCode, cmdSeq, Fw::CmdResponse::OK);
}


void SiliconTelescope ::EnableInstrument_cmdHandler(FwOpcodeType opCode, U32 cmdSeq) {
    if(this->instrumentState == OFF) {
        this->instrumentState = IDLE;
        this->log_ACTIVITY_LO_InstrumentEnabled();
    this->cmdResponse_out(opCode, cmdSeq, Fw::CmdResponse::OK);
    }else {
        this->cmdResponse_out(opCode, cmdSeq, Fw::CmdResponse::EXECUTION_ERROR);
    }
}

void SiliconTelescope ::DisableInstrument_cmdHandler(FwOpcodeType opCode, U32 cmdSeq) {
    if(this->instrumentState != OFF) {
        this->instrumentState = OFF;
        this->log_ACTIVITY_LO_InstrumentDisabled();
        this->cmdResponse_out(opCode, cmdSeq, Fw::CmdResponse::OK);
    }else {
        this->cmdResponse_out(opCode, cmdSeq, Fw::CmdResponse::EXECUTION_ERROR);
    }
}

void SiliconTelescope ::ResetCounters_cmdHandler(FwOpcodeType opCode, U32 cmdSeq) {
    if(this->instrumentState == DETECTING) {
        this->instrumentState = IDLE;
        this->log_ACTIVITY_LO_CountersResetEvent();
        this->tlmWrite_EventCount(0);
        this->cmdResponse_out(opCode, cmdSeq, Fw::CmdResponse::OK);
    }else {
        this->cmdResponse_out(opCode, cmdSeq, Fw::CmdResponse::EXECUTION_ERROR);
    }
}

void SiliconTelescope ::ForceAlarmClear_cmdHandler(FwOpcodeType opCode, U32 cmdSeq) {
    if (this->instrumentState == ALARM) {
        this->instrumentState = IDLE;
        this->log_ACTIVITY_HI_AlarmClearedEvent();
        this->cmdResponse_out(opCode, cmdSeq, Fw::CmdResponse::OK);
    }else {
        this->cmdResponse_out(opCode, cmdSeq, Fw::CmdResponse::EXECUTION_ERROR);
    }

}

float SiliconTelescope::readAdcLayer1() {
    return 0.0f; // stub
}

float SiliconTelescope::readAdcLayer2() {
    return 0.0f;
}

float SiliconTelescope::readAdcLayer3() {
    return 0.0f;
}

SiliconTelescope::ParticleClass SiliconTelescope::classifyParticle(F32 e1, F32 e2, F32 e3) {
    // TODO: implement logic
    return ParticleClass::UNKNOWN;  // placeholder
}

float SiliconTelescope::computeEventRate() {
    return 0.0f;
}               

} // namespace SiliconTelescope

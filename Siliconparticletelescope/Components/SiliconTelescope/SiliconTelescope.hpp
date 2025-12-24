// ======================================================================
// \title  SiliconTelescope.hpp
// \author valedictorian101
// \brief  hpp file for SiliconTelescope component implementation class
// ======================================================================

#ifndef SiliconTelescope_SiliconTelescope_HPP
#define SiliconTelescope_SiliconTelescope_HPP

#include "Siliconparticletelescope/Components/SiliconTelescope/SiliconTelescopeComponentAc.hpp"

namespace SiliconTelescope {

class SiliconTelescope final : public SiliconTelescopeComponentBase {
  public:
    // ----------------------------------------------------------------------
    // Component construction and destruction
    // ----------------------------------------------------------------------
    //! Handler implementation for run
    void run_handler(FwIndexType portNum,  //!< The port number
                     U32 context           //!< The call order
                     ) override;
    //! Construct SiliconTelescope object
    SiliconTelescope(const char* const compName  //!< The component name
    );

    //! Destroy SiliconTelescope object
    ~SiliconTelescope();
  
    private:
    // ----------------------------------------------------------------------
    // Component states
    // ----------------------------------------------------------------------

    //! Internal operational states of the SiliconTelescope
    enum InstrumentState {
      OFF = 0,       // The component is not active
      IDLE = 1,      // The component is active but not detecting particles
      DETECTING = 2, // The component is active and detecting particles
      ALARM = 3      // The component is in an alarm state (Radiation Storm Warning)
    };
    InstrumentState instrumentState = OFF;

    enum ParticleClass {
      UNKNOWN = 0,   // Unknown particle class
      PROTON = 1,    // Proton particle class
      ALPHA = 2,     // Alpha particle class
      HEAVYION = 3,  // Heavy ion particle class
    };
    ParticleClass particleClass   = UNKNOWN;
    
    enum AlarmFlag {
      CLEAR = 0,     // No alarm
      ALARM_SET = 1         // Alarm set (Radiation Storm Warning)
    };
    AlarmFlag alarmFlag = CLEAR;

    private:
    // ----------------------------------------------------------------------
    // Handler implementations for typed input ports
    // ----------------------------------------------------------------------
    
    //! Handler implementation for schedIn
    void schedIn_handler(FwIndexType portNum,  //!< The port number
                         U32 context           //!< The call order
                         ) override;

  private:
    // ----------------------------------------------------------------------
    // Handler implementations for commands
    // ----------------------------------------------------------------------

    //! Handler implementation for command TODO
    //!
    //! TODO
    void TODO_cmdHandler(FwOpcodeType opCode,  //!< The opcode
                         U32 cmdSeq            //!< The command sequence number
                         ) override;

    //! Handler implementation for command EnableInstrument
    //!
    //! Command to Enable the SiliconTelescope component
    void EnableInstrument_cmdHandler(FwOpcodeType opCode,  //!< The opcode
                                     U32 cmdSeq            //!< The command sequence number
                                     ) override;

    //! Handler implementation for command DisableInstrument
    //!
    //! Command to Disable the SiliconTelescope component
    void DisableInstrument_cmdHandler(FwOpcodeType opCode,  //!< The opcode
                                      U32 cmdSeq            //!< The command sequence number
                                      ) override;

    //! Handler implementation for command ResetCounters
    //!
    //! Command to Reset the Particle Counter in the SiliconTelescope component
    void ResetCounters_cmdHandler(FwOpcodeType opCode,  //!< The opcode
                                  U32 cmdSeq            //!< The command sequence number
                                  ) override;

    //! Handler implementation for command ForceAlarmClear
    //!
    //! Command to Clear the alarm in the SiliconTelescope component (Radiation Storm Warning)
    void ForceAlarmClear_cmdHandler(FwOpcodeType opCode,  //!< The opcode
                                    U32 cmdSeq            //!< The command sequence number
                                    ) override;
U32 eventCount;
F32 energyLayer1;
F32 energyLayer2;
F32 energyLayer3;
F32 eventRate;
F32 readAdcLayer1();
F32 readAdcLayer2();
F32 readAdcLayer3();

F32 energyThreshold;
F32 stormRateThreshold;

bool enableTelemetry;
bool enableEvent;

ParticleClass classifyParticle(F32 e1, F32 e2, F32 e3);
F32 computeEventRate();


};

}  // namespace SiliconTelescope

#endif

#ifndef PLANT_REGISTERS_HPP
#define PLANT_REGISTERS_HPP

#include <cstdint>

namespace PlantRegisters {

    constexpr uint16_t TOTAL_REGISTERS = 64;

    // 1. BOILER & STEAM DRUM SUBSYSTEM (Registers 0 - 9)
    constexpr uint16_t REG_BOILER_DRUM_TEMP         = 0;
    constexpr uint16_t REG_BOILER_DRUM_PRESS        = 1;
    constexpr uint16_t REG_BOILER_DRUM_LEVEL        = 2;
    constexpr uint16_t REG_SUPERHEATER_TEMP         = 3;
    constexpr uint16_t REG_STEAM_MASS_FLOW          = 4;
    constexpr uint16_t REG_FEEDWATER_MASS_FLOW      = 5;
    constexpr uint16_t REG_SAFETY_VALVE_1           = 6;
    constexpr uint16_t REG_SAFETY_VALVE_2           = 7;
    constexpr uint16_t REG_ATTEMPERATOR_SPRAY       = 8;
    constexpr uint16_t REG_BLOWDOWN_VALVE           = 9;

    // 2. COMBUSTION & DRAFT AIR SUBSYSTEM (Registers 10 - 19)
    constexpr uint16_t REG_FUEL_FEED_RATE           = 10;
    constexpr uint16_t REG_FD_FAN_SPEED             = 11;
    constexpr uint16_t REG_ID_FAN_SPEED             = 12;
    constexpr uint16_t REG_FURNACE_PRESSURE         = 13;
    constexpr uint16_t REG_FLUE_GAS_O2              = 14;
    constexpr uint16_t REG_AIR_FUEL_RATIO           = 15;
    constexpr uint16_t REG_BURNER_FIRING_STATE      = 16;
    constexpr uint16_t REG_FLAME_DETECTOR           = 17;
    constexpr uint16_t REG_SOOTBLOWER_STATE         = 18;
    constexpr uint16_t REG_COMBUSTION_EFFICIENCY    = 19;

    // 3. STEAM TURBINE & DEH GOVERNOR SUBSYSTEM (Registers 20 - 29)
    constexpr uint16_t REG_TURBINE_SPEED_RPM        = 20;
    constexpr uint16_t REG_MAIN_STEAM_STOP_VALVE    = 21;
    constexpr uint16_t REG_GOVERNOR_CONTROL_VALVE   = 22;
    constexpr uint16_t REG_TURBINE_VIBRATION_BRG1   = 23;
    constexpr uint16_t REG_TURBINE_VIBRATION_BRG2   = 24;
    constexpr uint16_t REG_TURBINE_ROTOR_EXPANSION  = 25;
    constexpr uint16_t REG_LUBE_OIL_PRESSURE        = 26;
    constexpr uint16_t REG_LUBE_OIL_TEMP            = 27;
    constexpr uint16_t REG_TURBINE_TRIP_SOLENOID    = 28;
    constexpr uint16_t REG_TURBINE_CHEST_TEMP       = 29;

    // 4. SYNCHRONOUS GENERATOR & ELECTRICAL SWITCHYARD (Registers 30 - 39)
    constexpr uint16_t REG_GEN_ACTIVE_POWER_MW      = 30;
    constexpr uint16_t REG_GEN_REACTIVE_POWER_MVAR  = 31;
    constexpr uint16_t REG_GEN_FREQUENCY_HZ         = 32;
    constexpr uint16_t REG_GEN_TERMINAL_VOLT_KV     = 33;
    constexpr uint16_t REG_GRID_BREAKER_52G         = 34;
    constexpr uint16_t REG_SYNCHROSCOPE_PHASE_DELTA = 35;
    constexpr uint16_t REG_EXCITER_FIELD_CURRENT    = 36;
    constexpr uint16_t REG_POWER_FACTOR             = 37;
    constexpr uint16_t REG_STATOR_TEMP              = 38;
    constexpr uint16_t REG_GRID_SYNC_PERMIT         = 39;

    // 5. CONDENSER & FEEDWATER LOOP SUBSYSTEM (Registers 40 - 49)
    constexpr uint16_t REG_COND_HOTWELL_TEMP        = 40;
    constexpr uint16_t REG_COND_VACUUM_INHG         = 41;
    constexpr uint16_t REG_CIRC_WATER_FLOW          = 42;
    constexpr uint16_t REG_CIRC_WATER_INLET_TEMP    = 43;
    constexpr uint16_t REG_BFP_A_SPEED              = 44;
    constexpr uint16_t REG_BFP_B_SPEED              = 45;
    constexpr uint16_t REG_DEAERATOR_PRESSURE       = 46;
    constexpr uint16_t REG_DEAERATOR_LEVEL          = 47;
    constexpr uint16_t REG_CONDENSATE_PUMP_STATE    = 48;
    constexpr uint16_t REG_COOLING_TOWER_FAN        = 49;

    // 6. SAFETY INSTRUMENTED SYSTEM (SIS) & OPERATOR COMMANDS (Registers 50 - 63)
    constexpr uint16_t REG_MASTER_FUEL_TRIP         = 50;
    constexpr uint16_t REG_TURBINE_TRIP             = 51;
    constexpr uint16_t REG_GENERATOR_TRIP           = 52;
    constexpr uint16_t REG_EMERGENCY_SHUTDOWN_CMD   = 53;
    constexpr uint16_t REG_ALARM_WORD_HIGH          = 54;
    constexpr uint16_t REG_ALARM_WORD_LOW           = 55;
    constexpr uint16_t REG_FIRST_OUT_TRIP_CODE      = 56;
    constexpr uint16_t REG_OPERATOR_TARGET_MW       = 57;
    constexpr uint16_t REG_OPERATOR_TARGET_DRUM_LVL = 58;
    constexpr uint16_t REG_WATCHDOG_HEARTBEAT       = 59;
    constexpr uint16_t REG_PLC_MODE                 = 60;
    constexpr uint16_t REG_ANOMALY_STATUS           = 61;
    constexpr uint16_t REG_SECURITY_ALERT_LEVEL     = 62;
    constexpr uint16_t REG_RESET_SIMULATION_CMD     = 63;

    // SECURITY & ANOMALY DETECTION BITMASKS
    namespace AnomalyBits {
        constexpr uint16_t NONE                          = 0;
        constexpr uint16_t RAPID_FUEL_MANIPULATION       = (1 << 0);
        constexpr uint16_t PRESSURE_TEMP_DISPARITY       = (1 << 1);
        constexpr uint16_t MASS_BALANCE_IMBALANCE        = (1 << 2);
        constexpr uint16_t TURBINE_SPEED_RUNAWAY         = (1 << 3);
        constexpr uint16_t COOLING_WATER_COLLAPSE        = (1 << 4);
        constexpr uint16_t SENSOR_SPOOFING_INCONSISTENCY = (1 << 5);
    }

    // SECURITY ALERT LEVELS
    namespace SecurityAlertLevel {
        constexpr uint16_t NORMAL   = 0;
        constexpr uint16_t WARNING  = 1;
        constexpr uint16_t CRITICAL = 2;
        constexpr uint16_t TRIPPED  = 3;
    }

    // FIRST-OUT ROOT CAUSE CODES
    namespace FirstOutCode {
        constexpr uint16_t NONE                    = 0;
        constexpr uint16_t MANUAL_ESD_OPERATOR     = 1;
        constexpr uint16_t BOILER_OVERPRESSURE     = 2;
        constexpr uint16_t DRUM_LEVEL_LOW_LOW      = 3;
        constexpr uint16_t DRUM_LEVEL_HIGH_HIGH    = 4;
        constexpr uint16_t FLAME_FAILURE           = 5;
        constexpr uint16_t TURBINE_OVERSPEED       = 6;
        constexpr uint16_t HIGH_BEARING_VIBRATION  = 7;
        constexpr uint16_t LOSS_OF_LUBE_OIL        = 8;
        constexpr uint16_t CONDENSER_VACUUM_LOSS   = 9;
        constexpr uint16_t GENERATOR_REVERSE_POWER = 10;
        constexpr uint16_t LOSS_OF_EXCITATION      = 11;
        constexpr uint16_t ELECTRICAL_FAULT_87G    = 12;
    }

    // ALARM BITMASK DEFINITIONS (LOW WORD)
    namespace AlarmLowBits {
        constexpr uint16_t BOILER_PRESS_HIGH      = (1 << 0);
        constexpr uint16_t BOILER_PRESS_HI_HI     = (1 << 1);
        constexpr uint16_t DRUM_LEVEL_LOW         = (1 << 2);
        constexpr uint16_t DRUM_LEVEL_LO_LO       = (1 << 3);
        constexpr uint16_t DRUM_LEVEL_HIGH        = (1 << 4);
        constexpr uint16_t DRUM_LEVEL_HI_HI       = (1 << 5);
        constexpr uint16_t SUPERHEATER_TEMP_HIGH  = (1 << 6);
        constexpr uint16_t FURNACE_PRESS_ABNORMAL = (1 << 7);
        constexpr uint16_t FLAME_LOST             = (1 << 8);
        constexpr uint16_t TURBINE_VIBRATION_WARN = (1 << 9);
        constexpr uint16_t TURBINE_VIBRATION_TRIP = (1 << 10);
        constexpr uint16_t TURBINE_OVERSPEED_WARN = (1 << 11);
        constexpr uint16_t TURBINE_OVERSPEED_TRIP = (1 << 12);
        constexpr uint16_t LUBE_OIL_PRESS_LOW     = (1 << 13);
        constexpr uint16_t CONDENSER_VACUUM_LOW   = (1 << 14);
        constexpr uint16_t HOTWELL_TEMP_HIGH      = (1 << 15);
    }

    // ALARM BITMASK DEFINITIONS (HIGH WORD)
    namespace AlarmHighBits {
        constexpr uint16_t MASTER_FUEL_TRIP_ACTIVE = (1 << 0);
        constexpr uint16_t TURBINE_TRIP_ACTIVE     = (1 << 1);
        constexpr uint16_t GENERATOR_TRIP_ACTIVE   = (1 << 2);
        constexpr uint16_t SYNCHRONIZATION_FAIL    = (1 << 3);
        constexpr uint16_t REVERSE_POWER_TRIP      = (1 << 4);
        constexpr uint16_t STATOR_TEMP_HIGH        = (1 << 5);
        constexpr uint16_t BFP_A_TRIP              = (1 << 6);
        constexpr uint16_t BFP_B_TRIP              = (1 << 7);
        constexpr uint16_t DEAERATOR_LEVEL_LOW     = (1 << 8);
        constexpr uint16_t ESD_TRIGGERED           = (1 << 9);
    }
}

#endif // PLANT_REGISTERS_HPP
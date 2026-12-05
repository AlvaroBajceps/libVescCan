#ifndef VESC_Structs_h_
#define VESC_Structs_h_

#include <libVescCan/VESC_Mux_Consts.h>
#include <libVescCan/VESC_Defines.h>
#include <libVescCan/VESC_Consts.h>
#include <libVescCan/VESC_Heartbeat_Consts.h>
#include <libVescCan/VESC_HotSwap_Consts.h>
#include <libVescCan/VESC_Status_10_Consts.h>
#include <libVescCan/VESC_Status_11_Consts.h>
#include <stdint.h>

//****
// structs
//****


/// <summary>
/// Basicly CAN Frame.
/// Literally can be reinterpreted as CAN Frame.
/// </summary>
typedef struct _VESC_RawFrame
{
#if __BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__
    VESC_Id_t vescID;
    VESC_Command_t command;
    uint16_t _reserved;
#elif __BYTE_ORDER__ == __ORDER_BIG_ENDIAN__
    uint16_t _reserved;
    VESC_Command_t command;
    VESC_Id_t vescID;
#else
#error "Unsupported endiannes"
#endif
    uint8_t can_dlc;
    uint8_t _pad0;
    uint8_t _res0;
    uint8_t _res1;

    uint8_t rawData[VESC_CAN_DLEN_MAX];
} _VESC_GCC_ATTRIBUTE_PACKED VESC_RawFrame;

/// <summary>
/// Frame for commanding.
/// For commands 0-4 and 10-13 use `commandData`.
/// For command 5 use `commandDataExB`.
/// For command 6 use `commandDataEx_0`, `commandDataEx_1` and `commandDataEx_2`.
/// Convert to VESC_RawFrame before sending!
/// </summary>
typedef struct _VESC_CommandFrame
{
    VESC_Id_t vescID;
    VESC_Command_t command;
    union {
        //For commands 0-4 and 10-13
        float commandData;

		//For command 5
		uint8_t commandDataExB;

        //For command 6
        struct {
			//For command 6 position
            float commandDataEx_0;
			//For command 6 speed
            float commandDataEx_1;
            //For command 6 acceleration
			float commandDataEx_2;
        };

		uint8_t _commandDataRaw[12];
	};
} VESC_CommandFrame;

/* Generic SET_CONFIG payload. The addressed device defines both bytes. */
typedef struct _VESC_SetConfig
{
    VESC_Id_t vescID;
    uint8_t data[VESC_CAN_SET_CONFIG_DLEN];
} VESC_SetConfig;


/// <summary>
/// Status 1 frame
/// Convert to VESC_RawFrame before sending!
/// </summary>
typedef struct _VESC_Status_1
{
    VESC_Id_t vescID;
    float erpm;
    float current;
    float dutyCycle;
} VESC_Status_1;

/// <summary>
/// Status 2 frame
/// Convert to VESC_RawFrame before sending!
/// </summary>
typedef struct _VESC_Status_2
{
    VESC_Id_t vescID;
    float apmHours;
    float apmHoursChg;
} VESC_Status_2;

/// <summary>
/// Status 3 frame
/// Convert to VESC_RawFrame before sending!
/// </summary>
typedef struct _VESC_Status_3
{
    VESC_Id_t vescID;
    float wattHours;
    float wattHoursChg;
} VESC_Status_3;

/// <summary>
/// Status 4 frame
/// Convert to VESC_RawFrame before sending!
/// </summary>
typedef struct _VESC_Status_4
{
    VESC_Id_t vescID;
    float tempFet;
    float tempMotor;
    float currentIn;
    float pidPos;
} VESC_Status_4;

/// <summary>
/// Status 5 frame
/// Convert to VESC_RawFrame before sending!
/// </summary>
typedef struct _VESC_Status_5
{
    VESC_Id_t vescID;
    float tachometer;
    float voltsIn;
} VESC_Status_5;

/// <summary>
/// Status 6 frame
/// Convert to VESC_RawFrame before sending!
/// </summary>
typedef struct _VESC_Status_6
{
    VESC_Id_t vescID;
    float adc1;
    float adc2;
    float adc3;
    float ppm;
} VESC_Status_6;

/// <summary>
/// Status 7 frame (note: not standard frame)
/// Convert to VESC_RawFrame before sending!
/// </summary>
typedef struct _VESC_Status_7
{
    VESC_Id_t vescID;
    float precisePos;
} VESC_Status_7;

/// <summary>
/// Status 8 frame (note: not standard frame)
/// Convert to VESC_RawFrame before sending!
/// </summary>
typedef struct _VESC_Status_8
{
    VESC_Id_t vescID;
    float weightA;
    float weightB;
    float weightC;
    float ph;
    float distance;
} VESC_Status_8;

/// <summary>
/// Status 9 frame (note: not standard frame)
/// Convert to VESC_RawFrame before sending!
/// </summary>
typedef struct _VESC_Status_9
{
    VESC_Id_t vescID;
    float voltage;       /* V, 0..25.5, nearest 0.1 V on wire. */
    float current;       /* A, -131.072 to +131.068. Positive means charging. */
    float temperature;   /* Celsius, -128..127, truncated to whole degrees. */
	float charge;        /* SOC percent, 0..100. */
	uint8_t minutesToTarget; /* 0..253; 254 = >=254 min; 255 = unavailable. */
	uint8_t batteryStatus;
	uint8_t safetyStatus;
} VESC_Status_9;

/// <summary>
/// Status 10 frame (note: not standard frame)
/// See VESC_Status_10_Consts.h for enum values.
/// Convert to VESC_RawFrame before sending!
/// </summary>
typedef struct _VESC_Status_10
{
    VESC_Id_t vescID;
    VESC_Status_10_CommunicationState communicationState;
	VESC_Status_10_controlMode_t controlMode;
} VESC_Status_10;

/// <summary>
/// Status 11 frame (note: cubemars frame)
/// Convert to VESC_RawFrame before sending!
/// </summary>
typedef struct _VESC_Status_11
{
    VESC_Id_t vescID;
    float position;
    float speed;
    float current;
    float motorTemp;
    VESC_Status_11_ErrorCode errorCode;

} VESC_Status_11;

/// <summary>
/// Status 12 frame (note: non-standard IMU quaternion, W, X, Y, Z).
/// Normalize the quaternion and convert to VESC_RawFrame before sending!
/// </summary>
typedef struct _VESC_Status_12
{
    VESC_Id_t vescID;
    float w;
    float x;
    float y;
    float z;
} VESC_Status_12;

/* HotSwap STATUS_13. The codec packs the four state fields into B6 and B7. */
typedef struct _VESC_Status_13
{
    VESC_Id_t vescID;
    uint8_t hsStatus;             /* B0, VESC_HOTSWAP_STATUS_MASK_* flags. */
    uint8_t efuseStatus;          /* B1, raw device value. */
    float resistorTemperature;    /* Celsius. B2 carries whole degrees or 0x80 for NaN. */
    uint8_t leftBatteryNumber;
    uint8_t centerBatteryNumber;
    uint8_t rightBatteryNumber;
    uint8_t controllerState;      /* VESC_HotSwapControllerState code. */
    uint8_t leftBatteryState;     /* VESC_HotSwapBatteryState code. */
    uint8_t centerBatteryState;
    uint8_t rightBatteryState;
} VESC_Status_13;

/* The codec combines flags and resetReason in B0. */
typedef struct _VESC_Heartbeat_Status
{
    VESC_Id_t vescID;
    uint8_t flags; /* Any combination of VESC_HeartbeatFlags. */
    VESC_HeartbeatResetReason resetReason;
    uint8_t deviceStatus; /* Device-specific B1. */
} VESC_Heartbeat_Status;

/// <summary>
/// Mux CamSelect frame (note: camera/mux frame)
/// Convert to VESC_RawFrame before sending!
/// </summary>
typedef struct _VESC_Mux_CamSel
{
    VESC_Id_t vescID;
    uint8_t cameraSelect;
} VESC_Mux_CamSel;

// <summary>
/// Mux Status frame (note: camera/mux frame)
/// Convert to VESC_RawFrame before sending!
/// </summary>
typedef struct _VESC_Mux_Status
{
    VESC_Id_t vescID;
    struct {
        bool state;
        VESC_Mux_Mode mode;
        uint8_t _reserved;
    } settings;
    struct {
        VESC_Mux_Power power;
        VESC_Mux_Band band;
        uint8_t channel;
        uint8_t _reserved;
    } vtxConfig;
    uint8_t cameraSelect;
    float vtxTemp;
    float boardTemp;
} VESC_Mux_Status;

//****
// internal structs
//****

typedef struct _VESC_CAN_Mux_Status_settings
{
    uint8_t state : 1;
    uint8_t mode : 2;
    uint8_t reserved : 5;
} VESC_CAN_Mux_Status_settings ;

typedef struct _VESC_CAN_Mux_Status_vtxConfig
{
    uint8_t power : 2;
    uint8_t band : 2;
    uint8_t channel : 3;
    uint8_t reserved : 1;
} VESC_CAN_Mux_Status_vtxConfig ;

#endif //VESC_Structs_h_

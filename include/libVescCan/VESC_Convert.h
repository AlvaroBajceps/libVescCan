#ifndef VESC_Convert_h_
#define VESC_Convert_h_

#include <libVescCan/VESC_Defines.h>
#include <libVescCan/VESC_Consts.h>
#include <libVescCan/VESC_Structs.h>
#include <libVescCan/VESC_Endian.h>
#include <libVescCan/VESC_Status_10_Consts.h>
#include <libVescCan/VESC_Status_11_Consts.h>

#define _VESC_WriteRawData8(rawf,off,in,scale) *( (int8_t*)&rawf->rawData[off] ) = (int8_t)(in * ((float)scale))
#define _VESC_WriteRawData16(rawf,off,in,scale) *( (int16_t*)&rawf->rawData[off] ) = VESC_htobe16( (int16_t)(in * ((float)scale)) )
#define _VESC_WriteRawData32(rawf,off,in,scale) *( (int32_t*)&rawf->rawData[off] ) = VESC_htobe32( (int32_t)(in * ((float)scale)) )
#define _VESC_WriteRawData64(rawf,off,in,scale) *( (int64_t*)&rawf->rawData[off] ) = VESC_htobe64( (int64_t)(in * ((float)scale)) )
#define _VESC_WriteRawData8u(rawf,off,in,scale) *( (uint8_t*)&rawf->rawData[off] ) = (uint8_t)(in * ((float)scale))
#define _VESC_WriteRawData16u(rawf,off,in,scale) *( (uint16_t*)&rawf->rawData[off] ) = VESC_htobe16( (uint16_t)(in * ((float)scale)) )
#define _VESC_WriteRawData32u(rawf,off,in,scale) *( (uint32_t*)&rawf->rawData[off] ) = VESC_htobe32( (uint32_t)(in * ((float)scale)) )
#define _VESC_WriteRawData64u(rawf,off,in,scale) *( (uint64_t*)&rawf->rawData[off] ) = VESC_htobe64( (uint64_t)(in * ((float)scale)) )

#define _VESC_ReadRawData8(dst,rawf,off,scale,explicitType) dst = explicitType(*((int8_t*)&rawf->rawData[off]) / ((float)scale))
#define _VESC_ReadRawData16(dst,rawf,off,scale,explicitType) dst = explicitType(VESC_be16toh(*((int16_t*)&rawf->rawData[off])) / ((float)scale))
#define _VESC_ReadRawData32(dst,rawf,off,scale,explicitType) dst = explicitType(VESC_be32toh(*((int32_t*)&rawf->rawData[off])) / ((float)scale))
#define _VESC_ReadRawData64(dst,rawf,off,scale,explicitType) dst = explicitType(VESC_be64toh(*((int64_t*)&rawf->rawData[off])) / ((float)scale))
#define _VESC_ReadRawData8u(dst,rawf,off,scale,explicitType) dst = explicitType(*((uint8_t*)&rawf->rawData[off]) / ((float)scale))
#define _VESC_ReadRawData16u(dst,rawf,off,scale,explicitType) dst = explicitType(VESC_be16toh(*((uint16_t*)&rawf->rawData[off])) / ((float)scale))
#define _VESC_ReadRawData32u(dst,rawf,off,scale,explicitType) dst = explicitType(VESC_be32toh(*((uint32_t*)&rawf->rawData[off])) / ((float)scale))
#define _VESC_ReadRawData64u(dst,rawf,off,scale,explicitType) dst = explicitType(VESC_be64toh(*((uint64_t*)&rawf->rawData[off])) / ((float)scale))

//****
// to VESC_RawFrame
//****

bool VESC_convertCmdToRaw(VESC_RawFrame* out, const VESC_CommandFrame* in);

bool VESC_convertStatus1ToRaw(VESC_RawFrame* out, const VESC_Status_1* in);

bool VESC_convertStatus2ToRaw(VESC_RawFrame* out, const VESC_Status_2* in);

bool VESC_convertStatus3ToRaw(VESC_RawFrame* out, const VESC_Status_3* in);

bool VESC_convertStatus4ToRaw(VESC_RawFrame* out, const VESC_Status_4* in);

bool VESC_convertStatus5ToRaw(VESC_RawFrame* out, const VESC_Status_5* in);

bool VESC_convertStatus6ToRaw(VESC_RawFrame* out, const VESC_Status_6* in);

bool VESC_convertStatus7ToRaw(VESC_RawFrame* out, const VESC_Status_7* in);

bool VESC_convertStatus8ToRaw(VESC_RawFrame* out, const VESC_Status_8* in);

/* STATUS_9 rejects non-finite or out-of-range source measurements.
 * Voltage rounds to 0.1 V and current to 1 mA (halves away from zero).
 * Temperature and charge truncate to whole units. Rejection leaves out unchanged. */
bool VESC_convertStatus9ToRaw(VESC_RawFrame* out, const VESC_Status_9* in);

bool VESC_convertStatus10ToRaw(VESC_RawFrame* out, const VESC_Status_10* in);

bool VESC_convertMuxCamSelToRaw(VESC_RawFrame* out, const VESC_Mux_CamSel* in);

bool VESC_convertMuxStatusToRaw(VESC_RawFrame* out, const VESC_Mux_Status* in);

bool VESC_convertStatus11ToRaw(VESC_RawFrame* out, const VESC_Status_11* in);

bool VESC_convertStatus12ToRaw(VESC_RawFrame* out, const VESC_Status_12* in);

/* Copies both device-specific bytes without interpretation. */
bool VESC_convertSetConfigToRaw(VESC_RawFrame* out, const VESC_SetConfig* in);

/* State fields take values 0..15, including reserved values.
 * Resistor temperature truncates toward zero. NaN and -128 encode as 0x80.
 * Other inputs must be in (-128, 127] degrees Celsius. */
bool VESC_convertStatus13ToRaw(VESC_RawFrame* out, const VESC_Status_13* in);

/* Flags take values 0..31 and resetReason 0..7, including reserved reset codes.
 * Both status encoders leave out unchanged when rejecting input. */
bool VESC_convertHeartbeatStatusToRaw(VESC_RawFrame* out, const VESC_Heartbeat_Status* in);


//****
// from VESC_RawFrame
//****

bool VESC_convertRawToCmd(VESC_CommandFrame* out, const VESC_RawFrame* in);

bool VESC_convertRawToStatus1(VESC_Status_1* out, const VESC_RawFrame* in);

bool VESC_convertRawToStatus2(VESC_Status_2* out, const VESC_RawFrame* in);

bool VESC_convertRawToStatus3(VESC_Status_3* out, const VESC_RawFrame* in);

bool VESC_convertRawToStatus4(VESC_Status_4* out, const VESC_RawFrame* in);

bool VESC_convertRawToStatus5(VESC_Status_5* out, const VESC_RawFrame* in);

bool VESC_convertRawToStatus6(VESC_Status_6* out, const VESC_RawFrame* in);

bool VESC_convertRawToStatus7(VESC_Status_7* out, const VESC_RawFrame* in);

bool VESC_convertRawToStatus8(VESC_Status_8* out, const VESC_RawFrame* in);

bool VESC_convertRawToStatus9(VESC_Status_9* out, const VESC_RawFrame* in);

bool VESC_convertRawToStatus10(VESC_Status_10* out, const VESC_RawFrame* in);

bool VESC_convertRawToMuxCamSel(VESC_Mux_CamSel* out, const VESC_RawFrame* in);

bool VESC_convertRawToMuxStatus(VESC_Mux_Status* out, const VESC_RawFrame* in);

bool VESC_convertRawToStatus11(VESC_Status_11* out, const VESC_RawFrame* in);

bool VESC_convertRawToStatus12(VESC_Status_12* out, const VESC_RawFrame* in);

/* Reject NULL, a different command, or a nonmatching DLC without changing out. */
bool VESC_convertRawToSetConfig(VESC_SetConfig* out, const VESC_RawFrame* in);

/* B2 = 0x80 decodes to NaN in resistorTemperature. */
bool VESC_convertRawToStatus13(VESC_Status_13* out, const VESC_RawFrame* in);

bool VESC_convertRawToHeartbeatStatus(VESC_Heartbeat_Status* out, const VESC_RawFrame* in);

#endif //VESC_Convert_h_

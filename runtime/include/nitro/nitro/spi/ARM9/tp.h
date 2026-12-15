#pragma once


#include <nitro/types.h>

typedef struct NvTpData {
    s16 x0;
    s16 y0;
    s16 xDotSize;
    s16 yDotSize;
} TPCalibrateParam;

typedef enum {
    TP_REQUEST_COMMAND_SAMPLING = 0x0,
    TP_REQUEST_COMMAND_AUTO_ON = 0x1,
    TP_REQUEST_COMMAND_AUTO_OFF = 0x2,
    TP_REQUEST_COMMAND_SET_STABILITY = 0x3,
    TP_REQUEST_COMMAND_AUTO_SAMPLING = 0x10
} TPRequestCommand;

typedef enum {
    TP_REQUEST_COMMAND_FLAG_SAMPLING = 1 << TP_REQUEST_COMMAND_SAMPLING,
    TP_REQUEST_COMMAND_FLAG_AUTO_ON = 1 << TP_REQUEST_COMMAND_AUTO_ON,
    TP_REQUEST_COMMAND_FLAG_AUTO_OFF = 1 << TP_REQUEST_COMMAND_AUTO_OFF,
    TP_REQUEST_COMMAND_FLAG_SET_STABILITY = 1 << TP_REQUEST_COMMAND_SET_STABILITY
} TPRequestCommandFlag;


typedef enum {
    TP_RESULT_SUCCESS = 0,
    TP_RESULT_INVALID_PARAMETER,
    TP_RESULT_ILLEGAL_STATUS,
    TP_RESULT_EXCLUSIVE,
    TP_RESULT_PXI_BUSY
} TPRequestResult;

typedef enum {
    TP_STATE_READY = 0,
    TP_STATE_SAMPLING,
    TP_STATE_AUTO_SAMPLING,
    TP_STATE_AUTO_WAIT_END
} TPState;

typedef struct {
    u16 x;
    u16 y;
    u16 touch;
    u16 validity;
} TPData;


#define TP_SAMPLING_FREQUENCY_MAX   16

#define TP_TOUCH_OFF                0
#define TP_TOUCH_ON                 1

#define TP_VALIDITY_VALID           0
#define TP_VALIDITY_INVALID_X       1
#define TP_VALIDITY_INVALID_Y       2
#define TP_VALIDITY_INVALID_XY      (TP_VALIDITY_INVALID_X | TP_VALIDITY_INVALID_Y)

#define SPI_TP_SAMPLING_FREQUENCY_MAX       4

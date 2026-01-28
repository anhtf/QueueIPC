#include "stdint.h"
#include <chrono>
/* Ban tin gui tu Databox -> Main theo kich ban Kinh theo phao */
typedef struct _Databox2MainKPMessageDefine {
    uint8_t yc_laser = 0xff;
    float Vtilt = 0;
    float Vpan = 0;
    float Tilt = 0;
    float Pan = 0;
    float debugGocBuTam = 0;
    float debugGocBuHuong = 0;
    float debugGocEncoder = 0;
    uint8_t debugLoaiDan = 0x06; // MACHINE GUN
    float debugCuLyBan = 0;
    uint8_t banDonStatus = 0;// [debug] uint8: Trang thai ban don
    float banDonOffsetMotionEle;// [debug] float: Offset motion ele
    float banDonOffsetMotionAzi;// [debug] float: Offset motion azi
    float banDonRangeCorrectionLAC;// [debug] float: range correction LAC
    float gocNghiengRoll;// cam bien goc nghieng
    float gocNghiengVelocity;// cam bien goc nghieng
    uint64_t id = 0;
    std::chrono::system_clock::time_point timeStamp;
} Databox2MainKPMessageType;

/* Ban tin gui tu Databox -> Main theo kich ban Phao theo Kinh */
typedef struct _Databox2MainPKMessageDefine {
    uint8_t yc_laser = 0xff;
    int16_t taiVoiTilt = 0;
    int16_t taiVoiPan = 0;
    int16_t encoderPan = 0;
    uint16_t az_rate_pid_input = 0;
    int16_t conQuayCo3TrucPan = 0;
    int16_t conQuayCo2TrucTilt = 0;
    int16_t conQuayCo2TrucPan = 0;
    uint16_t errorCode = 0;
    float debugGocBuTam = 0;
    float debugGocBuHuong = 0;
    float debugGocEncoder = 0;
    uint8_t debugLoaiDan = 0x06; // MACHINE GUN
    float debugCuLyBan = 0;
    uint8_t banDonStatus = 0;// [debug] uint8: Trang thai ban don
    float banDonOffsetMotionEle;// [debug] float: Offset motion ele
    float banDonOffsetMotionAzi;// [debug] float: Offset motion azi
    float banDonRangeCorrectionLAC;// [debug] float: range correction LAC
    float gocNghiengRoll;// cam bien goc nghieng
    float gocNghiengVelocity;// cam bien goc nghieng
    uint64_t id = 0;
    std::chrono::system_clock::time_point timeStamp;
} Databox2MainPKMessageType;

/* Ban tin gui tu Databox <- Main */
typedef struct _Main2DataboxMessageDefine {
    float laserResult = 0; //ket qua du doan bang kalman
    float laserRaw = 0; // ket qua that
    float tilt = 0;
    float ele = 0;
    float azi = 0;
    float vtilt = 0;
    float vpan = 0;
    float encoderTiltCanon = 0;
    float imuVpan = 0;
    //---------
    float vtiltPrediction = 0;
    float vpanPrediction = 0;

    // BoxTTDD
    float vtilBoxTTDD = 0;
    float vpanBoxTTDD = 0;
} Main2DataboxMessageType;

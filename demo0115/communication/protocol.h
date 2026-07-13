#ifndef PROTOCOL_H
#define PROTOCOL_H

#include "common/constants.h"

/** @file protocol.h 与下位机约定数据帧格式
 *  示例：帧头(1) + 设备编号长度(1) + 设备编号 + 温度(4字节float) + 时间(14 BCD) + 标志(1: bit0报警 bit1故障) + CRC(1) + 帧尾(1)
 *  简化：帧头0xAA + 设备编号(定长8字节) + 温度(4) + 时间(6字节 BCD yyMMddhhmmss) + 标志(1) + CRC(1) + 帧尾0x55
 */

const int PROTOCOL_DEVICE_ID_LEN = 8;
const int PROTOCOL_TIME_LEN = 6;
const int PROTOCOL_MIN_FRAME_LEN = 1 + PROTOCOL_DEVICE_ID_LEN + 4 + PROTOCOL_TIME_LEN + 1 + 1 + 1;  // head + id + temp + time + flag + crc + tail

/** 命令帧：设置阈值 0xAB + 设备ID(8) + 高温(4 float) + 低温(4 float) + CRC + 0x55 */
const quint8 PROTOCOL_CMD_SET_THRESHOLD = 0xAB;

#endif // PROTOCOL_H

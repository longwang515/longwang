#ifndef _BLUETOOTH_H_
#define _BLUETOOTH_H_

#include "main.h"

// 数据包格式：0xA5 + 12个数据字节 + 校验和 + 0x5A
#define BLUETOOTH_HEAD 0xA5    // 包头
#define BLUETOOTH_TAIL 0x5A    // 包尾
#define BLUETOOTH_DATA_SIZE 12 // 数据长度

// 数据包结构
typedef struct {
    unsigned char up;
    unsigned char down;
    unsigned char t_left;
    unsigned char t_right;
    unsigned char c_left;
    unsigned char c_right;
    unsigned char mode;
    unsigned char scene;
    unsigned char base;
    unsigned char arm;
    unsigned char hand;
    unsigned char house; // 12个字节的数据
} BluetoothData;

// 函数声明
void bluetooth_init(void);                          // 初始化蓝牙
void bluetooth_receive_byte(unsigned char data);    // 接收一个字节
int bluetooth_has_data(void);                       // 检查是否有数据
void bluetooth_get_data(BluetoothData *data);       // 获取数据
void bluetooth_send_data(BluetoothData *data);      // 发送数据

#endif


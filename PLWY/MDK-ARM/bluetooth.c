//#include "bluetooth.h"
//#include "usart.h"

//// 接收状态
//static int bluetooth_state = 0;           // 0=等待包头, 1=接收数据, 2=接收校验和, 3=等待包尾
//static int bluetooth_data_count = 0;      // 已接收数据计数
//static unsigned char bluetooth_buffer[16]; // 缓冲区：包头1+数据12+校验和1+包尾1=15字节
//static int bluetooth_data_ready = 0;      // 数据就绪标志
//static BluetoothData bluetooth_current_data; // 当前数据

//// 初始化
//void bluetooth_init()
//{
//    bluetooth_state = 0;
//    bluetooth_data_count = 0;
//    bluetooth_data_ready = 0;
//    
//    // 启动串口接收中断
//    unsigned char temp;
//    HAL_UART_Receive_IT(&huart1, &temp, 1);
//}

//// 处理接收到的字节
//void bluetooth_receive_byte(unsigned char data)
//{
//    switch(bluetooth_state)
//    {
//        case 0: // 等待包头
//            if(data == BLUETOOTH_HEAD) // 收到包头
//            {
//                bluetooth_buffer[0] = data;
//                bluetooth_data_count = 0;
//                bluetooth_state = 1; // 进入接收数据状态
//            }
//            break;
//            
//        case 1: // 接收数据
//            bluetooth_buffer[1 + bluetooth_data_count] = data;
//            bluetooth_data_count++;
//            
//            if(bluetooth_data_count >= BLUETOOTH_DATA_SIZE) // 收完12个数据
//            {
//                bluetooth_state = 2; // 进入接收校验和状态
//            }
//            break;
//            
//        case 2: // 接收校验和
//            bluetooth_buffer[1 + BLUETOOTH_DATA_SIZE] = data;
//            bluetooth_state = 3; // 进入等待包尾状态
//            break;
//            
//        case 3: // 等待包尾
//            if(data == BLUETOOTH_TAIL) // 收到包尾
//            {
//                // 计算校验和
//                unsigned char checksum = 0;
//                for(int i = 0; i < BLUETOOTH_DATA_SIZE; i++)
//                {
//                    checksum += bluetooth_buffer[1 + i];
//                }
//                
//                // 检查校验和是否正确
//                if(checksum == bluetooth_buffer[1 + BLUETOOTH_DATA_SIZE])
//                {
//                    // 校验正确，保存数据
//                    for(int i = 0; i < BLUETOOTH_DATA_SIZE; i++)
//                    {
//                        bluetooth_current_data.data[i] = bluetooth_buffer[1 + i];
//                    }
//                    bluetooth_data_ready = 1; // 标记数据就绪
//                }
//            }
//            bluetooth_state = 0; // 回到等待包头状态
//            break;
//    }
//}

//// 检查是否有数据
//int bluetooth_has_data(void)
//{
//    return bluetooth_data_ready;
//}

//// 获取数据
//void bluetooth_get_data(BluetoothData *data)
//{
//    if(bluetooth_data_ready)
//    {
//        for(int i = 0; i < BLUETOOTH_DATA_SIZE; i++)
//        {
//            data->data[i] = bluetooth_current_data.data[i];
//        }
//        bluetooth_data_ready = 0; // 清除就绪标志
//    }
//}

//// 发送数据
//void bluetooth_send_data(BluetoothData *data)
//{
//    unsigned char send_buffer[15]; // 15字节发送缓冲区
//    unsigned char checksum = 0;
//    
//    // 构建数据包
//    send_buffer[0] = BLUETOOTH_HEAD; // 包头
//    
//    // 复制数据并计算校验和
//    for(int i = 0; i < BLUETOOTH_DATA_SIZE; i++)
//    {
//        send_buffer[1 + i] = data->data[i];
//        checksum += data->data[i];
//    }
//    
//    send_buffer[13] = checksum;    // 校验和
//    send_buffer[14] = BLUETOOTH_TAIL; // 包尾
//    
//    // 发送数据
//    HAL_UART_Transmit(&huart1, send_buffer, 15, 1000);
//}
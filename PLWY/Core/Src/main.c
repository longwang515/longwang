/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "dma.h"
#include "tim.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "bluetooth.h"
#include <stdio.h>






/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
uint8_t servo_running=1; // 1=转动，0=停止
uint16_t servo_val_base=150;  // 初始角度
uint16_t servo_val_arm=150;  // 初始角度
uint16_t servo_val_hand=150;  // 初始角度
uint16_t servo_val_house=250;  // 初始角度

uint8_t message[2];

//uint8_t sign[]="success";
//uint8_t worning[]="redo";
//typedef struct {
//    uint8_t up;
//    uint8_t down;
//    uint8_t t_left;
//    uint8_t t_right;
//    uint8_t c_left;
//    uint8_t c_right;
//    uint8_t mode;
//    uint8_t scene;
//    uint8_t base;
//    uint8_t arm;
//    uint8_t hand;
//    uint8_t house;
//}Data;

//Data bt_control;

uint8_t L1_laststate;
uint8_t L1_currentstate;

uint8_t L2_laststate;
uint8_t L2_currentstate;

uint8_t R1_laststate;
uint8_t R1_currentstate;

uint8_t R2_laststate;
uint8_t R2_currentstate;

uint8_t middle;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

//初始状态
//void control_init()
//{
//    bt_control.up = 0;
//    bt_control.down = 0;
//    bt_control.t_left = 0;
//    bt_control.t_right = 0;
//    bt_control.c_left = 0;
//    bt_control.c_right = 0;
//    bt_control.mode = 0;
//    bt_control.scene = 0;
//    bt_control.base = 0;
//    bt_control.arm = 0;
//    bt_control.hand = 0;
//    bt_control.house = 0;
//}


////状态量设置
//void control_update()
//{
//    bt_control.up = message[1];
//    bt_control.down = message[2];
//    bt_control.t_left = message[3];
//    bt_control.t_right = message[4];
//    bt_control.c_left = message[5];
//    bt_control.c_right = message[6];
//    bt_control.mode = message[7];
//    bt_control.scene = message[8];
//    bt_control.base = message[9];
//    bt_control.arm = message[10];
//    bt_control.hand = message[11];
//    bt_control.house = message[12];
//}



void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
//		if(message[0]==0xA5&&message[14]==0x5A)
//	{
//		if(message[1]+message[2]+message[3]+message[4]+message[5]+message[6]+message[7]+message[8]+message[9]+message[10]+message[11]+message[12]==message[13])
//		{
//		HAL_UART_Transmit_DMA(&huart1,sign,sizeof(sign));
////				control_update();
//		}
//	}
//	else HAL_UART_Transmit_DMA(&huart1,worning,sizeof(worning));
	
			HAL_UART_Transmit_DMA(&huart1,message,2);
			
        // 重新启动接收
        HAL_UART_Receive_DMA(&huart1, message,2);
   
}

// 急停
void motor_stop(void)
{
    HAL_GPIO_WritePin(IN1_GPIO_Port, IN1_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(IN2_GPIO_Port, IN2_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(IN3_GPIO_Port, IN3_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(IN4_GPIO_Port, IN4_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(IN5_GPIO_Port, IN5_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(IN6_GPIO_Port, IN6_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(IN7_GPIO_Port, IN7_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(IN8_GPIO_Port, IN8_Pin, GPIO_PIN_SET);
__HAL_TIM_SET_COMPARE(&htim1,TIM_CHANNEL_1,999);
__HAL_TIM_SET_COMPARE(&htim1,TIM_CHANNEL_2,999);
__HAL_TIM_SET_COMPARE(&htim1,TIM_CHANNEL_3,999);
__HAL_TIM_SET_COMPARE(&htim1,TIM_CHANNEL_4,999);
}

// 前进
void motor_forward(void)
{
    HAL_GPIO_WritePin(IN1_GPIO_Port, IN1_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(IN2_GPIO_Port, IN2_Pin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(IN3_GPIO_Port, IN3_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(IN4_GPIO_Port, IN4_Pin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(IN5_GPIO_Port, IN5_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(IN6_GPIO_Port, IN6_Pin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(IN7_GPIO_Port, IN7_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(IN8_GPIO_Port, IN8_Pin, GPIO_PIN_RESET);
}

// 后退
void motor_backward(void)
{
    HAL_GPIO_WritePin(IN1_GPIO_Port, IN1_Pin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(IN2_GPIO_Port, IN2_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(IN3_GPIO_Port, IN3_Pin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(IN4_GPIO_Port, IN4_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(IN5_GPIO_Port, IN5_Pin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(IN6_GPIO_Port, IN6_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(IN7_GPIO_Port, IN7_Pin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(IN8_GPIO_Port, IN8_Pin, GPIO_PIN_SET);
}

// 左转
void motor_turn_left(void)
{__HAL_TIM_SET_COMPARE(&htim1,TIM_CHANNEL_1,777);
__HAL_TIM_SET_COMPARE(&htim1,TIM_CHANNEL_2,777);
__HAL_TIM_SET_COMPARE(&htim1,TIM_CHANNEL_3,777);
__HAL_TIM_SET_COMPARE(&htim1,TIM_CHANNEL_4,777);
    HAL_GPIO_WritePin(IN1_GPIO_Port, IN1_Pin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(IN2_GPIO_Port, IN2_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(IN3_GPIO_Port, IN3_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(IN4_GPIO_Port, IN4_Pin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(IN5_GPIO_Port, IN5_Pin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(IN6_GPIO_Port, IN6_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(IN7_GPIO_Port, IN7_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(IN8_GPIO_Port, IN8_Pin, GPIO_PIN_RESET);
}

// 右转
void motor_turn_right(void)
{__HAL_TIM_SET_COMPARE(&htim1,TIM_CHANNEL_1,777);
__HAL_TIM_SET_COMPARE(&htim1,TIM_CHANNEL_2,777);
__HAL_TIM_SET_COMPARE(&htim1,TIM_CHANNEL_3,777);
__HAL_TIM_SET_COMPARE(&htim1,TIM_CHANNEL_4,777);
    HAL_GPIO_WritePin(IN1_GPIO_Port, IN1_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(IN2_GPIO_Port, IN2_Pin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(IN3_GPIO_Port, IN3_Pin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(IN4_GPIO_Port, IN4_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(IN5_GPIO_Port, IN5_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(IN6_GPIO_Port, IN6_Pin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(IN7_GPIO_Port, IN7_Pin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(IN8_GPIO_Port, IN8_Pin, GPIO_PIN_SET);
}

// 左平移
void motor_strafe_left(void)
{
__HAL_TIM_SET_COMPARE(&htim1,TIM_CHANNEL_1,777);
__HAL_TIM_SET_COMPARE(&htim1,TIM_CHANNEL_2,777);
__HAL_TIM_SET_COMPARE(&htim1,TIM_CHANNEL_3,777);
__HAL_TIM_SET_COMPARE(&htim1,TIM_CHANNEL_4,777);
    HAL_GPIO_WritePin(IN1_GPIO_Port, IN1_Pin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(IN2_GPIO_Port, IN2_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(IN3_GPIO_Port, IN3_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(IN4_GPIO_Port, IN4_Pin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(IN5_GPIO_Port, IN5_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(IN6_GPIO_Port, IN6_Pin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(IN7_GPIO_Port, IN7_Pin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(IN8_GPIO_Port, IN8_Pin, GPIO_PIN_SET);
}

// 右平移
void motor_strafe_right(void)
{
__HAL_TIM_SET_COMPARE(&htim1,TIM_CHANNEL_1,777);
__HAL_TIM_SET_COMPARE(&htim1,TIM_CHANNEL_2,777);
__HAL_TIM_SET_COMPARE(&htim1,TIM_CHANNEL_3,777);
__HAL_TIM_SET_COMPARE(&htim1,TIM_CHANNEL_4,777);
    HAL_GPIO_WritePin(IN1_GPIO_Port, IN1_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(IN2_GPIO_Port, IN2_Pin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(IN3_GPIO_Port, IN3_Pin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(IN4_GPIO_Port, IN4_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(IN5_GPIO_Port, IN5_Pin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(IN6_GPIO_Port, IN6_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(IN7_GPIO_Port, IN7_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(IN8_GPIO_Port, IN8_Pin, GPIO_PIN_RESET);
}


//左前
void zuoqian()
{motor_stop();
__HAL_TIM_SET_COMPARE(&htim1,TIM_CHANNEL_1,666);
__HAL_TIM_SET_COMPARE(&htim1,TIM_CHANNEL_2,666);
__HAL_TIM_SET_COMPARE(&htim1,TIM_CHANNEL_3,666);
__HAL_TIM_SET_COMPARE(&htim1,TIM_CHANNEL_4,666);
    HAL_GPIO_WritePin(IN1_GPIO_Port, IN1_Pin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(IN2_GPIO_Port, IN2_Pin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(IN3_GPIO_Port, IN3_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(IN4_GPIO_Port, IN4_Pin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(IN5_GPIO_Port, IN5_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(IN6_GPIO_Port, IN6_Pin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(IN7_GPIO_Port, IN7_Pin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(IN8_GPIO_Port, IN8_Pin, GPIO_PIN_RESET);
}


//右前
void youqian()
{motor_stop();
__HAL_TIM_SET_COMPARE(&htim1,TIM_CHANNEL_1,666);
__HAL_TIM_SET_COMPARE(&htim1,TIM_CHANNEL_2,666);
__HAL_TIM_SET_COMPARE(&htim1,TIM_CHANNEL_3,666);
__HAL_TIM_SET_COMPARE(&htim1,TIM_CHANNEL_4,666);
    HAL_GPIO_WritePin(IN1_GPIO_Port, IN1_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(IN2_GPIO_Port, IN2_Pin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(IN3_GPIO_Port, IN3_Pin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(IN4_GPIO_Port, IN4_Pin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(IN5_GPIO_Port, IN5_Pin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(IN6_GPIO_Port, IN6_Pin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(IN7_GPIO_Port, IN7_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(IN8_GPIO_Port, IN8_Pin, GPIO_PIN_RESET);
}




//底座
void set_base()
{


if(message[1]=='0'){__HAL_TIM_SET_COMPARE(&htim3,TIM_CHANNEL_1,servo_val_base);}


else if(message[1]=='1')
{while(1){
	if(servo_val_base<=250){
		while(1){
			servo_val_base+=2;
			if(servo_val_base>=250)servo_val_base=250;
			__HAL_TIM_SET_COMPARE(&htim3,TIM_CHANNEL_1,servo_val_base);
			HAL_Delay(10);
			if(servo_val_base==250)break;
			if(message[1]!='1')break;
		}
	}
	if(servo_val_base>=50){
		while(1){
			servo_val_base-=2;
			if(servo_val_base<=50)servo_val_base=50;
			__HAL_TIM_SET_COMPARE(&htim3,TIM_CHANNEL_1,servo_val_base);
			HAL_Delay(10);
			if(servo_val_base==50)break;
			if(message[1]!='1')break;
		}
	}
	if(message[1]!='1')break;
	}
  __HAL_TIM_SET_COMPARE(&htim3,TIM_CHANNEL_1,servo_val_base);
}
}

//大臂
void set_arm()
{
	//停止旋转并保持原位置========================================================================
	if(message[1]=='0'){__HAL_TIM_SET_COMPARE(&htim3,TIM_CHANNEL_2,servo_val_arm);}
	
	//===========================================================================================
	else if(message[1]=='1')
{while(servo_val_arm<=250){
	
	 servo_val_arm+=1;
__HAL_TIM_SET_COMPARE(&htim3,TIM_CHANNEL_2,servo_val_arm);
	HAL_Delay(10);
	if(servo_val_arm>250)servo_val_arm=250;
__HAL_TIM_SET_COMPARE(&htim3,TIM_CHANNEL_2,servo_val_arm);
		if(message[1]!='1') break;
	}
__HAL_TIM_SET_COMPARE(&htim3,TIM_CHANNEL_2,servo_val_arm);

}


	//=========================================================================================
	else if(message[1]=='2')
{while(servo_val_arm>=50){
	
	servo_val_arm-=1;
	__HAL_TIM_SET_COMPARE(&htim3,TIM_CHANNEL_2,servo_val_arm);
	HAL_Delay(10);
	if(servo_val_arm<50)servo_val_arm=50;
__HAL_TIM_SET_COMPARE(&htim3,TIM_CHANNEL_2,servo_val_arm);
	if(message[1]!='2') break;}
}
__HAL_TIM_SET_COMPARE(&htim3,TIM_CHANNEL_2,servo_val_arm);
}

//抓夹
void set_hand()
{
	//===========================================================================================
	if(message[1]=='0'){__HAL_TIM_SET_COMPARE(&htim3,TIM_CHANNEL_3,servo_val_hand);}
	
	
	//===========================================================================================
	else if(message[1]=='1')
{while(servo_val_hand<=175){
	
	 servo_val_hand+=1;
__HAL_TIM_SET_COMPARE(&htim3,TIM_CHANNEL_3,servo_val_hand);
	HAL_Delay(10);if(servo_val_hand>175)servo_val_hand=175;
__HAL_TIM_SET_COMPARE(&htim3,TIM_CHANNEL_3,servo_val_hand);
		if(message[1]!='1') break;
	}
__HAL_TIM_SET_COMPARE(&htim3,TIM_CHANNEL_3,servo_val_hand);

}

//================================================================================================
	else if(message[1]=='2')
{while(servo_val_hand>=50){
	
	 servo_val_hand-=1;
	__HAL_TIM_SET_COMPARE(&htim3,TIM_CHANNEL_3,servo_val_hand);
	HAL_Delay(10);if(servo_val_hand<50)servo_val_hand=50;
__HAL_TIM_SET_COMPARE(&htim3,TIM_CHANNEL_3,servo_val_hand);
	if(message[1]!='2') break;}
}
__HAL_TIM_SET_COMPARE(&htim3,TIM_CHANNEL_3,servo_val_hand);
}

//盒子
void set_house()
{
	if(message[1]=='1'){
	__HAL_TIM_SET_COMPARE(&htim3,TIM_CHANNEL_4,250);
	HAL_Delay(10);}
	if(message[1]=='2'){
	__HAL_TIM_SET_COMPARE(&htim3,TIM_CHANNEL_4,50);
	HAL_Delay(10);
	}
}

//模式
void judge_mode()
{
	motor_forward();
	HAL_Delay(500);
	
//	char laststate_L=GPIO_PIN_RESET;
//	char currenttstate_L=HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_1);
//	char laststate_R=GPIO_PIN_RESET;
//	char currenttstate_R=HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_2);
//	
//	while(1){if(message[0]!='C')break;
//		currenttstate_L=HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_1);
//		currenttstate_R=HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_2);
//	
//		if(message[1]=='0')
//	{
//		if(((laststate_L==GPIO_PIN_RESET)&&(currenttstate_L==GPIO_PIN_SET))&&((laststate_R==GPIO_PIN_RESET)&&(currenttstate_R==GPIO_PIN_SET))){
//			motor_stop();HAL_Delay(10);motor_turn_right();
//			laststate_R=GPIO_PIN_SET;laststate_L=GPIO_PIN_SET;
//			while(1){
//				currenttstate_L=HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_1);
//				currenttstate_R=HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_2);
//				if((currenttstate_L==GPIO_PIN_RESET)&&(currenttstate_R==GPIO_PIN_RESET)){laststate_L=GPIO_PIN_RESET;laststate_R=GPIO_PIN_RESET;break;}
//			}
//			while(1){
//				currenttstate_L=HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_1);
//			if((laststate_L==GPIO_PIN_RESET)&&(currenttstate_L==GPIO_PIN_SET)){laststate_L=GPIO_PIN_SET;break;}
//			}
//			motor_stop();HAL_Delay(10);
//		}
//		
//		else if((laststate_L==GPIO_PIN_RESET)&&(currenttstate_L==GPIO_PIN_SET))
//		{
//		motor_stop();HAL_Delay(10);
//		motor_turn_left();
//			laststate_L=GPIO_PIN_SET;
//			while(currenttstate_L==GPIO_PIN_SET){currenttstate_L=HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_1);}
//			if((laststate_L==GPIO_PIN_SET)&&(currenttstate_L==GPIO_PIN_RESET)){laststate_L=GPIO_PIN_RESET;motor_stop();HAL_Delay(10);motor_forward();}
//		}
//		
//		else if((laststate_R==GPIO_PIN_RESET)&&(currenttstate_R==GPIO_PIN_SET))
//		{
//		motor_stop();HAL_Delay(10);
//		motor_turn_right();
//			laststate_R=GPIO_PIN_SET;
//			while(currenttstate_R==GPIO_PIN_SET){currenttstate_R=HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_1);}
//			if((laststate_R==GPIO_PIN_SET)&&(currenttstate_R==GPIO_PIN_RESET)){laststate_R=GPIO_PIN_RESET;motor_stop();HAL_Delay(10);motor_forward();}
//		}
//		
//		else{motor_forward();}
//		
//	
//	}
//	if(message[1]=='R'){}
//}

	while(1){
		L1_currentstate=HAL_GPIO_ReadPin(L1_GPIO_Port,L1_Pin);
		L2_currentstate=HAL_GPIO_ReadPin(L2_GPIO_Port,L2_Pin);
		R1_currentstate=HAL_GPIO_ReadPin(R1_GPIO_Port,R1_Pin);
		R2_currentstate=HAL_GPIO_ReadPin(R2_GPIO_Port,R2_Pin);
		middle=HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_12);
		
		//走直线
				if(middle==GPIO_PIN_SET&&L2_currentstate==GPIO_PIN_RESET&&R2_currentstate==GPIO_PIN_RESET)motor_forward();
		if(middle==GPIO_PIN_SET&&L2_currentstate==GPIO_PIN_SET){while(1){youqian();if(HAL_GPIO_ReadPin(L2_GPIO_Port,L2_Pin)==GPIO_PIN_RESET)break;}}
		if(middle==GPIO_PIN_SET&&R2_currentstate==GPIO_PIN_SET){while(1){zuoqian();if(HAL_GPIO_ReadPin(L2_GPIO_Port,L2_Pin)==GPIO_PIN_RESET)break;}}

		//三叉路口
		if((L2_currentstate==GPIO_PIN_SET||R2_currentstate==GPIO_PIN_SET)&&(middle==GPIO_PIN_RESET||L1_currentstate==GPIO_PIN_RESET||R1_currentstate==GPIO_PIN_RESET))while(1){motor_strafe_left();HAL_Delay(1000);if(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_12)==GPIO_PIN_SET)break;}
				
			//空白
	  if(L2_currentstate==GPIO_PIN_RESET&&middle==GPIO_PIN_RESET&&R2_currentstate==GPIO_PIN_RESET&&L1_currentstate==GPIO_PIN_RESET&&R1_currentstate==GPIO_PIN_RESET){motor_stop();HAL_Delay(10);break;}
//		//直角
//		if(L2_currentstate==GPIO_PIN_SET&&middle==){while(1){
//		L1_currentstate=HAL_GPIO_ReadPin(L1_GPIO_Port,L1_Pin);
//		L2_currentstate=HAL_GPIO_ReadPin(L2_GPIO_Port,L2_Pin);
//		R1_currentstate=HAL_GPIO_ReadPin(R1_GPIO_Port,R1_Pin);
//		R2_currentstate=HAL_GPIO_ReadPin(R2_GPIO_Port,R2_Pin);
//			motor_strafe_left();
//			HAL_Delay(20);
//		if(L2_currentstate==GPIO_PIN_RESET&&R2_currentstate==GPIO_PIN_RESET&&middle==GPIO_PIN_SET){motor_stop();HAL_Delay(10);}
//		}}
		
	}


    }






//场景
void judge_scene()
{
	
}



/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_DMA_Init();
  MX_TIM1_Init();
  MX_TIM3_Init();
  MX_USART1_UART_Init();
  /* USER CODE BEGIN 2 */
	
//开启PWM
HAL_TIM_PWM_Start(&htim1,TIM_CHANNEL_1);
HAL_TIM_PWM_Start(&htim1,TIM_CHANNEL_2);
HAL_TIM_PWM_Start(&htim1,TIM_CHANNEL_3);
HAL_TIM_PWM_Start(&htim1,TIM_CHANNEL_4);

HAL_TIM_PWM_Start(&htim3,TIM_CHANNEL_1);
HAL_TIM_PWM_Start(&htim3,TIM_CHANNEL_2);
HAL_TIM_PWM_Start(&htim3,TIM_CHANNEL_3);
HAL_TIM_PWM_Start(&htim3,TIM_CHANNEL_4);

__HAL_TIM_SET_COMPARE(&htim1,TIM_CHANNEL_1,999);
__HAL_TIM_SET_COMPARE(&htim1,TIM_CHANNEL_2,999);
__HAL_TIM_SET_COMPARE(&htim1,TIM_CHANNEL_3,999);
__HAL_TIM_SET_COMPARE(&htim1,TIM_CHANNEL_4,999);

__HAL_TIM_SET_COMPARE(&htim3,TIM_CHANNEL_1,50);
__HAL_TIM_SET_COMPARE(&htim3,TIM_CHANNEL_2,150);
__HAL_TIM_SET_COMPARE(&htim3,TIM_CHANNEL_3,250);
__HAL_TIM_SET_COMPARE(&htim3,TIM_CHANNEL_4,250);

//control_init();
motor_stop();

__HAL_TIM_SET_COMPARE(&htim3,TIM_CHANNEL_1,50);
__HAL_TIM_SET_COMPARE(&htim3,TIM_CHANNEL_2,200);
__HAL_TIM_SET_COMPARE(&htim3,TIM_CHANNEL_3,150);

__HAL_TIM_SET_COMPARE(&htim3,TIM_CHANNEL_4,50);

HAL_UART_Receive_DMA(&huart1,message,2);
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
		
        
//        // 运动控制
//        if(bt_control.up != 0)
//        {
//            motor_forward();
//        }
//        else if(bt_control.down != 0)
//        {
//            motor_backward();
//        }
//        else if(bt_control.t_left != 0)
//        {
//            motor_turn_left();
//        }
//        else if(bt_control.t_right != 0)
//        {
//            motor_turn_right();
//        }
//        else if(bt_control.c_left != 0)
//        {
//            motor_strafe_left();
//        }
//        else if(bt_control.c_right != 0)
//        {
//            motor_strafe_right();
//        }
//				else if(bt_control.base!=0)
//				{
//				if(bt_control.base!=0){
//					 __HAL_TIM_SET_COMPARE(&htim3,TIM_CHANNEL_1,50);
//     
//				}
//				}
//        else
//        {
//            motor_stop();
//        }
//        
//        HAL_Delay(10);
    
		
		// 运动控制
		if(message[0]=='S') motor_stop();
		else if(message[0]=='F') motor_forward();
		else if(message[0]=='B') motor_backward();
		else if(message[0]=='L') motor_turn_left();
		else if(message[0]=='R') motor_turn_right();
		else if(message[0]=='Z') motor_strafe_left();
		else if(message[0]=='Y') motor_strafe_right();
		
		if(message[0]=='M')set_arm();
		else if(message[0]=='D')set_base();
		
		
		else if(message[0]=='N')set_hand();
		
		if(message[0]=='X')set_house();
		
		if(message[0]=='C') judge_mode();
		
//		else if(message[0]=='D')
//						{
//							if(message[1]=='0')
//							if(message[1]=='1')
//							if(message[1]=='2')
//						}
		
		
		
		
		
		
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.HSEPredivValue = RCC_HSE_PREDIV_DIV1;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL9;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */

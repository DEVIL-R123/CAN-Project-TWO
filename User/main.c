#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"
<<<<<<< HEAD
#include "Buzzer.h"
#include "Light.h"
#include "CountSensor.h"
#include "Servo.h"
#include "Montor.h"
#include "DHT11.h"
#include "MyCAN.h"
#include "TIM.h"
#include "LED.h"

/* 发送方任务：
1.测量湿度，温度，红外对射次数(工厂进出人数)
2.每隔1ms定时向CAN总线发送温度，湿度，次数的数据
3.触发发送：当温度达到预警值 向CAN总线发送数据0x11 表示当前温度过高 
触发开启制冷模式（马达——风扇）和报警模式（蜂鸣器）
4.当达到触发发送的条件 定时发送和触发发送都会发送
*/

#define Temp_Waring     30
#define Montor_Power    80
#define Montor_NoPower  0

CanRxMsg RxMsg;
uint8_t humi,temp,ret;//记录湿度 温度
uint8_t CounterSensor_Value;//记录对射次数
uint8_t Light_value; //光照强度 
/*定时发送温度， 湿度，红外对射次数*/
CanTxMsg TxTimMsg=
{
	.StdId=0x111,
	.ExtId=0x000000,
	.IDE=CAN_Id_Standard,
	.RTR=CAN_RTR_Data,
	.DLC=3,
	.Data={0x00,0x00,0x00}
};

/*触发发送，当温度达到规定值触发控制室报警and LED闪烁*/
CanTxMsg TxTrigMsg=
{
	.StdId=0x222,
	.ExtId=0x000000,
	.IDE=CAN_Id_Standard,
	.RTR=CAN_RTR_Data,
	.DLC=4,
	.Data={0x00,0x00,0x00,0x00}
};

int main(void)
{
	OLED_Init();
	LED_Init();
	LED_OFF();
	TIM_Init();//定时器
	Buzzer_Init();//蜂鸣器
	Light_Init();//光敏
    CountSensor_Init();//红外对射
	Servo_Init();//舵机
	Montor_Init();//马达
	DHT_Init();//温湿度
	MyCAN_Init();//CAN总线--发送部分
=======
#include "OLED_Data.h"
#include "Buzzer.h"
#include "LED.h"
#include "MyCAN.h"
#include "esp8266wifi.h"

/* 接受方           
每隔1ms定时接受数据，当发送方达到指定条件触发发送 接受方执行相应的行为
*/

CanTxMsg TrigMsg=
{
	.StdId=0x123,
	.ExtId=0x000000,
	.IDE=CAN_Id_Standard,
	.RTR=CAN_RTR_Data,
	.DLC=1,
	.Data={0x00}
};

uint8_t humi,temp,retry;
CanRxMsg RxMsg;
char ssid[] = "HONOR 70";
char password[] = "785855795";
char client_id[]="mqtt_c23b394b";
char server[]="t8f95e07.ala.dedicated.aliyun.emqxcloud.cn";
uint16_t port=8883;
char username[]="w-esp8266";
char topic1[]="humi";
char topic2[]="temp";
char topic3[]="control";

int main(void)
{
	LED_Init();
	USART_ESP8266_Init();
	ESP8266_ConnectWiFi(ssid,password);
	Delay_s(2);
	ESP8266_ConnectMQTT(server,port,client_id,username,password);
	Delay_s(3);
	OLED_Init();
	Buzzer_Init();
	//Montor_Init();
	MyCAN_Init();
	
>>>>>>> 91798321c2152b5d036d1cbbdb1389842f0817cf
	OLED_ShowString(0,0,"Humi:",OLED_8X16);
	OLED_ShowString(0,16,"Temp:",OLED_8X16);
	OLED_ShowString(0,32,"Count:",OLED_8X16);
	OLED_Update();
<<<<<<< HEAD
	
	while(1)
	{
		//获取触发红外中断的次数（人数）
		CounterSensor_Value=CountSensor_Get();
		
		Light_value=Light_Value();
		ret=DHT_ReadData(&humi,&temp);
		if(ret==0)
		{
			/*定时发送 每隔1ms发送一次数据*/
			if(CAN_TimFlag==1)
			{			
			    CAN_TimFlag=0;
				TxTimMsg.Data[0]=humi;
				TxTimMsg.Data[1]=temp;
				TxTimMsg.Data[2]=CounterSensor_Value;
				MyCAN_Transmit(&TxTimMsg);
				OLED_ShowNum(40,0,TxTimMsg.Data[0],3,OLED_8X16);
				OLED_ShowNum(40,16,TxTimMsg.Data[1],3,OLED_8X16);
				OLED_ShowNum(48,32,TxTimMsg.Data[2],3,OLED_8X16);
				OLED_Update();
				LED_OFF();
				Buzzer_OFF();
				Montor_SetPower(Montor_NoPower);
			}
			/*触发发送 当温度达到预警值*/
			if(temp >= Temp_Waring)
			{
				Buzzer_ON();
				LED_ON();
				Montor_SetPower(Montor_Power);
				TxTrigMsg.Data[0]=0x11;
				MyCAN_Transmit(&TxTrigMsg);
				OLED_Update();
			}
		}
		/*接收控制室发送的EMQX数据进行相应操作*/
		if(MyCAN_ReceiveFlag()){
			MyCAN_Receive(&RxMsg);
			if(RxMsg.IDE==CAN_Id_Standard && RxMsg.ExtId==0x123){
				if(RxMsg.Data[0]==0x01){
					//执行打开降温操作（风扇）
					Montor_SetPower(Montor_Power);
				}
				else if(RxMsg.Data[0]==0x02){
					//执行关操作
					Montor_SetPower(Montor_NoPower);
				}
=======
	while(1)
	{
		if(MyCAN_ReceiveFlag())
		{	
			MyCAN_Receive(&RxMsg);
			/*接受到定时发送的数据*/
			if(RxMsg.IDE==CAN_Id_Standard && RxMsg.StdId==0x111)
			{
				OLED_ShowNum(40,0,RxMsg.Data[0],3,OLED_8X16);
				OLED_ShowNum(40,16,RxMsg.Data[1],3,OLED_8X16);
				OLED_ShowNum(48,32,RxMsg.Data[2],3,OLED_8X16);
				OLED_Update();
				//向订阅的主题发送对应的数据
				ESP8266_PublishMQTT(topic1,RxMsg.Data[0]);
				ESP8266_PublishMQTT(topic2,RxMsg.Data[1]);
				LED_OFF();
				Buzzer_OFF();
			}
			/*接受到触发发送的数据*/
			if(RxMsg.IDE==CAN_Id_Standard && RxMsg.StdId==0x222)
			{		
				/*触发系统预警模式*/
				if(RxMsg.Data[0]==0x11)
				{
					LED_Trigger();
					Buzzer_ON();
				}
			}
			/*解释EMQX的数据向工厂发送*/
			if(ESP8266_RecieveMQTT(topic3)!=0){
				TrigMsg.Data[0]=ESP8266_RecieveMQTT(topic3);
				CAN_Transmit(CAN1,&TrigMsg);
>>>>>>> 91798321c2152b5d036d1cbbdb1389842f0817cf
			}
		}
	}
}

<<<<<<< HEAD
=======

>>>>>>> 91798321c2152b5d036d1cbbdb1389842f0817cf

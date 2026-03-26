#include "sys.h"
#include "delay.h"
#include "usart.h"
#include "led.h"
#include "key.h"
#include "lcd.h"
#include "usmart.h"
#include "touch.h"
#include "app_x-cube-ai.h"

/************************************************
 ALIENTEK 探索者STM32F407开发板 实验28
 触摸屏实验-HAL库函数版
 技术支持：www.openedv.com
 淘宝店铺：http://eboard.taobao.com 
 关注微信公众平台微信号："正点原子"，免费获取STM32资料。
 广州市星翼电子科技有限公司  
 作者：正点原子 @ALIENTEK
************************************************/

//清空屏幕并在右上角显示"RST"
void Load_Drow_Dialog(void)
{
	LCD_Clear(WHITE);//清屏   
 	POINT_COLOR=BLUE;//设置字体为蓝色 
	//LCD_ShowString(lcddev.width-24,0,200,16,16,"RST");//显示清屏区域
	//LCD_ShowString(lcddev.width-56,32,200,16,16,"PREDICT");//显示清屏区域
	LCD_ShowString(0,460,200,16,16,"RESULT:");//显示清屏区域
  	POINT_COLOR=RED;//设置画笔蓝色 
	LCD_DrawRectangle(0, 0, 28 *16, 28 *16);
}

//char classname[37]="0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ";
uint8_t in_buffer[28][28];
float out_buffer[36] = {0};
int oldx;
int oldy;

//电阻触摸屏测试函数
void rtp_test(void)
{
	u8 key;
	u8 i=0;	  
	int times=0;
	float max_value = 0;
	uint8_t max_index = 0;
	bool f=1;
	bool aif=0;
	bool l=0,r=0,u=0,d=0;
	LCD_DrawRectangle(0, 0, 28 *16, 28 *16);
	while(1)
	{
	 	key=KEY_Scan(0);
		tp_dev.scan(0); 		 
		if(tp_dev.sta&TP_PRES_DOWN)			//触摸屏被按下
		{	
		 	if(tp_dev.x[0]<lcddev.width&&tp_dev.y[0]<lcddev.height)
			{			
				if(tp_dev.x[0]<28*16&&tp_dev.y[0]<28*16)
				{
					//TP_Draw_Big_Point(tp_dev.x[0],tp_dev.y[0],RED);		//画图
					times=0;
					POINT_COLOR=BLUE;
					if(f)
					{
						oldx=tp_dev.x[0];
						oldy=tp_dev.y[0];
						f=0;
					}
					LCD_DrawLine(oldx,oldy,tp_dev.x[0],tp_dev.y[0]);
					oldx=tp_dev.x[0];
					oldy=tp_dev.y[0];
					int in_buffer_x,in_buffer_y;
					in_buffer_y =  tp_dev.x[0]/16;
					in_buffer_x =  tp_dev.y[0]/16;
					
					in_buffer[in_buffer_x][in_buffer_y] = 255;
					
					if(in_buffer_x<=0)
						l=1;
					if (in_buffer_x>=28)
						r=1;
					if(in_buffer_y<=0)
						d=1;
					if(in_buffer_y>=28)
						u=1;
					if(!l)
						in_buffer[in_buffer_x-1][in_buffer_y]=200;
					if(!r)
						in_buffer[in_buffer_x+1][in_buffer_y]=200;
					if(!u)
						in_buffer[in_buffer_x][in_buffer_y+1]=200;
					if(!d)
						in_buffer[in_buffer_x][in_buffer_y-1]=200;
					if(!l&&!u)
						in_buffer[in_buffer_x-1][in_buffer_y+1]=200;
					if(!r&&!u)
						in_buffer[in_buffer_x+1][in_buffer_y+1]=200;
					if(!l&&!d)
						in_buffer[in_buffer_x-1][in_buffer_y-1]=200;
					if(!r&&!d)
						in_buffer[in_buffer_x+1][in_buffer_y-1]=200;
					aif=1;
				}
			}					
		}
		else
		{
			delay_ms(10);	
			f=1;
			LCD_ShowNum(48,600,times,4,24);
			if(aif)
			{
				times=times+10;
				if(times>1000)
				{
					//LCD_ShowNum(48,500,0,2,24);
					aif=0;
					times=0;
					MX_X_CUBE_AI_Process();
					max_value = -100;
					max_index = 0;
					for (uint8_t i = 0; i < 36; i++) {
						if (out_buffer[i] > max_value) {
								max_value = out_buffer[i];
								max_index = i;
						}
					}
					Load_Drow_Dialog();
					for(int i=0;i<28;i++)
					{
						for(int k=0;k<28;k++)
							in_buffer[i][k] = 0;
					}
						
					for(int i=0;i<36;i++)
						out_buffer[i] = 0.0;
					l=0;
					r=0;
					u=0;
					d=0;
					if(max_index>=10)
						max_index+=55;
					else
						max_index+=48;
					LCD_ShowChar(64,460,max_index,16,0);
				}
			}
			
		}
		
		if(key==KEY0_PRES)	//KEY0按下,则执行校准程序
		{
			LCD_Clear(WHITE);	//清屏
		    TP_Adjust();  		//屏幕校准 
			TP_Save_Adjdata();	 
			Load_Drow_Dialog();
		}
		i++;
		if(i%20==0)LED0=!LED0;
	}
}

int main(void)
{ 
	
    HAL_Init();                   	//初始化HAL库    
    Stm32_Clock_Init(336,8,2,7);  	//设置时钟,168Mhz
	delay_init(168);               	//初始化延时函数
	uart_init(115200);             	//初始化USART
	usmart_dev.init(84); 		    //初始化USMART
	LED_Init();						//初始化LED	
	KEY_Init();						//初始化KEY
 	LCD_Init();           			//初始化LCD
	tp_dev.init();				    //触摸屏初始化 
	
  POINT_COLOR=RED;
	for(int i=0;i<28;i++)
	{
		for(int k=0;k<28;k++)
			in_buffer[i][k] = 0;
	}
 	Load_Drow_Dialog();	 	
	MX_X_CUBE_AI_Init();
	rtp_test(); 					//电阻屏测试  
}


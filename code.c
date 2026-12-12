#include "stm32f4xx.h"
#include "stdio.h"
#include "lcd.h"

#define ADC1_DR_ADDRESS     ((uint32_t)0x4001204C)

GPIO_InitTypeDef  GPIO_InitStructure;
ADC_InitTypeDef ADC_InitStruct;
ADC_CommonInitTypeDef ADC_CommonInitStruct;

__IO uint16_t ADC1ConvertedValue[6];
uint32_t PrescalerValue = 0;
uint32_t TimerCntClock = 0;
uint32_t TimerPWMfreq = 0;
uint32_t TimerPeriode=0;
uint16_t CCR3_Val = 14000;
uint16_t CCR4_Val = 14000;
#define treshold 1000

int i;
int adcvalue,counter;
char buff[20];

void Delay (int ms);
void ADC_Configuration(void);
void GPIO_Configuration(void);
void TIM_config(void);
void SetSpeed(int left,int right);
void Maju(void);
void Mundur(void);
void BKanan(void);
void BKiri(void);
void Trace_Kanan(void);
void Trace_Kiri(void);
void scanper4an(void);
void Trace_Tengah(void);


int main()
{
//Adc Configuration setting
	ADC_Configuration();
	// Setting timer Configuration
	TimerCntClock = 28000000;
	 PrescalerValue = (uint16_t) ((SystemCoreClock /2) / TimerCntClock ) - 1;
	TimerPWMfreq = 800;
	TimerPeriode = TimerCntClock/TimerPWMfreq;
	TIM_config();
	//ADC SettingConfiguration
	GPIO_Configuration();
	lcd_init();	
	

while(1)
{
	sprintf(buff,"%4d %4d %4d",ADC1ConvertedValue[0],ADC1ConvertedValue[1],ADC1ConvertedValue[2]);
 		lcd_gotoxy(0,0);
 		lcd_puts(buff);
		sprintf(buff,"%4d %4d",ADC1ConvertedValue[3],ADC1ConvertedValue[4]);
 		lcd_gotoxy(0,1);
 		lcd_puts(buff);
		counter=0;

		while (counter<1)
	{
	Trace_Tengah();
	scanper4an();
	};	
	SetSpeed(100,100);
	Maju();
	counter=0;
	SetSpeed(50,80);
	BKanan();
	counter=0;
	while (counter<1)
	{
		Trace_Kiri();
	scanper4an();	
	};
	SetSpeed(80,80);
	Maju();
	counter=0;
}
	
}




void Trace_Kanan()
{
		if( ADC1ConvertedValue[3] < treshold && ADC1ConvertedValue[1] > treshold)
		{
			Maju();
			SetSpeed(100,100);
			lcd_gotoxy(12,1);lcd_puts("Maj");
		}
			
		else if( (ADC1ConvertedValue[3] > treshold && ADC1ConvertedValue[1] < treshold))
		{
			BKanan();
			SetSpeed(40,80);
			lcd_gotoxy(12,1);lcd_puts("Bkn");
		}
		
		else if( (ADC1ConvertedValue[3] < treshold && ADC1ConvertedValue[1] < treshold))
		{
			BKanan();
			SetSpeed(40,80);
			lcd_gotoxy(12,1);lcd_puts("Bkn");
		}
		else if( ADC1ConvertedValue[3] > treshold && ADC1ConvertedValue[1] > treshold)
		{
			BKiri();
			SetSpeed(80,40);
			lcd_gotoxy(12,1);lcd_puts("Bki");
		}
		else 
		{
			Mundur();
			SetSpeed(60,60);
			lcd_gotoxy(12,1);lcd_puts("Bki");
		}
}
void Trace_Kiri()
{
		if( ADC1ConvertedValue[1] < treshold && ADC1ConvertedValue[3] > treshold)
		{
			Maju();
			SetSpeed(100,100);
			lcd_gotoxy(12,1);lcd_puts("Maj");
		}
			
		else if( (ADC1ConvertedValue[1] > treshold && ADC1ConvertedValue[3] > treshold))
		{
			BKanan();
			SetSpeed(40,80);
			lcd_gotoxy(12,1);lcd_puts("Bkn");
		}
		
			else if( ADC1ConvertedValue[1] > treshold && ADC1ConvertedValue[3] < treshold)
		{
			BKiri();
			SetSpeed(80,40);
			lcd_gotoxy(12,1);lcd_puts("Bki");
		}
		else if( (ADC1ConvertedValue[1] < treshold && ADC1ConvertedValue[3] < treshold))
		{
			BKiri();
			SetSpeed(80,40);
			lcd_gotoxy(12,1);lcd_puts("Bki");
		}
		else 
		{
			Mundur();
			SetSpeed(60,60);
			lcd_gotoxy(12,1);lcd_puts("Bki");
		}
	
}


void Trace_Tengah()
{
		if( ADC1ConvertedValue[2] < treshold && ADC1ConvertedValue[3] < treshold)
		{
			Maju();
			SetSpeed(100,100);
			lcd_gotoxy(12,1);lcd_puts("Maj");
		}
			
		else if( ADC1ConvertedValue[2] < treshold && ADC1ConvertedValue[3] > treshold)
		{
			BKanan();
			SetSpeed(60,90);
			lcd_gotoxy(12,1);lcd_puts("Bkn");
		}
		
		else if( ADC1ConvertedValue[2] > treshold && ADC1ConvertedValue[3] < treshold)
		{
			BKiri();
			SetSpeed(90,60);
			lcd_gotoxy(12,1);lcd_puts("Bki");
		}
		else 
		{
			Mundur();
			SetSpeed(60,60);
			lcd_gotoxy(12,1);lcd_puts("Bki");
		}
}
void scanper4an()
{	
	int x,y;
	for(x=0,y=0;x<10000;x++)
	{
		if( ADC1ConvertedValue[4] < treshold && ADC1ConvertedValue[0] < treshold)
		{
			y++;
		}	
	}
	if(y>7000)
	{counter++;
	while(ADC1ConvertedValue[4] < treshold && ADC1ConvertedValue[0] < treshold);
	}
}


void SetSpeed(int right, int left)
{
	//kec = (x/100)*TimerPeriode;
	uint16_t kec;
	kec = (right*TimerPeriode)/100;
	TIM_SetCompare3(TIM3, kec);
  kec = (left*TimerPeriode)/100;
	TIM_SetCompare4(TIM3, kec);
}
void Maju(void)
{
		//Motor Kanan
		GPIO_SetBits(GPIOD, GPIO_Pin_8);	
		GPIO_ResetBits(GPIOD,GPIO_Pin_9);
	
		//Motor Kiri
		GPIO_SetBits(GPIOD, GPIO_Pin_10);
	  GPIO_ResetBits(GPIOD,GPIO_Pin_11);

	
}
void Mundur(void)
{
	  //Motor Kanan
		GPIO_SetBits(GPIOD, GPIO_Pin_9);
		GPIO_ResetBits(GPIOD,GPIO_Pin_8);

		//Motor Kiri
		GPIO_SetBits(GPIOD, GPIO_Pin_11);
	  GPIO_ResetBits(GPIOD,GPIO_Pin_10);
}

void BKiri(void)
{
		//Motor Kanan
		GPIO_SetBits(GPIOD, GPIO_Pin_9);	
		GPIO_ResetBits(GPIOD,GPIO_Pin_8);
	
		//Motor Kiri
		GPIO_SetBits(GPIOD, GPIO_Pin_10);
	  GPIO_ResetBits(GPIOD,GPIO_Pin_11);
}

void BKanan(void)
{
		//Motor Kanan
		GPIO_SetBits(GPIOD, GPIO_Pin_8);	
		GPIO_ResetBits(GPIOD,GPIO_Pin_9);
	
		//Motor Kiri
		GPIO_SetBits(GPIOD, GPIO_Pin_11);
	  GPIO_ResetBits(GPIOD,GPIO_Pin_10);
}

void ADC_Configuration(void)
{
	
	#define no_of_used_adc_chanel 5
  ADC_InitTypeDef       ADC_InitStructure;
  ADC_CommonInitTypeDef ADC_CommonInitStructure;
  DMA_InitTypeDef       DMA_InitStructure;
  GPIO_InitTypeDef      GPIO_InitStructure;

  /* Enable ADC3, DMA2 and GPIO clocks */
  RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_DMA2 | RCC_AHB1Periph_GPIOA, ENABLE);
  // RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_DMA2, ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_ADC1, ENABLE);

	ADC_DeInit();
	
  /* DMA2 Stream0 channel0 configuration*/
  DMA_InitStructure.DMA_Channel = DMA_Channel_0;  
  DMA_InitStructure.DMA_PeripheralBaseAddr = (uint32_t)ADC1_DR_ADDRESS; 
  DMA_InitStructure.DMA_Memory0BaseAddr = (uint32_t)&ADC1ConvertedValue;
  DMA_InitStructure.DMA_DIR = DMA_DIR_PeripheralToMemory;
  DMA_InitStructure.DMA_BufferSize = no_of_used_adc_chanel;
  DMA_InitStructure.DMA_PeripheralInc = DMA_PeripheralInc_Disable;
  DMA_InitStructure.DMA_MemoryInc = DMA_MemoryInc_Enable;
  DMA_InitStructure.DMA_PeripheralDataSize = DMA_PeripheralDataSize_HalfWord;
  DMA_InitStructure.DMA_MemoryDataSize = DMA_MemoryDataSize_HalfWord;
  DMA_InitStructure.DMA_Mode = DMA_Mode_Circular;
  DMA_InitStructure.DMA_Priority = DMA_Priority_High;
  DMA_InitStructure.DMA_FIFOMode = DMA_FIFOMode_Enable;         
  DMA_InitStructure.DMA_FIFOThreshold = DMA_FIFOThreshold_HalfFull;
  DMA_InitStructure.DMA_MemoryBurst = DMA_MemoryBurst_Single;
  DMA_InitStructure.DMA_PeripheralBurst = DMA_PeripheralBurst_Single;
  DMA_Init(DMA2_Stream0, &DMA_InitStructure);
  DMA_Cmd(DMA2_Stream0, ENABLE);

	GPIO_InitStructure.GPIO_Pin  = GPIO_Pin_1|GPIO_Pin_2|GPIO_Pin_3|GPIO_Pin_4|GPIO_Pin_5;  
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AN;
  GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz;
  GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL;
	GPIO_Init(GPIOA,&GPIO_InitStructure);
	
	//ADC_DeInit();

  ADC_CommonInitStructure.ADC_Mode = ADC_Mode_Independent;
  ADC_CommonInitStructure.ADC_Prescaler = ADC_Prescaler_Div8;
  ADC_CommonInitStructure.ADC_DMAAccessMode = ADC_DMAAccessMode_1;
  ADC_CommonInitStructure.ADC_TwoSamplingDelay = ADC_TwoSamplingDelay_15Cycles;
  ADC_CommonInit(&ADC_CommonInitStructure);

  ADC_InitStructure.ADC_Resolution = ADC_Resolution_12b;
  ADC_InitStructure.ADC_ScanConvMode = ENABLE;
  ADC_InitStructure.ADC_ContinuousConvMode = ENABLE;
  ADC_InitStructure.ADC_ExternalTrigConvEdge = ADC_ExternalTrigConvEdge_None;
  ADC_InitStructure.ADC_DataAlign = ADC_DataAlign_Right;
  ADC_InitStructure.ADC_NbrOfConversion = no_of_used_adc_chanel;
  ADC_Init(ADC1, &ADC_InitStructure);

  ADC_DMARequestAfterLastTransferCmd(ADC1, ENABLE);
	ADC_ContinuousModeCmd(ADC1,ENABLE);
	ADC_EOCOnEachRegularChannelCmd(ADC1,DISABLE);
  ADC_DMACmd(ADC1, ENABLE);
  ADC_Cmd(ADC1, ENABLE);

	ADC_RegularChannelConfig(ADC1, ADC_Channel_1, 1, ADC_SampleTime_15Cycles); //Hasil Conversi index 0
 	ADC_RegularChannelConfig(ADC1, ADC_Channel_2, 2, ADC_SampleTime_15Cycles);
	ADC_RegularChannelConfig(ADC1, ADC_Channel_3, 3, ADC_SampleTime_15Cycles);	
	ADC_RegularChannelConfig(ADC1, ADC_Channel_4, 4, ADC_SampleTime_15Cycles);	
	ADC_RegularChannelConfig(ADC1, ADC_Channel_5, 5, ADC_SampleTime_15Cycles);	
	
  ADC_SoftwareStartConv(ADC1);
}
void GPIO_Configuration(void)
{
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOD, ENABLE);
		//output Directioan
	GPIO_InitStructure.GPIO_Pin  = GPIO_Pin_8|GPIO_Pin_9|GPIO_Pin_10|GPIO_Pin_11|GPIO_Pin_12|GPIO_Pin_13|GPIO_Pin_14|GPIO_Pin_15; 
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;
  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_2MHz;
  GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
  GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_DOWN;
	GPIO_Init(GPIOD, &GPIO_InitStructure);
}

void TIM_config(void)
{
  GPIO_InitTypeDef GPIO_InitStructure;
	TIM_TimeBaseInitTypeDef  TIM_TimeBaseStructure;
	TIM_OCInitTypeDef  TIM_OCInitStructure;


  /* TIM3 clock enable */
  RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM3, ENABLE);

  /* GPIOB clock enable */
  RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOB, ENABLE);
  
  /* GPIOB Configuration: TIM3 CH3 (PB0)  TIM3 CH4(PB1)*/
  GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0 | GPIO_Pin_1;
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;
  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz;
  GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
  GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP ;
  GPIO_Init(GPIOB, &GPIO_InitStructure); 
 
	
  /* Connect TIM3 pins to AF2 */  
  GPIO_PinAFConfig(GPIOB, GPIO_PinSource0, GPIO_AF_TIM3);
  GPIO_PinAFConfig(GPIOB, GPIO_PinSource1, GPIO_AF_TIM3); 
	
  /* -----------------------------------------------------------------------
    TIM3 Configuration: generate 4 PWM signals with 4 different duty cycles.
    
    In this example TIM3 input clock (TIM3CLK) is set to 2 * APB1 clock (PCLK1), 
    since APB1 prescaler is different from 1.   
      TIM3CLK = 2 * PCLK1  
      PCLK1 = HCLK / 4 
      => TIM3CLK = HCLK / 2 = SystemCoreClock /2
          
    To get TIM3 counter clock at 28 MHz, the prescaler is computed as follows:
       Prescaler = (TIM3CLK / TIM3 counter clock) - 1
       Prescaler = ((SystemCoreClock /2) /28 MHz) - 1
                                              
    To get TIM3 output clock at 30 KHz, the period (ARR)) is computed as follows:
       ARR = (TIM3 counter clock / TIM3 output clock) - 1
           = 665

    Note: 
     SystemCoreClock variable holds HCLK frequency and is defined in system_stm32f4xx.c file.
     Each time the core clock (HCLK) changes, user had to call SystemCoreClockUpdate()
     function to update SystemCoreClock variable value. Otherwise, any configuration
     based on this variable will be incorrect.    
  ----------------------------------------------------------------------- */  

  
	
  /* Time base configuration */
  TIM_TimeBaseStructure.TIM_Period = TimerPeriode;
  TIM_TimeBaseStructure.TIM_Prescaler = PrescalerValue;
  TIM_TimeBaseStructure.TIM_ClockDivision = 0;
  TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;

  TIM_TimeBaseInit(TIM3, &TIM_TimeBaseStructure);

//  /* PWM1 Mode configuration: Channel1 */
//  TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM1;
//  TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable;
//  TIM_OCInitStructure.TIM_Pulse = 0;
//  TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_High;
//  TIM_OC1Init(TIM3, &TIM_OCInitStructure);

//  TIM_OC1PreloadConfig(TIM3, TIM_OCPreload_Enable);
//  TIM_ARRPreloadConfig(TIM3, ENABLE);

/* PWM1 Mode configuration: Channel3 */
  TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM1;
	TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_High;
  TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable;
  TIM_OCInitStructure.TIM_Pulse = CCR3_Val;
  TIM_OC3Init(TIM3, &TIM_OCInitStructure);
  TIM_OC3PreloadConfig(TIM3, TIM_OCPreload_Enable);

  /* PWM1 Mode configuration: Channel4 */
  TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable;
  TIM_OCInitStructure.TIM_Pulse = CCR4_Val;
  TIM_OC4Init(TIM3, &TIM_OCInitStructure);
  TIM_OC4PreloadConfig(TIM3, TIM_OCPreload_Enable);
	
  TIM_ARRPreloadConfig(TIM3, ENABLE);

  /* TIM3 enable counter */
  TIM_Cmd(TIM3, ENABLE);
}
void Delay(int ms) 
	{
    ms = ms * 168000 / 4;
    while (ms) 
			{
        ms--;
      } 
	}	



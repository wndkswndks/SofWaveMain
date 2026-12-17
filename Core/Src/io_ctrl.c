/*
 * io_ctrl.c
 *
 *  Created on: Aug 25, 2025
 *      Author: Cellah_SW
 */

#include "io_ctrl.h"

IO_T m_io;

uint32_t timeTerm;

float Get_X_From_Y(float y)
{
    float x;
    x = (y + 1.0f) / 14.0f;
    return x;
}

void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
	static uint32_t timeStamp;


	if(GPIO_Pin == FLOWSENSOR_OUT_Pin)
	{
		m_io.flowTimeTerm = HAL_GetTick()-timeStamp;
		m_io.flowSensorFrq = (1000.0f) / (float)m_io.flowTimeTerm;
		m_io.flowSensorFrqChk = m_io.flowSensorFrq;
		m_io.LperSec = Get_X_From_Y(m_io.flowSensorFrq);

		timeStamp = HAL_GetTick();
		m_io.flowPulseCnt++;

	}
}


void PELTIER_PWR_ON()
{
	PELTIER_PWR_H();
	Debug_Printf("PELTIER_PWR_ON",1);
	Tx_Hand1_Msg(CMD_HP1_ADD, CMD_HP1_COOL_ON);
	m_io.ptrPwrOn = 1;
}
void PELTIER_PWR_OFF()
{
	PELTIER_PWR_L();
	Debug_Printf("PELTIER_PWR_OFF",1);
	Tx_Hand1_Msg(CMD_HP1_ADD, CMD_HP1_COOL_OFF);
	m_io.ptrPwrOn = 0;
}

void SOL1_ON()
{
	CON_SOL1_ON_GPIO_Port_L();  //////ï¿½Ý´ï¿½
	Debug_Printf("SOL1_ON",1);
	m_io.sol1On= 1;
}
void SOL1_OFF()
{
	CON_SOL1_ON_GPIO_Port_H();	//////ï¿½Ý´ï¿½
	Debug_Printf("SOL1_OFF",1);
	m_io.sol1On= 0;
}


void RF_Pwr_ON()
{
	RF_PWR_EN_H();
	Debug_Printf("RF_Pwr_ON",1);
	m_io.rfPwrEn = 1;
}
void RF_Pwr_OFF()
{
	RF_PWR_EN_L();
	Debug_Printf("RF_Pwr_OFF",1);
	m_io.rfPwrEn = 0;
}

void HP1_Pwr_ON()
{
	HP1_PWR_EN_H();
	Debug_Printf("HP1_Pwr_ON",1);
	m_io.HP1PwrEn = 1;
}

void HP1_Pwr_OFF()
{
	HP1_PWR_EN_L();
	Debug_Printf("HP1_Pwr_OFF",1);
	m_io.HP1PwrEn = 0;
}



void HP2_Pwr_ON()
{
	HP2_PWR_EN_H();
	Debug_Printf("HP2_Pwr_ON",1);
	m_io.HP2PwrEn = 1;
}
void HP2_Pwr_OFF()
{
	HP2_PWR_EN_L();
	Debug_Printf("HP2_Pwr_OFF",1);
	m_io.HP2PwrEn = 0;
}

void Pump_Pwr_ON()
{
	if(!m_io.waterPumpPwrEn)
	{
		WATER_PUMP_PWR_EN_H();
		Debug_Printf("PUMP ON",1);
		m_io.waterPumpPwrEn = 1;
	}
}

void Pump_Pwr_OFF()
{
	WATER_PUMP_PWR_EN_L();
	Debug_Printf("PUMP OFF",1);
	m_io.waterPumpPwrEn = 0;
}


void Ciller_Pwr_ON()
{
	if(!m_io.ChillerPwrEn && m_io.waterPumpPwrEn)
	{
//		CILLER_PWR_ON_GPIO_Port_H();
		CON_COMP_ON();
		Debug_Printf("Ciller ON",1);
		m_io.ChillerPwrEn = 1;
	}
}

void Ciller_Pwr_OFF()
{
//	CILLER_PWR_ON_GPIO_Port_L();
	CON_COMP_OFF();
	Debug_Printf("Ciller OFF",1);
	m_io.ChillerPwrEn = 0;
}

void Pump_Ciller_Pwr_ON()
{
	Pump_Pwr_ON();
	Ciller_Pwr_ON();
	CILLER_PWR_ON_GPIO_Port_H();
}

void Pump_Ciller_Pwr_OFF()
{
	Ciller_Pwr_OFF();
	Pump_Pwr_OFF();
	CILLER_PWR_ON_GPIO_Port_L();
}

void Buzzer_ON()
{
	BUZZER_H();
	m_io.buzzerOn = 1;
}

void Buzzer_OFF_Config()
{
	static uint16_t buzzCnt;
	if(m_io.buzzerOn)
	{
		buzzCnt++;
		if(buzzCnt == BUZZER_ON_TIME)
		{
			buzzCnt = 0;
			BUZZER_L();
			m_io.buzzerOn = 0;
		}
	}
}

void DIP_SW_Config()
{
	if(!IS_STATE_A_ON() && !IS_STATE_B_ON())
	{
		m_io.dipState = DIP_STATE_0;
	}
	else if(IS_STATE_A_ON() && !IS_STATE_B_ON())
	{
		m_io.dipState = DIP_STATE_1;
	}
	else if(!IS_STATE_A_ON() && IS_STATE_B_ON())
	{
		m_io.dipState = DIP_STATE_2;
	}
	else if(IS_STATE_A_ON() && IS_STATE_B_ON())
	{
		m_io.dipState = DIP_STATE_3;
	}


}


 void ADC1_Channel_Selection(uint8_t ch)
 {
   ADC_ChannelConfTypeDef sConfig = {0};
   if(ch == 0) sConfig.Channel = ADC_CHANNEL_10;
   else if(ch == 1)  sConfig.Channel = ADC_CHANNEL_13;
   else if(ch == 2)  sConfig.Channel = ADC_CHANNEL_1;

   else return;

   sConfig.Rank = ADC_REGULAR_RANK_1;
   sConfig.SamplingTime = ADC_SAMPLETIME_1CYCLE_5;
   if (HAL_ADC_ConfigChannel(&hadc1, &sConfig) != HAL_OK)
   {
	 Error_Handler();
   }

 }

 uint16_t adcQQ,adcQQ2;


void Battery_Read(void)
{
	static uint32_t timeStamp;

	if(HAL_GetTick()-timeStamp >= 1000)
	{

		ADC1_Channel_Selection(ADC_CH_RTC_BATTERY);
		HAL_ADC_Start(&hadc1);
		if(HAL_ADC_PollForConversion(&hadc1, 10) == HAL_OK) {
			uint16_t adc = (uint16_t)HAL_ADC_GetValue(&hadc1);
			adcQQ = adc;
			m_io.battery = 3.3f * ((float)adc / 4095.0f);
		}
		HAL_ADC_Stop(&hadc1);
		timeStamp = HAL_GetTick();
	}


}

//==========================================================================================================
//ï¿½ï¿½ï¿½Ì³ï¿½ï¿½ï¿½
// ï¿½ï¿½ï¿½ï¿½ï¿½Í½ï¿½Æ® ï¿½ï¿½ È¸ï¿½ï¿½ ï¿½ï¿½ï¿?ï¿½ï¿½ï¿?ï¿½ï¿½ï¿½ï¿½
#define R25          10000.0f   // 25ï¿½ï¿½ï¿½ï¿½ ï¿½ï¿½ ï¿½ï¿½ï¿½ï¿½ (10k)
#define B_VALUE      3984.0f    // B25/85 ï¿½ï¿½
#define T25          298.15f    // 25ï¿½ï¿½ï¿½ï¿½ ï¿½Ìºï¿½ ï¿½Âµï¿½ï¿½ï¿½ ï¿½ï¿½È¯ (273.15 + 25)
//#define R_PULLUP     24000.0f   // ï¿½ï¿½ï¿½ï¿½ï¿?ï¿½ï¿½ï¿½ï¿½ Ç®ï¿½ï¿½ ï¿½ï¿½ï¿½ï¿½ (24k)

#define ADC_MAX      4095.0f    // STM32F103 12ï¿½ï¿½Æ® ADC ï¿½Ö´ë°ª
uint32_t R_PULLUP    = 10000;   // ï¿½ï¿½ï¿½ï¿½ï¿?ï¿½ï¿½ï¿½ï¿½ Ç®ï¿½ï¿½ ï¿½ï¿½ï¿½ï¿½ (24k)

/**
 * @brief ADC ï¿½ï¿½ï¿½ï¿½ ï¿½Ô·Â¹Þ¾ï¿½ ï¿½ï¿½ï¿½ï¿½ ï¿½Âµï¿½ï¿½ï¿½ ï¿½ï¿½È¯ï¿½Ï´ï¿½ ï¿½Ô¼ï¿½
 * @param adc_value ADC_INï¿½ï¿½ï¿½ï¿½ ï¿½Ð¾ï¿½ï¿½ï¿½ï¿?RAW ï¿½ï¿½
 * @return float ï¿½ï¿½ï¿½ï¿½ ï¿½ï¿½ï¿½ï¿½ ï¿½Âµï¿½ (ï¿½ï¿½C)
 */
float Get_NTC_Temperature_j(uint32_t adc_value) {
    if (adc_value == 0) return -99.0f; // Open circuit or GND short error Ã³ï¿½ï¿½

    // 1. ADC ï¿½ï¿½ï¿½ï¿½ ï¿½Ì¿ï¿½ï¿½Ï¿ï¿½ ï¿½ï¿½ï¿½ï¿½ NTC ï¿½ï¿½ï¿½×°ï¿½ ï¿½ï¿½ï¿?
    // Ç®ï¿½Ù¿ï¿½ ï¿½ï¿½ï¿½ï¿½: R_ntc = R_pullup * (V_out / (V_cc - V_out))
    // ï¿½ï¿½ï¿½ï¿½ ï¿½ï¿½Ê½Ä¿ï¿?ï¿½ï¿½ï¿½ï¿½ V_cc ï¿½ï¿½ï¿½ï¿½ ï¿½ï¿½ï¿½ï¿½: R_ntc = R_pullup * (adc / (4095 - adc))
    float r_ntc = R_PULLUP * ((float)adc_value / (ADC_MAX - (float)adc_value));

    // 2. B-parameter ï¿½ï¿½ï¿½ï¿½ ï¿½Ì¿ï¿½ï¿½ï¿½ ï¿½Âµï¿½(Kelvin) ï¿½ï¿½ï¿?
    float temperature;
    temperature = r_ntc / R25;              // R/R0
    temperature = log(temperature);         // ln(R/R0)
    temperature /= B_VALUE;                 // 1/B * ln(R/R0)
    temperature += (1.0f / T25);            // + (1/T0)
    temperature = 1.0f / temperature;       // ï¿½Ìºï¿½ ï¿½Âµï¿½ ï¿½Ï¼ï¿½

    // 3. ï¿½Ìºï¿½ ï¿½Âµï¿½ï¿½ï¿½ ï¿½ï¿½ï¿½ï¿½ ï¿½Âµï¿½ï¿½ï¿½ ï¿½ï¿½È¯
    float temperature_c = temperature - 273.15f;
	temperature_c +=19;

    return temperature_c;
}

/* ï¿½ï¿½ï¿½ï¿½ ï¿½ï¿½ï¿½ï¿½ ï¿½ï¿½ï¿?ï¿½ï¿½ï¿½ï¿½ */
// uint32_t adc_raw = HAL_ADC_GetValue(&hadc1);
// float current_temp = Get_NTC_Temperature(adc_raw);

//==========================================================================================================


//==========================================================================================================

uint8_t chilFlag = 0;
uint32_t chilTerm = 0;
uint32_t pwOffTime;

void Chiller_Temperature_Read()
{
	static uint32_t timeStamp;
	uint32_t adc = 0;
	if(m_rf.exhibition == 1)return;
	if(!m_rf.sysChkFlag) return;

	ADC1_Channel_Selection(ADC_CH_WATER_TEMP);
	HAL_ADC_Start(&hadc1);
	if(HAL_ADC_PollForConversion(&hadc1, 10) == HAL_OK)
	{
		adc = (uint16_t)HAL_ADC_GetValue(&hadc1);
	}
	HAL_ADC_Stop(&hadc1);
	adcQQ2 = adc;
	m_io.chillerTemp = Get_NTC_Temperature_j(adc);


	if(HAL_GetTick()-timeStamp >= 10000)
	{
		timeStamp = HAL_GetTick();

		if(m_io.chillerTemp< 0.0)
		{
			Ciller_Pwr_OFF();
		}
		else if(m_io.chillerTemp> 5.0)
		{
			Ciller_Pwr_ON();
		}
	}



}


void HP_Connect_Config()
{
	static uint32_t timeStamp;
	static uint8_t isCartDetectCnt = 0;

	if(HAL_GetTick()-timeStamp >= 500)
	{
		timeStamp = HAL_GetTick();

		if(IS_HP1_INSERT())
		{
			if(m_io.HP1_Insert != HP_INSERT) Debug_Printf("HP_INSERT",1);
			m_io.HP1_Insert = HP_INSERT;
		}
		else
		{
			if(m_io.HP1_Insert != HP_UN_INSERT)
			{
				Debug_Printf("HP_UN_INSERT",1);
				m_eep.catridgeDetect = CATRIGE_CHK_UN_DETECT;
			}
			m_io.HP1_Insert = HP_UN_INSERT;
		}

		if(!m_hand1.cartDetectFlag && isCartDetectCnt<3)
		{
			Tx_Hand1_Msg(CMD_CATRIDGE_EVENT, 0XFF);
			isCartDetectCnt++;
		}


	}
	if(m_io.HP1_Insert == HP_INSERT)
	{
		if(!m_io.HP1PwrEn)HP1_Pwr_ON();
	}
	else
	{
		if(m_io.HP1PwrEn)HP1_Pwr_OFF();
	}


	if((m_io.HP1_Insert == HP_INSERT) && (m_eep.catridgeDetect != CATRIGE_CHK_UN_DETECT))
	{
		m_io.sol1OnStatus = 1;
		isCartDetectCnt = 0;
		Flow_Stop_Check();
	}
	else
	{
		if(m_io.sol1OnStatus)
		{
			Ready_OFF(EVENT_3);
			SOL1_OFF();
			PELTIER_PWR_OFF();
		}
		m_io.sol1OnStatus = 0;
	}


}







void Level_Check()
{
	m_io.levelMedle = IS_LEVEL_SENSOR1_ON() ;//
	m_io.levelHigh = IS_LEVEL_SENSOR2_ON() ;//
	m_io.levelLow = WATER_ON; //ÀÓ½Ã ¾ÆÁ÷ ¼¾¼­ ¿¬°á¾ÈÇÔ//IS_LEVEL_SENSOR3_ON() ;//

	if(m_io.levelHigh==WATER_ON && m_io.levelMedle==WATER_ON && m_io.levelLow==WATER_ON)
	{
		m_io.levelStatus = WATER_LV_FULL;
	}
	else if(m_io.levelHigh==WATER_OFF && m_io.levelMedle==WATER_ON && m_io.levelLow==WATER_ON)
	{
		m_io.levelStatus = WATER_LV_NOMAL;
	}
	else if(m_io.levelHigh==WATER_OFF && m_io.levelMedle==WATER_OFF && m_io.levelLow==WATER_ON)
	{
		m_io.levelStatus = WATER_LV_LOW;
	}
	else if(m_io.levelHigh==WATER_OFF && m_io.levelMedle==WATER_OFF && m_io.levelLow==WATER_OFF)
	{
		m_io.levelStatus = WATER_LV_EMPTY;
	}
}


void Flow_Stop_Check()
{

	uint8_t is_flowOkSolOn = (1<m_io.flowSensorFrq&&m_io.flowSensorFrq<10);
	uint8_t is_flowOkSolOff = (10<m_io.flowSensorFrq&&m_io.flowSensorFrq<40);

	static uint32_t timeStamp;

	if(!m_rf.sysChkFlag) return;
	if(HAL_GetTick()-timeStamp >= 1000)
	{
		timeStamp = HAL_GetTick();

		switch (m_io.sol1On)
		{
			case 1:
				if((!is_flowOkSolOn)||(!m_io.flowSensorFrqChk))
				{
					m_err.flowLimitUnder1 = 1;
				}
				else
				{
					m_err.flowLimitUnder1 = 0;
				}
			break;

			case 0:
				if((!is_flowOkSolOff)||(!m_io.flowSensorFrqChk))
				{
					m_err.flowLimitUnder2 = 1;
				}
				else
				{
					m_err.flowLimitUnder2 = 0;
				}
			break;


		}

		m_io.flowSensorFrqChk = 0;
	}

}


void IO_Init()
{

	AC_RLY_H();
	for(int i =0 ;i < 2;i++)
	{
	    BUZZER_H();
	    HAL_Delay(50);//
	    BUZZER_L();
	    HAL_Delay(50);

	}
	Pump_Ciller_Pwr_OFF();

	if(IS_AC_INPUT_STATE()) m_io.powerSpecs = POWER_AC_KOREA;
	else m_io.powerSpecs = POWER_AC_OTHER;
	Debug_View("m_io.powerSpecs : %u\r\n", m_io.powerSpecs);

	HP1_PELT_ON();
	PELTIER_PWR_OFF();

	BAT_CHG_ON_H();
//	BAT_ADC_EN_H();

	SOL1_OFF();
	m_io.sol1OnStatus = 0;


	m_io.HP1_Insert = HP_YET_INSERT;
	m_eep.catridgeDetect = CATRIGE_CHK_UN_DETECT;

	m_io.rtcEn = 1;
	if(IS_HP1_INSERT())HP1_Pwr_ON();
	Body_Led_Ctrl(BODY_LED_BOOT);
//	HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_1);

	if(IS_HP1_FOOT_INSERT())
	{
		m_io.footInsert = 1;
		m_rf.switchHandFoot = SWITCH_FOOT;
	}
	else
	{
		m_io.footInsert = 0;
		m_rf.switchHandFoot = SWITCH_HAND_FOOT_NO;
	}


	m_io.infoMainFw = MAIN_FW_VER;

	RTC_Init();
}
void RTC_Init(void)
{

	//2601220918 start
	//m_io.battery  : 2.06V
	// no charge

#if 0
		DS1308_SetTime(9, 18, 0);
		DS1308_SetDay(4,22,1,26);
		HAL_Delay(500); //
#endif
	BAT_CHG_ON_L();

	DS1308_GetTime(&m_io.hour, &m_io.min, &m_io.sec);
	DS1308_GetDay(&m_io.dayOfWeek, &m_io.DD, &m_io.MM, &m_io.YY);

	m_io.day = m_io.YY*10000 + m_io.MM*100 + m_io.DD;
	m_io.hhmmss = m_io.hour*10000 + m_io.min*100 + m_io.sec;
	m_io.hhmm = m_io.hour*100 + m_io.min;

	Debug_View("day: %06u, time: %06u\r\n",m_io.day, m_io.hhmmss);
}

void RTC_Config(void)
{
	static uint32_t timeStamp;

	if(!m_io.rtcEn)return;

	if(HAL_GetTick()-timeStamp >= 1000)
	{

		timeStamp = HAL_GetTick();
		// RTCï¿½Îºï¿½ï¿½ï¿½ ï¿½Ã°ï¿½ ï¿½Ð±ï¿½
		DS1308_GetTime(&m_io.hour, &m_io.min, &m_io.sec);
		DS1308_GetDay(&m_io.dayOfWeek, &m_io.DD, &m_io.MM, &m_io.YY);

		m_io.day = m_io.YY*10000 + m_io.MM*100 + m_io.DD;
		m_io.hhmmss = m_io.hour*10000 + m_io.min*100 + m_io.sec;
		m_io.hhmm = m_io.hour*100 + m_io.min;


#if 0
		if(m_io.min != m_io.minPre)
		{
			Tx_LCD_Msg(CMD_RTC_YY, m_io.YY);
			Tx_LCD_Msg(CMD_RTC_MM, m_io.MM);
			Tx_LCD_Msg(CMD_RTC_DD, m_io.DD);
			Tx_LCD_Msg(CMD_RTC_HOUR, m_io.hour);
			Tx_LCD_Msg(CMD_RTC_MIN, m_io.min);
			Tx_LCD_Msg(CMD_RTC_SEC, m_io.sec);
			m_io.minPre = m_io.min;
		}
#endif
		// ï¿½ï¿½ï¿½ï¿½ ï¿½ï¿½ È®ï¿½Î¿ï¿½ (ï¿½ï¿½: UART ï¿½ï¿½ï¿?- ï¿½ï¿½ï¿½ï¿½ È¯ï¿½æ¿¡ ï¿½Â°ï¿½ ï¿½ï¿½Ã¼)
//		printf("RTC Time: %02d:%02d:%02d\r\n", hour, min, sec);
	}
}
void Body_Led_Ctrl(uint8_t mode)
{
	switch (mode)
	{
		case BODY_LED_STANDBY:
			BODY_LED_1_OFF();
			BODY_LED_2_OFF();
			BODY_LED_3_OFF();
			Debug_Printf("LED_NOMAL", 1);
		break;

		case BODY_LED_BOOT:
			BODY_LED_1_ON();
			BODY_LED_2_OFF();
			BODY_LED_3_OFF();
			Debug_Printf("LED_BOOT", 1);
		break;

		case BODY_LED_ERROR:
			BODY_LED_1_OFF();
			BODY_LED_2_ON();
			BODY_LED_3_OFF();
			m_err.errLedViewTime = 5;
			Debug_Printf("LED_ERROR", 1);
		break;


		case BODY_LED_READY:
			BODY_LED_1_ON();
			BODY_LED_2_ON();
			BODY_LED_3_OFF();
			Debug_Printf("LED_NOMAL", 1);
		break;

		case BODY_LED_SHOT:
			BODY_LED_1_OFF();
			BODY_LED_2_OFF();
			BODY_LED_3_ON();
			Debug_Printf("LED_SHOT", 1);
		break;

	}

}

void Foot_Insert_Chk()
{
	static uint32_t timeStamp;

	if(HAL_GetTick()-timeStamp >= 100)
	{

		if(IS_HP1_FOOT_INSERT())
		{
			if(!m_io.footInsert)
			{
				Tx_LCD_Msg(CMD_ALRAM, IDX_FOOT_CONNECT);
				m_rf.switchHandFoot = SWITCH_FOOT;
				Tx_LCD_Msg(CMD_HAND_FOOT, m_rf.switchHandFoot);
			}
			m_io.footInsert = 1;
		}
		else
		{
			if(m_io.footInsert)
			{
				Tx_LCD_Msg(CMD_ALRAM, IDX_FOOT_DISCONNECT);
				m_rf.switchHandFoot = SWITCH_HAND_FOOT_NO;
				Tx_LCD_Msg(CMD_HAND_FOOT, m_rf.switchHandFoot);
			}
			m_io.footInsert = 0;
		}
		timeStamp = HAL_GetTick();
	}

}

void PowerSpecs_Chk()
{
	if(m_io.powerSpecs != m_eep.powerSpecs) m_err.powerSpecs = 1;
	else m_err.powerSpecs = 0;
}
void WDT_LED_Config()
{
	static uint32_t timeStamp;

	if(HAL_GetTick()-timeStamp >= 100)
	{
		LED_DR2_TOGGLE();
		timeStamp = HAL_GetTick();
	}
}
void Currnt_Chk()
{
	if(IS_PEL_OC()) m_err.pelOcCur = 1;
	else m_err.pelOcCur = 0;

	if(IS_PEL_NOR_CUR()) m_err.pelLowCur = 1;
	else m_err.pelLowCur = 0;

	if(IS_CHILLER_OC()) m_err.chillerOcCur = 1;
	else m_err.chillerOcCur = 0;
}
void BoardB_Fw_Buzz(uint8_t status)
{
	if (status)
	{
		for(int i =0 ;i < 8;i++)
		{
		    BUZZER_H();
		    HAL_Delay(50);//
		    BUZZER_L();
		    HAL_Delay(50);
		}
	}
	else
	{
		BUZZER_H();
		HAL_Delay(2000);//
		BUZZER_L();
	}

}

void Board_Down_Ing_Buzz()
{
	static uint32_t timeStamp;

	if(HAL_GetTick()-timeStamp >= 1000)
	{

		Buzzer_ON();
		timeStamp = HAL_GetTick();
	}
}
void IO_Config()
{

	Level_Check();
	HP_Connect_Config();
 	WDT_LED_Config();
 	Currnt_Chk();

	if(m_rf.pluseOn) return;
	Battery_Read();
	RTC_Config();
	Chiller_Temperature_Read();
 	Foot_Insert_Chk();
 	PowerSpecs_Chk();


 }





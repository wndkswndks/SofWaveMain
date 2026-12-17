/*
 * error_handler.c
 *
 *  Created on: Mar 25, 2026
 *      Author: Cellah_SW
 */

#include "error_handler.h"
ERROR_T m_err;


#define DAY_LIMIT   1000      // 이 일수 이상 차이나면 부저

/* YYMMDD(예: 260928) -> 누적 일수 (2000년대 기준) */
static int32_t Date_ToDays(uint32_t yymmdd)
{
    int32_t y = 2000 + (int32_t)(yymmdd / 10000);
    int32_t m = (int32_t)((yymmdd / 100) % 100);
    int32_t d = (int32_t)(yymmdd % 100);

    // 1,2월을 전년도 13,14월로 취급 → 윤일(2/29)이 연말로 가서 계산이 단순해짐
    if (m <= 2) { y -= 1; m += 12; }

    return 365 * y + y / 4 - y / 100 + y / 400
         + (153 * (m - 3) + 2) / 5 + d;
}

/* 날짜 형식 유효성 체크 (0 같은 쓰레기값 방지) */
static uint8_t Date_IsValid(uint32_t yymmdd)
{
    uint32_t m = (yymmdd / 100) % 100;
    uint32_t d = yymmdd % 100;
    return (yymmdd <= 991231) && (m >= 1 && m <= 12) && (d >= 1 && d <= 31);
}

/* day2 - day1 일수 (day2가 더 이전이면 음수) */
int32_t Date_Diff(uint32_t day1, uint32_t day2)
{
    return Date_ToDays(day2) - Date_ToDays(day1);
}

/* 체크 후 부저 */
uint8_t Date_Over_Check(uint32_t day1, uint32_t day2)
{
    if (!Date_IsValid(day1) || !Date_IsValid(day2)) return 0;

    if (Date_Diff(day1, day2) >= DAY_LIMIT)
    {
		return 0;
    }
	else
	{
		return 1;
	}

}

uint8_t Check_ERROR(uint8_t nomal, uint8_t cmd, uint8_t delay)
{
	static uint8_t errCntBuff[50];
	static uint8_t clrCntBuff[50];
	uint8_t str[20] ={0,};
	if(nomal)//Nomal
	{
		if(m_err.errDataBuff[cmd])
		{
			clrCntBuff[cmd]++;
			if(delay <= clrCntBuff[cmd])
			{
				clrCntBuff[cmd] = 0;
				m_err.errDataBuff[cmd] = 0;
				Debug_Printf_Value("[ERR Clear] ",cmd,1);
				Body_Led_Ctrl(BODY_LED_STANDBY);
			}

		}
		errCntBuff[cmd] = 0;
	}
	else//err
	{
		if(!m_err.errDataBuff[cmd])
		{
			errCntBuff[cmd]++;
			if(delay <= errCntBuff[cmd])
			{
				errCntBuff[cmd] = 0;
				m_err.errDataBuff[cmd] = cmd;
				Body_Led_Ctrl(BODY_LED_ERROR);
				if(m_err.txEn)Tx_LCD_Msg(CMD_ERR, cmd);
				Debug_Printf_Value("[ERR Event] ",cmd,1);

				SD_Error_NUM_Save(m_io.day,m_io.hhmm, cmd);
				SD_Error_Status_Save(m_io.day, m_io.hhmm);
			}
		}
		clrCntBuff[cmd] = 0;
	}
	return m_err.errDataBuff[cmd];

}




uint8_t Check_Day_ERROR(uint16_t YY, uint16_t MM, uint16_t DD, uint8_t cmd)
{
	uint8_t yyOk = (YY_MIN <= YY && YY <=YY_MAX);
	uint8_t mmOk = (MM_MIN <= MM && MM <=MM_MAX);
	uint8_t ddOk = (DD_MIN <= DD && DD <=DD_MAX);
	uint8_t status = (yyOk && mmOk && ddOk);
	uint8_t returnValue = 0;
	returnValue = Check_ERROR(status, cmd, ERR_DEL_1);

	return returnValue;
}


uint8_t Check_Time_ERROR(uint8_t hour, uint8_t min, uint8_t sec, uint8_t cmd)
{
	uint8_t hourOk = (HOUR_MIN <= hour && hour <=HOUR_MAX);
	uint8_t minOk = (MIN_MIN <= min && min <=MIN_MAX);
	uint8_t secOk = (SEC_MIN <= sec && sec <=SEC_MAX);
	uint8_t status = (hourOk && minOk && secOk);
	uint8_t returnValue = 0;

	returnValue = Check_ERROR(status, cmd, ERR_DEL_1);

	return returnValue;


}
void Error_Led_View()
{
	if(m_err.errLedViewTime )
	{
		m_err.errLedViewTime--;
		if(!m_err.errLedViewTime)
		{
			Body_Led_Ctrl(BODY_LED_STANDBY);
		}

	}

}
void Error_Buff_Clear()
{
	memset(m_err.errDataBuff, 0, sizeof(m_err.errDataBuff));
}


void Error_Buff_Main_Tx()
{
	uint8_t errCnt = 0;
	for(int i =IDX_MAIN_EVENT_START ;i < IDX_MAIN_EVENT_END; i++)
	{
		if(m_err.errDataBuff[i])
		{
			errCnt++;
			Tx_LCD_Msg(CMD_ERR, m_err.errDataBuff[i]);
			HAL_Delay(1000);
		}
	}
	if(errCnt==0)
	{
		Tx_LCD_Msg(CMD_OK, OK_MAIN);
	}
}

void Error_Buff_HP_Tx()
{
	uint8_t errCnt = 0;
	for(int i =IDX_HP_EVENT_START ;i < IDX_HP_EVENT_END; i++)
	{
		if(m_err.errDataBuff[i])
		{
			errCnt++;
			Tx_LCD_Msg(CMD_ERR, m_err.errDataBuff[i]);
			HAL_Delay(1000);
		}
	}
	if(errCnt==0)
	{
		Tx_LCD_Msg(CMD_OK, OK_HP);
	}
}

void Error_Buff_Rf_Tx()
{
	uint8_t errCnt = 0;
	for(int i =IDX_RF_EVENT_START ;i < IDX_RF_EVENT_END; i++)
	{
		if(m_err.errDataBuff[i])
		{
			errCnt++;
			Tx_LCD_Msg(CMD_ERR, m_err.errDataBuff[i]);
			HAL_Delay(1000);
		}
	}
	if(errCnt==0)
	{
		Tx_LCD_Msg(CMD_OK, OK_RF);
	}
}




/*
m_err.errDataBuff[IDX_TEMP_OUT]
m_err.errDataBuff[IDX_TEMP_LIMIT_UNDER]
m_err.errDataBuff[IDX_TEMP_LOW]
m_err.errDataBuff[IDX_FLOW_LIMIT_UNDER]
m_err.errDataBuff[IDX_FLOW_ZERO_IDX]
m_err.errDataBuff[IDX_LEVEL_LOW]
m_err.errDataBuff[IDX_AUTO_CAL_COMU_ERR]
m_err.errDataBuff[IDX_BATTRY_LIMIT_OVER]
m_err.errDataBuff[IDX_BATTRY_LIMIT_UNDER]
m_err.errDataBuff[IDX_BATTRY_LIMIT_LOW]
m_err.errDataBuff[IDX_RTC_ERR]
m_err.errDataBuff[IDX_PRE_COOL_ERR]
m_err.errDataBuff[IDX_HAND_COMU_ERR]
m_err.errDataBuff[IDX_CATRIGE_ID_ERR]
m_err.errDataBuff[IDX_CATRIGE_MANU_ERR]
m_err.errDataBuff[IDX_CATRIGE_MANU_OVER_ERR]
m_err.errDataBuff[IDX_CATRIGE_ISUE_ERR]
m_err.errDataBuff[IDX_CATRIGE_ISUE_OVER_ERR]
m_err.errDataBuff[IDX_CATRIGE_WATT_ERR]
m_err.errDataBuff[IDX_CATRIGE_FRQ_ERR]
m_err.errDataBuff[IDX_CATRIGE_RESHOT_ERR]
m_err.errDataBuff[IDX_CATRIGE_RESHOT_LOW_1000]
m_err.errDataBuff[IDX_CATRIGE_RESHOT_ZERO]
m_err.errDataBuff[IDX_CATRIGE_DETECT]
m_err.errDataBuff[IDX_CATRIGE_UN_DETEC]
m_err.errDataBuff[IDX_HAND_TIMEOUT]
m_err.errDataBuff[IDX_RF_COMU_ERR]
m_err.errDataBuff[IDX_RF_STATUS_ERR]
m_err.errDataBuff[IDX_RF_EVENT_END]
m_err.errDataBuff[IDX_LCD_COMU_ERR]
m_err.errDataBuff[IDX_LCD_TIMEOUT]
m_err.errDataBuff[IDX_IS_CURRNTSHOT_RESET]
m_err.errDataBuff[IDX_IS_TOTALJULE_RESET]
m_err.errDataBuff[IDX_CATRIGE_NEW]
*/


void Error_Check_Main()
{
	static uint8_t flowChkFlag1, flowChkFlag2, LvFlag;
	static uint8_t pelOc, pelLc, cliOc;
//=============================================
	if(Check_ERROR((m_io.levelStatus != WATER_LV_EMPTY), IDX_LEVEL_LIMIT, ERR_DEL_3))
	{
		if(!LvFlag)
		{
			Pump_Ciller_Pwr_OFF();
			LvFlag = 1;
		}
	}
	else if(Check_ERROR((m_io.levelStatus != WATER_LV_LOW), IDX_LEVEL_LOW, ERR_DEL_3)){}
	else LvFlag = 0;


	if(Check_ERROR((m_err.flowLimitUnder1==0), IDX_FLOW_LIMIT_UNDER, ERR_DEL_5))
	{
		if(!flowChkFlag1)
		{
			Ready_OFF(EVENT_4);
			PELTIER_PWR_OFF();
			SOL1_OFF();
			if(m_io.flowSensorFrqChk==0) m_io.flowSensorFrq = 0;
			flowChkFlag1 = 1;
		}
	}
	else flowChkFlag1 = 0;


	if(Check_ERROR((m_err.flowLimitUnder2==0), IDX_FLOW_LIMIT_STOP, ERR_DEL_5))
	{
		if(!flowChkFlag2)
		{
			Ready_OFF(EVENT_10);
			PELTIER_PWR_OFF();
			Pump_Ciller_Pwr_OFF();
			SOL1_OFF();
			if(m_io.flowSensorFrqChk==0) m_io.flowSensorFrq = 0;
			flowChkFlag2 = 1;
		}

	}
	else flowChkFlag2 = 0;



	Check_ERROR((m_io.chillerTemp<CHILLER_TEMP_MAX), IDX_CHILER_TEMP_OVER, ERR_DEL_3);
	Check_ERROR((m_err.autoCalStatus==0), IDX_AUTO_CAL_COMU_ERR, ERR_DEL_1);

	Check_ERROR((m_io.battery*10.0 > BATTRY_LIMIT_MIN), IDX_BATTRY_LIMIT_UNDER, ERR_DEL_3);
#if 0
	Check_ERROR((m_err.flowZero==0), IDX_FLOW_LIMIT_UNDER, ERR_DEL_1);
	if(Check_ERROR((m_io.battery*10.0< BATTRY_LIMIT_MAX), IDX_BATTRY_LIMIT_OVER, ERR_DEL_1)){}
	else if(Check_ERROR((m_io.battery*10.0 > BATTRY_LIMIT_MIN), IDX_BATTRY_LIMIT_UNDER, ERR_DEL_1)){}
	else if(Check_ERROR((m_io.battery*10.0 > BATTRY_NOMAL_MIN), IDX_BATTRY_LIMIT_LOW, ERR_DEL_1)){}
	Check_Time_ERROR(m_io.hour, m_io.min, m_io.sec, IDX_RTC_ERR);
#endif

	if(Check_ERROR((m_err.chillerOcCur==0), IDX_CHILER_OC, ERR_DEL_3))
	{
		if(!cliOc)
		{
			cliOc = 1;
//			Ready_OFF(EVENT_10);
//			PELTIER_PWR_OFF();
//			Pump_Ciller_Pwr_OFF();
//			SOL1_OFF();
		}
	}
	else
	{
		cliOc = 0;
	}

	if(Check_ERROR((m_err.pelOcCur==0), IDX_PELTIER_OC, ERR_DEL_3))
	{
		if(!pelOc)
		{
			pelOc = 1;
//			Ready_OFF(EVENT_10);
//			PELTIER_PWR_OFF();
//			SOL1_OFF();
		}
	}
	else
	{
		pelOc = 0;
	}



	if(m_hand1.pwmDuty == 100)
	{
		if(Check_ERROR((m_err.pelLowCur==1), IDX_PELTIER_LC, ERR_DEL_3))
		{
			if(!pelLc)
			{
				pelLc = 1;
//				Ready_OFF(EVENT_10);
//				PELTIER_PWR_OFF();
//				SOL1_OFF();
			}
		}
		else
		{
			pelLc = 0;
		}
	}


}

void Error_Check_HP()
{


	static uint8_t errFrqNum;
	static uint8_t errWattNum;
	uint16_t Frq;
	uint16_t watt;

	m_err.handTimeout++;
	if(Check_ERROR((m_err.handTimeout < COMU_MAX_CNT), IDX_HAND_COMU_ERR ,ERR_DEL_1)){m_hand1.temprature = 0;}
	if(Check_ERROR((m_err.preCoolStatus == 0), IDX_PRE_COOL_ERR ,ERR_DEL_1)){}

	if(Check_ERROR((TEMP_OUT_MIN <= m_hand1.temprature && m_hand1.temprature <TEMP_OUT_MAX),IDX_TEMP_OUT ,ERR_DEL_1))
	{
		Ready_OFF(EVENT_5);
		PELTIER_PWR_OFF();
	}
	else if(Check_ERROR((m_hand1.temprature > TEMP_MIN), IDX_TEMP_LIMIT_UNDER ,ERR_DEL_1)){}
	else if(Check_ERROR((m_hand1.temprature > TEMP_LOW_VALUE), IDX_TEMP_LOW ,ERR_DEL_1)){}

	if(m_eep.catridgeDetect == CATRIGE_CHK_OK && m_eep.catridgeStatus == SING_UP_CODE && m_rf.expStep != STEP2)
	{
		if (errFrqNum)
		{
			Frq = m_eep.rfFrqBuff[errFrqNum];
			if(Check_ERROR((CATRIDGE_FRQ_MIN <= Frq && Frq <CATRIDGE_FRQ_MAX), IDX_CATRIGE_FRQ_ERR ,ERR_DEL_1)==0) errFrqNum = 0;
		}
		else
		{
			for(int i = 1; i <= 7; i++)
			{
				Frq = m_eep.rfFrqBuff[i];
				if(Check_ERROR((CATRIDGE_FRQ_MIN <= Frq && Frq <CATRIDGE_FRQ_MAX), IDX_CATRIGE_FRQ_ERR ,ERR_DEL_1)){ errFrqNum = i; break;}
			}
		}


		if (errWattNum)
		{
			watt = m_eep.rfWattBuff[errWattNum];
			if(Check_ERROR((CATRIDGE_WATT_MIN <= watt && watt <CATRIDGE_WATT_MAX), IDX_CATRIGE_WATT_ERR ,ERR_DEL_1)==0) errWattNum = 0;
		}
		else
		{
			for(int i = 1; i <= 77; i++)
			{
				if((i==11)||(i==22)||(i==33)||(i==44)||(i==55)||(i==66)||(i==77))continue;
				watt = m_eep.rfWattBuff[i];
				if(Check_ERROR((CATRIDGE_WATT_MIN <= watt && watt <CATRIDGE_WATT_MAX), IDX_CATRIGE_WATT_ERR ,ERR_DEL_1)){ errWattNum = i; break;}
			}
		}

		if(Check_ERROR((CART_ID_MIN_H <= m_eep.catridgeIdHead && m_eep.catridgeIdHead <=CART_ID_MAX_H), IDX_CATRIGE_ID_ERR ,ERR_DEL_1)){}
		else if(Check_ERROR((CART_ID_MIN_T <= m_eep.catridgeIdTeal && m_eep.catridgeIdTeal <=CART_ID_MAX_T), IDX_CATRIGE_ID_ERR ,ERR_DEL_1)){}

		Check_Day_ERROR(m_eep.manufacYY, m_eep.manufacMM, m_eep.manufacDD, IDX_CATRIGE_MANU_ERR);
		Check_Day_ERROR(m_eep.issuedYY, m_eep.issuedMM, m_eep.issuedDD, IDX_CATRIGE_ISUE_ERR);

		m_eep.manufacDay = m_eep.manufacYY*10000 + m_eep.manufacMM*100 + m_eep.manufacDD;
		m_eep.issuedDay = m_eep.issuedYY*10000 + m_eep.issuedMM*100 + m_eep.issuedDD;


		Check_ERROR(Date_Over_Check(m_eep.manufacDay, m_io.day), IDX_CATRIGE_MANU_OVER_ERR ,ERR_DEL_1);
		Check_ERROR(Date_Over_Check(m_eep.issuedDay, m_io.day), IDX_CATRIGE_ISUE_OVER_ERR ,ERR_DEL_1);


		Check_ERROR((m_eep.remainingShotNum < CATRIDGE_REMAIN_MAX), IDX_CATRIGE_RESHOT_ERR ,ERR_DEL_1);

		if(Check_ERROR((m_eep.remainingShotNum > 0), IDX_CATRIGE_RESHOT_ZERO ,ERR_DEL_1)){}
		else if(Check_ERROR((m_eep.remainingShotNum > CATRIDGE_REMAIN_LOW_500), IDX_CATRIGE_RESHOT_LOW_500 ,ERR_DEL_1)){}
		else if(Check_ERROR((m_eep.remainingShotNum > CATRIDGE_REMAIN_LOW_1000), IDX_CATRIGE_RESHOT_LOW_1000 ,ERR_DEL_1)){}

		Check_ERROR((m_err.powerSpecs==0), IDX_POWER_SPECS, ERR_DEL_1);

	}

}

void Error_Check_RF()
{
#if 1

	m_err.rfTimeout++;
	Tx_RF_GenStatus_Check();
	if(Check_ERROR((m_err.rfTimeout< COMU_MAX_CNT), IDX_RF_COMU_ERR, ERR_DEL_1)){RF_Pulse_Signal_GPIO_Port_L();}//E02
	Check_ERROR((m_err.rfStatus == 1), IDX_RF_STATUS_ERR, ERR_DEL_5);//E14
#if 0
#endif

#endif

}
extern uint8_t sdExist;
void SD_Error_NUM_Save(uint32_t YYMMDD, uint32_t hhmm, uint8_t cmd)
{
	uint8_t logData[20];
	if(!sdExist)return;

	sprintf(logData,"[ERR_EVENT_%02u]\r\n",cmd);
	int len = strlen((char*)logData);
	SD_Write_Record("error_log.txt",YYMMDD, hhmm, logData, len);
}
void SD_Error_Status_Save(uint32_t YYMMDD, uint32_t hhmm)
{
	static uint8_t logData[200];
	if(!sdExist)return;

	int len = snprintf(logData, sizeof(logData), ">> Status:%u, tTemp:%d, Duty:%u, flow:%.1f, Chill:%u, Pump:%u, Ptr:%u, cTemp:%.1f, Sol:%u, Lv:%u, batt:%.1f, cOc:%u, pOc:%u, pLow:%u, rfS:%u, rfT:%u, rfN%u\r\n",
	m_rf.treatStatus,
	m_hand1.temprature,
	m_hand1.pwmDuty,
	m_io.flowSensorFrq,
	m_io.ChillerPwrEn,//f
	m_io.waterPumpPwrEn,
	m_io.ptrPwrOn,
	m_io.chillerTemp,//f
	m_io.sol1On,
	m_io.levelStatus,
	m_io.battery,
	m_err.chillerOcCur,
	m_err.pelOcCur,
	m_err.pelLowCur,
	m_err.rfStatus,
	m_err.rfStatusTemp,
	m_err.rfStatusErrNo
	);

	if (len < 0) return;
	if (len >= sizeof(logData)) len = sizeof(logData) - 1;   // 잘렸으면 있는 만큼만

	SD_Write_Record("status_log.txt",YYMMDD, hhmm, logData, len);

}

uint32_t tt1,tt2;
void SD_Test()
{
	if(!sdExist)return;
	static uint32_t timeStamp;

	if(HAL_GetTick()-timeStamp >= 1000)
	{

		timeStamp = HAL_GetTick();
		tt1 = timeStamp;
		SD_Error_NUM_Save(m_io.day,m_io.hhmm,"test");
		printf("%08lu\r\n",timeStamp);
		tt2= HAL_GetTick() -tt1;
	}

}

void Error_Check_Config()
{
	static uint32_t timeStamp;
	if(!m_rf.sysChkFlag) return;
//	if(m_eep.cartDataMoving) return;

	Check_Cart_Req_Config();
	if(HAL_GetTick()-timeStamp >= 1000)
	{
		Error_Check_Main();
		Error_Check_HP();
		Error_Check_RF();
		Error_Led_View();

		timeStamp = HAL_GetTick();
	}
}


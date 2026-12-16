//cmd.c

#include "cmd.h"
UART_T m_uart1;
UART_T m_uart2;
UART_T m_uart3;
UART_T m_uart4;
UART_T m_uart5;
DEBUG_CMD_T m_debug;



uint8_t Rx_data1[1];
uint8_t Rx_data2[1];
uint8_t Rx_data3[1];
uint8_t Rx_data4[1];
uint8_t Rx_data5[1];

void Uart_Init()
{
	HAL_UART_Receive_IT(&huart1, Rx_data1, 1);
	HAL_UART_Receive_IT(&huart2, Rx_data2, 1);
	HAL_UART_Receive_IT(&huart3, Rx_data3, 1);
	HAL_UART_Receive_IT(&huart4, Rx_data4, 1);
	HAL_UART_Receive_IT(&huart5, Rx_data5, 1);
}


#if 0
int putchar(int ch)
{
	while(HAL_OK != HAL_UART_Transmit_IT(&huart1, (uint8_t *)&ch, 1))
	{}
	return ch;

}

#else
int __io_putchar(int ch)
{
    while(HAL_OK != HAL_UART_Transmit(&huart1, (uint8_t *)&ch, 1,100))
	{}
	return ch;
}

#endif


void Rx_BuffClear(UART_T *uart)
{
	memset(uart->rxBuff,0,RX_BUFF_SIZE);
	uart->rxCnt = 0;
}
void Uart_Clear_Rx_Ring(UART_T* uart, uint8_t idx)
{
	uart->rxRingBuff[idx][IDX_RX_CMD] = 0;
	uart->rxRingBuff[idx][IDX_RX_DATA] = 0;
	uart->rxCmdChk &= ~(1<<idx);
}


void Debug_printf_str(const char *format, ...)
{
	char buffer[128]; // ��ȯ�� ���ڿ��� ���� �ӽ� ���� (ũ���?�ý��ۿ� �°� ����)
	va_list args; // ���� ���� �����?������ ����

	// 1. ���� ���� ó�� ���� (format ������ ���ڵ��� args�� ����)
	va_start(args, format);

	// 2. ���� ���ڵ��� �����?���Ŀ� �°� ���ڿ��� �����?buffer�� ����
	// vsnprintf�� ���� ũ��(sizeof)�� ���� �ʰ� �����־� ������!
	vsnprintf(buffer, sizeof(buffer), format, args);

	// 3. ���� ���� ó�� ����
	va_end(args);

	// 4. �ϼ��� �ؽ�Ʈ(buffer)�� ���� UART�� ���� (�� �κ��� DMA�� ���ͷ�Ʈ �Լ��� ����)
	// ��: HAL_UART_Transmit_DMA(&huart1, (uint8_t*)buffer, strlen(buffer));
	HAL_UART_Transmit(&huart1, (uint8_t*)buffer, strlen(buffer), 100);
}


void Debug_Printf(char* str, uint8_t cr)
{
#ifdef DEBUG_PRINT

	printf("%s",str);
	if(cr)printf("\r\n");
#endif

}
void Debug_Printf_Value(char* str, int data, uint8_t cr)
{
#ifdef DEBUG_PRINT
	printf("%s",str);
	printf("%d",data);
	if(cr)printf("\r\n");
#endif

}
void Debug_Event(uint8_t event)
{
	Debug_Printf_Value("EVENT", event, 1);

}

void Debug_HAND_Printf(uint8_t rxtx, uint8_t cmd, int data)
{
	if((cmd == CMD_TEMPERATURE) ||(cmd == CMD_PWM_DUTY))return;
	if(rxtx != DEBUG_RX && rxtx != DEBUG_TX) return;
	char rxtxStr[2][3] = {"Rx","Tx"};

	printf("[%s_HAND] [%u,%d]\r\n",rxtxStr[rxtx], cmd, data);

}

void Debug_LCD_Printf(uint8_t rxtx, uint8_t cmd, int data)
{
	if(rxtx != DEBUG_RX && rxtx != DEBUG_TX) return;
	char rxtxStr[2][3] = {"Rx","Tx"};

	printf("[%s_LCD] [%u,%d]\r\n",rxtxStr[rxtx], cmd, data);
}


void Debug_Rx_RF_Printf(uint8_t* buff, uint8_t cnt)
{
#if 1
	printf("[RX_RF] ");
	for(int i =0 ;i < cnt;i++)
	{
		printf("%02X ", buff[i]);
	}
	printf("\r\n");

	//printf("%02X %02X %02X %02X %02X %02X %02X\r\n",buff[0], buff[1], buff[2], buff[3], buff[4], buff[5], buff[6] );
#endif

}
void Debug_Tx_RF_Printf(uint8_t* buff,uint8_t len)
{
#if 1
	printf("[TX_RF] ");
	for(int i =0 ;i < len;i++)
	{
		printf("%02X ",buff[i]);

	}
	printf("\r\n");
#endif

}

void Debug_Tx_RF_Watt_Printf(uint8_t ch, uint16_t watt)
{
#if 1
	printf("[TX_RF] ");
	printf("Ch[%u] Watt[%u] \r\n",ch, watt);

#endif

}
void Debug_Tx_RF_Frq_Printf(uint8_t ch, uint16_t frq)
{
#if 1
	printf("[TX_RF] ");
	printf("Ch[%u] Frq[%u] \r\n",ch, frq);
#endif

}


void Debug_Tx_RF_All_Watt_Printf()
{
#if 1
	printf("[TX_RF] ");
	printf("> %u Watt \r\n", m_rf.watt);
	for(int i =0 ;i < 7;i++)
	{
		printf("[%d] %u\r\n", i, (unsigned int)m_rf.rfwattBuff[i]);

	}
	printf("\r\n");
#endif

}
void Debug_Tx_RF_All_Zero_Watt_Printf()
{
#if 1
	printf("[TX_RF] ");
	printf(">Watt Zero Da\r\n");
	for(int i =0 ;i < 7;i++)
	{
		printf("[%d] 0\r\n", i);
	}
	printf("\r\n");
#endif

}

void Debug_Tx_RF_All_Frq_Printf()
{
#if 1
	printf("[TX_RF] ");
	printf(">Frq\r\n");
	for(int i =0 ;i < 7;i++)
	{
		printf("[%d] %u \r\n", i, (unsigned int)m_rf.rfFrqBuff[i]);

	}
	printf("\r\n");
#endif

}
void Debug_Tx_RF_MaxOntime_Printf()
{
#if 1
	printf("[TX_RF] ");
	printf(">MaxOntime = %u\r\n", MAX_ONTIME);
#endif
}

void Debug_Tx_FeedBack_Check_Printf()
{
#if 1
	printf("[TX_RF] ");
	printf("FeedBack_Check\r\n");
#endif
}

uint8_t kp,ki,kd;
void Debug_TempAll_View()
{
	static uint32_t timeStamp;
	if(m_debug.statusView)
	{
		if(HAL_GetTick()-timeStamp >= 1000)
		{
			timeStamp = HAL_GetTick();

			printf(">>\t%u\t%d\t%u\t%.1f\t%u\t%u\t%u\t%.1f\t%u\t%u\t%06u\t%06u\t%.1f\t%u\t%u\t%u\r\n",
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
			m_io.day,
			m_io.hhmmss,
			m_io.battery,
			m_err.chillerOcCur,
			m_err.pelOcCur,
			m_err.pelLowCur
			);
		}



	}
}
void Tx_LCD_Msg(uint8_t add, int data)
{
	while(HAL_GetTick() -m_rf.lastLcdTxTime<10);

	Debug_LCD_Printf(DEBUG_TX, add, data);

	char str[20]={0,};
	sprintf(str,"[%d,%d]\r\n",add, data);
	HAL_UART_Transmit(&huart5, (uint8_t *)str, strlen(str), 100);

	m_rf.lastLcdTxTime = HAL_GetTick();

}


void Tx_Hand1_Msg(uint8_t add, int data)
{
	char str[20];
	while(HAL_GetTick() -m_hand1.lastHPTxTime<10);

	sprintf(str,"[%d,%d]\r\n",add, data);

	Debug_HAND_Printf(DEBUG_TX, add, data);
	HAL_UART_Transmit(&huart2,(uint8_t *)str, strlen(str),100);
	m_hand1.lastHPTxTime = HAL_GetTick();
}


void Tx_RF_Msg(uint8_t* buff, uint8_t len)
{
	while(HAL_GetTick() -m_rf.lastRfGenTxTime<50);
	Debug_Tx_RF_Printf(buff, len);
	HAL_UART_Transmit(&huart4,buff, len,100);
	m_rf.lastRfGenTxTime = HAL_GetTick();
	m_rf.lastTimeStamp = HAL_GetTick();

}


void AutoCal_Tx_IP_Msg()
{
	char buff[5] = "IP\r\n";
	HAL_UART_Transmit(&huart3,(uint8_t *)buff, 4,100);
#ifdef DEBUG_PRINT

#endif

}

void AutoCal_Tx_Z_Msg()
{
	char buff[5] = "Z\r\n";
	HAL_UART_Transmit(&huart3,(uint8_t *)buff, 3,100);
	Debug_Printf("Z",1);
#ifdef DEBUG_PRINT

#endif

}
void Ready_ON()
{
	m_rf.readyFlag = READY_ON;
	Debug_Printf("READY_ON",1);
}

void Ready_OFF(uint8_t event)
{
	m_rf.treatStatus = STATUS_STNBY;
	m_rf.preStatus = STATUS_STNBY;
	RF_Pulse_Signal_GPIO_Port_L();
	RF_PWM_Force_Stop();
	Tx_LCD_Msg(CMD_LCD_STATUS, STATUS_STNBY);
	Tx_Hand1_Msg(CMD_LCD_STATUS, STATUS_STNBY);
	m_rf.readyFlag = READY_OFF;
	Body_Led_Ctrl(BODY_LED_STANDBY);
	Debug_Printf("READY_OFF",1);
	Debug_Event(event);

}

uint8_t Ready_Enter_Chk()
{
	uint8_t bool1 = (m_eep.catridgeDetect == CATRIGE_CHK_OK);
	uint8_t bool2 = (m_io.HP1_Insert == HP_INSERT);
	uint8_t bool3 = (m_eep.catridgeStatus == SING_UP_CODE);
	uint8_t bool4 = 1;
	uint8_t bool5 = 0;

	if(m_err.errSkip)
	{
		Debug_printf_str("Ready ERROR Skip\r\n");
		return 1;
	}
	for(int i =0 ;i < 50;i++)
	{
		if(i==IDX_CATRIGE_RESHOT_LOW_1000)continue;
		if(i==IDX_CATRIGE_RESHOT_LOW_500)continue;
		if(i==IDX_CATRIGE_RESHOT_ERR)continue;
		if(i==IDX_PRE_COOL_ERR)continue;
		if(i==IDX_FLOW_LIMIT_UNDER)continue;
		if(i==IDX_FLOW_LIMIT_STOP)continue;

		if(m_err.errDataBuff[i])
		{
			Debug_printf_str("Ready Err errCode [%u]\r\n", i);
			Tx_LCD_Msg(CMD_ERR, m_err.errDataBuff[i]);
			HAL_Delay(1000);
			bool4 = 0;
		}

	}
	if(!bool1) Tx_LCD_Msg(CMD_CATRIDGE_EVENT, m_eep.catridgeDetect);


	if(bool1 && bool2 && bool3 && bool4)
	{
		return 1;
	}

	if(!bool1) Debug_printf_str("Ready Err catridgeDetect\r\n");
	if(!bool2) Debug_printf_str("Ready Err HP1_Insert\r\n");
	if(!bool3) Debug_printf_str("Ready Err catridgeStatus\r\n");

	return 0;
}

void PreCooling_ON()
{
	m_rf.preCooltime = HAL_GetTick();
	m_rf.treatStatus = STATUS_PRECOOLING;
	m_rf.preStatus = STATUS_PRECOOLING;

	PELTIER_PWR_ON();
	Tx_LCD_Msg(CMD_LCD_STATUS, STATUS_PRECOOLING);
	if(m_io.sol1OnStatus) SOL1_ON();
	Debug_Printf("PreCooling_ON",1);

}

void Peltier_Ctrl_Start()
{
	if(m_io.waterPumpPwrEn && m_io.ChillerPwrEn && m_io.sol1OnStatus)
	{
		PELTIER_PWR_ON();
		SOL1_ON();
		Debug_Printf("PreCooling_Start",1);
	}

}
void Peltier_Ctrl_Stop()
{
	PELTIER_PWR_OFF();
	SOL1_OFF();
	Debug_Printf("PreCooling_Stop",1);
}


void CMD_Is_All_Live(uint8_t who)
{
	switch (who)
	{
		case LIVE_HP:
			m_hand1.liveChkCnt = 0;
			m_hand1.liveOk = 0;
			for(int i =0 ;i < 3;i++)
			{
				Tx_Hand1_Msg(CMD_DO_ALL_LIVE, 0);
				HAL_Delay(50);
				UartRx2DataProcess();
			}
			if(m_hand1.liveChkCnt >= 2)
			{
				m_hand1.liveOk = 1;
				Tx_LCD_Msg(CMD_DO_ALL_LIVE, LIVE_HP);
				Peltier_Ctrl_Start();
			}
			else
			{
				m_hand1.liveOk = 0;
				Tx_LCD_Msg(CMD_DO_ALL_LIVE, LIVE_HP_DETH);
			}

		break;

		case LIVE_RF:
			m_rf.liveChkCnt = 0;
			m_rf.liveOk = 0;
			for(int i =0 ;i < 10;i++)
			{
				Tx_RF_Version_Check();
				HAL_Delay(100);
				if(m_rf.liveChkCnt)break;
				else HAL_Delay(100);
			}
			if(m_rf.liveChkCnt)
			{
				m_rf.liveOk = 1;
				Tx_LCD_Msg(CMD_DO_ALL_LIVE, LIVE_RF);
			}
			else
			{
				m_rf.liveOk = 0;
				Tx_LCD_Msg(CMD_DO_ALL_LIVE, LIVE_RF_DETH);
			}
		break;
	}





}


void HP_Cmd_Recall(uint8_t cmd, uint32_t data, uint8_t status)
{
	if (status)
	{
		if(data == 0)
		{
			Debug_Printf_Value("NoZero", cmd, 1);
			Tx_Hand1_Msg(cmd, REQ_DATA);
			m_eep.catridgeRxErrCnt++;
		}
	}
	else
	{
		if(data)
		{
			Debug_Printf_Value("Zero", cmd, 1);
			Tx_Hand1_Msg(cmd, REQ_DATA);
			m_eep.catridgeRxErrCnt++;
		}
	}
}
void Data_Req_Set(uint8_t cmd, uint16_t rxData, uint16_t* data)
{
	if (rxData== REQ_DATA)
	{
		Tx_LCD_Msg(cmd, *data);

	}
	else
	{
		*data = rxData;
		Tx_LCD_Msg(cmd, rxData);
		Tx_Hand1_Msg(cmd, rxData);
	}

}

void HP_Reset(uint8_t color)
{
	Tx_Hand1_Msg(CMD_DEBUG_HP_RESET, color);
	HAL_Delay(100);
	HP1_RST_CONTROL_H();
	HAL_Delay(100);
	HP1_RST_CONTROL_L();

}
void HP_Reset_Config()
{
	static uint32_t timeStamp;

	if(HAL_GetTick()-timeStamp >= 1500)
	{

		timeStamp = HAL_GetTick();
		HP_Reset(YELLOW_COLOR);
	}

}



uint8_t Check_Cart_Req(uint8_t cmd, uint16_t nowValue, uint16_t min, uint16_t max)
{
	if((nowValue < min) || (nowValue > max))
	{
		Tx_Hand1_Msg(cmd, REQ_DATA);
		return 1;
	}
	return 0;
}

void Check_Cart_Req_Config()
{
	uint8_t txCnt = 0;
	static uint8_t txOver = 0;

	static uint32_t timeStamp;

	if(!m_eep.catridgeChk)return;

	if(((m_eep.catridgeDetect != CATRIGE_CHK_OK) && (m_eep.catridgeDetect != CATRIGE_CHK_NEW)) ||
	(m_eep.catridgeStatus != SING_UP_CODE) ||
	(m_err.handTimeout >=COMU_MAX_CNT))
	{
		txOver = 0;
		m_eep.catridgeChk = 0;
		return;
	}


	if(HAL_GetTick()-timeStamp >= 500)
	{

		timeStamp = HAL_GetTick();

		    if(Check_Cart_Req(CMD_CART_ID_HEAD, m_eep.catridgeIdHead, CART_ID_MIN_H, CART_ID_MAX_H) ){txCnt++; }
		else if(Check_Cart_Req(CMD_CART_ID_TEAL, m_eep.catridgeIdTeal, CART_ID_MIN_T, CART_ID_MAX_T) ){txCnt++; }
		else if(Check_Cart_Req(CMD_MANUFAC_YY, m_eep.manufacYY, YY_MIN, YY_MAX) ){txCnt++; }
		else if(Check_Cart_Req(CMD_MANUFAC_MM, m_eep.manufacMM, MM_MIN, MM_MAX) ){txCnt++; }
		else if(Check_Cart_Req(CMD_MANUFAC_DD, m_eep.manufacDD, DD_MIN, DD_MAX) ){txCnt++; }
		else if(Check_Cart_Req(CMD_ISSUED_YY, m_eep.issuedYY, YY_MIN, YY_MAX)){txCnt++; }
		else if(Check_Cart_Req(CMD_ISSUED_MM, m_eep.issuedMM, MM_MIN, MM_MAX)){txCnt++; }
		else if(Check_Cart_Req(CMD_ISSUED_DD, m_eep.issuedDD, DD_MIN, DD_MAX)){txCnt++; }
		else if(Check_Cart_Req(CMD_REMIND_SHOT, m_eep.remainingShotNum, 1, CATRIDGE_REMAIN_MAX)){txCnt++; }
		else if(Check_Cart_Req(CMD_POWER_SPECS, m_eep.powerSpecs, POWER_AC_KOREA, POWER_AC_OTHER)){txCnt++; }
		else if(Check_Cart_Req(CMD_CATRIDGE_STATUS, m_eep.catridgeStatus, NONE_SING_UP_CODE, SING_UP_CODE)){txCnt++; }
		else
		{
			for(int i =1 ;i <= 7;i++)
			{
				if(Check_Cart_Req(CMD_TRANDU_FRQ_BASE + i,m_eep.rfFrqBuff[i], CATRIDGE_FRQ_MIN, CATRIDGE_FRQ_MAX)){txCnt++; break; }
			}

			if(!txCnt)
			{
				for(int i =1 ;i <= 77;i++)
				{
					if(Check_Cart_Req(CMD_TRANDU_WATT_BASE + i,m_eep.rfWattBuff[i], CATRIDGE_WATT_MIN, CATRIDGE_WATT_MAX)){txCnt++; break; }
				}
			}
		}
		if(txCnt==0)
		{
			Debug_Printf("CartAll Chk Complite",1);
			m_eep.catridgeChk = 0;
		}
		//�µ� �������� 0�ϼ����־ ������ �ȵǼ� ���⼭ ������


		txOver++;
		if(txOver >= 10)
		{
			txOver = 0;
			Debug_Printf("[ERR]CartAll Chk 10 Over",1);
			m_eep.catridgeChk = 0;
		}
	}



}

void Cartridge_SerialNo_Printf()
{
	uint8_t yy,mm,td;
	uint16_t num;
	yy = m_eep.catridgeIdHead/100;
	mm = m_eep.catridgeIdHead%100;
	td = m_eep.catridgeIdTeal/10000;
	num = m_eep.catridgeIdTeal%10000;
	Debug_printf_str("Cartridge No : %02u%c-%c-%04u\r\n",yy, ('A'+mm), ('A'+td), num);
}

uint8_t dRed = 255;
uint8_t dGreen = 70;
uint8_t dBlue = 140;
void Debug_Rx_Parssing(uint8_t add, int data)
{
	uint32_t timeS;
	uint8_t wattidx;
	if(add==0)return;
	switch (add)
	{
		case CMD_TEST_DEBUG:
			Tx_RF_FRQ_ALL_Module();
			TX_RF_Max_Ontime_Set();
			for (int i = 0; i < 7; i++)
			{
				wattidx = data + (i * 11);
				Tx_RF_Watt_Module(RF_WATT_CH0, m_eep.rfWattBuff[wattidx]);
				HAL_Delay(50);
			}

			wattidx = (data-1)*11+data;
		break;

		case CMD_TEST_PULSE:
			m_rf.PulseOption++;
			if(m_rf.PulseOption == 5) m_rf.PulseOption = 1;
			Tx_LCD_Msg(CMD_TEST_PULSE, m_rf.PulseOption);
		break;

		case CMD_TEST_FORCE_PAGE_CHANGE:
			LCD_Init();
			Tx_LCD_Msg(CMD_TEST_FORCE_PAGE_CHANGE, data);
		break;

		case CMD_DEBUG_RF_ALL_SETTING:
			Tx_RF_FRQ_ALL_Module();
			Tx_RF_Watt_Zero_ALL_Module();
			TX_RF_Max_Ontime_Set();
		break;

		case CMD_DEBUG_RF_WATT_MEATER_Z:
			AutoCal_Tx_Z_Msg();
		break;

		case CMD_DEBUG_RF_SINGLE_EXP:
			uint8_t tdu = data/1000;
			uint16_t da = data%1000;
			Tx_RF_Watt_Zero_ALL_Module();
			Tx_RF_Watt_Module(tdu, da);
			RF_eg_Exp_On(3000);
		break;
		case CMD_TEMP_DUTY_ON:
			Tx_Hand1_Msg(CMD_TEMP_DUTY_ON, data);
		break;

		case CMD_DEBUG_RF_WATT_MEATER_IP:
			AutoCal_Tx_IP_Msg();
		break;

		case CMD_AUTO_CAL_START:
			m_rf.autoCalFlag = data;
			if(data)
			{
				switch (data)
				{
					case AUTOCAL_DA:
						Debug_Printf("Autocal main",1);
						m_rf.wattDa = 30;
						memset(m_rf.autoCalFrqFlag, 1, sizeof(m_rf.autoCalFrqFlag));
					break;

					case AUTOCAL_100MS:
						Debug_Printf("Autocal 100ms",1);
						m_rf.wattDa = 350;
					break;

					case AUTOCAL_1WATT:
						Debug_Printf("Autocal 1watt",1);
						m_rf.wattDa = 280;
					break;

					case AUTOCAL_FRQ:
						Debug_Printf("Autocal Frq",1);
						m_rf.wattDa = 100;
						m_rf.frqQ = AUTO_FRQ_MIN;
						memset(m_rf.autoCalFrqFlag, 0, sizeof(m_rf.autoCalFrqFlag));
					break;

					case AUTOCAL_TEST:
						Debug_Printf("Autocal Test",1);
						m_rf.wattDa = 0;
					break;

					case AUTOCAL_SIMPLE_1WATT:
						Debug_Printf("Autocal Simple 1watt",1);
						m_rf.trandu = 0;
						m_rf.wattDa = 350;
					break;

					case AUTOCAL_REAL_OUTPUT:
						m_rf.trandu = 0;
					break;

				}
				TX_RF_Max_Ontime_Set();
				Tx_RF_FRQ_ALL_Module();
				Tx_RF_Watt_Zero_ALL_Module();
				Debug_Printf("Autocal Start",1);
			}
			else Debug_Printf("Autocal End",1);

		break;

		case CMD_DO_ALL_LIVE:
			CMD_Is_All_Live(data);
		break;



		case CMD_DEBUG_PUMP:
			if(data) Pump_Pwr_ON();
			else Pump_Pwr_OFF();
		break;

		case CMD_DEBUG_CHILLER:
			if(data) Ciller_Pwr_ON();
			else Ciller_Pwr_OFF();
		break;

		case CMD_DEBUG_CHLLER_TEST:
			if (data)
			{
				AC_RLY_H();
				Debug_Printf("AC_RLY_H",1);
			}
			else
			{
				AC_RLY_L();
				Debug_Printf("AC_RLY_L",1);
			}

		break;


		case CMD_DEBUG_PELTIER:
			Tx_Hand1_Msg(CMD_HP1_ADD, data);
		break;


		case CMD_DEBUG_FEEDBACK:
			m_rf.energy =20;
			m_rf.pulseDuration = 70;
			Tx_RF_FRQ_ALL_Module();
			RF_Watt_All_Calculate();
			Tx_RF_Watt_ALL_Module();
			TX_RF_Max_Ontime_Set();
			HAL_Delay(500);

			m_rf.FBtestCnt = 0;
			memset(m_rf.FBtestBuff, 0, sizeof(m_rf.FBtestBuff));
			RF_eg_Exp_On(2000);
			HAL_Delay(500);
			timeS = HAL_GetTick();
			for(int i =0 ;i < 5;i++)
			{
				Tx_RF_FeedBack_Check(FB_MODE_TEST);
			}
			for(int i =0 ;i < 2;i++)
			{
				Debug_printf_str("<%d> : ",i);
				for(int j =0 ;j < 5;j++)
				{
					Debug_printf_str("%u /", m_rf.FBtestBuff[j][i]);
				}
				Debug_printf_str("\r\n");
			}
			Debug_printf_str("T:%u\r\n",(HAL_GetTick()-timeS));

		break;


		case CMD_IS_CATRIDGE:
			Tx_Hand1_Msg(CMD_IS_CATRIDGE, 0);
			Debug_Printf("CMD_IS_CATRIDGE",1);
		break;

		case CMD_DEBUG_BODY_LED_TEST:
			Body_Led_Ctrl(data);
		break;

		case CMD_NTC_NUM_0:
			Tx_Hand1_Msg(CMD_NTC_NUM_0, data);
		break;
		case CMD_NTC_NUM_1:
			Tx_Hand1_Msg(CMD_NTC_NUM_1, data);
		break;
		case CMD_NTC_NUM_2:
			Tx_Hand1_Msg(CMD_NTC_NUM_2, data);
		break;
		case CMD_NTC_NUM_3:
			Tx_Hand1_Msg(CMD_NTC_NUM_3, data);
		break;

		case CMD_TEMP_OFFSET:
			Tx_Hand1_Msg(CMD_TEMP_OFFSET, data);
		break;

		case CMD_DEBUG_ERR:
			Tx_LCD_Msg(CMD_ERR, data);
		break;
		case CMD_DEBUG_ERR_CRL:
			if (data)
			{
				m_err.errSkip = 1;
				Debug_printf_str("ERROR Skip");
			}
			else
			{
				m_err.errSkip = 0;
				Debug_printf_str("ERROR Check");
			}

		break;


		case CMD_DEBUG_MAIN_RESET:
			NVIC_SystemReset();
		break;

		case CMD_DEBUG_HP_RESET:
			HP_Reset(data);
		break;

		case CMD_DEBUG_HP_RF_ALL_SAND:
			Rf_TD_BHB004_Table_260212();

			for(int i =1 ;i <= 7;i++)
			{
				Tx_Hand1_Msg(CMD_TRANDU_FRQ_BASE+i, m_eep.rfFrqBuff[i]);
			}

			for(int i =1 ;i <= 77;i++)
			{
				Tx_Hand1_Msg(CMD_TRANDU_WATT_BASE+i, m_eep.rfWattBuff[i]);
			}

		break;


		case CMD_DEBUG_AUTOCAL_TD_NO:
			m_rf.trandu = data;
			Debug_Printf_Value("trandu = ", data,1);
		break;

		case CMD_DEBUG_AUTOCAL_DA:
			m_rf.wattDa = data;
			Debug_Printf_Value("wattDa = ", data,1);
		break;

		case CMD_DEBUG_NO_VIEW:


			m_debug.statusView = data;
			Cartridge_SerialNo_Printf();


			Debug_printf_str(">>\tStatus\t");
			Debug_printf_str("tTemp\t");
			Debug_printf_str("Duty\t");
			Debug_printf_str("flow\t");
			Debug_printf_str("Chill\t");
			Debug_printf_str("Pump\t");
			Debug_printf_str("Ptr\t");
			Debug_printf_str("cTemp\t");
			Debug_printf_str("Sol\t");
			Debug_printf_str("Lv\t");
			Debug_printf_str("day\t");
			Debug_printf_str("time\t");
			Debug_printf_str("batt\t");
			Debug_printf_str("cOc\t");
			Debug_printf_str("pOc\t");
			Debug_printf_str("pLow\r\n");


		break;

		case CMD_DEBUG_CART_AGING:
			Tx_Hand1_Msg(CMD_DEBUG_CART_AGING, data);
		break;

		case CMD_DEBUG_COOL_TIMEOUT:
		if (data)
		{
			m_rf.preCooltimeOut = PRECOOL_TIMEOUT;
		}
		else
		{
			m_rf.preCooltimeOut = PRECOOL_FAST_TIMEOUT;
		}

		break;


		case CMD_DEBUG_VIBE:
			Tx_Hand1_Msg(CMD_DEBUG_VIBE, data);
		break;

		case CMD_DEBUG_FRQ_CH0:
			m_rf.rfFrqBuff[RF_FRQ_CH0] = data;
			Tx_RF_FRQ_Module(RF_FRQ_CH0, data);
		break;

		case CMD_DEBUG_FRQ_CH1:
			m_rf.rfFrqBuff[RF_FRQ_CH1] = data;
			Tx_RF_FRQ_Module(RF_FRQ_CH1, data);
		break;

		case CMD_DEBUG_FRQ_CH2:
			m_rf.rfFrqBuff[RF_FRQ_CH2] = data;
			Tx_RF_FRQ_Module(RF_FRQ_CH2, data);
		break;

		case CMD_DEBUG_FRQ_CH3:
			m_rf.rfFrqBuff[RF_FRQ_CH3] = data;
			Tx_RF_FRQ_Module(RF_FRQ_CH3, data);
		break;

		case CMD_DEBUG_FRQ_CH4:
			m_rf.rfFrqBuff[RF_FRQ_CH4] = data;
			Tx_RF_FRQ_Module(RF_FRQ_CH4, data);
		break;

		case CMD_DEBUG_FRQ_CH5:
			m_rf.rfFrqBuff[RF_FRQ_CH5] = data;
			Tx_RF_FRQ_Module(RF_FRQ_CH5, data);
		break;

		case CMD_DEBUG_FRQ_CH6:
			m_rf.rfFrqBuff[RF_FRQ_CH6] = data;
			Tx_RF_FRQ_Module(RF_FRQ_CH6, data);
		break;
		case CMD_DEBUG_SOL_TEST:
			if (data)
			{
				SOL1_ON();
			}
			else
			{
				SOL1_OFF();
			}

		break;

		case CMD_DEBUG_PID_P:
			kp = data;
			Tx_Hand1_Msg(CMD_DEBUG_PID_P, data);
		break;

		case CMD_DEBUG_PID_I:
			ki = data;
			Tx_Hand1_Msg(CMD_DEBUG_PID_I, data);
		break;

		case CMD_DEBUG_PID_D:
			kd = data;
			Tx_Hand1_Msg(CMD_DEBUG_PID_D, data);
		break;

		case CMD_AGING_BUTTON:
			if(data<=30)
			{
				Tx_LCD_Msg(CMD_AGING_BUTTON, data);
				Debug_Printf_Value("Aging Button",data,1);
			}
			else
			{
				m_rf.agingUpDn = data%100;
				m_rf.agingCnt = data/100;
			}

		break;

		case CMD_DEBUG_AUTO_EXP:
			testExpFlag  = 1;
			Debug_Printf("Auto Exp",1);
		break;

		case CMD_COLOR_RED:
			if (data)
			{
				if(dRed<255)dRed += 5;
			}
			else
			{
				if(dRed>0)dRed -= 5;
			}
			Debug_Printf_Value("Red",dRed,1);
			Debug_Printf_Value("Green",dGreen,1);
			Debug_Printf_Value("Blue",dBlue,1);
			Tx_Hand1_Msg(CMD_COLOR_RED, data);
		break;

		case CMD_COLOR_GREEN:
			if (data)
			{
				if(dGreen<255)dGreen += 5;
			}
			else
			{
				if(dGreen>0)dGreen -= 5;
			}
			Debug_Printf_Value("Red",dRed,1);
			Debug_Printf_Value("Green",dGreen,1);
			Debug_Printf_Value("Blue",dBlue,1);
			Tx_Hand1_Msg(CMD_COLOR_GREEN, data);
		break;

		case CMD_COLOR_BLUE:
			if (data)
			{
				if(dBlue<255)dBlue += 5;
			}
			else
			{
				if(dBlue>0)dBlue -= 5;
			}
			Debug_Printf_Value("Red",dRed,1);
			Debug_Printf_Value("Green",dGreen,1);
			Debug_Printf_Value("Blue",dBlue,1);
			Tx_Hand1_Msg(CMD_COLOR_BLUE, data);
		break;

		case CMD_SDCARD_READ:
			SD_Read_All_Binary("ERROR_LOG/error_log.txt");
		break;

		case CMD_GET_ALL_CART:
			Tx_Hand1_Msg(CMD_GET_ALL_CART, 1);
			m_eep.cartDataMoving = 1;
		break;

		case CMD_CART_ID_HEAD:
			Tx_LCD_Msg(CMD_CART_ID_HEAD, data);
		break;

		case CMD_CART_ID_TEAL:
			Tx_LCD_Msg(CMD_CART_ID_TEAL, data);
		break;


		case CMD_HP_FW_DOWN:
			BoardB_Firmware_Update();
		break;

		case CMD_REAL_TD_TEMP:
			Tx_Hand1_Msg(CMD_REAL_TD_TEMP, data);
			m_hand1.tempView = 2;
		break;


	}


}



void LCD_Rx_Parssing(uint8_t add, int data)
{

	if(add==0)return;
	Debug_LCD_Printf(DEBUG_RX, add, data);
	m_rf.noTouchStayCnt = 0;

	if(m_rf.treatStatus == STATUS_TRET ||m_rf.treatStatus == STATUS_PRECOOLING)
	{
		if((add != CMD_LCD_STATUS) && (add != CMD_DEVICE_STATUS) && (add != CMD_REAL_TD_TEMP))
		{
			if(m_rf.preStatus == STATUS_TRET)
			m_rf.stbyTimeStamp = HAL_GetTick();
			Ready_OFF(EVENT_1);
		}
	}
	switch (add)
	{
		case CMD_ENERGY:
			if(data == BUTTON_UP)
			{
				if(m_rf.energy<MAX_ENERGY)
				{
					float wattF = ((float)(m_rf.energy+1) /(float)m_rf.pulseDuration);
					uint8_t wattRange = (wattF <= 1.0);
					if(wattRange)
					{
						m_rf.energy += 2;
					}
				}
			}
			else if(data == BUTTON_DN)
			{
				if(m_rf.energy>MIN_ENERGY)
				{
					float wattF = ((float)(m_rf.energy-1) /(float)m_rf.pulseDuration);
					uint8_t wattRange = (0.1 <= wattF);
					if(wattRange)
					{
						m_rf.energy -= 2;
					}
				}
			}
			Tx_LCD_Msg(CMD_ENERGY, m_rf.energy);
		break;

		case CMD_PULSE_DURATION:
			if(data == BUTTON_UP)
			{
				if(m_rf.pulseDuration<MAX_PULSE_DURATION)
				{
					float wattF = ((float)(m_rf.energy) /(float)(m_rf.pulseDuration+5));
					uint8_t wattRange = (0.1 <= wattF);
					if(wattRange)
					{
						m_rf.pulseDuration += 5;
					}
				}
			}
			else if(data == BUTTON_DN)
			{
				if(m_rf.pulseDuration>MIN_PULSE_DURATION)
				{
					float wattF = ((float)(m_rf.energy) /(float)(m_rf.pulseDuration-5));
					uint8_t wattRange = (wattF <= 1.0);
					if(wattRange)
					{
						m_rf.pulseDuration -= 5;
					}
				}
			}
			Tx_LCD_Msg(CMD_PULSE_DURATION, m_rf.pulseDuration);
		break;

		case CMD_POST_COOLING:

			if(data == BUTTON_UP&& m_rf.postCooling<MAX_POST_COOLING)
				m_rf.postCooling += 5;
			else if(data == BUTTON_DN&& m_rf.postCooling>MIN_POST_COOLING)
				m_rf.postCooling -= 5;
			Tx_LCD_Msg(CMD_POST_COOLING, m_rf.postCooling);
		break;

		case CMD_INTERVAL:
			if(m_rf.PulseOption == 1)
			{
				m_rf.interval = 0;
			}
			else
			{
				if(data == BUTTON_UP) //0, 0.5, 1.0, 2.0, 3.0
				{
					switch (m_rf.interval)
					{
						case 0:	  m_rf.interval = 5;	break;
						case 5:	  m_rf.interval = 10;	break;
						case 10:  m_rf.interval = 20;	break;
						case 20:  m_rf.interval = 30;	break;
						case 30:  m_rf.interval = 5;	break;
					}
				}
				else if(data == BUTTON_DN&& m_rf.interval > MIN_INTERVAL) //0, 0.5, 1.0, 2.0, 3.0
				{
					switch (m_rf.interval)
					{
						case 5:	  m_rf.interval = 30;	break;
						case 10:  m_rf.interval = 5;	break;
						case 20:  m_rf.interval = 10;	break;
						case 30:  m_rf.interval = 20;	break;
					}
				}
			}

			Tx_LCD_Msg(CMD_INTERVAL, m_rf.interval);
		break;

		case CMD_CURRENT_SHOT:
			if(data==0)
			{
				m_rf.currentShot = 0;
				Tx_LCD_Msg(CMD_CURRENT_SHOT, m_rf.currentShot);
			}
		break;

		case CMD_TOTAL_JOULE:
			if(data==0)
			{
				m_rf.totaEnergy = 0;
				Tx_LCD_Msg(CMD_TOTAL_JOULE, m_rf.totaEnergy);
			}
		break;

		case CMD_REMIND_SHOT:
			Data_Req_Set(CMD_REMIND_SHOT, data, &m_eep.remainingShotNum);
		break;

		case CMD_REAL_TD_TEMP:
			Tx_Hand1_Msg(CMD_REAL_TD_TEMP, data);
			m_hand1.tempView = 1;
		break;


		case CMD_POWER_SPECS:
			Data_Req_Set(CMD_POWER_SPECS, data, &m_eep.powerSpecs);
		break;


		case CMD_CATRIDGE_STATUS:
			if (data== REQ_DATA)
			{
				Tx_LCD_Msg(CMD_CATRIDGE_STATUS, m_eep.catridgeStatus);

			}

			//�־����?
		break;

		case CMD_WATT_CH0:
			m_rf.rfwattBuff[RF_WATT_CH0] = data;
			Tx_RF_Watt_Module(RF_WATT_CH0, data);
		break;

		case CMD_WATT_CH1:
			m_rf.rfwattBuff[RF_WATT_CH1] = data;
			Tx_RF_Watt_Module(RF_WATT_CH1, data);
		break;

		case CMD_WATT_CH2:
			m_rf.rfwattBuff[RF_WATT_CH2] = data;
			Tx_RF_Watt_Module(RF_WATT_CH2, data);
		break;

		case CMD_WATT_CH3:
			m_rf.rfwattBuff[RF_WATT_CH3] = data;
			Tx_RF_Watt_Module(RF_WATT_CH3, data);
		break;

		case CMD_WATT_CH4:
			m_rf.rfwattBuff[RF_WATT_CH4] = data;
			Tx_RF_Watt_Module(RF_WATT_CH4, data);
		break;

		case CMD_WATT_CH5:
			m_rf.rfwattBuff[RF_WATT_CH5] = data;
			Tx_RF_Watt_Module(RF_WATT_CH5, data);
		break;

		case CMD_WATT_CH6:
			m_rf.rfwattBuff[RF_WATT_CH6] = data;
			Tx_RF_Watt_Module(RF_WATT_CH6, data);
		break;


		case CMD_TEST_FORCE_PAGE_CHANGE:
			LCD_Init();
			Tx_LCD_Msg(CMD_TEST_FORCE_PAGE_CHANGE, data);
		break;

		case CMD_CALIV_SHOT:

			TX_RF_Max_Ontime_Set();
			Tx_RF_FRQ_ALL_Module();
			RF_eg_LCD_Exp_On(data*100);


//			Tx_Hand1_Msg(CMD_VIBE_LEVEL, 2);
//			Tx_Hand1_Msg(CMD_DEBUG_VIBE, 1);
		break;

		case CMD_OK:
			switch (data)
			{
				case ERR_CHK_MAIN:
					Error_Buff_Main_Tx();
				break;
				case ERR_CHK_HP:
					Error_Buff_HP_Tx();
				break;
				case ERR_CHK_RF:
					Error_Buff_Rf_Tx();
				break;
			}
		break;

		case CMD_CART_ID_HEAD:
			Data_Req_Set(CMD_CART_ID_HEAD, data, &m_eep.catridgeIdHead);
		break;

		case CMD_CART_ID_TEAL:
			Data_Req_Set(CMD_CART_ID_TEAL, data, &m_eep.catridgeIdTeal);

			if(data != REQ_DATA)
			{
				if(data/10000 == 0)
				{
					m_rf.rfAreaHw = IDX_RF_AREA_ALL;
					m_rf.rfAreaMode = IDX_RF_AREA_ALL;
				}
				else
				{
					m_rf.rfAreaHw = IDX_RF_AREA_3_FIX;
					m_rf.rfAreaMode = IDX_RF_AREA_3_FIX;
				}
				Tx_LCD_Msg(CMD_RF_AREA_SEL, m_rf.rfAreaMode);
			}
		break;

		case CMD_MANUFAC_YY:
			Data_Req_Set(CMD_MANUFAC_YY, data, &m_eep.manufacYY);
		break;

		case CMD_MANUFAC_MM:
			Data_Req_Set(CMD_MANUFAC_MM, data, &m_eep.manufacMM);
		break;

		case CMD_MANUFAC_DD:
			Data_Req_Set(CMD_MANUFAC_DD, data, &m_eep.manufacDD);
		break;

		case CMD_ISSUED_YY:
			Data_Req_Set(CMD_ISSUED_YY, data, &m_eep.issuedYY);
		break;

		case CMD_ISSUED_MM:
			Data_Req_Set(CMD_ISSUED_MM, data, &m_eep.issuedMM);
		break;

		case CMD_ISSUED_DD:
			Data_Req_Set(CMD_ISSUED_DD, data, &m_eep.issuedDD);
		break;

		case CMD_DAY_REQ:
//			Tx_LCD_Msg(CMD_DAY_REQ, data);
			Tx_Hand1_Msg(CMD_DAY_REQ, 0);
		break;


		case CMD_RTC_YY:
			m_io.YY = data;
			Tx_LCD_Msg(CMD_RTC_YY, m_io.YY);
			DS1308_SetParts(RTC_REG_YY, m_io.YY);
		break;

		case CMD_RTC_MM:
			m_io.MM = data;
			Tx_LCD_Msg(CMD_RTC_MM, m_io.MM);
			DS1308_SetParts(RTC_REG_MM, m_io.MM);
		break;

		case CMD_RTC_DD:
			m_io.DD = data;
			Tx_LCD_Msg(CMD_RTC_DD, m_io.DD);
			DS1308_SetParts(RTC_REG_DD, m_io.DD);
		break;

		case CMD_RTC_HOUR:
			m_io.hour = data;
			Tx_LCD_Msg(CMD_RTC_HOUR, m_io.hour);
			DS1308_SetParts(RTC_REG_HOUR, m_io.hour);
		break;

		case CMD_RTC_MIN:
			m_io.min = data;
			Tx_LCD_Msg(CMD_RTC_MIN, m_io.min);
			DS1308_SetParts(RTC_REG_MIN, m_io.min);
		break;

		case CMD_RTC_SEC:
			m_io.sec = data;
			Tx_LCD_Msg(CMD_RTC_SEC, m_io.sec);
			DS1308_SetParts(RTC_REG_SEC, m_io.sec);
		break;

		case CMD_RTC_EN:
			m_io.rtcEn = data;
		break;

		case CMD_CART_ALLOW:
			if(data==1)
			{
				m_eep.issuedYY = m_io.YY;
				m_eep.issuedMM = m_io.MM;
				m_eep.issuedDD = m_io.DD;
				Tx_Hand1_Msg(CMD_ISSUED_YY, m_eep.issuedYY);
				Tx_Hand1_Msg(CMD_ISSUED_MM, m_eep.issuedMM);
				Tx_Hand1_Msg(CMD_ISSUED_DD, m_eep.issuedDD);

				Tx_Hand1_Msg(CMD_CART_ALLOW, 1);
			}
			else
			{
				Tx_Hand1_Msg(CMD_CART_ALLOW, 0);
			}

		break;

		case CMD_SYS_CHK:
			m_rf.sysChkFlag = 1;
			m_err.txEn = 1;
			m_eep.catridgeChk = 1;
			Body_Led_Ctrl(BODY_LED_STANDBY);
			Tx_Hand1_Msg(CMD_SYS_CHK, 1);
			LCD_Init();
			Cartridge_SerialNo_Printf();
		break;

		case CMD_LCD_STATUS:
			if(data == STATUS_PRECOOLING)
			{
				if(Ready_Enter_Chk())
				{
					Pump_Ciller_Pwr_ON();
					PreCooling_ON();
					Tx_Hand1_Msg(CMD_LCD_STATUS, STATUS_PRECOOLING);
					if(m_rf.stbyTimeStamp && HAL_GetTick() - m_rf.stbyTimeStamp <15000)
					{
						m_rf.stbyTimeStamp = 0;
						m_rf.readyHighPass = 1;
						HAL_Delay(500);
					}
					Tx_RF_FRQ_ALL_Module();
					RF_Watt_All_Calculate();
					Tx_RF_Watt_ALL_Module();
					TX_RF_Max_Ontime_Set();
					HAL_Delay(500);
//					FB_Idel_Chk();
				}
				else Ready_OFF(EVENT_9);
			}
			else if(data == STATUS_STNBY)
			{
				Ready_OFF(EVENT_2);
				if(m_rf.preStatus == STATUS_TRET)
				m_rf.stbyTimeStamp = HAL_GetTick();
			}



		break;

		case CMD_INFOMATION:

			Tx_LCD_Msg(CMD_INFO_MAIN_FW, m_io.infoMainFw);
			Tx_LCD_Msg(CMD_INFO_HP_FW, m_io.infoHPFw);
			Tx_LCD_Msg(CMD_INFO_RF_FW, m_io.infoRfFw);

			Tx_LCD_Msg(CMD_RTC_YY, m_io.YY);
			Tx_LCD_Msg(CMD_RTC_MM, m_io.MM);
			Tx_LCD_Msg(CMD_RTC_DD, m_io.DD);
			Tx_LCD_Msg(CMD_RTC_HOUR, m_io.hour);
			Tx_LCD_Msg(CMD_RTC_MIN, m_io.min);
			Tx_LCD_Msg(CMD_RTC_SEC, m_io.sec);
			Tx_LCD_Msg(CMD_RF_AREA_ALL_EN, m_rf.rfAreaAllEn);
			Tx_LCD_Msg(CMD_RF_AREA_3_EN, m_rf.rfArea3En);
			Tx_LCD_Msg(CMD_RF_AREA_4_EN, m_rf.rfArea4En);
		break;

		case CMD_DEVICE_STATUS:
			m_err.statusTx = data;
		break;

		case CMD_ERR_EVENT:

		break;

		case CMD_DO_ALL_LIVE:

			CMD_Is_All_Live(data);
		break;

		case CMD_GET_ALL_CART:
			Tx_Hand1_Msg(CMD_GET_ALL_CART, 1);
			m_eep.cartDataMoving = 1;
		break;

		case CMD_GET_ALL_CART_END:
			Debug_Printf("lcd all cart Recive",1);
			Tx_Hand1_Msg(CMD_GET_ALL_CART_END, 0);
			m_eep.cartDataMoving = 0;




		break;

		case CMD_AUTO_CAL_START:
			m_rf.autoCalFlag = data;
			if(data == AUTOCAL_DA)
			{
				m_rf.trandu = 0;
				m_rf.tranduEnd = 6;
				m_rf.wattDa = 30;
				memset(m_rf.autoCalFrqFlag, 1, sizeof(m_rf.autoCalFrqFlag));
				TX_RF_Max_Ontime_Set();
				Tx_RF_FRQ_ALL_Module();
				Tx_RF_Watt_Zero_ALL_Module();
				Debug_Printf("Autocal Da",1);
				HAL_Delay(500);
			}
			else if(data == AUTOCAL_FRQ)
			{
				m_rf.trandu = 0;
				m_rf.tranduEnd = 6;
				m_rf.wattDa = 100;
				m_rf.frqQ = AUTO_FRQ_MIN;
				memset(m_rf.autoCalFrqFlag, 0, sizeof(m_rf.autoCalFrqFlag));
				Debug_Printf("Autocal Frq",1);
				TX_RF_Max_Ontime_Set();
				Tx_RF_Watt_Zero_ALL_Module();
			}
			else if(data == AUTOCAL_REAL_OUTPUT)
			{
				m_rf.trandu = 0;
				Debug_Printf("Autocal Real Output",1);
			}
			else Debug_Printf("Autocal End",1);

		break;

		case CMD_AUTOCAL_DA_INDV:
			m_rf.autoCalFlag = AUTOCAL_DA;
			m_rf.trandu = data;
			m_rf.tranduEnd = data;
			m_rf.wattDa = 30;
			TX_RF_Max_Ontime_Set();
			Tx_RF_FRQ_ALL_Module();
			Tx_RF_Watt_Zero_ALL_Module();
			Debug_Printf("Autocal Da",1);
			HAL_Delay(500);
		break;

		case CMD_AUTOCAL_FRQ_INDV:
			m_rf.autoCalFlag = AUTOCAL_FRQ;
			m_rf.trandu = data;
			m_rf.tranduEnd = data;
			m_rf.wattDa = 100;
			m_rf.frqQ = AUTO_FRQ_MIN;
			Debug_Printf("Autocal Frq",1);
			TX_RF_Max_Ontime_Set();
			Tx_RF_Watt_Zero_ALL_Module();
		break;

		case CMD_GET_WATT_CART:
			for(int i =1 ;i <= 77;i++)
			{
				Tx_LCD_Msg(CMD_TRANDU_WATT_BASE + i,m_eep.rfWattBuff[i]);
			}
		break;


		case CMD_TEMP_DUTY_ON:
			Tx_Hand1_Msg(CMD_TEMP_DUTY_ON, data);
		break;

		case CMD_TEST_PULSE:
			m_rf.PulseOption++;
			if(m_rf.PulseOption == 5) m_rf.PulseOption = 1;

			Tx_LCD_Msg(CMD_TEST_PULSE, m_rf.PulseOption);

			if(m_rf.PulseOption == 1)
			{
				m_rf.interval = 0;
				Tx_LCD_Msg(CMD_INTERVAL, m_rf.interval);

			}
			else if(m_rf.PulseOption == 2)
			{
				m_rf.interval = 5;
				Tx_LCD_Msg(CMD_INTERVAL, m_rf.interval);
			}


		break;

		case CMD_VIBE_LEVEL:
			if (m_rf.vibeOn)
			{
				if(m_rf.vibeLevel ==1) m_rf.vibeLevel = 2;
				else m_rf.vibeLevel = 1;
				Tx_LCD_Msg(CMD_VIBE_LEVEL, m_rf.vibeLevel);
				Tx_Hand1_Msg(CMD_VIBE_LEVEL, m_rf.vibeLevel);
			}
			else
			{
				Tx_LCD_Msg(CMD_ALRAM, IDX_CATRIGE_VIBE_DISABLE);
			}
		break;

		case CMD_VIBE_ON:
			m_rf.vibeOn = data;
			m_rf.vibeLevel = data;
			Tx_Hand1_Msg(CMD_VIBE_LEVEL, m_rf.vibeLevel);

		break;

		case CMD_HAND_FOOT:

			if(!m_io.footInsert)
			{
				break;
			}
			else if (m_rf.switchHandFoot == SWITCH_HAND)
			{

				m_rf.switchHandFoot = SWITCH_FOOT;
				Tx_LCD_Msg(CMD_HAND_FOOT, m_rf.switchHandFoot);

			}
			else if (m_rf.switchHandFoot == SWITCH_FOOT)
			{
				m_rf.switchHandFoot = SWITCH_HAND;
				Tx_LCD_Msg(CMD_HAND_FOOT, m_rf.switchHandFoot);

			}

		break;

		case CMD_COOLING:
			if(data) Pump_Ciller_Pwr_ON();
			else Pump_Ciller_Pwr_OFF();

		break;

		case CMD_TEMP_OFFSET:
			Tx_Hand1_Msg(CMD_TEMP_OFFSET, data);
		break;

		case CMD_DEBUG_PUMP:
			if(data) Pump_Pwr_ON();
			else Pump_Pwr_OFF();
		break;

		case CMD_DEBUG_CHILLER:
			if(data) Ciller_Pwr_ON();
			else Ciller_Pwr_OFF();
		break;

		case CMD_DEBUG_PELTIER:
			if (data== CMD_HP1_COOL_ON)
			{
				PELTIER_PWR_ON();
			}
			else if (data== CMD_HP1_COOL_OFF)
			{
				PELTIER_PWR_OFF();
			}

		break;

		case CMD_DEBUG_ERR_CRL:
			if (data)
			{
				m_err.errSkip = 1;
				Debug_printf_str("ERROR Skip");
			}
			else
			{
				m_err.errSkip = 0;
				Debug_printf_str("ERROR Check");
			}

		break;

		case CMD_RF_AREA_ALL_EN:
			if (data) Tx_LCD_Msg(CMD_RF_AREA_ALL_EN, 1);
			else
			{
				if (m_rf.rfAreaMode == IDX_RF_AREA_ALL)
				{
					if(m_rf.rfArea3En) m_rf.rfAreaMode = IDX_RF_AREA_3;
					else if(m_rf.rfArea4En) m_rf.rfAreaMode = IDX_RF_AREA_NONE;
					else break;


					Tx_LCD_Msg(CMD_RF_AREA_SEL, m_rf.rfAreaMode);
					Tx_Hand1_Msg(CMD_RF_AREA_SEL, m_rf.rfAreaMode);
					Eeprom_Byte_Write(IDX_RF_AREA_MODE_START, m_rf.rfAreaMode);
				}
				Tx_LCD_Msg(CMD_RF_AREA_ALL_EN, 0);
			}
			m_rf.rfAreaAllEn = data;
			Eeprom_Byte_Write(IDX_RF_AREA_ALL_START, data);
		break;
		case CMD_RF_AREA_3_EN:
			if (data) Tx_LCD_Msg(CMD_RF_AREA_3_EN, 1);
			else
			{
				if (m_rf.rfAreaMode == IDX_RF_AREA_3)
				{
					if(m_rf.rfArea4En) m_rf.rfAreaMode = IDX_RF_AREA_NONE;
					else if(m_rf.rfAreaAllEn) m_rf.rfAreaMode = IDX_RF_AREA_ALL;
					else break;
					Tx_LCD_Msg(CMD_RF_AREA_SEL, m_rf.rfAreaMode);
					Tx_Hand1_Msg(CMD_RF_AREA_SEL, m_rf.rfAreaMode);
					Eeprom_Byte_Write(IDX_RF_AREA_MODE_START, m_rf.rfAreaMode);
				}
				Tx_LCD_Msg(CMD_RF_AREA_3_EN, 0);
			}
			m_rf.rfArea3En = data;
			Eeprom_Byte_Write(IDX_RF_AREA_3_START, data);
		break;
		case CMD_RF_AREA_4_EN:
			if (data) Tx_LCD_Msg(CMD_RF_AREA_4_EN, 1);
			else
			{
				if (m_rf.rfAreaMode == IDX_RF_AREA_NONE)
				{
					if(m_rf.rfAreaAllEn) m_rf.rfAreaMode = IDX_RF_AREA_ALL;
					else if(m_rf.rfArea3En) m_rf.rfAreaMode = IDX_RF_AREA_3;
					else break;
					Tx_LCD_Msg(CMD_RF_AREA_SEL, m_rf.rfAreaMode);
					Tx_Hand1_Msg(CMD_RF_AREA_SEL, m_rf.rfAreaMode);
					Eeprom_Byte_Write(IDX_RF_AREA_MODE_START, m_rf.rfAreaMode);
				}
				Tx_LCD_Msg(CMD_RF_AREA_4_EN, 0);
			}
			m_rf.rfArea4En = data;
			Eeprom_Byte_Write(IDX_RF_AREA_4_START, data);
		break;

//		case CMD_RF_AREA_SEL:
//			switch (data)
//			{
//				case IDX_RF_AREA_ALL:
//					if(m_rf.rfArea3En) m_rf.rfAreaMode = IDX_RF_AREA_3;
//					else if(m_rf.rfArea4En) m_rf.rfAreaMode = IDX_RF_AREA_NONE;
//					else m_rf.rfAreaMode = IDX_RF_AREA_ALL;
//				break;
//				case IDX_RF_AREA_3:
//					if(m_rf.rfArea4En) m_rf.rfAreaMode = IDX_RF_AREA_NONE;
//					else if(m_rf.rfAreaAllEn) m_rf.rfAreaMode = IDX_RF_AREA_ALL;
//					else m_rf.rfAreaMode = IDX_RF_AREA_3;
//				break;
//				case IDX_RF_AREA_NONE:
//					if(m_rf.rfAreaAllEn) m_rf.rfAreaMode = IDX_RF_AREA_ALL;
//					else if(m_rf.rfArea3En) m_rf.rfAreaMode = IDX_RF_AREA_3;
//					else m_rf.rfAreaMode = IDX_RF_AREA_NONE;
//				break;
//			}
//			Tx_LCD_Msg(CMD_RF_AREA_SEL, m_rf.rfAreaMode);
//			Tx_Hand1_Msg(CMD_RF_AREA_SEL, m_rf.rfAreaMode);
//			Eeprom_Byte_Write(IDX_RF_AREA_MODE_START, m_rf.rfAreaMode);
//		break;
		case CMD_RF_AREA_SEL:
			if(m_rf.rfAreaHw == IDX_RF_AREA_ALL)
			{
				if(data == IDX_RF_AREA_ALL)
				{
					m_rf.rfAreaMode = IDX_RF_AREA_3;
				}
				else
				{
					m_rf.rfAreaMode = IDX_RF_AREA_ALL;
				}
			}
			else if(m_rf.rfAreaHw == IDX_RF_AREA_3_FIX)
			{
				m_rf.rfAreaMode = IDX_RF_AREA_3_FIX;
			}
			else if(m_rf.rfAreaHw == IDX_RF_AREA_NONE)
			{
				m_rf.rfAreaMode = IDX_RF_AREA_NONE;
			}
			Tx_LCD_Msg(CMD_RF_AREA_SEL, m_rf.rfAreaMode);

		break;


		case CMD_TARGET_TEMP:
			Tx_Hand1_Msg(CMD_TARGET_TEMP, data);
		break;

		case CMD_COOL_ON_OFF:
			if (data)
			{
				Pump_Ciller_Pwr_ON();
				Peltier_Ctrl_Start();
				m_rf.exhibition = 0;
			}
			else
			{
				Pump_Ciller_Pwr_OFF();
				Peltier_Ctrl_Stop();
				m_rf.exhibition = 1;
			}
		break;


		case CMD_NTC_NUM_0:
			Data_Req_Set(CMD_NTC_NUM_0, data, &m_eep.ntcUse[0]);
		break;
		case CMD_NTC_NUM_1:
			Data_Req_Set(CMD_NTC_NUM_1, data, &m_eep.ntcUse[1]);
		break;
		case CMD_NTC_NUM_2:
			Data_Req_Set(CMD_NTC_NUM_2, data, &m_eep.ntcUse[2]);
		break;
		case CMD_NTC_NUM_3:
			Data_Req_Set(CMD_NTC_NUM_3, data, &m_eep.ntcUse[3]);
		break;

		case CMD_HP_FW_DOWN:
			BoardB_Firmware_Update();
		break;

		case CMD_DEBUG_NO_VIEW:
			m_debug.statusView = data;
			Cartridge_SerialNo_Printf();

			Debug_printf_str(">>\tStatus\t");
			Debug_printf_str("tTemp\t");
			Debug_printf_str("Duty\t");
			Debug_printf_str("flow\t");
			Debug_printf_str("Chill\t");
			Debug_printf_str("Pump\t");
			Debug_printf_str("Ptr\t");
			Debug_printf_str("cTemp\t");
			Debug_printf_str("Sol\t");
			Debug_printf_str("Lv\t");
			Debug_printf_str("day\t");
			Debug_printf_str("time\t");
			Debug_printf_str("batt\t");
			Debug_printf_str("cOc\t");
			Debug_printf_str("pOc\t");
			Debug_printf_str("pLow\r\n");
		break;

		case CMD_EEPSAVE:
			if (m_eep.saveFlag)
			{
				m_eep.saveFlag = 0;
				Tx_LCD_Msg(CMD_EEPSAVE, 0);
			}
			else
			{
				m_eep.saveFlag = 1;
				Tx_LCD_Msg(CMD_EEPSAVE, 1);
			}
		break;


		default:
			uint16_t reqAdd, reqData;
			if(data == REQ_DATA)
			{
				if(CMD_TRANDU1_FRQ <= add && add <= CMD_TRANDU7_FRQ)
				{
					reqAdd = add - CMD_TRANDU_FRQ_BASE;
					reqData = m_eep.rfFrqBuff[reqAdd];
					Tx_LCD_Msg(add, reqData);
				}
				else if(CMD_TRANDU1_WATT10 <= add && add <=CMD_TRANDU7_WATT005)
				{
					reqAdd = add-CMD_TRANDU_WATT_BASE;
					reqData = m_eep.rfWattBuff[reqAdd];
					Tx_LCD_Msg(add, reqData);
				}

			}
			else
			{
				if(CMD_TRANDU1_FRQ <= add && add <=CMD_TRANDU7_FRQ)
				{
					m_eep.rfFrqBuff[add-CMD_TRANDU_FRQ_BASE] = data;
					Tx_Hand1_Msg(add, data);
				}
				else if(CMD_TRANDU1_WATT10 <= add && add <=CMD_TRANDU7_WATT005)
				{
					reqAdd = add-CMD_TRANDU_WATT_BASE;
					m_eep.rfWattBuff[reqAdd] = data;
					Tx_Hand1_Msg(add, data);
				}
			}

		break;



	}
}


void Hand_Rx_Parssing(uint8_t add, int data)
{
	uint8_t tNum;
	uint16_t tValue;

	if(add !=0)
	{
		if(add != CMD_REAL_TD_TEMP)
		{
			Debug_HAND_Printf(DEBUG_RX, add, data);
		}
		m_err.handTimeout = 0;

		switch (add)
		{

			case CMD_CART_ID_HEAD:
				m_eep.catridgeIdHead = data;
				Tx_LCD_Msg(CMD_CART_ID_HEAD, data);
			break;

			case CMD_CART_ID_TEAL:
				m_eep.catridgeIdTeal = data;
				Tx_LCD_Msg(CMD_CART_ID_TEAL, data);
				if(data == 0)
				{
					m_rf.rfAreaHw = IDX_RF_AREA_NONE;
					m_rf.rfAreaMode = IDX_RF_AREA_NONE;
				}
				else if(data/10000 == 0)
				{
					m_rf.rfAreaHw = IDX_RF_AREA_ALL;
					m_rf.rfAreaMode = IDX_RF_AREA_ALL;
				}
				else if(data/10000 == 1)
				{
					m_rf.rfAreaHw = IDX_RF_AREA_3_FIX;
					m_rf.rfAreaMode = IDX_RF_AREA_3_FIX;
				}
				Tx_LCD_Msg(CMD_RF_AREA_SEL, m_rf.rfAreaMode);
			break;

			case CMD_MANUFAC_YY:
				m_eep.manufacYY = data;
				Tx_LCD_Msg(CMD_MANUFAC_YY, data);
			break;

			case CMD_MANUFAC_MM:
				m_eep.manufacMM = data;
				Tx_LCD_Msg(CMD_MANUFAC_MM, data);
			break;

			case CMD_MANUFAC_DD:
				m_eep.manufacDD = data;
				Tx_LCD_Msg(CMD_MANUFAC_DD, data);
			break;

			case CMD_ISSUED_YY:
				m_eep.issuedYY = data;
				Tx_LCD_Msg(CMD_ISSUED_YY, data);
			break;

			case CMD_ISSUED_MM:
				m_eep.issuedMM = data;
				Tx_LCD_Msg(CMD_ISSUED_MM, data);
			break;

			case CMD_ISSUED_DD:
				m_eep.issuedDD = data;
				Tx_LCD_Msg(CMD_ISSUED_DD, data);
			break;

			case CMD_REMIND_SHOT:
				m_eep.remainingShotNum = data;
				Tx_LCD_Msg(CMD_REMIND_SHOT, data);
			break;

			case CMD_REAL_TD_TEMP:
				tNum = data/1000;
				tValue = data%1000;
				if(m_hand1.tempView == 1)
				{
					Tx_LCD_Msg(CMD_REAL_TD_TEMP, data);
				}
				else if(m_hand1.tempView == 2)
				{
					if(tNum<8)
					{
						m_hand1.tempBuff[tNum] = tValue;
						if(tNum==7)
						{
							for(int i =0 ;i < 8;i++)
							{
								Debug_printf_str("%d\t",m_hand1.tempBuff[i]);
							}
							Debug_printf_str("\r\n");
						}
					}
				}
			break;

			case CMD_POWER_SPECS:
				m_eep.powerSpecs = data;
				Tx_LCD_Msg(CMD_POWER_SPECS, data);
			break;

			case CMD_CATRIDGE_STATUS:
				m_eep.catridgeStatus = data;
				Tx_LCD_Msg(CMD_CATRIDGE_STATUS, data);
				//�־����?
			break;

			case CMD_INFO_HP_FW:
				m_io.infoHPFw = data;
			break;


			case CMD_CATRIDGE_EVENT:
				m_eep.catridgeDetect = data;
				m_hand1.cartDetectFlag = 1;
				switch (data)
				{
					case CATRIGE_CHK_OK:

						if(m_rf.sysChkFlag)
						{
							Tx_LCD_Msg(CMD_CATRIDGE_EVENT, CATRIGE_CHK_OK);
							m_eep.catridgeChk = 1;
						}
						Debug_Printf("CATRIDGE Detect",1);
					break;

					case CATRIGE_CHK_NEW:
						if(m_rf.sysChkFlag)
						{
							Tx_LCD_Msg(CMD_CATRIDGE_EVENT, CATRIGE_CHK_NEW);
							m_eep.catridgeChk = 1;
						}
						Debug_Printf("CATRIDGE Detect NeW",1);
					break;

					case CATRIGE_CHK_I2C_READ_ERR:
						Tx_LCD_Msg(CMD_CATRIDGE_EVENT, CATRIGE_CHK_I2C_READ_ERR);
						Debug_Printf("CATRIDGE Detect I2C read Err",1);
					break;

					case CATRIGE_CHK_I2C_WRITE_ERR:
						Tx_LCD_Msg(CMD_CATRIDGE_EVENT, CATRIGE_CHK_I2C_WRITE_ERR);
						Debug_Printf("CATRIDGE Detec I2C write Err",1);
					break;

					case CATRIGE_CHK_REMIND_ZERO_ERR:
						Tx_LCD_Msg(CMD_CATRIDGE_EVENT, CATRIGE_CHK_REMIND_ZERO_ERR);
						Debug_Printf("CATRIDGE Detect Remind zero Err",1);
					break;

					case CATRIGE_CHK_UN_DETECT:
						Tx_LCD_Msg(CMD_CATRIDGE_EVENT, CATRIGE_CHK_UN_DETECT);
						Debug_Printf("CATRIDGE Undetect",1);
					break;
				}



				//�־����?
			break;


			case CMD_DO_ALL_LIVE:
				m_hand1.liveChkCnt++;
				//�־����?
			break;

			case CMD_TEMPERATURE:
				if(m_eep.catridgeDetect != CATRIGE_CHK_UN_DETECT)
				{
					m_hand1.temprature = data;
				}
				else
				{
					m_hand1.temprature = 0;
				}

			break;

			case CMD_PWM_DUTY:
				m_hand1.pwmDuty = data;
			break;

			case CMD_IS_CATRIDGE:

				switch (m_eep.catridgeDetect)
				{
					case CATRIGE_CHK_OK:
						Debug_Printf("CATRIDGE Detect",1);
					break;

					case CATRIGE_CHK_NEW:
						Debug_Printf("CATRIDGE Detect NeW",1);
					break;

					case CATRIGE_CHK_I2C_READ_ERR:
						Debug_Printf("CATRIDGE Detect I2C read Err",1);
					break;

					case CATRIGE_CHK_I2C_WRITE_ERR:
						Debug_Printf("CATRIDGE Detec I2C write Err",1);
					break;

					case CATRIGE_CHK_REMIND_ZERO_ERR:
						Debug_Printf("CATRIDGE Detect Remind zero Err",1);
					break;

					case CATRIGE_CHK_UN_DETECT:
						Debug_Printf("CATRIDGE Undetect",1);
					break;

				}
			break;

			case CMD_TEMP_OFFSET:
				Tx_LCD_Msg(CMD_TEMP_OFFSET, data);
			break;



			case CMD_GET_ALL_CART_END:
//				Check_CartAllData(data);
				Tx_LCD_Msg(CMD_GET_ALL_CART_END, data);
			break;

			case CMD_CONTECT_CHK:

			break;

			case CMD_NTC_NUM_0:
				m_eep.ntcUse[0] = data;
				Tx_LCD_Msg(CMD_NTC_NUM_0, data);
			break;
			case CMD_NTC_NUM_1:
				m_eep.ntcUse[1] = data;
				Tx_LCD_Msg(CMD_NTC_NUM_1, data);
			break;
			case CMD_NTC_NUM_2:
				m_eep.ntcUse[2] = data;
				Tx_LCD_Msg(CMD_NTC_NUM_2, data);
			break;
			case CMD_NTC_NUM_3:
				m_eep.ntcUse[3] = data;
				Tx_LCD_Msg(CMD_NTC_NUM_3, data);
			break;

			default:
				if(CMD_TRANDU1_FRQ <= add && add <=CMD_TRANDU7_FRQ)
				{
					m_eep.rfFrqBuff[add-CMD_TRANDU_FRQ_BASE] = data;
					Tx_LCD_Msg(add, data);
				}
				else if(CMD_TRANDU1_WATT10 <= add && add <=CMD_TRANDU7_WATT005)
				{
					m_eep.rfWattBuff[add -CMD_TRANDU_WATT_BASE] = data;
					//Tx_LCD_Msg(add, data);
				}

			break;

		}

	}


}



void UartRx1DataProcess()
{
	int cmd;
	int data;
	if(m_uart1.rxCmdChk == 0x0000)return;

	for(int i =0 ;i < RX_BUFF_SIZE;i++)
	{
		if(m_uart1.rxRingBuff[i][IDX_RX_CMD] !=0)
		{
			cmd = m_uart1.rxRingBuff[i][IDX_RX_CMD];
			data = m_uart1.rxRingBuff[i][IDX_RX_DATA];
			m_uart1.traceBuff[5]++;
			Debug_Rx_Parssing(cmd, data);

			Uart_Clear_Rx_Ring(&m_uart1, i);

		}

	}
}

void UartRx2DataProcess()
{
	int cmd;
	int data;

	if(m_uart2.rxCmdChk == 0x0000)return;
	for(int i =0 ;i < RX_BUFF_SIZE;i++)
	{
		if(m_uart2.rxRingBuff[i][IDX_RX_CMD] !=0)
		{
			cmd = m_uart2.rxRingBuff[i][IDX_RX_CMD];
			data = m_uart2.rxRingBuff[i][IDX_RX_DATA];
			m_uart2.traceBuff[5]++;
			Hand_Rx_Parssing(cmd, data);
			Uart_Clear_Rx_Ring(&m_uart2, i);


		}
	}
}

void UartRx4DataProcess()
{
	if(m_rf.rxErrCnt)
	{
		Debug_Printf("E_Gen",1);
		Debug_Rx_RF_Printf(m_rf.rxErrBuff, m_rf.rxErrCnt);
		m_rf.rxErrCnt = 0;
	}
	if(m_rf.lastTimeStamp && (HAL_GetTick() - m_rf.lastTimeStamp>= 2000))
	{
		Debug_Printf("C_Gen",1);
		Debug_Rx_RF_Printf(m_rf.rxBuff, m_rf.rxCnt);
		m_rf.rxStart = 0;
		m_rf.rxEnd = 0;
		memset(m_rf.rxBuff, 0, sizeof(m_rf.rxBuff));
		m_rf.rxCnt = 0;
		m_rf.lastTimeStamp = 0;
	}
	if(m_rf.rxStart && m_rf.rxEnd)
	{
		m_rf.rxStart = 0;
		m_rf.rxEnd = 0;
		RF_Rx_Parssing();
	}




}
void UartRx5DataProcess()
{
	int cmd;
	int data;

	if(m_uart5.rxCmdChk == 0x0000)return;

	for(int i =0 ;i < RX_BUFF_SIZE;i++)
	{
		if(m_uart5.rxRingBuff[i][IDX_RX_CMD] !=0)
		{
			cmd = m_uart5.rxRingBuff[i][IDX_RX_CMD];
			data = m_uart5.rxRingBuff[i][IDX_RX_DATA];
			m_uart5.traceBuff[5]++;
			LCD_Rx_Parssing(cmd, data);
			Uart_Clear_Rx_Ring(&m_uart5, i);

		}

	}


}

void Tx_Device_Status(uint8_t num, int txData)
{
	uint32_t idxTxData = num*1000 + txData;
	Tx_LCD_Msg(CMD_DEVICE_STATUS, idxTxData);
}

void Uart_Tx_Polling_Status()
{
	static uint32_t timeStamp2;
	int chillerTemp;
	if(m_err.statusTx)
	{

		if(HAL_GetTick()-timeStamp2 >= 1000)
		{

			uint16_t txData;
			timeStamp2 = HAL_GetTick();

			Tx_Device_Status(IDX_DEBUG_TEMP, m_hand1.temprature);
			Tx_Device_Status(IDX_DEBUG_PWM_DUTY, m_hand1.pwmDuty);
			Tx_Device_Status(IDX_DEBUG_HAND_COMMU,  (m_err.handTimeout%1000));
			Tx_Device_Status(IDX_DEBUG_DETECTE_CART, m_eep.catridgeDetect);
			Tx_Device_Status(IDX_DEBUG_PTR_STATUS, m_io.ptrPwrOn);

			Tx_Device_Status(IDX_DEBUG_FLOW_SENSOR, (m_io.flowSensorFrq*10.0));
			Tx_Device_Status(IDX_DEBUG_SOL_STATUS, m_io.sol1On);
			Tx_Device_Status(IDX_DEBUG_CHIL_STATUS, m_io.ChillerPwrEn);

			chillerTemp = m_io.chillerTemp +30;
			if(m_io.chillerTemp == -99)chillerTemp = 99;
			else if(chillerTemp<0)chillerTemp = 255;
			Tx_Device_Status(IDX_DEBUG_CHILLER_TEMP, chillerTemp);

			Tx_Device_Status(IDX_DEBUG_RF_COMMU, (m_err.rfTimeout%1000));
			Tx_Device_Status(IDX_DEBUG_RF_STATUS, m_err.rfStatus);
			Tx_Device_Status(IDX_DEBUG_RF_TEMP, m_err.rfStatusTemp);
			Tx_Device_Status(IDX_DEBUG_RF_ERR_NO, m_err.rfStatusErrNo);

			Tx_Device_Status(IDX_DEBUG_RTC_BATTRY,(m_io.battery*10));
			Tx_Device_Status(IDX_DEBUG_LEVEL_SENSOR, m_io.levelStatus);
			Tx_Device_Status(IDX_DEBUG_INSERT_HP, m_io.HP1_Insert);


		}

	}
	if(m_rf.agingCnt)
	{
		static uint32_t timeStamp;

		if(HAL_GetTick()-timeStamp >= 200)
		{
			timeStamp = HAL_GetTick();
			Tx_LCD_Msg(CMD_AGING_BUTTON, m_rf.agingUpDn);
			Debug_Printf_Value("Aging Button",m_rf.agingUpDn,1);
			m_rf.agingCnt--;
		}
	}
}
uint32_t ott1, ott2, ott3, ott4;

void UartRxDataProcess()
{

ott2 = HAL_GetTick() - ott1;
ott1 = HAL_GetTick();

//	if(m_rf.pluseOn) return;
	UartRx1DataProcess();
	UartRx2DataProcess();//hp
	UartRx4DataProcess();//gen
	UartRx5DataProcess();//lcd
	Uart_Tx_Polling_Status();
	Debug_TempAll_View();
}


void Uart3_Passing(uint8_t data)//stm32��
{
	float FeedBackWtemp;
	if(data == '\n')
	{
		FeedBackWtemp = atof(m_uart3.rxBuff);
		FeedBackWtemp = FeedBackWtemp*100.0;
//		if(0< FeedBackWtemp&&FeedBackWtemp<=4000000)//4w max
		{
			m_rf.FeedBackW = FeedBackWtemp;
			m_rf.FeedBackWBuff[m_rf.FeedBackCnt] = m_rf.FeedBackW;
			m_rf.FeedBackCnt++;
			m_rf.FeedBackCnt %= 70;
		}

		Rx_BuffClear(&m_uart3);
	}
	else
	{
		m_uart3.rxBuff[m_uart3.rxCnt] = data;
		m_uart3.rxCnt++;
		m_uart3.rxCnt %= RX_BUFF_SIZE;
	}

}



void TxTest()
{

}
void Uart_RxBuff_View(UART_T* uart, uint8_t data)
{
	uart->rxViewBuff[uart->rxViewCnt++] = data;
	uart->rxViewCnt %= RX_BUFF_SIZE;
}


void Uart_Simple_Rx_Passing(UART_T* uart, uint8_t rxData)
{
	switch (uart->rxStep)
	{
		case STEP0:
			if(rxData == '[')
			{
				uart->minusFlag = 0;
				uart->rxCmdAdd = 0;
				uart->rxCmdData  = 0;
				uart->rxStep = STEP1;
				uart->traceBuff[0]++;
			}

		break;

		case STEP1:
			if('0' <= rxData && rxData <= '9')
			{
				rxData = rxData -'0';
				uart->rxCmdAdd *= 10;
				uart->rxCmdAdd += rxData;
				uart->traceBuff[1]++;
			}
			else if(rxData == ',')
			{
				uart->rxStep = STEP2;
				uart->traceBuff[2]++;
			}
			else
			{
				uart->rxStep = STEP0;
			}

		break;

		case STEP2:
			if('0' <= rxData && rxData <= '9')
			{
				rxData = rxData -'0';
				uart->rxCmdData *= 10;
				uart->rxCmdData += rxData;
				uart->traceBuff[3]++;
			}
			else if(rxData == '-')//must start
			{
				uart->minusFlag = 1;
			}
			else if(rxData == ']')
			{
				if(uart->minusFlag)
				{
					uart->minusFlag = 0;
					uart->rxCmdData *= -1;
				}
				uart->rxCmdChk |= (1<< uart->rxRingCnt);
				uart->rxRingBuff[uart->rxRingCnt][IDX_RX_CMD] = uart->rxCmdAdd;
				uart->rxRingBuff[uart->rxRingCnt][IDX_RX_DATA] = uart->rxCmdData;
				uart->rxRingCnt++;
				uart->rxRingCnt %= RX_BUFF_SIZE;
				uart->traceBuff[4]++;
				uart->rxStep = STEP0;
			}
			else
			{
				uart->rxStep = STEP0;
			}
		break;


	}
}

static void UART1_RxRestart(void)
{
    // 1) ���� �ߴ�/���� �ʱ�ȭ
    (void)HAL_UART_AbortReceive_IT(&huart1);

    // 2) ���� �÷��� ���� (ORE/FE/NE/PE ��)
    __HAL_UART_CLEAR_OREFLAG(&huart1);
    __HAL_UART_CLEAR_FEFLAG(&huart1);
    __HAL_UART_CLEAR_NEFLAG(&huart1);
    __HAL_UART_CLEAR_PEFLAG(&huart1);

    // 3) IDLE �� ���� ���µ� ����(����)
    __HAL_UART_CLEAR_IDLEFLAG(&huart1);

    // 4) RX ���ͷ�Ʈ �簡��
    __HAL_UART_ENABLE_IT(&huart1, UART_IT_RXNE);
    __HAL_UART_ENABLE_IT(&huart1, UART_IT_ERR);

    // 5) ���� �����?
    (void)HAL_UART_Receive_IT(&huart1, Rx_data1, 1);
}

static void UART2_RxRestart(void)
{
    // 1) ���� �ߴ�/���� �ʱ�ȭ
    (void)HAL_UART_AbortReceive_IT(&huart2);

    // 2) ���� �÷��� ���� (ORE/FE/NE/PE ��)
    __HAL_UART_CLEAR_OREFLAG(&huart2);
    __HAL_UART_CLEAR_FEFLAG(&huart2);
    __HAL_UART_CLEAR_NEFLAG(&huart2);
    __HAL_UART_CLEAR_PEFLAG(&huart2);

    // 3) IDLE �� ���� ���µ� ����(����)
    __HAL_UART_CLEAR_IDLEFLAG(&huart2);

    // 4) RX ���ͷ�Ʈ �簡��
    __HAL_UART_ENABLE_IT(&huart2, UART_IT_RXNE);
    __HAL_UART_ENABLE_IT(&huart2, UART_IT_ERR);

    // 5) ���� �����?
    (void)HAL_UART_Receive_IT(&huart2, Rx_data2, 1);
}

static void UART3_RxRestart(void)
{
    // 1) ���� �ߴ�/���� �ʱ�ȭ
    (void)HAL_UART_AbortReceive_IT(&huart3);

    // 2) ���� �÷��� ���� (ORE/FE/NE/PE ��)
    __HAL_UART_CLEAR_OREFLAG(&huart3);
    __HAL_UART_CLEAR_FEFLAG(&huart3);
    __HAL_UART_CLEAR_NEFLAG(&huart3);
    __HAL_UART_CLEAR_PEFLAG(&huart3);

    // 3) IDLE �� ���� ���µ� ����(����)
    __HAL_UART_CLEAR_IDLEFLAG(&huart3);

    // 4) RX ���ͷ�Ʈ �簡��
    __HAL_UART_ENABLE_IT(&huart3, UART_IT_RXNE);
    __HAL_UART_ENABLE_IT(&huart3, UART_IT_ERR);

    // 5) ���� �����?
    (void)HAL_UART_Receive_IT(&huart3, Rx_data3, 1);
}


static void UART4_RxRestart(void)
{
    // 1) ���� �ߴ�/���� �ʱ�ȭ
    (void)HAL_UART_AbortReceive_IT(&huart4);

    // 2) ���� �÷��� ���� (ORE/FE/NE/PE ��)
    __HAL_UART_CLEAR_OREFLAG(&huart4);
    __HAL_UART_CLEAR_FEFLAG(&huart4);
    __HAL_UART_CLEAR_NEFLAG(&huart4);
    __HAL_UART_CLEAR_PEFLAG(&huart4);

    // 3) IDLE �� ���� ���µ� ����(����)
    __HAL_UART_CLEAR_IDLEFLAG(&huart4);

    // 4) RX ���ͷ�Ʈ �簡��
    __HAL_UART_ENABLE_IT(&huart4, UART_IT_RXNE);
    __HAL_UART_ENABLE_IT(&huart4, UART_IT_ERR);

    // 5) ���� �����?
    (void)HAL_UART_Receive_IT(&huart4, Rx_data4, 1);
}


static void UART5_RxRestart(void)
{
    // 1) ���� �ߴ�/���� �ʱ�ȭ
    (void)HAL_UART_AbortReceive_IT(&huart5);

    // 2) ���� �÷��� ���� (ORE/FE/NE/PE ��)
    __HAL_UART_CLEAR_OREFLAG(&huart5);
    __HAL_UART_CLEAR_FEFLAG(&huart5);
    __HAL_UART_CLEAR_NEFLAG(&huart5);
    __HAL_UART_CLEAR_PEFLAG(&huart5);

    // 3) IDLE �� ���� ���µ� ����(����)
    __HAL_UART_CLEAR_IDLEFLAG(&huart5);

    // 4) RX ���ͷ�Ʈ �簡��
    __HAL_UART_ENABLE_IT(&huart5, UART_IT_RXNE);
    __HAL_UART_ENABLE_IT(&huart5, UART_IT_ERR);

    // 5) ���� �����?
    (void)HAL_UART_Receive_IT(&huart5, Rx_data5, 1);
}

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{

	 if (huart == &huart1)//debug
	 {
		HAL_UART_Receive_IT(&huart1, Rx_data1, 1);
		Uart_RxBuff_View(&m_uart1, Rx_data1[0]);
		Uart_Simple_Rx_Passing(&m_uart1, Rx_data1[0]);

	 }
	 else if (huart == &huart2)
	 {
		HAL_UART_Receive_IT(&huart2, Rx_data2, 1);
		Uart_RxBuff_View(&m_uart2, Rx_data2[0]);
		Uart_Simple_Rx_Passing(&m_uart2, Rx_data2[0]);
	 }
	 else if (huart == &huart3)
	 {
		HAL_UART_Receive_IT(&huart3, Rx_data3, 1);
		Uart_RxBuff_View(&m_uart3, Rx_data3[0]);
		Uart3_Passing(Rx_data3[0]);
	 }
	 else if (huart == &huart4)
	 {
		HAL_UART_Receive_IT(&huart4, Rx_data4, 1);
		Uart_RxBuff_View(&m_uart4, Rx_data4[0]);
		Rx_RF_Get(Rx_data4[0]);//

	 }
	 else if (huart == &huart5)
	 {
		HAL_UART_Receive_IT(&huart5, Rx_data5, 1);
		Uart_RxBuff_View(&m_uart5, Rx_data5[0]);
		Uart_Simple_Rx_Passing(&m_uart5, Rx_data5[0]);
	 }

}


uint16_t uart1ErrCnt, uart2ErrCnt, uart3ErrCnt, uart4ErrCnt, uart5ErrCnt;
void HAL_UART_ErrorCallback(UART_HandleTypeDef *huart)
{
    if(huart->Instance == USART1)
    {
    	uart1ErrCnt++;
        UART1_RxRestart();
    }

    if(huart->Instance == USART2)
    {
    	uart2ErrCnt++;
    	UART2_RxRestart();
    }
    if(huart->Instance == USART3)
    {
    	uart3ErrCnt++;
    	UART3_RxRestart();
    }
    if(huart->Instance == UART4)
    {
    	uart4ErrCnt++;
    	UART4_RxRestart();
    }
    if(huart->Instance == UART5)
    {
    	uart5ErrCnt++;
    	UART5_RxRestart();
    }

}

void HAL_UART_TxCpltCallback(UART_HandleTypeDef *huart)//485
{
	if(huart == &huart2)
	{
//		HAL_GPIO_WritePin(RS485_EN_GPIO_Port, RS485_EN_Pin, GPIO_PIN_RESET);//485
	}

}






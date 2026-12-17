


#include "hifu_ctrl.h"
uint8_t testExpFlag;
RF_T m_rf;
EEPROM_T m_eep;
HAND_T m_hand1;
int tranduOut = 6;
int qsortBuff[5] = {0,};
int qsort10Buff[10] = {0,};


void Rf_TD_BHB004_Table_260212()//260212
{
	//BHB004
	m_eep.rfFrqBuff[0] = 0;
	m_eep.rfFrqBuff[1] = 11342;
	m_eep.rfFrqBuff[2] = 11367;
	m_eep.rfFrqBuff[3] = 11302;
	m_eep.rfFrqBuff[4] = 11345;
	m_eep.rfFrqBuff[5] = 11372;
	m_eep.rfFrqBuff[6] = 11352;
	m_eep.rfFrqBuff[7] = 11380;

#if 0//OLD BOARD
		m_eep.rfWattBuff[10] = 150 ; //1.0w
		m_eep.rfWattBuff[21] = 152 ; //1.0w
		m_eep.rfWattBuff[32] = 154 ; //1.0w
		m_eep.rfWattBuff[43] = 160 ; //1.0w
		m_eep.rfWattBuff[54] = 162 ; //1.0w
		m_eep.rfWattBuff[65] = 158 ; //1.0w
		m_eep.rfWattBuff[76] = 156 ; //1.0w
#else//NEW BOARD
		m_eep.rfWattBuff[0] = 0 ;
		m_eep.rfWattBuff[1] = 66 ; // 10
		m_eep.rfWattBuff[2] = 114; // 20
		m_eep.rfWattBuff[3] = 150; // 30
		m_eep.rfWattBuff[4] = 180; // 40
		m_eep.rfWattBuff[5] = 212; // 50
		m_eep.rfWattBuff[6] = 238; // 60
		m_eep.rfWattBuff[7] = 262; // 70
		m_eep.rfWattBuff[8] = 286; // 80
		m_eep.rfWattBuff[9] = 308; // 90
		m_eep.rfWattBuff[10] = 328;//100
		m_eep.rfWattBuff[11] = 380;// 110

		m_eep.rfWattBuff[12] = 66 ; // 10
		m_eep.rfWattBuff[13] = 116; // 20
		m_eep.rfWattBuff[14] = 154; // 30
		m_eep.rfWattBuff[15] = 190; // 40
		m_eep.rfWattBuff[16] = 222; // 50
		m_eep.rfWattBuff[17] = 248; // 60
		m_eep.rfWattBuff[18] = 274; // 70
		m_eep.rfWattBuff[19] = 296; // 80
		m_eep.rfWattBuff[20] = 318; // 90
		m_eep.rfWattBuff[21] = 338; // 100
		m_eep.rfWattBuff[22] = 380; // 110

		m_eep.rfWattBuff[23] = 76 ; // 10
		m_eep.rfWattBuff[24] = 126; // 20
		m_eep.rfWattBuff[25] = 160; // 30
		m_eep.rfWattBuff[26] = 196; // 40
		m_eep.rfWattBuff[27] = 226; // 50
		m_eep.rfWattBuff[28] = 258; // 60
		m_eep.rfWattBuff[29] = 280; // 70
		m_eep.rfWattBuff[30] = 302; // 80
		m_eep.rfWattBuff[31] = 326; // 90
		m_eep.rfWattBuff[32] = 348; // 100
		m_eep.rfWattBuff[33] = 380; // 110

		m_eep.rfWattBuff[34] = 64 ; // 10
		m_eep.rfWattBuff[35] = 114; // 20
		m_eep.rfWattBuff[36] = 148; // 30
		m_eep.rfWattBuff[37] = 184; // 40
		m_eep.rfWattBuff[38] = 212; // 50
		m_eep.rfWattBuff[39] = 240; // 60
		m_eep.rfWattBuff[40] = 266; // 70
		m_eep.rfWattBuff[41] = 290; // 80
		m_eep.rfWattBuff[42] = 310; // 90
		m_eep.rfWattBuff[43] = 332; // 100
		m_eep.rfWattBuff[44] = 380; // 110

		m_eep.rfWattBuff[45] = 62 ; // 10
		m_eep.rfWattBuff[46] = 110; // 20
		m_eep.rfWattBuff[47] = 156; // 30
		m_eep.rfWattBuff[48] = 194; // 40
		m_eep.rfWattBuff[49] = 218; // 50
		m_eep.rfWattBuff[50] = 246; // 60
		m_eep.rfWattBuff[51] = 272; // 70
		m_eep.rfWattBuff[52] = 294; // 80
		m_eep.rfWattBuff[53] = 314; // 90
		m_eep.rfWattBuff[54] = 338; // 100
		m_eep.rfWattBuff[55] = 380; // 110

		m_eep.rfWattBuff[56] = 64 ; // 10
		m_eep.rfWattBuff[57] = 116; // 20
		m_eep.rfWattBuff[58] = 152; // 30
		m_eep.rfWattBuff[59] = 190; // 40
		m_eep.rfWattBuff[60] = 216; // 50
		m_eep.rfWattBuff[61] = 244; // 60
		m_eep.rfWattBuff[62] = 268; // 70
		m_eep.rfWattBuff[63] = 292; // 80
		m_eep.rfWattBuff[64] = 312; // 90
		m_eep.rfWattBuff[65] = 334; // 100
		m_eep.rfWattBuff[66] = 380;// 110

		m_eep.rfWattBuff[67] = 66 ; // 10
		m_eep.rfWattBuff[68] = 114; // 20
		m_eep.rfWattBuff[69] = 156; // 30
		m_eep.rfWattBuff[70] = 192; // 40
		m_eep.rfWattBuff[71] = 218; // 50
		m_eep.rfWattBuff[72] = 248; // 60
		m_eep.rfWattBuff[73] = 272; // 70
		m_eep.rfWattBuff[74] = 296; // 80
		m_eep.rfWattBuff[75] = 320; // 90
		m_eep.rfWattBuff[76] = 344; // 100
		m_eep.rfWattBuff[77] = 380; // 110

#endif


}

void Rf_Init()
{
//	HP1_Pwr_ON();
	m_rf.pluseOn = 0;
	m_rf.pluseLevel = PWM_PRE_LEVEL;
	RF_Pulse_Signal_GPIO_Port_L();
	HAL_Delay(1500);
	RF_Pwr_ON();
	m_rf.frqQ = AUTO_FRQ_MIN;
	m_rf.tranduEnd = 6;
	for(int i =0 ;i < 7;i++)
	{
		m_eep.rfWattBuff[11*(i+1)] = 321 ;//1.1w not Use
		Tx_Hand1_Msg(CMD_TRANDU1_WATT005+(11*i), 321); //�ӽ�
	}



}
void Hand_Init()//
{
}





void LCD_Init()
{
	m_rf.energy = 30;
	m_rf.pulseDuration = 50;
	m_rf.postCooling = 5;
	m_rf.preCooling = 5;
	m_rf.PulseOption = 2;
	m_rf.interval = 5;
	m_rf.currentShot = 0;
	m_rf.totaEnergy = 0;
	m_rf.totaEnergyTd = 0;
	m_rf.intervalAuto = 5;

	Tx_LCD_Msg(CMD_ENERGY, m_rf.energy);
	Tx_LCD_Msg(CMD_PULSE_DURATION, m_rf.pulseDuration);
	Tx_LCD_Msg(CMD_POST_COOLING, m_rf.postCooling);
	Tx_LCD_Msg(CMD_PRE_COOLING, m_rf.preCooling);
	Tx_LCD_Msg(CMD_TEST_PULSE, m_rf.PulseOption);
	Tx_LCD_Msg(CMD_INTERVAL_AUTO, m_rf.intervalAuto);

	Tx_LCD_Msg(CMD_CURRENT_SHOT, m_rf.currentShot);
	Tx_LCD_Msg(CMD_TOTAL_JOULE, m_rf.totaEnergy);
	Tx_LCD_Msg(CMD_TOTAL_JOULE_TD, m_rf.totaEnergyTd);
	Tx_LCD_Msg(CMD_HAND_FOOT, m_rf.switchHandFoot);
	Tx_LCD_Msg(CMD_REMIND_SHOT, m_eep.remainingShotNum);
	Tx_LCD_Msg(CMD_LCD_STATUS, STATUS_STNBY);
	Tx_LCD_Msg(CMD_RF_AREA_SEL, m_rf.rfAreaMode);
	Tx_Hand1_Msg(CMD_RF_AREA_SEL, m_rf.rfAreaMode);
//	Tx_Hand1_Msg(CMD_NTC_NUM_0, 4);//TEMP 4


	m_rf.preCooltimeOut = PRECOOL_TIMEOUT;
	m_rf.vibeOn = 1;
	m_rf.vibeLevel = 2;
	m_eep.saveFlag = 1;

}

void RF_Watt_Fix_Calculate(int watt)
{
	int wattM, wattS;
	int gap;

	wattM = watt/10;
	wattS = (watt%10)/2;

	for(int i =0 ;i < 7; i++)
	{
		m_rf.rfwattBuff[i] = m_eep.rfWattBuff[wattM+(i*11)];

		if(wattS != 0)
		{
			gap = (m_eep.rfWattBuff[wattM+(i*11)+1] - m_eep.rfWattBuff[wattM+(i*11)])/5;
			m_rf.rfwattBuff[i] += (gap*wattS);
		}
	}
}

void RF_Watt_All_Calculate()
{
	float wattF;
	int wattI;
	int wattM, wattS;
	int gap;
	wattF = ((float)m_rf.energy /(float)m_rf.pulseDuration);

	wattI = (int)(wattF * 100.0);
	if(wattI>100) wattI = 100;
	if((wattI%2) != 0)wattI--;

	m_rf.watt = wattI;

	wattM = wattI/10;
	wattS = (wattI%10)/2;

	for(int i =0 ;i < 7; i++)
	{
		m_rf.rfwattBuff[i] = m_eep.rfWattBuff[wattM+(i*11)];

		if(wattS != 0)
		{
			gap = (m_eep.rfWattBuff[wattM+(i*11)+1] - m_eep.rfWattBuff[wattM+(i*11)])/5;
			m_rf.rfwattBuff[i] += (gap*wattS);
		}
	}


	if((m_rf.rfAreaMode == IDX_RF_AREA_3) || (m_rf.rfAreaMode == IDX_RF_AREA_3_FIX))
	{
		m_rf.rfwattBuff[0] = 0;
		m_rf.rfwattBuff[1] = 0;
		m_rf.rfwattBuff[2] = 0;
		m_rf.rfwattBuff[3] = 0;
	}

}


void RF_Frq_All_Calculate()
{

	for(int i =0 ;i < 7;i++)
	{
		m_rf.rfFrqBuff[i] = m_eep.rfFrqBuff[i+1];
	}
}

void Tx_RF_GenStatus_Check()
{

	uint8_t len = 0;

	len = RF_NUM_FIX+1;
	m_rf.txBuff[RF_INDEX_STX] = STX;
	m_rf.txBuff[RF_INDEX_LEN] = len;
	m_rf.txBuff[RF_INDEX_ADDR] = 'B';//���ʷ����� B, �ý��� b
	m_rf.txBuff[RF_INDEX_CMD] = GEN_STATUS_CHECK;

	m_rf.txBuff[RF_INDEX_DATA] = 0x00;


	for(int i =0 ;i <= RF_INDEX_DATA ;i++)
	{
		m_rf.txBuff[RF_INDEX_DATA+1] ^= m_rf.txBuff[i];
	}

	m_rf.txBuff[RF_INDEX_DATA+2] = ETX;
	Tx_RF_Msg(m_rf.txBuff, len);
	memset(m_rf.txBuff, 0, 30);

}
void Tx_RF_Version_Check()
{

	uint8_t len = 0;

	len = RF_NUM_FIX+1;
	m_rf.txBuff[RF_INDEX_STX] = STX;
	m_rf.txBuff[RF_INDEX_LEN] = len;
	m_rf.txBuff[RF_INDEX_ADDR] = 'B';//���ʷ����� B, �ý��� b
	m_rf.txBuff[RF_INDEX_CMD] = GEN_GET_VERSION;

	m_rf.txBuff[RF_INDEX_DATA] = 0x00;


	for(int i =0 ;i <= RF_INDEX_DATA ;i++)
	{
		m_rf.txBuff[RF_INDEX_DATA+1] ^= m_rf.txBuff[i];
	}

	m_rf.txBuff[RF_INDEX_DATA+2] = ETX;
	Debug_View("[TX_RF] Version Check\r\n");
	Tx_RF_Msg(m_rf.txBuff, len);
	memset(m_rf.txBuff, 0, 30);

}

void Tx_RF_FeedBack_Check(uint8_t mode)
{

	uint8_t len = 0;
	m_rf.FBmode = mode;

	len = RF_NUM_FIX + 1;
	m_rf.txBuff[RF_INDEX_STX] = STX;
	m_rf.txBuff[RF_INDEX_LEN] = len;
	m_rf.txBuff[RF_INDEX_ADDR] = 'B';//���ʷ����� B, �ý��� b
	m_rf.txBuff[RF_INDEX_CMD] = GEN_RF_VOLTAGE_REQ;

	m_rf.txBuff[RF_INDEX_DATA] = 0x00;


	for(int i =0 ;i <= RF_INDEX_DATA ;i++)
	{
		m_rf.txBuff[RF_INDEX_DATA+1] ^= m_rf.txBuff[i];
	}

	m_rf.txBuff[RF_INDEX_DATA+2] = ETX;
//	Debug_Tx_FeedBack_Check_Printf();
	Tx_RF_Msg(m_rf.txBuff, len);
	memset(m_rf.txBuff, 0, 30);

}
void Tx_RF_FeedBack_Filter_V_Check()
{

	uint8_t len = 0;

	len = RF_NUM_FIX + 1;
	m_rf.txBuff[RF_INDEX_STX] = STX;
	m_rf.txBuff[RF_INDEX_LEN] = len;
	m_rf.txBuff[RF_INDEX_ADDR] = 'B';//���ʷ����� B, �ý��� b
	m_rf.txBuff[RF_INDEX_CMD] = GEN_RF_FILLTER_VOLTAGE_REQ;

	m_rf.txBuff[RF_INDEX_DATA] = 0x00;


	for(int i =0 ;i <= RF_INDEX_DATA ;i++)
	{
		m_rf.txBuff[RF_INDEX_DATA+1] ^= m_rf.txBuff[i];
	}

	m_rf.txBuff[RF_INDEX_DATA+2] = ETX;
//	Debug_Tx_FeedBack_Check_Printf();
	Tx_RF_Msg(m_rf.txBuff, len);
	memset(m_rf.txBuff, 0, 30);

}
void Tx_RF_FeedBack_Filter_Curnt_Check()
{

	uint8_t len = 0;

	len = RF_NUM_FIX + 1;
	m_rf.txBuff[RF_INDEX_STX] = STX;
	m_rf.txBuff[RF_INDEX_LEN] = len;
	m_rf.txBuff[RF_INDEX_ADDR] = 'B';//���ʷ����� B, �ý��� b
	m_rf.txBuff[RF_INDEX_CMD] = GEN_RF_FILLTER_CURRNT_REQ;

	m_rf.txBuff[RF_INDEX_DATA] = 0x00;


	for(int i =0 ;i <= RF_INDEX_DATA ;i++)
	{
		m_rf.txBuff[RF_INDEX_DATA+1] ^= m_rf.txBuff[i];
	}

	m_rf.txBuff[RF_INDEX_DATA+2] = ETX;
//	Debug_Tx_FeedBack_Check_Printf();
	Tx_RF_Msg(m_rf.txBuff, len);
	memset(m_rf.txBuff, 0, 30);

}



void Tx_RF_FRQ_Module(uint8_t ch, uint16_t frequency)
{

	uint8_t len = 0;

	len = RF_NUM_FIX + 3;
	m_rf.txBuff[RF_INDEX_STX] = STX;
	m_rf.txBuff[RF_INDEX_LEN] = len;
	m_rf.txBuff[RF_INDEX_ADDR] = 'B';//���ʷ����� B, �ý��� b
	m_rf.txBuff[RF_INDEX_CMD] = GEN_FREQ_SET;

	m_rf.txBuff[RF_INDEX_DATA] = ch+1;
	m_rf.txBuff[RF_INDEX_DATA+1] = (frequency>>8)&0xff;
	m_rf.txBuff[RF_INDEX_DATA+2] = (frequency)&0xff;


	for(int i =0 ;i <= RF_INDEX_DATA+2 ;i++)
	{
		m_rf.txBuff[RF_INDEX_DATA+3] ^= m_rf.txBuff[i];
	}
	m_rf.txBuff[RF_INDEX_DATA+4] = ETX;
	Debug_Tx_RF_Frq_Printf(ch+1, frequency);
	Tx_RF_Msg(m_rf.txBuff, len);
	memset(m_rf.txBuff, 0, 30);

}




void Tx_RF_Watt_Module(uint8_t ch, uint16_t watt)
{

	uint8_t len = 0;

	len = RF_NUM_FIX + 3;
	m_rf.txBuff[RF_INDEX_STX] = STX;
	m_rf.txBuff[RF_INDEX_LEN] = len;
	m_rf.txBuff[RF_INDEX_ADDR] = 'B';//���ʷ����� B, �ý��� b
	m_rf.txBuff[RF_INDEX_CMD] = GEN_OUTPUT_SET;

	m_rf.txBuff[RF_INDEX_DATA] = ch+1;
	m_rf.txBuff[RF_INDEX_DATA+1] = (watt>>8)&0xff;
	m_rf.txBuff[RF_INDEX_DATA+2] = (watt)&0xff;


	for(int i =0 ;i <= RF_INDEX_DATA+2 ;i++)
	{
		m_rf.txBuff[RF_INDEX_DATA+3] ^= m_rf.txBuff[i];
	}

	m_rf.txBuff[RF_INDEX_DATA+4] = ETX;
	Debug_Tx_RF_Watt_Printf(ch+1, watt);
	Tx_RF_Msg(m_rf.txBuff, len);
	memset(m_rf.txBuff, 0, 30);

}




void Tx_RF_FRQ_ALL_Module( )
{

	uint8_t len = 0;

	len = RF_NUM_FIX + 16;
	m_rf.txBuff[RF_INDEX_STX] = STX;
	m_rf.txBuff[RF_INDEX_LEN] = len;
	m_rf.txBuff[RF_INDEX_ADDR] = 'B';//���ʷ����� B, �ý��� b
	m_rf.txBuff[RF_INDEX_CMD] = ALL_CH_FREQ_SET;

	RF_Frq_All_Calculate();


	m_rf.txBuff[RF_INDEX_DATA+0] = (m_rf.rfFrqBuff[RF_FRQ_CH0]>>8)&0xff;
	m_rf.txBuff[RF_INDEX_DATA+1] = (m_rf.rfFrqBuff[RF_FRQ_CH0])&0xff;

	m_rf.txBuff[RF_INDEX_DATA+2] = (m_rf.rfFrqBuff[RF_FRQ_CH1]>>8)&0xff;
	m_rf.txBuff[RF_INDEX_DATA+3] = (m_rf.rfFrqBuff[RF_FRQ_CH1])&0xff;

	m_rf.txBuff[RF_INDEX_DATA+4] = (m_rf.rfFrqBuff[RF_FRQ_CH2]>>8)&0xff;
	m_rf.txBuff[RF_INDEX_DATA+5] = (m_rf.rfFrqBuff[RF_FRQ_CH2])&0xff;

	m_rf.txBuff[RF_INDEX_DATA+6] = (m_rf.rfFrqBuff[RF_FRQ_CH3]>>8)&0xff;
	m_rf.txBuff[RF_INDEX_DATA+7] = (m_rf.rfFrqBuff[RF_FRQ_CH3])&0xff;

	m_rf.txBuff[RF_INDEX_DATA+8] = (m_rf.rfFrqBuff[RF_FRQ_CH4]>>8)&0xff;
	m_rf.txBuff[RF_INDEX_DATA+9] = (m_rf.rfFrqBuff[RF_FRQ_CH4])&0xff;

	m_rf.txBuff[RF_INDEX_DATA+10] = (m_rf.rfFrqBuff[RF_FRQ_CH5]>>8)&0xff;
	m_rf.txBuff[RF_INDEX_DATA+11] = (m_rf.rfFrqBuff[RF_FRQ_CH5])&0xff;

	m_rf.txBuff[RF_INDEX_DATA+12] = (m_rf.rfFrqBuff[RF_FRQ_CH6]>>8)&0xff;
	m_rf.txBuff[RF_INDEX_DATA+13] = (m_rf.rfFrqBuff[RF_FRQ_CH6])&0xff;

	m_rf.txBuff[RF_INDEX_DATA+14] = (m_rf.rfFrqBuff[RF_FRQ_CH6]>>8)&0xff;
	m_rf.txBuff[RF_INDEX_DATA+15] = (m_rf.rfFrqBuff[RF_FRQ_CH6])&0xff;

	for(int i =0 ;i <= RF_INDEX_DATA+15 ;i++)
	{
		m_rf.txBuff[RF_INDEX_DATA+16] ^= m_rf.txBuff[i];
	}
	m_rf.txBuff[RF_INDEX_DATA+17] = ETX;
	Debug_Tx_RF_All_Frq_Printf();
	Tx_RF_Msg(m_rf.txBuff, len);
	memset(m_rf.txBuff, 0, 30);

}




void Tx_RF_Watt_ALL_Module_Force(uint16_t da)
{
	if(da>400) da = 400;

	uint8_t len = 0;
	uint8_t daH = (da>>8)&0xff;
	uint8_t daL = (da)&0xff;
	uint8_t point3 = da%10;
	ddTimeStart1(); //wndksdebug
	len = RF_NUM_FIX + 16;
	m_rf.txBuff[RF_INDEX_STX] = STX;
	m_rf.txBuff[RF_INDEX_LEN] = len;
	m_rf.txBuff[RF_INDEX_ADDR] = 'B';//���ʷ����� B, �ý��� b
	m_rf.txBuff[RF_INDEX_CMD] = ALL_CH_OUTPUT_SET;

	m_rf.txBuff[RF_INDEX_DATA+0] = daH;
	m_rf.txBuff[RF_INDEX_DATA+1] = daL;

	m_rf.txBuff[RF_INDEX_DATA+2] = daH;
	m_rf.txBuff[RF_INDEX_DATA+3] = daL;

	m_rf.txBuff[RF_INDEX_DATA+4] = daH;
	m_rf.txBuff[RF_INDEX_DATA+5] = daL;

	if(point3 ==3)
	{
		daH = 0;
		daL = 0;
	}
	m_rf.txBuff[RF_INDEX_DATA+6] = daH;
	m_rf.txBuff[RF_INDEX_DATA+7] = daL;

	m_rf.txBuff[RF_INDEX_DATA+8] = daH;
	m_rf.txBuff[RF_INDEX_DATA+9] = daL;

	m_rf.txBuff[RF_INDEX_DATA+10] = daH;
	m_rf.txBuff[RF_INDEX_DATA+11] = daL;

	m_rf.txBuff[RF_INDEX_DATA+12] = daH;
	m_rf.txBuff[RF_INDEX_DATA+13] = daL;

	m_rf.txBuff[RF_INDEX_DATA+14] = 0;
	m_rf.txBuff[RF_INDEX_DATA+15] = 0;


	for(int i =0 ;i <= RF_INDEX_DATA+15 ;i++)
	{
		m_rf.txBuff[RF_INDEX_DATA+16] ^= m_rf.txBuff[i];
	}
	m_rf.txBuff[RF_INDEX_DATA+17] = ETX;
	Debug_View("Common Watt : %u\r\n",da);
	Tx_RF_Msg(m_rf.txBuff, len);
	memset(m_rf.txBuff, 0, 30);
	ddTimeEnd1(); //wndksdebug

}




void Tx_RF_Watt_ALL_Module( )
{

	uint8_t len = 0;
	ddTimeStart1(); //wndksdebug
	len = RF_NUM_FIX + 16;
	m_rf.txBuff[RF_INDEX_STX] = STX;
	m_rf.txBuff[RF_INDEX_LEN] = len;
	m_rf.txBuff[RF_INDEX_ADDR] = 'B';//���ʷ����� B, �ý��� b
	m_rf.txBuff[RF_INDEX_CMD] = ALL_CH_OUTPUT_SET;


	m_rf.txBuff[RF_INDEX_DATA+0] = (m_rf.rfwattBuff[RF_WATT_CH0]>>8)&0xff;
	m_rf.txBuff[RF_INDEX_DATA+1] = (m_rf.rfwattBuff[RF_WATT_CH0])&0xff;

	m_rf.txBuff[RF_INDEX_DATA+2] = (m_rf.rfwattBuff[RF_WATT_CH1]>>8)&0xff;
	m_rf.txBuff[RF_INDEX_DATA+3] = (m_rf.rfwattBuff[RF_WATT_CH1])&0xff;

	m_rf.txBuff[RF_INDEX_DATA+4] = (m_rf.rfwattBuff[RF_WATT_CH2]>>8)&0xff;
	m_rf.txBuff[RF_INDEX_DATA+5] = (m_rf.rfwattBuff[RF_WATT_CH2])&0xff;

	m_rf.txBuff[RF_INDEX_DATA+6] = (m_rf.rfwattBuff[RF_WATT_CH3]>>8)&0xff;
	m_rf.txBuff[RF_INDEX_DATA+7] = (m_rf.rfwattBuff[RF_WATT_CH3])&0xff;

	m_rf.txBuff[RF_INDEX_DATA+8] = (m_rf.rfwattBuff[RF_WATT_CH4]>>8)&0xff;
	m_rf.txBuff[RF_INDEX_DATA+9] = (m_rf.rfwattBuff[RF_WATT_CH4])&0xff;

	m_rf.txBuff[RF_INDEX_DATA+10] = (m_rf.rfwattBuff[RF_WATT_CH5]>>8)&0xff;
	m_rf.txBuff[RF_INDEX_DATA+11] = (m_rf.rfwattBuff[RF_WATT_CH5])&0xff;

	m_rf.txBuff[RF_INDEX_DATA+12] = (m_rf.rfwattBuff[RF_WATT_CH6]>>8)&0xff;
	m_rf.txBuff[RF_INDEX_DATA+13] = (m_rf.rfwattBuff[RF_WATT_CH6])&0xff;

	m_rf.txBuff[RF_INDEX_DATA+14] = 0;
	m_rf.txBuff[RF_INDEX_DATA+15] = 0;


	for(int i =0 ;i <= RF_INDEX_DATA+15 ;i++)
	{
		m_rf.txBuff[RF_INDEX_DATA+16] ^= m_rf.txBuff[i];
	}
	m_rf.txBuff[RF_INDEX_DATA+17] = ETX;
	Debug_Tx_RF_All_Watt_Printf();
	Tx_RF_Msg(m_rf.txBuff, len);
	memset(m_rf.txBuff, 0, 30);
	ddTimeEnd1(); //wndksdebug

}






void TX_RF_Max_Ontime_Set()
{
	uint8_t len;

	len = RF_NUM_FIX + 2;
	m_rf.txBuff[RF_INDEX_STX] = STX;
	m_rf.txBuff[RF_INDEX_LEN] = len;
	m_rf.txBuff[RF_INDEX_ADDR] = 'B';//���ʷ����� B, �ý��� b
	m_rf.txBuff[RF_INDEX_CMD] = GEN_MAX_ON_TIME_SET;

	m_rf.txBuff[RF_INDEX_DATA] = (MAX_ONTIME>>8)&0xff;
	m_rf.txBuff[RF_INDEX_DATA+1] = (MAX_ONTIME)&0xff;


	for(int i =0 ;i <= RF_INDEX_DATA+1 ;i++)
	{
		m_rf.txBuff[RF_INDEX_DATA+2] ^= m_rf.txBuff[i];
	}
	m_rf.txBuff[RF_INDEX_DATA+3] = ETX;
	Debug_Tx_RF_MaxOntime_Printf();
	Tx_RF_Msg(m_rf.txBuff, len);
	memset(m_rf.txBuff, 0, 30);
}


void Tx_RF_Watt_Zero_ALL_Module( )
{

	uint8_t len = 0;

	len = RF_NUM_FIX + 16;
	m_rf.txBuff[RF_INDEX_STX] = STX;
	m_rf.txBuff[RF_INDEX_LEN] = len;
	m_rf.txBuff[RF_INDEX_ADDR] = 'B';//���ʷ����� B, �ý��� b
	m_rf.txBuff[RF_INDEX_CMD] = ALL_CH_OUTPUT_SET;

 	m_rf.txBuff[RF_INDEX_DATA+0] = 0;
	m_rf.txBuff[RF_INDEX_DATA+1] = 0;

	m_rf.txBuff[RF_INDEX_DATA+2] = 0;
	m_rf.txBuff[RF_INDEX_DATA+3] = 0;

	m_rf.txBuff[RF_INDEX_DATA+4] = 0;
	m_rf.txBuff[RF_INDEX_DATA+5] = 0;

	m_rf.txBuff[RF_INDEX_DATA+6] = 0;
	m_rf.txBuff[RF_INDEX_DATA+7] = 0;

	m_rf.txBuff[RF_INDEX_DATA+8] = 0;
	m_rf.txBuff[RF_INDEX_DATA+9] = 0;

	m_rf.txBuff[RF_INDEX_DATA+10] = 0;
	m_rf.txBuff[RF_INDEX_DATA+11] = 0;

	m_rf.txBuff[RF_INDEX_DATA+12] = 0;
	m_rf.txBuff[RF_INDEX_DATA+13] = 0;

	m_rf.txBuff[RF_INDEX_DATA+14] = 0;
	m_rf.txBuff[RF_INDEX_DATA+15] = 0;

	for(int i =0 ;i <= RF_INDEX_DATA+15 ;i++)
	{
		m_rf.txBuff[RF_INDEX_DATA+16] ^= m_rf.txBuff[i];
	}
	m_rf.txBuff[RF_INDEX_DATA+17] = ETX;
	Debug_Tx_RF_All_Zero_Watt_Printf();
	Tx_RF_Msg(m_rf.txBuff, len);
	memset(m_rf.txBuff, 0, 30);

}


void Rx_RF_Get(uint8_t getData) // HAL_UART_RxCpltCallback ȣ��
{
	if(getData == STX)
	{
		if(m_rf.rxStart)
		{
			memcpy(m_rf.rxErrBuff, m_rf.rxBuff, m_rf.rxCnt);
			m_rf.rxErrCnt = m_rf.rxCnt;
		}
		m_rf.rxCnt = 0;
		m_rf.rxStart = 1;
		memset(m_rf.rxBuff, 0, sizeof(m_rf.rxBuff));
	}
	else if(getData == ETX)
	{
		if((m_rf.rxCnt>=5) && m_rf.rxStart)// ������ rx�����ʹ� �ּ� 5����Ʈ �̻��� ����
		{
			m_rf.rxEnd = 1;
		}
		else
		{
			m_rf.rxBuff[m_rf.rxCnt] = getData;
    		m_rf.rxCnt++;
			memcpy(m_rf.rxErrBuff, m_rf.rxBuff, m_rf.rxCnt);
			m_rf.rxErrCnt = m_rf.rxCnt;
			m_rf.rxCnt = 0;
			m_rf.rxStart = 0;
			m_rf.rxEnd = 0;
			memset(m_rf.rxBuff, 0, sizeof(m_rf.rxBuff));
			return;
		}
	}

	m_rf.rxBuff[m_rf.rxCnt] = getData;
	m_rf.rxCnt++;
	m_rf.rxCnt %= 50;// �ִ� rx���̴� 30�� ���������� 50�س���
	m_rf.liveChkCnt++;

	if(m_rf.rxStart && m_rf.rxEnd)
	{
		memcpy(m_rf.cpyRxBuff, m_rf.rxBuff, sizeof(m_rf.cpyRxBuff));
		m_rf.cpyRxCnt = m_rf.rxCnt;
		memset(m_rf.rxBuff, 0, sizeof(m_rf.rxBuff));
		m_rf.rxCnt = 0;
		m_rf.lastTimeStamp = 0;
	}

	//m_rf.lastTimeStamp = HAL_GetTick();
}

uint8_t RF_Buff_Chk() //mainȣ��
{
	uint8_t crc = 0;
	uint8_t len = m_rf.cpyRxCnt;
	for(int i =0 ;i < (len -2);i++) crc ^= m_rf.cpyRxBuff[i];

	if((m_rf.cpyRxBuff[RF_INDEX_STX] == STX) &&
	  (m_rf.cpyRxBuff[RF_INDEX_LEN] == len) &&
	  (m_rf.cpyRxBuff[RF_INDEX_ADDR] == 'b') &&
	  (m_rf.cpyRxBuff[len-2] == crc) &&
	  (m_rf.cpyRxBuff[len-1] == ETX)
	)
	{
		//	m_rf.cpyRxBuff m_rf.cpyRxCnt �Ľ�
		//�Ľ��� ������
		return 0;
	}
	else
	{
		Debug_Printf("Rf_DataErr",1);
		Debug_Rx_RF_Printf(m_rf.cpyRxBuff, m_rf.cpyRxCnt);
		return 1;
	}


}


void RF_Pwm_On()
{
	m_rf.pluseOn = 1;
	m_rf.pluseTimeStamp = HAL_GetTick();
	m_rf.fbTimeStamp = m_rf.pluseTimeStamp;
	Pulse_Trig_TimeSave();
	m_rf.pluseLevel = PWM_PRE_LEVEL;
	RF_Pulse_Signal_GPIO_Port_H();

}

void RF_eg_Exp_On(uint32_t expTime)
{
//	Debug_Printf_Value("RF_eg_Exp_On ",expTime,1);
	m_rf.egExpOn = 1;

	m_rf.pluseEgTimeStamp = HAL_GetTick();
	m_rf.pluseEnginerHigh = expTime;
	RF_Pulse_Signal_GPIO_Port_H();
}
void RF_eg_LCD_Exp_On(uint32_t expTime)
{
//	Debug_Printf_Value("RF_eg_Exp_On ",expTime,1);
	m_rf.egExpOn = 1;
	m_rf.egExpFb = 1;
	m_rf.pluseEgTimeStamp = HAL_GetTick();
	m_rf.pluseEnginerHigh = expTime;
	RF_Pulse_Signal_GPIO_Port_H();
}


void Pulse_Trig_TimeSave()
{
	m_rf.trigTemeStamp[m_rf.trigCnt++] = HAL_GetTick();
	m_rf.trigCnt %= 30;
}


void Exp_Total_Log()
{
	int timeGap;

	Debug_Printf(">>================================",1 );
	Debug_Printf_Value("Watt",m_rf.watt,1);
	Debug_View("Sec");

	if(m_rf.trigCnt>=2)
	{
		for(int i =0 ;i < m_rf.trigCnt-1;i++)
		{
			timeGap = m_rf.trigTemeStamp[i+1] -m_rf.trigTemeStamp[i];
			Debug_View("%d /", timeGap);


		}
	}
	memset(m_rf.trigTemeStamp, 0, sizeof(m_rf.trigTemeStamp));
	m_rf.trigCnt = 0;

#if 0
	for(int i =0 ;i < m_rf.getWattCnt;i++)
	{
		printf("[%d] Watt %u \r\n",i, m_rf.getWattBuff[i]);
	}
	memset(m_rf.getWattBuff, 0, sizeof(m_rf.getWattBuff));
	m_rf.getWattCnt = 0;
#endif

	Debug_Printf_Value("TotEng",m_rf.totaEnergy,1);
	Debug_Printf_Value("TotEngTd",m_rf.totaEnergyTd,1);

	Debug_Printf(">>================================",1 );

}


void RF_Pwm_Conter_Common(uint8_t pulseNum)
{
	if(m_rf.pluseOn)
	{
		switch (m_rf.pluseLevel)
		{
			case PWM_PRE_LEVEL:
				RF_Pulse_Signal_GPIO_Port_L();
				if(HAL_GetTick() - m_rf.pluseTimeStamp >= (m_rf.preCooling *TIME_100MS))
				{
					Pulse_Trig_TimeSave();
					m_rf.pluseTimeStamp = HAL_GetTick();
					m_rf.pluseLevel = PWM_H_LEVEL;
				}
			break;

			case PWM_H_LEVEL:
				RF_Pulse_Signal_GPIO_Port_H();
				if(HAL_GetTick() - m_rf.pluseTimeStamp >= ((float)m_rf.pulseDuration/pulseNum *TIME_100MS))
				{
					Pulse_Trig_TimeSave();
					m_rf.pluseTimeStamp = HAL_GetTick();
					m_rf.pulseCnt++;
					if(m_rf.pulseCnt == pulseNum)
					{
						m_rf.pluseLevel = PWM_POST_LEVEL;
						m_rf.pulseCnt = 0;
					}
					else
					{
						m_rf.pluseLevel = PWM_L_LEVEL;
					}

				}
			break;

			case PWM_L_LEVEL:
				m_rf.FBcnt = 0;
				m_rf.FBLow = 1;
				m_rf.FBstart = 1;
				if(m_rf.interval != 0)RF_Pulse_Signal_GPIO_Port_L();
				if(HAL_GetTick() - m_rf.pluseTimeStamp >= m_rf.interval*TIME_100MS)
				{
					Pulse_Trig_TimeSave();
					m_rf.pluseTimeStamp = HAL_GetTick();

					m_rf.pluseLevel = PWM_H_LEVEL;
//					m_rf.FBstart = 0;
				}
			break;

			case PWM_POST_LEVEL:
				RF_Pulse_Signal_GPIO_Port_L();
				if(HAL_GetTick() - m_rf.pluseTimeStamp >= m_rf.postCooling*TIME_100MS)
				{
					Pulse_Trig_TimeSave();

					m_rf.pluseLevel = PWM_H_LEVEL;
					m_rf.expEndFlag = 1;

					m_rf.pluseOn = 0;
				}
			break;

		}
	}
}

void RF_PWM_Force_Stop()
{
	if(m_rf.pluseOn)
	{
		m_rf.pluseOn = 0;
		Pulse_Trig_TimeSave();
		m_rf.pluseLevel = PWM_PRE_LEVEL;
		m_rf.readyFlag = READY_OFF;
		m_rf.expEndFlag = 0;
		m_rf.expStep = STEP0;
		m_rf.pulseCnt = 0;
		Tx_LCD_Msg(CMD_FORCE_STOP, 0);
		Tx_Hand1_Msg(CMD_FORCE_STOP, 0);
		Body_Led_Ctrl(BODY_LED_STANDBY);
		m_rf.stbyTimeStamp = HAL_GetTick();
	}
}
void RF_PWM_Force_Force_Stop()
{
	m_rf.pluseOn = 0;
	m_rf.treatStatus = STATUS_STNBY;
	m_rf.preStatus = STATUS_STNBY;
	RF_Pulse_Signal_GPIO_Port_L();
	Pulse_Trig_TimeSave();
	m_rf.pluseLevel = PWM_PRE_LEVEL;
	m_rf.readyFlag = READY_OFF;
	m_rf.expEndFlag = 0;
	m_rf.expStep = STEP0;
	m_rf.pulseCnt = 0;
	Tx_LCD_Msg(CMD_FORCE_STOP, 0);
	Tx_Hand1_Msg(CMD_FORCE_STOP, 0);
	Body_Led_Ctrl(BODY_LED_STANDBY);

	Tx_LCD_Msg(CMD_LCD_STATUS, STATUS_STNBY);
	Tx_Hand1_Msg(CMD_LCD_STATUS, STATUS_STNBY);
	m_rf.readyFlag = READY_OFF;
	Body_Led_Ctrl(BODY_LED_STANDBY);
	Debug_Printf("FORCE READY_OFF",1);
	m_rf.stbyTimeStamp = HAL_GetTick();
}

void RF_Eg_FB_Chk()
{
	if(m_rf.egExpOn)
	{
		if(m_rf.egExpFb && (HAL_GetTick()- m_rf.pluseEgTimeStamp > (m_rf.pluseEnginerHigh/2)))
		{

			Tx_RF_FeedBack_Check(FB_MODE_ENGI);
			m_rf.egExpFb = 0;
		}
	}

}
void RF_Eg_Exp_Conter()
{
	if(m_rf.egExpOn)
	{
		if(HAL_GetTick()- m_rf.pluseEgTimeStamp > m_rf.pluseEnginerHigh)
		{
			RF_Pulse_Signal_GPIO_Port_L();
			m_rf.egExpOn = 0;
			m_rf.expEndFlag = 1;
		}
	}
}

void Vibe_Time_Cal()
{
	float tempF;
	if(m_rf.PulseOption==1)
	{
		if(m_rf.pulseDuration>20) tempF = m_rf.pulseDuration - 20;
		else tempF = 0;

	}
	else
	{
		tempF = (m_rf.pulseDuration + (m_rf.PulseOption-1)*m_rf.interval);// 2/3 = 0.66
		tempF -=  ((float)m_rf.pulseDuration/m_rf.PulseOption);
	}

	tempF *= 100.0;
	uint16_t vibeOnPointTime = tempF;
	Tx_Hand1_Msg(CMD_DEBUG_VIBE, vibeOnPointTime);

}

void FB_Idel_Chk()
{
	uint8_t cnt1 = 0, cnt2 = 0;
	uint32_t sum1 = 0, sum2 = 0;
#if 0
	RF_eg_Exp_On(1000);
	HAL_Delay(800);
	m_rf.FBReTry = 0;
	Tx_RF_FeedBack_Check();
	if(m_rf.FBReTry)Tx_RF_FeedBack_Check();
	m_rf.FBReTry = 0;
#endif


	m_rf.FBtestCnt = 0;
	memset(m_rf.FBtestBuff, 0, sizeof(m_rf.FBtestBuff));
	RF_eg_Exp_On(1000);
	HAL_Delay(800);
	for(int i =0 ;i < 5;i++)
	{
		Tx_RF_FeedBack_Check(FB_MODE_IDEL);
	}
	for(int i =0 ;i < 2;i++)
	{
		Debug_View("<%d> : ",i);
		for(int j =0 ;j < 5;j++)
		{
			Debug_View("%u /", m_rf.FBtestBuff[j][i]);
		}
		Debug_View("\r\n");
	}

	for(int i =0 ;i < 5;i++)
	{
		if(m_rf.FBtestBuff[i][0])
		{
			cnt1++;
			sum1 += m_rf.FBtestBuff[i][0];
		}
		if(m_rf.FBtestBuff[i][1])
		{
			cnt2++;
			sum2 += m_rf.FBtestBuff[i][1];
		}
	}
	int idx = (m_rf.watt - 28) / 2;
	m_rf.FBbuff[idx][0] = (sum1/cnt1);
	m_rf.FBbuff[idx][1] = (sum2/cnt2);

	Debug_View(">>[%u] [%u]\r\n", m_rf.FBbuff[idx][0], m_rf.FBbuff[idx][1]);

}
void LCD_Goto_Tret()
{
	static uint32_t timeStamp;
	int totalTime;

	if(m_rf.pluseOn) return;
	if(m_rf.treatStatus == STATUS_PRECOOLING)
	{
		if(m_hand1.temprature <90 ||m_rf.readyHighPass)
		{
			m_rf.readyHighPass = 0;
			Ready_ON();

			Tx_LCD_Msg(CMD_LCD_STATUS, STATUS_TRET);
			totalTime = m_rf.pulseDuration*TIME_100MS + (m_rf.postCooling*TIME_100MS)
			+ (m_rf.preCooling*TIME_100MS)+ m_rf.interval*TIME_100MS;
			Tx_Hand1_Msg(CMD_PULSE_DURATION, totalTime);
			Tx_Hand1_Msg(CMD_LCD_STATUS, STATUS_TRET);
			Body_Led_Ctrl(BODY_LED_READY);

			m_rf.treatStatus = STATUS_TRET;
			m_rf.preStatus = STATUS_TRET;

			m_rf.preCooltime = 0;
			m_err.preCoolStatus = 0;
			m_rf.expStep = STEP0;

		}

		if(m_rf.preCooltime && HAL_GetTick()- m_rf.preCooltime> m_rf.preCooltimeOut)
		{
			m_err.preCoolStatus = 1;
#if 0
			Ready_ON();
			Tx_LCD_Msg(CMD_LCD_STATUS, STATUS_TRET);
			totalTime = m_rf.pulseDuration*TIME_100MS + m_rf.postCooling*TIME_100MS + m_rf.interval*TIME_100MS;
			Tx_Hand1_Msg(CMD_PULSE_DURATION, totalTime);
			Tx_Hand1_Msg(CMD_LCD_STATUS, STATUS_TRET);
			Body_Led_Ctrl(BODY_LED_READY);
			m_rf.treatStatus = STATUS_TRET;

			m_rf.preCooltime = 0;
#endif
		}
	}


	if(HAL_GetTick()-timeStamp >= 1000)
	{
		if(m_rf.treatStatus == STATUS_TRET)
		{
			m_rf.readyStayCnt++;
			if(m_rf.readyStayCnt >= NO_SHOT_SEC)
			{
				m_rf.readyStayCnt = 0;
				Ready_OFF(EVENT_12);
				Tx_LCD_Msg(CMD_ALRAM, IDX_GOTO_IDEL);
			}
		}
		else
		{
			m_rf.readyStayCnt = 0;
		}
#if 0
		if(m_rf.exhibition==0)
		{
			m_rf.noTouchStayCnt++;
			if(m_rf.noTouchStayCnt > NO_TOUCH_SEC)
			{
				m_rf.noTouchStayCnt = 0;
				m_rf.exhibition = 1;
				Pump_Ciller_Pwr_OFF();
				Peltier_Ctrl_Stop();
				Tx_LCD_Msg(CMD_COOL_ON_OFF, 0);
			}
		}
#endif

		timeStamp = HAL_GetTick();
	}
}

int compare_32(const void *a, const void *b)    // �������� �� �Լ� (uint32_t ����)
{
    int num1 = *(int *)a;
    int num2 = *(int *)b;

    if (num1 < num2)    // a�� b���� ���� ����
        return -1;      // -1 ��ȯ

    if (num1 > num2)    // a�� b���� Ŭ ����
        return 1;       // 1 ��ȯ

    return 0;    // a�� b�� ���� ���� 0 ��ȯ
}




int AutoCal_Avg()// ������������ ����
{
	int sum =0, avgInt;
	float avg = 0;
	qsort(qsortBuff, sizeof(qsortBuff) / sizeof(int), sizeof(int), compare_32);// u32
	sum += qsortBuff[0];
	sum += qsortBuff[1];
	sum += qsortBuff[2];
	sum += qsortBuff[3];
	sum += qsortBuff[4];

	avg = (float)(sum)/5;
	avg +=0.5;
	avgInt = avg;
	Debug_View("avg : %d \r\n",avgInt);
	memset(qsortBuff, 0, sizeof(qsortBuff));

	return avg;

}

int AutoCal_10_Avg()// ������������ ����
{
	int sum =0;
	float avg = 0;
	qsort(qsort10Buff, sizeof(qsort10Buff) / sizeof(int), sizeof(int), compare_32);// u32

	for(int i =2 ;i < 8;i++)
	{
		sum += qsort10Buff[i];
	}

	avg = (float)(sum)/6;
	Debug_View(">>avg : %d %.2f \r\n", m_rf.trandu, avg);
	memset(qsort10Buff, 0, sizeof(qsort10Buff));

	return avg;

}




void AutoCal()
{
	uint8_t wattBuff[10] = {10, 20, 30, 40, 50, 60 , 70, 80 , 90, 100};
	int watt = 0;
	int wattRear = 0;
	static int preWatt = 0;
	uint16_t add;
	static uint8_t jump = 0;
	if(m_rf.autoCalFlag != AUTOCAL_DA)return;

	memset(m_rf.FeedBackWBuff, 0, sizeof(m_rf.FeedBackWBuff));
	m_rf.FeedBackCnt = 0;

	Tx_RF_Watt_Module(m_rf.trandu, m_rf.wattDa);


	AutoCal_Tx_IP_Msg();//���̵� 0,2,4,6,8,
	HAL_Delay(500);

	RF_eg_Exp_On(2000);
	HAL_Delay(1500);

	AutoCal_Tx_IP_Msg();//��Ƽ�� 1,3,5,7,9
	HAL_Delay(4000); // �޽�


	Debug_View("ACal\t%d\t%d",m_rf.trandu, m_rf.wattDa);
	qsortBuff[0] = m_rf.FeedBackWBuff[1] +(-1*m_rf.FeedBackWBuff[0]);
	Debug_View("\t%d \r\n",qsortBuff[0]);
#if 0
	qsortBuff[1] = m_rf.FeedBackWBuff[3] +(-1*m_rf.FeedBackWBuff[2]);
	printf("%d ",qsortBuff[1]);

	qsortBuff[2] = m_rf.FeedBackWBuff[5] +(-1*m_rf.FeedBackWBuff[4]);
	printf("%d ",qsortBuff[2]);

	qsortBuff[3] = m_rf.FeedBackWBuff[7] +(-1*m_rf.FeedBackWBuff[6]);
	printf("%d ",qsortBuff[3]);

	qsortBuff[4] = m_rf.FeedBackWBuff[9] +(-1*m_rf.FeedBackWBuff[8]);
	printf("%d ",qsortBuff[4]);

	watt = AutoCal_Avg();
#endif

	watt = qsortBuff[0];
#if 0
	if((watt-preWatt >= 4) && !jump) watt = preWatt;
	preWatt = watt;
	jump = 0;
#endif

	if(watt >= wattBuff[m_rf.autoCalWattLevel])
	{
		add = (CMD_TRANDU_WATT_BASE + m_rf.trandu*11 +m_rf.autoCalWattLevel+1);
		Tx_LCD_Msg(add, m_rf.wattDa);
		if(m_eep.saveFlag)Tx_Hand1_Msg(add, m_rf.wattDa);
		m_rf.wattDa += 12;
		jump = 1;
		m_rf.autoCalWattLevel++;
		if(m_rf.autoCalWattLevel == 10)
		{
			m_rf.autoCalWattLevel = 0;
			Tx_RF_Watt_Zero_ALL_Module();

			m_rf.wattDa = 30;
			while(m_rf.trandu <= m_rf.tranduEnd)
			{
				m_rf.trandu++;
				if(m_rf.trandu > m_rf.tranduEnd) break;
				else if(m_rf.autoCalFrqFlag[m_rf.trandu]) break;
			}
			if(m_rf.trandu>m_rf.tranduEnd)
			{
				m_rf.autoCalFlag = 0;
				memset(m_rf.autoCalFrqFlag, 0, sizeof(m_rf.autoCalFrqFlag));
				Tx_LCD_Msg(CMD_AUTO_CAL_START, 0);
				Debug_Printf("AutoCal Da End",1);
			}
		}
	}

	wattRear = watt%10;

	if(m_rf.wattDa<400)
	{
		if(1 <= wattRear && wattRear <6)
		{
			m_rf.wattDa += 6 ;
		}
		else if(6 <= wattRear && wattRear <8)
		{
			m_rf.wattDa += 4 ;
		}
		else
		{
			m_rf.wattDa += 2 ;
		}

	}
	else
	{
		Debug_Printf("AutoCal Da Over Err",1);
		m_rf.trandu = 0;
		m_rf.wattDa = 0;
		m_rf.autoCalFlag = 0;
		m_rf.autoCalWattLevel = 0;
	}

}
void AutoCal_test()
{
  if(m_rf.autoCalFlag != AUTOCAL_TEST)return;

  memset(m_rf.FeedBackWBuff, 0, sizeof(m_rf.FeedBackWBuff));
  m_rf.FeedBackCnt = 0;
#if 0
  wattDa++;
  if(wattDa>=120)
  {
	  trandu++;
	  wattDa = 100;
  }
#endif

  Tx_RF_Watt_Module(m_rf.trandu, m_rf.wattDa);

  for(int i =0 ;i < 5;i++)
  {
    AutoCal_Tx_IP_Msg();//���̵� 0,2,4,6,8,
    HAL_Delay(500);

    RF_eg_Exp_On(2000);
    HAL_Delay(1000);

    AutoCal_Tx_IP_Msg();//��Ƽ�� 1,3,5,7,9
    HAL_Delay(4000); // �޽�

  }

  Debug_View("ACal %d %d -> \r\n",m_rf.trandu, m_rf.wattDa);

  if(m_rf.FeedBackCnt<5)// 10���߿� 5�� �̸��϶� ��źҷ�?
  {
    m_err.autoCalStatus = 1;
    Debug_Printf("AutoCal Commu Err",1);
  }
  else
  {
    m_err.autoCalStatus = 0;
  }

  qsortBuff[0] = m_rf.FeedBackWBuff[1] +(-1*m_rf.FeedBackWBuff[0]);
  Debug_View(">>> %d\r\n",qsortBuff[0]);

  qsortBuff[1] = m_rf.FeedBackWBuff[3] +(-1*m_rf.FeedBackWBuff[2]);
  Debug_View(">>> %d\r\n",qsortBuff[1]);

  qsortBuff[2] = m_rf.FeedBackWBuff[5] +(-1*m_rf.FeedBackWBuff[4]);
  Debug_View(">>> %d\r\n",qsortBuff[2]);

  qsortBuff[3] = m_rf.FeedBackWBuff[7] +(-1*m_rf.FeedBackWBuff[6]);
  Debug_View(">>> %d\r\n",qsortBuff[3]);

  qsortBuff[4] = m_rf.FeedBackWBuff[9] +(-1*m_rf.FeedBackWBuff[8]);
  Debug_View(">>> %d\r\n",qsortBuff[4]);

  AutoCal_Avg();

  m_rf.autoCalFlag = 0;

}
void AutoCal_100ms()// 100ms  ���� �д�
{
  int wattLongBuff[60] ={0,};

  if(m_rf.autoCalFlag != AUTOCAL_100MS)return;

  memset(m_rf.FeedBackWBuff, 0, sizeof(m_rf.FeedBackWBuff));
  m_rf.FeedBackCnt = 0;
#if 0
  wattDa++;
  if(wattDa>=120)
  {
	  trandu++;
	  wattDa = 100;
  }
#endif

  Tx_RF_Watt_Module(m_rf.trandu, m_rf.wattDa);

  AutoCal_Tx_IP_Msg();//���̵� 0,2,4,6,8,
  HAL_Delay(500);

  for(int i =0 ;i < 10;i++)
  {
    AutoCal_Tx_IP_Msg();//��Ƽ�� 1,3,5,7,9
	HAL_Delay(100);

  }
  RF_eg_Exp_On(4000);
  for(int i =0 ;i < 40;i++)
  {
    AutoCal_Tx_IP_Msg();//��Ƽ�� 1,3,5,7,9
	HAL_Delay(100);
  }

  for(int i =0 ;i < 10;i++)
  {
    AutoCal_Tx_IP_Msg();//��Ƽ�� 1,3,5,7,9
	HAL_Delay(100);

  }
  HAL_Delay(4000); // �޽�

  Debug_View("ACal %d %d -> \r\n",m_rf.trandu, m_rf.wattDa);



	for(int i =1 ;i < 60;i++)
	{
		wattLongBuff[i] = m_rf.FeedBackWBuff[i] +(-1*m_rf.FeedBackWBuff[0]);

		Debug_View(">>%d %d\r\n", m_rf.trandu, wattLongBuff[i]);
		if(25<=i && i<35)
		{
			qsort10Buff[i-25]= wattLongBuff[i];
		}
	}
	AutoCal_10_Avg();

}

void AutoCal_Simple_1watt()
{
	if(m_rf.autoCalFlag != AUTOCAL_SIMPLE_1WATT)return;

	memset(m_rf.FeedBackWBuff, 0, sizeof(m_rf.FeedBackWBuff));
	m_rf.FeedBackCnt = 0;


	m_rf.wattDa = 350;

	Tx_RF_Watt_Module(m_rf.trandu, m_rf.wattDa);

	for(int i =0 ;i < 1;i++)
	{
		AutoCal_Tx_IP_Msg();//���̵� 0,2,4,6,8,
		HAL_Delay(500);

		RF_eg_Exp_On(2000);
		HAL_Delay(1500);

		AutoCal_Tx_IP_Msg();//��Ƽ�� 1,3,5,7,9
		HAL_Delay(4000); // �޽�

	}

	Debug_View("ACal %d %d -> ",m_rf.trandu, m_rf.wattDa);


	qsortBuff[0] = m_rf.FeedBackWBuff[1] +(-1*m_rf.FeedBackWBuff[0]);
	Debug_View("%d\r\n",qsortBuff[0]);

	Tx_RF_Watt_Zero_ALL_Module();
	if(m_rf.trandu<tranduOut)
	{
		Debug_View("NEXT !!\r\n");
		m_rf.trandu++;
		m_rf.wattDa = 280;
	}
	else
	{
		Debug_View("OUT TD !!\r\n");
		m_rf.autoCalFlag = 0;
	}


}

void AutoCal_FindOnly_1watt()
{
	int avg = 0;

	if(m_rf.autoCalFlag != AUTOCAL_1WATT)return;

	memset(m_rf.FeedBackWBuff, 0, sizeof(m_rf.FeedBackWBuff));
	m_rf.FeedBackCnt = 0;

	if(m_rf.wattDa<200)
	{
		m_rf.wattDa += 2 ;
	}



	Tx_RF_Watt_Module(m_rf.trandu, m_rf.wattDa);

	for(int i =0 ;i < 1;i++)
	{
		AutoCal_Tx_IP_Msg();//���̵� 0,2,4,6,8,
		HAL_Delay(500);

		RF_eg_Exp_On(2000);
		HAL_Delay(1500);

		AutoCal_Tx_IP_Msg();//��Ƽ�� 1,3,5,7,9
		HAL_Delay(4000); // �޽�

	}

	Debug_View("ACal %d %d -> ",m_rf.trandu, m_rf.wattDa);


	qsortBuff[0] = m_rf.FeedBackWBuff[1] +(-1*m_rf.FeedBackWBuff[0]);
	Debug_View("%d\r\n",qsortBuff[0]);


	avg = qsortBuff[0];

	if(avg >=100)
	{
		Tx_RF_Watt_Zero_ALL_Module();
		if(m_rf.trandu<tranduOut)
		{
			Debug_View("NEXT !!\r\n");
			m_rf.trandu++;
			m_rf.wattDa = 280;
		}
		else
		{
			Debug_View("OUT TD !!\r\n");
			m_rf.autoCalFlag = 0;
		}

	}


}

void AutoCal_Frq()
{

  if(m_rf.autoCalFlag != AUTOCAL_FRQ)return;

  memset(m_rf.FeedBackWBuff, 0, sizeof(m_rf.FeedBackWBuff));
  m_rf.FeedBackCnt = 0;

  m_rf.frqQ += 20;
  Tx_RF_FRQ_Module(m_rf.trandu, m_rf.frqQ);
  Tx_RF_Watt_Module(m_rf.trandu, m_rf.wattDa);

  Debug_View("ACal\t%d\t%d\t->",m_rf.trandu, m_rf.frqQ);

  for(int i =0 ;i < 1;i++)
  {
    AutoCal_Tx_IP_Msg();//���̵� 0,2,4,6,8,
    HAL_Delay(500);

    RF_eg_Exp_On(2000);
    HAL_Delay(1500);

    AutoCal_Tx_IP_Msg();//��Ƽ�� 1,3,5,7,9
    HAL_Delay(4000); // �޽�

  }

  qsortBuff[0] = m_rf.FeedBackWBuff[1] +(-1*m_rf.FeedBackWBuff[0]);
  Debug_View(">>>\t%d\r\n",qsortBuff[0]);

  static int maxWatt;
  static int maxFrq;
  uint8_t pass = 0;
  if(maxWatt < qsortBuff[0] )
  {
	maxWatt = qsortBuff[0];
	maxFrq = m_rf.frqQ;
  }
  else if((maxWatt - qsortBuff[0]) >10)
  {
	pass = 1;
	uint8_t add = CMD_TRANDU1_FRQ + m_rf.trandu;
	m_eep.rfFrqBuff[m_rf.trandu+1] = maxFrq;
	if(m_eep.saveFlag)Tx_Hand1_Msg(add, maxFrq);
	Tx_LCD_Msg(add, maxFrq);
	Debug_View("ACal [%d]maxFrq = %d, maxWatt = %d\r\n", m_rf.trandu, maxFrq, maxWatt);
  }

  if(pass ||(m_rf.frqQ > AUTO_FRQ_MAX))
  {
	  if(pass)
	  {
		m_rf.autoCalFrqFlag[m_rf.trandu] = 1;

	  }
	  else
	  {
		m_rf.autoCalFrqFlag[m_rf.trandu] = 0;
		Debug_View("ACal [%d] Fail\r\n", m_rf.trandu);
	  }

  	  Tx_RF_Watt_Zero_ALL_Module();

	  m_rf.frqQ = AUTO_FRQ_MIN;
	  maxWatt = 0;
	  maxFrq = 0;
	  m_rf.trandu++;
	  if(m_rf.trandu>m_rf.tranduEnd)
	  {
		Tx_LCD_Msg(CMD_AUTO_CAL_START, 0);
		Debug_Printf("AutoCal Frq End",1);

		m_rf.autoCalFlag = AUTOCAL_DA;
		m_rf.trandu = 0;
		m_rf.tranduEnd = 6;
		m_rf.wattDa = 30;
		TX_RF_Max_Ontime_Set();
		Tx_RF_FRQ_ALL_Module();
		Tx_RF_Watt_Zero_ALL_Module();
		Debug_Printf("Goto Autocal Da",1);
		HAL_Delay(1000);
	  }
  }


}






void AutoCal_Real_Output()
{
	static uint8_t idxW = 2;
	static uint8_t idxAdd = 0;
	int watt = 0;
	int addWatt;
	int wattRear = 0;
	static int preWatt = 0;
	uint16_t add;
	static uint8_t jump = 0;
	if(m_rf.autoCalFlag != AUTOCAL_REAL_OUTPUT)return;

	memset(m_rf.FeedBackWBuff, 0, sizeof(m_rf.FeedBackWBuff));
	m_rf.FeedBackCnt = 0;

	Tx_RF_Watt_Module(m_rf.trandu, m_eep.rfWattBuff[idxW]);

	AutoCal_Tx_IP_Msg();//���̵� 0,2,4,6,8,
	HAL_Delay(500);

	RF_eg_Exp_On(2000);
	HAL_Delay(1500);

	AutoCal_Tx_IP_Msg();//��Ƽ�� 1,3,5,7,9
	HAL_Delay(4000); // �޽�


	Debug_View("ACal\t%d\t%d",m_rf.trandu, m_eep.rfWattBuff[idxW]);
	qsortBuff[0] = m_rf.FeedBackWBuff[1] +(-1*m_rf.FeedBackWBuff[0]);
	Debug_View("\t%d \r\n",qsortBuff[0]);


	watt = qsortBuff[0];

	addWatt = idxAdd*1000 + watt;

	Tx_LCD_Msg(CMD_REAL_OUTPUT, addWatt);

	if((idxW==10)||(idxW==21)||(idxW==32)||(idxW==43)||(idxW==54)||(idxW==65)) //1.0w idx
	{
		idxW += 3;
		m_rf.trandu++;
		Tx_RF_Watt_Zero_ALL_Module();
		idxAdd++;
	}
	else if(idxW==76)
	{
		Debug_Printf("AutoCal Real Output",1);
		m_rf.trandu = 0;
		m_rf.autoCalFlag = 0;
		idxW = 2;
		idxAdd = 0;
	}
	else
	{
		idxW++;
		idxAdd++;
	}


}


void FeedBack_Idel_Find()
{
	if(m_rf.autoCalFlag != FEED_BACK_IDEL)return;
	static int wattFB = 28;
	float wattFBf;
	m_rf.FBavg1 = 0;
	m_rf.FBavg2 = 0;

	wattFBf = (float)wattFB/100;
	Debug_View("wattFB = %.2f\r\n", wattFBf);
	RF_Watt_Fix_Calculate(wattFB);
	Tx_RF_Watt_ALL_Module();
	RF_eg_Exp_On(1000);
	HAL_Delay(500);
	Tx_RF_FeedBack_Check(FB_MODE_IDEL);
	HAL_Delay(3000);
	if((m_rf.FBavg1 != 0) && (m_rf.FBavg2 !=0))
	{
		m_rf.FBbuff[m_rf.FBcnt][0] = m_rf.FBavg1;
		m_rf.FBbuff[m_rf.FBcnt][1] = m_rf.FBavg2;
		if(m_rf.FBcnt<49) m_rf.FBcnt++;
		wattFB += 2;
	}

	if(wattFB==102)
	{
		m_rf.autoCalFlag = 0;
		m_rf.FBcnt = 0;
		wattFB = 28;
		for(int i =0 ;i < 50;i++)
		{
			Debug_View("%u, %u\r\n", m_rf.FBbuff[i][0], m_rf.FBbuff[i][1]);
		}
	}

}
void AutoCal_Config()
{
	switch (m_rf.autoCalFlag)
	{
		case AUTOCAL_DA:
			AutoCal();
		break;

		case AUTOCAL_100MS:
			AutoCal_100ms();
		break;

		case AUTOCAL_1WATT:
			AutoCal_FindOnly_1watt();
		break;

		case AUTOCAL_FRQ:
			AutoCal_Frq();
		break;

		case AUTOCAL_TEST:
			AutoCal_test();
		break;

		case AUTOCAL_SIMPLE_1WATT:
			AutoCal_Simple_1watt();
		break;

		case AUTOCAL_REAL_OUTPUT:
			AutoCal_Real_Output();
		break;

		default:
		break;

	}

}

void RF_Borad_FeedBack_Test()
{
	static uint8_t step = STEP0;
	static uint32_t timeStamp;
	uint8_t fBCh= 0;

	if(m_rf.feedBackTest==0)return;


	switch (step)
	{
		case STEP0:

			Tx_RF_Watt_Zero_ALL_Module();
			Tx_RF_Watt_Module(fBCh, m_rf.wattDa);
			RF_eg_Exp_On(1000);
			Debug_Printf_Value("wattDa = ",m_rf.wattDa,1);
			timeStamp = HAL_GetTick();
			m_rf.feedBackTest = 0;
			step = STEP1;
		break;

		case STEP1:

			if(HAL_GetTick()-timeStamp >= 2000)
			{
				Tx_RF_FeedBack_Check(FB_MODE_TEST);

				if(m_rf.wattDa<200)
				{
					m_rf.wattDa += 10;
				}
				else
				{
					Debug_Printf("End",1);
					m_rf.wattDa = 10;
					m_rf.feedBackTest--;
					if(!m_rf.feedBackTest)
					{
						Debug_Printf("Final End",1);
					}
				}
				step = STEP0;
			}
		break;

		case STEP2:

		break;

	}




}


void RF_FeedBack_FilterCurnt_Cal(uint8_t* buff)
{
	uint16_t fbVal[7] = {0,};

	Debug_View("FtC ");
	for(int i =0 ;i < 7;i++)
	{
		fbVal[i] = (buff[4+i*2]<<8) |buff[4+i*2+1];
		Debug_View("%u /", fbVal[i]);
	}
	Debug_View("(%u)(%u)\r\n",(unsigned int)fbVal[0], (unsigned int)fbVal[6]);

}


void RF_FeedBack_FilterV_Cal(uint8_t* buff)
{
	uint16_t fbVal[7] = {0,};
	Debug_View("FtV ");
	for(int i =0 ;i < 7;i++)
	{
		fbVal[i] = (buff[4+i*2]<<8) |buff[4+i*2+1];
		Debug_View("%u /", fbVal[i]);
	}
	Debug_View("(%u)(%u)\r\n",(unsigned int)fbVal[0], (unsigned int)fbVal[6]);
}



void RF_FeedBack_Cal_Test(uint8_t* buff)
{
	uint16_t fbVal[7] = {0,};
	static uint16_t fbValPre[7] = {0,};
	float diff[7] = {0,};

	Debug_View("FB ");
	for(int i =0 ;i < 7;i++)
	{
		fbVal[i] = (buff[4+i*2]<<8) |buff[4+i*2+1];
		diff[i] = ((float)(fbVal[i] -fbValPre[i])/fbValPre[i])*100.0;
		Debug_View("%u(%.1f) /", fbVal[i], diff[i]);
	}
	Debug_View("\r\n");
	memcpy(fbValPre, fbVal, sizeof(fbVal));
}
void RF_FeedBack_Cal_Engi(uint8_t* buff)
{
	uint16_t fbVal[7] = {0,};
	uint32_t addWatt;

	Debug_View("FB ");
	for(int i =0 ;i < 7;i++)
	{
		fbVal[i] = (buff[4+i*2]<<8) |buff[4+i*2+1];
		Debug_View("%u /", fbVal[i]);

		addWatt = i*1000 + fbVal[i];
		Tx_LCD_Msg(CMD_FEEDBACK_W, addWatt);
		HAL_Delay(10);
	}
	Debug_View("\r\n");
}

void RF_FeedBack_Cal_org(uint8_t* buff)
{
	uint16_t fbVal[7] = {0,};
	uint32_t over1,over2;
	uint32_t overVal = 15 +(m_rf.watt/5);

	Debug_View("FB ");
	for(int i =0 ;i < 7;i++)
	{
		fbVal[i] = (buff[4+i*2]<<8) |buff[4+i*2+1];
		Debug_View("%u /", fbVal[i]);


	}

	if((fbVal[0]==0)||(fbVal[6]==0))
	{
		Debug_View("FB ZeroErr skip\r\n");
		return;
	}

	if (m_rf.rfAreaMode == IDX_RF_AREA_ALL)
	{
		if(/*(fbVal[0]<15)||*/(fbVal[6]<8))
		{
			Debug_View("FB Low skip\r\n");
			return;
		}
	}
	else
	{
		if(fbVal[6]<15)
		{
			Debug_View("FB Low skip\r\n");
			return;
		}
	}


	Debug_View("(%u)(%u)\r\n",(unsigned int)fbVal[0], (unsigned int)fbVal[6]);

	over1 = m_rf.FBavg1+overVal;
	over2 = m_rf.FBavg2+overVal;

	if(m_rf.FBcnt>=3)
	{
		if (m_rf.rfAreaMode == IDX_RF_AREA_ALL)
		{
			if((fbVal[0] > over1) || (fbVal[6] > over2))
			{
				#if 0//�켱 �Ϻ��� ������ ����
				Buzzer_ON();
				Tx_LCD_Msg(CMD_CONTECT_CHK, 1);
				RF_Pulse_Signal_GPIO_Port_L();
				m_rf.expStep = STEP3;
				m_rf.expEndFlag = 1;
				m_rf.pluseOn = 0;
				#endif
				Debug_View("FB Over\r\n");
			}
		}
		else
		{
			if(fbVal[6] > over2)
			{
			#if 0//�켱 �Ϻ��� ������ ����
				Buzzer_ON();
				Tx_LCD_Msg(CMD_CONTECT_CHK, 1);
				RF_Pulse_Signal_GPIO_Port_L();
				m_rf.expStep = STEP3;
				m_rf.expEndFlag = 1;
				m_rf.pluseOn = 0;
			#endif
				Debug_View("FB Over\r\n");
			}
		}

	}

	if(!m_rf.FBLow)
	{
		m_rf.FBavg1 = fbVal[0];
		m_rf.FBavg2 = fbVal[6];
	}

	m_rf.FBcnt++;
}


void RF_FeedBack_Cal(uint8_t* buff)
{
	int fbVal[7] = {0,};
	static int fbValPre[7] = {0,};
	int overCnt = 0;
	uint32_t overVal = 15 +(m_rf.watt/5);
	static uint32_t ttt1, ttt2, ttt3, ttt4;

	Debug_View("FB ");
	for(int i =0 ;i < 7;i++)
	{
		fbVal[i] = (buff[4+i*2]<<8) |buff[4+i*2+1];
		Debug_View("%u /", fbVal[i]);
		if(fbVal[i] > fbValPre[i])
		{
			if(fbVal[i]-fbValPre[i] >overVal)
			{
				overCnt++;
			}
		}
	}
	Debug_View("\r\n");
	if(m_rf.FBcnt >= 5)
	{
		if(overCnt >= 2)
		{
			if(!m_rf.FBdelCnt)ttt3 = HAL_GetTick();

			m_rf.FBstart = 1;
			m_rf.FBdelCnt++;
			if(m_rf.FBdelCnt >= 10)
			{
#if 1
				ttt4 = HAL_GetTick() - ttt3;
				m_rf.FBdelCnt = 0;
				Buzzer_ON();
				Tx_LCD_Msg(CMD_CONTECT_CHK, 1);
				RF_Pulse_Signal_GPIO_Port_L();
				m_rf.expStep = STEP3;
				m_rf.expEndFlag = 1;
				m_rf.pluseOn = 0;
#endif
				Debug_View("FB Over t: %u\r\n", ttt4);
			}
		}
		else
		{
			if(m_rf.FBdelCnt)
			{
				Debug_View("FBdelCnt : %u\r\n", m_rf.FBdelCnt);
			}
			m_rf.FBdelCnt = 0;
			m_rf.FBstart = 0;
		}

	}
	if(!m_rf.FBstart) memcpy(fbValPre, fbVal, sizeof(fbValPre));

	m_rf.FBcnt++;
	ttt2 = HAL_GetTick() - ttt1;
	ttt1 = HAL_GetTick();
}


void RF_FeedBack_Cal_Start(uint8_t* buff)
{
	uint16_t fbVal[7] = {0,};
	uint32_t over1,over2;
	uint32_t overMagin = 20+(m_rf.watt/5);
	uint32_t maginVal1,maginVal2;

	Debug_View("FBstart ");
	for(int i =0 ;i < 7;i++)
	{
		fbVal[i] = (buff[4+i*2]<<8) |buff[4+i*2+1];
		Debug_View("%u /", fbVal[i]);
	}
	int idx = (m_rf.watt - 28) / 2;

	over1 = m_rf.FBbuff[idx][0];
	over2 = m_rf.FBbuff[idx][1];
	maginVal1 = fbVal[0]+overMagin;
	maginVal2 = fbVal[6]+overMagin;

	Debug_View("(%u)(%u) ",(unsigned int)maginVal1, (unsigned int)maginVal2);

	if((fbVal[0]==0)||(fbVal[6]==0))
	{
		Debug_View("FB Zero Err\r\n");
		Buzzer_ON();
//		RF_PWM_Force_Force_Stop();
		m_rf.FBReTry = 1;
		return;
	}


	Debug_View("< [%u] [%u]\r\n",(unsigned int)over1, (unsigned int)over2);

	if (m_rf.rfAreaMode == IDX_RF_AREA_ALL)
	{
		if((maginVal1 > over1) || (maginVal2 > over2))
		{
			Buzzer_ON();
//			RF_PWM_Force_Force_Stop();
			Debug_View("FB Idel Chk Fail\r\n");
			m_rf.FBstartFail = 1;
			return;
		}
	}
	else
	{
		if(maginVal2 > over2)
		{
			Buzzer_ON();
//			RF_PWM_Force_Force_Stop();
			Debug_View("FB Idel Chk Fail\r\n");
			m_rf.FBstartFail = 1;
			return;
		}
	}
	m_rf.FBstartFail = 0;

	Debug_View("FB Idel Chk PASS\r\n");

}

void RF_FeedBack_Cal_Idle_org(uint8_t* buff)
{
	uint16_t fbVal[7] = {0,};

	Debug_View("FB Idle ");
	for(int i =0 ;i < 7;i++)
	{
		fbVal[i] = (buff[4+i*2]<<8) |buff[4+i*2+1];
		Debug_View("%u /", fbVal[i]);
	}
	Debug_View("(%u)(%u)\r\n",fbVal[0], fbVal[6]);

	int idx = (m_rf.watt - 28) / 2;
	if(fbVal[0] && fbVal[6])
	{
		m_rf.FBbuff[idx][0] = fbVal[0];
		m_rf.FBbuff[idx][1] = fbVal[6];
	}
	else
	{
		m_rf.FBReTry = 1;
	}


}

void RF_FeedBack_Cal_Idle(uint8_t* buff)
{
	uint16_t fbVal[7] = {0,};

	Debug_View("FB Idle ");
	for(int i =0 ;i < 7;i++)
	{
		fbVal[i] = (buff[4+i*2]<<8) |buff[4+i*2+1];
		Debug_View("%u /", fbVal[i]);
	}
	Debug_View("(%u)(%u)\r\n",fbVal[0], fbVal[6]);
	m_rf.FBtestBuff[m_rf.FBtestCnt][0] = fbVal[0];
	m_rf.FBtestBuff[m_rf.FBtestCnt][1] = fbVal[6];

	m_rf.FBtestCnt++;
	m_rf.FBtestCnt %= 5;
}

void RF_Rx_Parssing()
{
	uint8_t rxCallBackCmd;
	uint8_t rxBuffPassing[50];
	uint8_t rxLen = 0;

	if(RF_Buff_Chk()) return;

	memcpy(rxBuffPassing, m_rf.cpyRxBuff, m_rf.cpyRxCnt);
	memset(m_rf.cpyRxBuff, 0, sizeof(m_rf.cpyRxBuff));
	rxLen = m_rf.cpyRxCnt;
	m_rf.cpyRxCnt = 0;


	rxCallBackCmd = rxBuffPassing[RF_INDEX_CMD];
	if(
	(rxCallBackCmd != GEN_STATUS_CHECK_R) &&
	(rxCallBackCmd != GEN_RF_VOLTAGE_REQ_R) &&
	(rxCallBackCmd != GEN_RF_FILLTER_VOLTAGE_REQ_R) &&
	(rxCallBackCmd != GEN_RF_FILLTER_CURRNT_REQ_R)
	)
	{
		Debug_Rx_RF_Printf(rxBuffPassing, rxLen);
	}
	switch (rxCallBackCmd)
	{
		case GEN_STATUS_CHECK_R:
			m_err.rfTimeout = 0;
			m_err.rfComuErr = 0;
			m_err.rfStatus= rxBuffPassing[RF_INDEX_ERR_STATUS];
			m_err.rfStatusTemp = rxBuffPassing[RF_INDEX_TEMP];
			m_err.rfStatusErrNo = rxBuffPassing[RF_INDEX_ERR_NO];
//			Debug_Printf("G_Gen",1);

		break;

		case GEN_GET_VERSION_R:

			m_io.infoRfFw = 0;
			m_io.infoRfFw += (rxBuffPassing[RF_INDEX_VER_MAJOR]*10000);
			m_io.infoRfFw += (rxBuffPassing[RF_INDEX_VER_MINOR]*100);
			m_io.infoRfFw += (rxBuffPassing[RF_INDEX_VER_PATCH]);
			Debug_View("Rf Fw Version : %u\r\n",m_io.infoRfFw);
		break;

		case GEN_FREQ_SET_R:
			Debug_Printf("[RX_RF] GEN_FREQ_SET_R",1);
		break;

		case GEN_OUTPUT_SET_R://
			Debug_Printf("[RX_RF] GEN_OUTPUT_SET_R",1);
		break;

		case GEN_MAX_ON_TIME_SET_R:
			Debug_Printf("[RX_RF] GEN_MAX_ON_TIME_SET_R",1);
		break;

		case GEN_RF_VOLTAGE_REQ_R:
//			Debug_Printf("[RX_RF] GEN_RF_VOLTAGE_REQ_R",1);
			switch (m_rf.FBmode)
			{
				case FB_MODE_IDEL:
					RF_FeedBack_Cal_Idle(rxBuffPassing);
				break;

				case FB_MODE_START:
					RF_FeedBack_Cal_Start(rxBuffPassing);
				break;

				case FB_MODE_NOMAL:
					RF_FeedBack_Cal(rxBuffPassing);
				break;

				case FB_MODE_ENGI:
					RF_FeedBack_Cal_Engi(rxBuffPassing);
				break;


			}
		break;
		case GEN_RF_FILLTER_VOLTAGE_REQ_R:
			RF_FeedBack_FilterV_Cal(rxBuffPassing);
		break;

		case GEN_RF_FILLTER_CURRNT_REQ_R:
			RF_FeedBack_FilterCurnt_Cal(rxBuffPassing);
		break;

		case ALL_CH_FREQ_SET_R:
			Debug_Printf("[RX_RF] ALL_CH_FREQ_SET_R",1);
		break;

		case ALL_CH_OUTPUT_SET_R:
			Debug_Printf("[RX_RF] ALL_CH_OUTPUT_SET_R",1);
		break;
	}

	ddTimeEnd1(); //wndksdebug


}


uint8_t FeedBack_StartChk()
{

	if(HAL_GetTick() - m_rf.fbTimeStamp >= 800)
	{
		m_rf.FBReTry = 0;
		Tx_RF_FeedBack_Check(FB_MODE_START);
		if(m_rf.FBReTry)Tx_RF_FeedBack_Check(FB_MODE_START);
		m_rf.FBReTry = 0;
		if(m_rf.FBstartFail)
		{
			RF_Pulse_Signal_GPIO_Port_L();
			m_rf.expStep = STEP0;
			return 0;
		}
		else
		{
			return 1;
		}

	}
	return 0;
}
void FeedBack_UnDetectChk()
{
	static uint32_t timeStamp;

	if(HAL_GetTick()-timeStamp >= 50)
	{
		Tx_RF_FeedBack_Check(FB_MODE_NOMAL);

		timeStamp = HAL_GetTick();
	}
}

uint8_t Exp_Shot_Chk()
{

	if((m_rf.switchHandFoot == SWITCH_HAND)||(m_rf.switchHandFoot == SWITCH_HAND_FOOT_NO))
	{
		if (IS_HP1_SHOT_PUSH())
		{
			return 1;
		}
		else
		{
			return 0;
		}

	}
	else if(m_rf.switchHandFoot == SWITCH_FOOT)
	{
		if (IS_HP1_FOOT_PUSH())
		{
			return 1;
		}
		else
		{
			return 0;
		}
	}
	return 0;

}


void Exp_Shot_Chk_Stop()
{
	static uint32_t timeStamp, timeStamp2;
	if(HAL_GetTick()-timeStamp >= 100)
	{
		timeStamp = HAL_GetTick();
		switch (m_rf.shotChkStep)
		{
			case STEP0:
				timeStamp2 = HAL_GetTick();
				m_rf.shotChkStep = STEP1;
			break;

			case STEP1:
				if(HAL_GetTick()-timeStamp2 >= 1000) m_rf.shotChkStep = STEP2;
			break;

			case STEP2:
				if(!Exp_Shot_Chk()) m_rf.shotChkStep = STEP3;
			break;

			case STEP3:
				if(!Exp_Shot_Chk()) m_rf.shotChkStep = STEP4;
			break;

			case STEP4:
				if(Exp_Shot_Chk())
				{
					m_rf.shotChkStep = STEP0;
					m_rf.stbyTimeStamp = HAL_GetTick();
					RF_PWM_Force_Force_Stop();
				}
			break;
		}
	}
}


void Exp_Init()
{
	testExpFlag = 0;
	m_rf.pulseCnt = 0;
	m_rf.expEndFlag = 0;
	m_rf.FBavg1 = 0;
	m_rf.FBavg2 = 0;
	m_rf.FBcnt = 0;
	m_rf.FBLow = 0;
	m_rf.FBstartFail = 0;
	m_rf.FBdelCnt = 0;
	m_rf.FBstart = 0;

}

void Exp_Config()
{
	static uint32_t timeStamp;
	static uint32_t timeStamp2;


	static uint8_t intervalAutoRel;
	if(m_rf.readyFlag != READY_ON)
	{
		if(testExpFlag)testExpFlag = 0;
		m_rf.expStep = STEP0;
		return;
	}

	if(intervalAutoRel)
	{
		if(!Exp_Shot_Chk())intervalAutoRel = 0;
		else return;
	}

	switch (m_rf.expStep)
	{
		case STEP0:
			if(testExpFlag || Exp_Shot_Chk())
			{
				Exp_Init();
				RF_Pwm_On();
				m_rf.expStep = STEP1;
			}
		break;

		case STEP1:
//			 if(FeedBack_StartChk())
			 {
			 	 m_rf.readyStayCnt = 0;
				 m_rf.shotChkStep = STEP0;
				 m_rf.totaEnergy += m_rf.energy;
				Tx_LCD_Msg(CMD_TOTAL_JOULE, m_rf.totaEnergy);

				if((m_rf.rfAreaMode == IDX_RF_AREA_3) || (m_rf.rfAreaMode == IDX_RF_AREA_3_FIX))
				{
					m_rf.totaEnergyTd += (m_rf.energy*3);
				}
				else
				{
					m_rf.totaEnergyTd += (m_rf.energy*7);
				}
				Tx_LCD_Msg(CMD_TOTAL_JOULE_TD, m_rf.totaEnergyTd);


				 m_rf.currentShot++;
				 Tx_LCD_Msg(CMD_CURRENT_SHOT, m_rf.currentShot);
				 if(m_eep.remainingShotNum > 0) m_eep.remainingShotNum--;

				 Tx_LCD_Msg(CMD_REMIND_SHOT, m_eep.remainingShotNum);
				 Tx_Hand1_Msg(CMD_REMIND_SHOT, m_eep.remainingShotNum);

				 HAL_Delay(100);//200org

				 Tx_LCD_Msg(CMD_LCD_EXP, LCD_EXP_START);
				 Tx_Hand1_Msg(CMD_LCD_EXP, LCD_EXP_START);
				 HAL_Delay(100);//200org
				 Body_Led_Ctrl(BODY_LED_SHOT);
				 Vibe_Time_Cal();
			 	 m_rf.expStep = STEP2;

			 }
		break;

		case STEP2:
			RF_Pwm_Conter_Common(m_rf.PulseOption);
			if(m_rf.expEndFlag) m_rf.expStep = STEP3;
			Exp_Shot_Chk_Stop();
//			FeedBack_UnDetectChk();
		break;

		case STEP3:
			if(m_rf.expEndFlag)
			{
				m_rf.expEndFlag = 0;

				Tx_LCD_Msg(CMD_LCD_EXP, LCD_EXP_END);
				Tx_Hand1_Msg(CMD_LCD_EXP, LCD_EXP_END);

				Exp_Total_Log();
				Body_Led_Ctrl(BODY_LED_READY);
//				HP_Reset(GREEN_COLOR);

				if(Exp_Shot_Chk())
				{
					if(m_rf.intervalAuto ==0)
					{
						intervalAutoRel = 1;
						m_rf.expStep = STEP0;
					}
					else
					{
						m_rf.expStep = STEP4;
						timeStamp = HAL_GetTick();
					}

				}
				else m_rf.expStep = STEP0;
			}
		break;

		case STEP4:
			if(HAL_GetTick()-timeStamp2 >= 500)
			{
				Debug_View("AutoInterval\r\n");
				timeStamp2 = HAL_GetTick();
			}
			if(HAL_GetTick()-timeStamp >= (m_rf.intervalAuto*TIME_100MS))
			{
				m_rf.expStep = STEP0;
			}

			if(!Exp_Shot_Chk())
			{
				m_rf.expStep = STEP0;
			}
		break;



	}

}

void RF_Config()
{


#if 1
	LCD_Goto_Tret();
	Exp_Config();
	AutoCal_Config();
	RF_Eg_FB_Chk();


#else
	RF_Borad_FeedBack_Test();
	Rf_Test();
#endif


}



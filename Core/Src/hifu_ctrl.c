


#include "hifu_ctrl.h"
uint8_t testExpFlag;


RF_T m_rf;
EEPROM_T m_eep;

HAND_T m_hand1;

int AutoWattDefulteTable[78] =
{
255,
11,10,9,8,7,6,5,4,3,2,1,
11,10,9,8,7,6,5,4,3,2,1,
11,10,9,8,7,6,5,4,3,2,1,
11,10,9,8,7,6,5,4,3,2,1,
11,10,9,8,7,6,5,4,3,2,1,
11,10,9,8,7,6,5,4,3,2,1,
11,10,9,8,7,6,5,4,3,2,1
};
uint8_t AutoDaDefulteTable[78];


uint32_t watt[5] ={10,100,5,20,30};
void Test_Init()
{
//	AutoCal_Avg();
}

void Rf_TD_BLS001_Table_2511()
{
	//frq
	m_eep.rfFrqBuff[0] = 0;
	m_eep.rfFrqBuff[1] = 11035;
	m_eep.rfFrqBuff[2] = 11027;
	m_eep.rfFrqBuff[3] = 10962;
	m_eep.rfFrqBuff[4] = 10992;
	m_eep.rfFrqBuff[5] = 11062;
	m_eep.rfFrqBuff[6] = 11045;
	m_eep.rfFrqBuff[7] = 11060;

	//no1
	m_eep.rfWattBuff[0] = 0;	   //0
	m_eep.rfWattBuff[1] = 1;    //0.1w
	m_eep.rfWattBuff[2] = 16;   //0.2w
	m_eep.rfWattBuff[3] = 32;   //0.3w
	m_eep.rfWattBuff[4] = 46;   //0.4w
	m_eep.rfWattBuff[5] = 64;   //0.5w
	m_eep.rfWattBuff[6] = 78;   //0.6w
	m_eep.rfWattBuff[7] = 91;   //0.7w
	m_eep.rfWattBuff[8] = 103;  //0.8w
	m_eep.rfWattBuff[9] = 118;  //0.9w
	m_eep.rfWattBuff[10] = 129;  //1.0w
	m_eep.rfWattBuff[11] = 150;  //1.1w
	//no2
	m_eep.rfWattBuff[12] = 1;   //0.1w
	m_eep.rfWattBuff[13] = 19;  //0.2w
	m_eep.rfWattBuff[14] = 37;  //0.3w
	m_eep.rfWattBuff[15] = 54;  //0.4w
	m_eep.rfWattBuff[16] = 69;  //0.5w
	m_eep.rfWattBuff[17] = 80;  //0.6w
	m_eep.rfWattBuff[18] = 96;  //0.7w
	m_eep.rfWattBuff[19] = 110; 	//0.8w
	m_eep.rfWattBuff[20] = 123;  //0.9w
	m_eep.rfWattBuff[21] = 138;  //1.0w
	m_eep.rfWattBuff[22] = 150;  //1.1w
	//no3
	m_eep.rfWattBuff[23] = 1;   //0.1w
	m_eep.rfWattBuff[24] = 13;  //0.2w
	m_eep.rfWattBuff[25] = 31;  //0.3w
	m_eep.rfWattBuff[26] = 45;  //0.4w
	m_eep.rfWattBuff[27] = 60;  //0.5w
	m_eep.rfWattBuff[28] = 72;  //0.6w
	m_eep.rfWattBuff[29] = 86;  //0.7w
	m_eep.rfWattBuff[30] = 97;  //0.8w
	m_eep.rfWattBuff[31] = 114;  //0.9w
	m_eep.rfWattBuff[32] = 125;  //1.0w
	m_eep.rfWattBuff[33] = 140;  //1.1w
	////no4
	m_eep.rfWattBuff[34] = 1;   //0.1w
	m_eep.rfWattBuff[35] = 15;  //0.2w
	m_eep.rfWattBuff[36] = 32;  //0.3w
	m_eep.rfWattBuff[37] = 46;  //0.4w
	m_eep.rfWattBuff[38] = 61;  //0.5w
	m_eep.rfWattBuff[39] = 75;  //0.6w
	m_eep.rfWattBuff[40] = 86;  //0.7w
	m_eep.rfWattBuff[41] = 101;  //0.8w
	m_eep.rfWattBuff[42] = 113;  //0.9w
	m_eep.rfWattBuff[43] = 127;  //1.0w
	m_eep.rfWattBuff[44] = 142;  //1.1w
	//no5
	m_eep.rfWattBuff[45] = 1;   //0.1w
	m_eep.rfWattBuff[46] = 19;  //0.2w
	m_eep.rfWattBuff[47] = 38;  //0.3w
	m_eep.rfWattBuff[48] = 55;  //0.4w
	m_eep.rfWattBuff[49] = 68;  //0.5w
	m_eep.rfWattBuff[50] = 85;  //0.6w
	m_eep.rfWattBuff[51] = 97;  //0.7w
	m_eep.rfWattBuff[52] = 110;  //0.8w
	m_eep.rfWattBuff[53] = 122;  //0.9w
	m_eep.rfWattBuff[54] = 136;  //1.0w
	m_eep.rfWattBuff[55] = 150;  //1.1w
	//no6
	m_eep.rfWattBuff[56] = 1;   //0.1w
	m_eep.rfWattBuff[57] = 21;  //0.2w
	m_eep.rfWattBuff[58] = 35;  //0.3w
	m_eep.rfWattBuff[59] = 50;  //0.4w
	m_eep.rfWattBuff[60] = 64;  //0.5w
	m_eep.rfWattBuff[61] = 80;  //0.6w
	m_eep.rfWattBuff[62] = 91;  //0.7w
	m_eep.rfWattBuff[63] = 104;  //0.8w
	m_eep.rfWattBuff[64] = 117;  //0.9w
	m_eep.rfWattBuff[65] = 128;  //1.0w
	m_eep.rfWattBuff[66] = 150;  //1.1w



}

void Rf_TD_BLS002_Table_2511()
{
	//frq
	m_eep.rfFrqBuff[0] = 0;
	m_eep.rfFrqBuff[1] = 11090;
	m_eep.rfFrqBuff[2] = 11037;
	m_eep.rfFrqBuff[3] = 11030;
	m_eep.rfFrqBuff[4] = 11025;
	m_eep.rfFrqBuff[5] = 11102;
	m_eep.rfFrqBuff[6] = 10972;
	m_eep.rfFrqBuff[7] = 11115;

	//no1
	m_eep.rfWattBuff[0]		= 0;
	m_eep.rfWattBuff[1]		= 1;		//0.1
	m_eep.rfWattBuff[2]		= 17;		//0.2
	m_eep.rfWattBuff[3]		= 34;		//0.3
	m_eep.rfWattBuff[4]		= 51;		//0.4
	m_eep.rfWattBuff[5]		= 68;		//0.5
	m_eep.rfWattBuff[6]		= 80;		//0.6
	m_eep.rfWattBuff[7]		= 97;		//0.7
	m_eep.rfWattBuff[8]		= 110;		//0.8
	m_eep.rfWattBuff[9]		= 126;		//0.9
	m_eep.rfWattBuff[10]	= 143;		//1.0
	m_eep.rfWattBuff[11]	= 160;		//
	//no2
	m_eep.rfWattBuff[12]	= 1	;		//0.1
	m_eep.rfWattBuff[13]	= 17;		//0.2
	m_eep.rfWattBuff[14]	= 35;		//0.3
	m_eep.rfWattBuff[15]	= 50;		//0.4
	m_eep.rfWattBuff[16]	= 64;		//0.5
	m_eep.rfWattBuff[17]	= 79;		//0.6
	m_eep.rfWattBuff[18]	= 94;		//0.7
	m_eep.rfWattBuff[19]	= 107;		//0.8
	m_eep.rfWattBuff[20]	= 120;		//0.9
	m_eep.rfWattBuff[21]	= 135;		//1.0
	m_eep.rfWattBuff[22]	= 160;		//
	//no3
	m_eep.rfWattBuff[23]	= 1	;		//0.1
	m_eep.rfWattBuff[24]	= 18;		//0.2
	m_eep.rfWattBuff[25]	= 33;		//0.3
	m_eep.rfWattBuff[26]	= 50;		//0.4
	m_eep.rfWattBuff[27]	= 66;		//0.5
	m_eep.rfWattBuff[28]	= 82;		//0.6
	m_eep.rfWattBuff[29]	= 95;		//0.7
	m_eep.rfWattBuff[30]	= 110;		//0.8
	m_eep.rfWattBuff[31]	= 122;		//0.9
	m_eep.rfWattBuff[32]	= 139;		//1.0
	m_eep.rfWattBuff[33]	= 160;		//
	//no4
	m_eep.rfWattBuff[34]	= 1	;		//0.1
	m_eep.rfWattBuff[35]	= 19;		//0.2
	m_eep.rfWattBuff[36]	= 37;		//0.3
	m_eep.rfWattBuff[37]	= 53;		//0.4
	m_eep.rfWattBuff[38]	= 72;		//0.5
	m_eep.rfWattBuff[39]	= 86;		//0.6
	m_eep.rfWattBuff[40]	= 100;		//0.7
	m_eep.rfWattBuff[41]	= 115;		//0.8
	m_eep.rfWattBuff[42]	= 130;		//0.9
	m_eep.rfWattBuff[43]	= 145;		//1.0
	m_eep.rfWattBuff[44]	= 160;		//
	//no5
	m_eep.rfWattBuff[45]	= 1	;		//0.1
	m_eep.rfWattBuff[46]	= 25;		//0.2
	m_eep.rfWattBuff[47]	= 42;		//0.3
	m_eep.rfWattBuff[48]	= 61;		//0.4
	m_eep.rfWattBuff[49]	= 76;		//0.5
	m_eep.rfWattBuff[50]	= 88;		//0.6
	m_eep.rfWattBuff[51]	= 103;		//0.7
	m_eep.rfWattBuff[52]	= 115;		//0.8
	m_eep.rfWattBuff[53]	= 129;		//0.9
	m_eep.rfWattBuff[54]	= 146;		//1.0
	m_eep.rfWattBuff[55]	= 160;		//
	//no6
	m_eep.rfWattBuff[56]	= 1	;		//0.1
	m_eep.rfWattBuff[57]	= 18;		//0.2
	m_eep.rfWattBuff[58]	= 34;		//0.3
	m_eep.rfWattBuff[59]	= 48;		//0.4
	m_eep.rfWattBuff[60]	= 63;		//0.5
	m_eep.rfWattBuff[61]	= 78;		//0.6
	m_eep.rfWattBuff[62]	= 88;		//0.7
	m_eep.rfWattBuff[63]	= 104;		//0.8
	m_eep.rfWattBuff[64]	= 119;		//0.9
	m_eep.rfWattBuff[65]	= 133;		//1.0
	m_eep.rfWattBuff[66]	= 160;		//
	//no7
	m_eep.rfWattBuff[67]	= 1	;		//0.1
	m_eep.rfWattBuff[68]	= 25;		//0.2
	m_eep.rfWattBuff[69]	= 41;		//0.3
	m_eep.rfWattBuff[70]	= 60;		//0.4
	m_eep.rfWattBuff[71]	= 75;		//0.5
	m_eep.rfWattBuff[72]	= 90;		//0.6
	m_eep.rfWattBuff[73]	= 103;		//0.7
	m_eep.rfWattBuff[74]	= 116;		//0.8
	m_eep.rfWattBuff[75]	= 132;		//0.9
	m_eep.rfWattBuff[76]	= 145;		//1.0
	m_eep.rfWattBuff[77]	= 160;		//

}


void Rf_TD_BLS001_Table_2601()
{
	//frq
	m_eep.rfFrqBuff[0] = 0;
	m_eep.rfFrqBuff[1] = 11035;
	m_eep.rfFrqBuff[2] = 11027;
	m_eep.rfFrqBuff[3] = 10962;
	m_eep.rfFrqBuff[4] = 10992;
	m_eep.rfFrqBuff[5] = 11062;
	m_eep.rfFrqBuff[6] = 11045;
	m_eep.rfFrqBuff[7] = 11060;

	//no.1
	m_eep.rfWattBuff[0]  = 0   ;
	m_eep.rfWattBuff[1]  = 1   ;//0.1w
	m_eep.rfWattBuff[2]  = 9   ;//0.2w
	m_eep.rfWattBuff[3]  = 24  ;//0.3w
	m_eep.rfWattBuff[4]  = 39  ;//0.4w
	m_eep.rfWattBuff[5]  = 50  ;//0.5w
	m_eep.rfWattBuff[6]  = 63  ;//0.6w
	m_eep.rfWattBuff[7]  = 78  ;//0.7w
	m_eep.rfWattBuff[8]  = 89  ;//0.8w
	m_eep.rfWattBuff[9]  = 101 ;//0.9w
	m_eep.rfWattBuff[10] = 115 ;//1.0w
	m_eep.rfWattBuff[11] = 160 ;//1.1w

	//no.2
	m_eep.rfWattBuff[12] = 2   ;//0.1w
	m_eep.rfWattBuff[13] = 18  ;//0.2w
	m_eep.rfWattBuff[14] = 34  ;//0.3w
	m_eep.rfWattBuff[15] = 46  ;//0.4w
	m_eep.rfWattBuff[16] = 60  ;//0.5w
	m_eep.rfWattBuff[17] = 72  ;//0.6w
	m_eep.rfWattBuff[18] = 86  ;//0.7w
	m_eep.rfWattBuff[19] = 98  ;//0.8w
	m_eep.rfWattBuff[20] = 108 ;//0.9w
	m_eep.rfWattBuff[21] = 122 ;//1.0w
	m_eep.rfWattBuff[22] = 160 ;//1.1w

	//no.3
	m_eep.rfWattBuff[23] = 1   ;//0.1w
	m_eep.rfWattBuff[24] = 14  ;//0.2w
	m_eep.rfWattBuff[25] = 28  ;//0.3w
	m_eep.rfWattBuff[26] = 42  ;//0.4w
	m_eep.rfWattBuff[27] = 52  ;//0.5w
	m_eep.rfWattBuff[28] = 64  ;//0.6w
	m_eep.rfWattBuff[29] = 76  ;//0.7w
	m_eep.rfWattBuff[30] = 87  ;//0.8w
	m_eep.rfWattBuff[31] = 101 ;//0.9w
	m_eep.rfWattBuff[32] = 110 ;//1.0w
	m_eep.rfWattBuff[33] = 160 ;//1.1w

	//no.4
	m_eep.rfWattBuff[34] = 1   ;//0.1w
	m_eep.rfWattBuff[35] = 16  ;//0.2w
	m_eep.rfWattBuff[36] = 32  ;//0.3w
	m_eep.rfWattBuff[37] = 46  ;//0.4w
	m_eep.rfWattBuff[38] = 58  ;//0.5w
	m_eep.rfWattBuff[39] = 72  ;//0.6w
	m_eep.rfWattBuff[40] = 82  ;//0.7w
	m_eep.rfWattBuff[41] = 95  ;//0.8w
	m_eep.rfWattBuff[42] = 106 ;//0.9w
	m_eep.rfWattBuff[43] = 117 ;//1.0w
	m_eep.rfWattBuff[44] = 160 ;//1.1w

	//no.5
	m_eep.rfWattBuff[45] = 2   ;//0.1w
	m_eep.rfWattBuff[46] = 22  ;//0.2w
	m_eep.rfWattBuff[47] = 40  ;//0.3w
	m_eep.rfWattBuff[48] = 52  ;//0.4w
	m_eep.rfWattBuff[49] = 64  ;//0.5w
	m_eep.rfWattBuff[50] = 80  ;//0.6w
	m_eep.rfWattBuff[51] = 92  ;//0.7w
	m_eep.rfWattBuff[52] = 102 ;//0.8w
	m_eep.rfWattBuff[53] = 115 ;//0.9w
	m_eep.rfWattBuff[54] = 126 ;//1.0w
	m_eep.rfWattBuff[55] = 160 ;//1.1w

	//no.6
	m_eep.rfWattBuff[56] = 1   ;//0.1w
	m_eep.rfWattBuff[57] = 18  ;//0.2w
	m_eep.rfWattBuff[58] = 36  ;//0.3w
	m_eep.rfWattBuff[59] = 46  ;//0.4w
	m_eep.rfWattBuff[60] = 60  ;//0.5w
	m_eep.rfWattBuff[61] = 71  ;//0.6w
	m_eep.rfWattBuff[62] = 84  ;//0.7w
	m_eep.rfWattBuff[63] = 93  ;//0.8w
	m_eep.rfWattBuff[64] = 108 ;//0.9w
	m_eep.rfWattBuff[65] = 119 ;//1.0w
	m_eep.rfWattBuff[66] = 160 ;//1.1w

	//no.7
	m_eep.rfWattBuff[67] = 2   ;//0.1w
	m_eep.rfWattBuff[68] = 20  ;//0.2w
	m_eep.rfWattBuff[69] = 36  ;//0.3w
	m_eep.rfWattBuff[70] = 50  ;//0.4w
	m_eep.rfWattBuff[71] = 64  ;//0.5w
	m_eep.rfWattBuff[72] = 76  ;//0.6w
	m_eep.rfWattBuff[73] = 88  ;//0.7w
	m_eep.rfWattBuff[74] = 98  ;//0.8w
	m_eep.rfWattBuff[75] = 112 ;//0.9w
	m_eep.rfWattBuff[76] = 122 ;//1.0w
	m_eep.rfWattBuff[77] = 160 ;//1.1w
}
void Rf_TD_BLS002_Table_2602()//260211
{

	m_eep.rfFrqBuff[0] = 0;
	m_eep.rfFrqBuff[1] = 11200;
	m_eep.rfFrqBuff[2] = 11132;
	m_eep.rfFrqBuff[3] = 11142;
	m_eep.rfFrqBuff[4] = 11145;
	m_eep.rfFrqBuff[5] = 11187;
	m_eep.rfFrqBuff[6] = 11085;
	m_eep.rfFrqBuff[7] = 11252;


	//no.1
	m_eep.rfWattBuff[0] =  0 ;
	m_eep.rfWattBuff[1] =  4  ;   //0.1w
	m_eep.rfWattBuff[2] =  30 ;   //0.2w
	m_eep.rfWattBuff[3] =  50 ;   //0.3w
	m_eep.rfWattBuff[4] =  68 ;   //0.4w
	m_eep.rfWattBuff[5] =  90 ;   //0.5w
	m_eep.rfWattBuff[6] =  108;   //0.6w
	m_eep.rfWattBuff[7] =  124;   //0.7w
	m_eep.rfWattBuff[8] =  146;   //0.8w
	m_eep.rfWattBuff[9] =  164;   //0.9w
	m_eep.rfWattBuff[10] =	184;  //1.0w
	m_eep.rfWattBuff[11] =	200;  //1.1w
	//==================
	//no.2
	m_eep.rfWattBuff[12] =	2  ;  //0.1w
	m_eep.rfWattBuff[13] =	24 ;  //0.2w
	m_eep.rfWattBuff[14] =	42 ;  //0.3w
	m_eep.rfWattBuff[15] =	60 ;  //0.4w
	m_eep.rfWattBuff[16] =	74 ;  //0.5w
	m_eep.rfWattBuff[17] =	90 ;  //0.6w
	m_eep.rfWattBuff[18] =	104;  //0.7w
	m_eep.rfWattBuff[19] =	120;  //0.8w
	m_eep.rfWattBuff[20] =	136;  //0.9w
	m_eep.rfWattBuff[21] =	152;  //1.0w
	m_eep.rfWattBuff[22] =	200;  //1.1w
	//==================
	//no.3
	m_eep.rfWattBuff[23] =	2  ;  //0.1w
	m_eep.rfWattBuff[24] =	22 ;  //0.2w
	m_eep.rfWattBuff[25] =	42 ;  //0.3w
	m_eep.rfWattBuff[26] =	60 ;  //0.4w
	m_eep.rfWattBuff[27] =	76 ;  //0.5w
	m_eep.rfWattBuff[28] =	90 ;  //0.6w
	m_eep.rfWattBuff[29] =	108;  //0.7w
	m_eep.rfWattBuff[30] =	122;  //0.8w
	m_eep.rfWattBuff[31] =	136;  //0.9w
	m_eep.rfWattBuff[32] =	154;  //1.0w
	m_eep.rfWattBuff[33] =	200;  //1.1w
	//==================
	//no.4
	m_eep.rfWattBuff[34] =	2  ;  //0.1w
	m_eep.rfWattBuff[35] =	28 ;  //0.2w
	m_eep.rfWattBuff[36] =	50 ;  //0.3w
	m_eep.rfWattBuff[37] =	68 ;  //0.4w
	m_eep.rfWattBuff[38] =	88 ;  //0.5w
	m_eep.rfWattBuff[39] =	104;  //0.6w
	m_eep.rfWattBuff[40] =	122;  //0.7w
	m_eep.rfWattBuff[41] =	140;  //0.8w
	m_eep.rfWattBuff[42] =	154;  //0.9w
	m_eep.rfWattBuff[43] =	172;  //1.0w
	m_eep.rfWattBuff[44] =	200;  //1.1w
	//==================
	//no.5
	m_eep.rfWattBuff[45] =	2  ;  //0.1w
	m_eep.rfWattBuff[46] =	28 ;  //0.2w
	m_eep.rfWattBuff[47] =	50 ;  //0.3w
	m_eep.rfWattBuff[48] =	66 ;  //0.4w
	m_eep.rfWattBuff[49] =	84 ;  //0.5w
	m_eep.rfWattBuff[50] =	98 ;  //0.6w
	m_eep.rfWattBuff[51] =	112;  //0.7w
	m_eep.rfWattBuff[52] =	128;  //0.8w
	m_eep.rfWattBuff[53] =	142;  //0.9w
	m_eep.rfWattBuff[54] =	160;  //1.0w
	m_eep.rfWattBuff[55] =	200;  //1.1w
	//==================
	//no.6
	m_eep.rfWattBuff[56] =	2  ;  //0.1w
	m_eep.rfWattBuff[57] =	22 ;  //0.2w
	m_eep.rfWattBuff[58] =	40 ;  //0.3w
	m_eep.rfWattBuff[59] =	56 ;  //0.4w
	m_eep.rfWattBuff[60] =	72 ;  //0.5w
	m_eep.rfWattBuff[61] =	86 ;  //0.6w
	m_eep.rfWattBuff[62] =	102;  //0.7w
	m_eep.rfWattBuff[63] =	116;  //0.8w
	m_eep.rfWattBuff[64] =	130;  //0.9w
	m_eep.rfWattBuff[65] =	142;  //1.0w
	m_eep.rfWattBuff[66] =	200;  //1.1w
	//==================
	//no.7
	m_eep.rfWattBuff[67] =	6  ;  //0.1w
	m_eep.rfWattBuff[68] =	30 ;  //0.2w
	m_eep.rfWattBuff[69] =	52 ;  //0.3w
	m_eep.rfWattBuff[70] =	70 ;  //0.4w
	m_eep.rfWattBuff[71] =	86 ;  //0.5w
	m_eep.rfWattBuff[72] =	104;  //0.6w
	m_eep.rfWattBuff[73] =	118;  //0.7w
	m_eep.rfWattBuff[74] =	134;  //0.8w
	m_eep.rfWattBuff[75] =	150;  //0.9w
	m_eep.rfWattBuff[76] =	164;  //1.0w
	m_eep.rfWattBuff[77] =	200;  //1.1w

}

void Rf_TD_BLS002_Table_2601()//260125
{

	//frq
	m_eep.rfFrqBuff[0] = 0;
	m_eep.rfFrqBuff[1] = 11090;
	m_eep.rfFrqBuff[2] = 11037;
	m_eep.rfFrqBuff[3] = 11030;
	m_eep.rfFrqBuff[4] = 11025;
	m_eep.rfFrqBuff[5] = 11102;
	m_eep.rfFrqBuff[6] = 10972;
	m_eep.rfFrqBuff[7] = 11115;


	//no.1
	m_eep.rfWattBuff[0] = 0 ;
	m_eep.rfWattBuff[1] = 1 ; //0.1w
	m_eep.rfWattBuff[2] = 13 ; //0.2w
	m_eep.rfWattBuff[3] = 29 ; //0.3w
	m_eep.rfWattBuff[4] = 43 ; //0.4w
	m_eep.rfWattBuff[5] = 59 ; //0.5w
	m_eep.rfWattBuff[6] = 73 ; //0.6w
	m_eep.rfWattBuff[7] = 89 ; //0.7w
	m_eep.rfWattBuff[8] = 102 ; //0.8w
	m_eep.rfWattBuff[9] = 113 ; //0.9w
	m_eep.rfWattBuff[10] = 127 ; //1.0w
	m_eep.rfWattBuff[11] = 160 ; //1.1w

	//no.2
	m_eep.rfWattBuff[12] = 1 ; //0.1w
	m_eep.rfWattBuff[13] = 16 ; //0.2w
	m_eep.rfWattBuff[14] = 34 ; //0.3w
	m_eep.rfWattBuff[15] = 48 ; //0.4w
	m_eep.rfWattBuff[16] = 60 ; //0.5w
	m_eep.rfWattBuff[17] = 75 ; //0.6w
	m_eep.rfWattBuff[18] = 86 ; //0.7w
	m_eep.rfWattBuff[19] = 100 ; //0.8w
	m_eep.rfWattBuff[20] = 114 ; //0.9w
	m_eep.rfWattBuff[21] = 126 ; //1.0w
	m_eep.rfWattBuff[22] = 160 ; //1.1w

	//no.3
	m_eep.rfWattBuff[23] = 1 ; //0.1w
	m_eep.rfWattBuff[24] = 16 ; //0.2w
	m_eep.rfWattBuff[25] = 30 ; //0.3w
	m_eep.rfWattBuff[26] = 46 ; //0.4w
	m_eep.rfWattBuff[27] = 58 ; //0.5w
	m_eep.rfWattBuff[28] = 73 ; //0.6w
	m_eep.rfWattBuff[29] = 84 ; //0.7w
	m_eep.rfWattBuff[30] = 98 ; //0.8w
	m_eep.rfWattBuff[31] = 110 ; //0.9w
	m_eep.rfWattBuff[32] = 124 ; //1.0w
	m_eep.rfWattBuff[33] = 160 ; //1.1w

	//no.4
	m_eep.rfWattBuff[34] = 1 ; //0.1w
	m_eep.rfWattBuff[35] = 20 ; //0.2w
	m_eep.rfWattBuff[36] = 38 ; //0.3w
	m_eep.rfWattBuff[37] = 50 ; //0.4w
	m_eep.rfWattBuff[38] = 66 ; //0.5w
	m_eep.rfWattBuff[39] = 80 ; //0.6w
	m_eep.rfWattBuff[40] = 94 ; //0.7w
	m_eep.rfWattBuff[41] = 106 ; //0.8w
	m_eep.rfWattBuff[42] = 124 ; //0.9w
	m_eep.rfWattBuff[43] = 136 ; //1.0w
	m_eep.rfWattBuff[44] = 160 ; //1.1w

	//no.5
	m_eep.rfWattBuff[45] = 1 ; //0.1w
	m_eep.rfWattBuff[46] = 22 ; //0.2w
	m_eep.rfWattBuff[47] = 40 ; //0.3w
	m_eep.rfWattBuff[48] = 58 ; //0.4w
	m_eep.rfWattBuff[49] = 72 ; //0.5w
	m_eep.rfWattBuff[50] = 82 ; //0.6w
	m_eep.rfWattBuff[51] = 94 ; //0.7w
	m_eep.rfWattBuff[52] = 108 ; //0.8w
	m_eep.rfWattBuff[53] = 120 ; //0.9w
	m_eep.rfWattBuff[54] = 134 ; //1.0w
	m_eep.rfWattBuff[55] = 160 ; //1.1w

	//no.6
	m_eep.rfWattBuff[56] = 1 ; //0.1w
	m_eep.rfWattBuff[57] = 16 ; //0.2w
	m_eep.rfWattBuff[58] = 30 ; //0.3w
	m_eep.rfWattBuff[59] = 46 ; //0.4w
	m_eep.rfWattBuff[60] = 56 ; //0.5w
	m_eep.rfWattBuff[61] = 70 ; //0.6w
	m_eep.rfWattBuff[62] = 82 ; //0.7w
	m_eep.rfWattBuff[63] = 94 ; //0.8w
	m_eep.rfWattBuff[64] = 107 ; //0.9w
	m_eep.rfWattBuff[65] = 120 ; //1.0w
	m_eep.rfWattBuff[66] = 160 ; //1.1w

	//no.7
	m_eep.rfWattBuff[67] = 1 ; //0.1w
	m_eep.rfWattBuff[68] = 22; //0.2w
	m_eep.rfWattBuff[69] = 38 ; //0.3w
	m_eep.rfWattBuff[70] = 54 ; //0.4w
	m_eep.rfWattBuff[71] = 66 ; //0.5w
	m_eep.rfWattBuff[72] = 80 ; //0.6w
	m_eep.rfWattBuff[73] = 94 ; //0.7w
	m_eep.rfWattBuff[74] = 108 ; //0.8w
	m_eep.rfWattBuff[75] = 120 ; //0.9w
	m_eep.rfWattBuff[76] = 134 ; //1.0w
	m_eep.rfWattBuff[77] = 160 ; //1.1w
}

void Rf_TD_BHB001_Table_260212()//260212
{
	//BHB001
	m_eep.rfFrqBuff[0] = 0;
	m_eep.rfFrqBuff[1] = 11395;
	m_eep.rfFrqBuff[2] = 11402;
	m_eep.rfFrqBuff[3] = 11400;
	m_eep.rfFrqBuff[4] = 11392;
	m_eep.rfFrqBuff[5] = 11407;
	m_eep.rfFrqBuff[6] = 11402;
	m_eep.rfFrqBuff[7] = 11412;

	m_eep.rfWattBuff[0] = 0;
	m_eep.rfWattBuff[1] = 64  ;// 10
	m_eep.rfWattBuff[2] = 118 ;// 20
	m_eep.rfWattBuff[3] = 158 ;// 30
	m_eep.rfWattBuff[4] = 188 ;// 40
	m_eep.rfWattBuff[5] = 218 ;// 50
	m_eep.rfWattBuff[6] = 244 ;// 60
	m_eep.rfWattBuff[7] = 268 ;// 70
	m_eep.rfWattBuff[8] = 294 ;// 80
	m_eep.rfWattBuff[9] = 316 ;// 90
	m_eep.rfWattBuff[10] = 336 ;// 100
	m_eep.rfWattBuff[11] = 380;

	m_eep.rfWattBuff[12] = 68  ;// 10
	m_eep.rfWattBuff[13] = 118 ;// 20
	m_eep.rfWattBuff[14] = 158 ;// 30
	m_eep.rfWattBuff[15] = 190 ;// 40
	m_eep.rfWattBuff[16] = 216 ;// 50
	m_eep.rfWattBuff[17] = 244 ;// 60
	m_eep.rfWattBuff[18] = 268 ;// 70
	m_eep.rfWattBuff[19] = 292 ;// 80
	m_eep.rfWattBuff[20] = 314 ;// 90
	m_eep.rfWattBuff[21] = 336 ;// 100
	m_eep.rfWattBuff[22] = 380;

	m_eep.rfWattBuff[23] = 72  ;// 10
	m_eep.rfWattBuff[24] = 116 ;// 20
	m_eep.rfWattBuff[25] = 158 ;// 30
	m_eep.rfWattBuff[26] = 192 ;// 40
	m_eep.rfWattBuff[27] = 220 ;// 50
	m_eep.rfWattBuff[28] = 242 ;// 60
	m_eep.rfWattBuff[29] = 266 ;// 70
	m_eep.rfWattBuff[30] = 290 ;// 80
	m_eep.rfWattBuff[31] = 310 ;// 90
	m_eep.rfWattBuff[32] = 330 ;// 100
	m_eep.rfWattBuff[33] = 380;

	m_eep.rfWattBuff[34] = 62  ;// 10
	m_eep.rfWattBuff[35] = 110 ;// 20
	m_eep.rfWattBuff[36] = 150 ;// 30
	m_eep.rfWattBuff[37] = 182 ;// 40
	m_eep.rfWattBuff[38] = 210 ;// 50
	m_eep.rfWattBuff[39] = 238 ;// 60
	m_eep.rfWattBuff[40] = 260 ;// 70
	m_eep.rfWattBuff[41] = 282 ;// 80
	m_eep.rfWattBuff[42] = 306 ;// 90
	m_eep.rfWattBuff[43] = 324 ;// 100
	m_eep.rfWattBuff[44] = 380;

	m_eep.rfWattBuff[45] = 62  ;// 10
	m_eep.rfWattBuff[46] = 112 ;// 20
	m_eep.rfWattBuff[47] = 150 ;// 30
	m_eep.rfWattBuff[48] = 184 ;// 40
	m_eep.rfWattBuff[49] = 216 ;// 50
	m_eep.rfWattBuff[50] = 242 ;// 60
	m_eep.rfWattBuff[51] = 266 ;// 70
	m_eep.rfWattBuff[52] = 290 ;// 80
	m_eep.rfWattBuff[53] = 310 ;// 90
	m_eep.rfWattBuff[54] = 330 ;// 100
	m_eep.rfWattBuff[55] = 380;

	m_eep.rfWattBuff[56] = 60  ;// 10
	m_eep.rfWattBuff[57] = 116 ;// 20
	m_eep.rfWattBuff[58] = 156 ;// 30
	m_eep.rfWattBuff[59] = 190 ;// 40
	m_eep.rfWattBuff[60] = 216 ;// 50
	m_eep.rfWattBuff[61] = 248 ;// 60
	m_eep.rfWattBuff[62] = 270 ;// 70
	m_eep.rfWattBuff[63] = 294 ;// 80
	m_eep.rfWattBuff[64] = 316 ;// 90
	m_eep.rfWattBuff[65] = 338 ;// 100
	m_eep.rfWattBuff[66] = 380;

	m_eep.rfWattBuff[67] = 64  ;// 10
	m_eep.rfWattBuff[68] = 114 ;// 20
	m_eep.rfWattBuff[69] = 154 ;// 30
	m_eep.rfWattBuff[70] = 186 ;// 40
	m_eep.rfWattBuff[71] = 216 ;// 50
	m_eep.rfWattBuff[72] = 244 ;// 60
	m_eep.rfWattBuff[73] = 270 ;// 70
	m_eep.rfWattBuff[74] = 294 ;// 80
	m_eep.rfWattBuff[75] = 316 ;// 90
	m_eep.rfWattBuff[76] = 334 ;// 100
	m_eep.rfWattBuff[77] = 380 ;


}
void Rf_TD_BHB002_Table_260212()//260212
{
	//BHB002
	m_eep.rfFrqBuff[0] = 0;
	m_eep.rfFrqBuff[1] = 11380;
	m_eep.rfFrqBuff[2] = 11350;
	m_eep.rfFrqBuff[3] = 11305;
	m_eep.rfFrqBuff[4] = 11345;
	m_eep.rfFrqBuff[5] = 11335;
	m_eep.rfFrqBuff[6] = 11352;
	m_eep.rfFrqBuff[7] = 11332;

#if 0//OLD BOARD
			m_eep.rfWattBuff[10] = 162 ; //1.0w
			m_eep.rfWattBuff[21] = 144 ; //1.0w
			m_eep.rfWattBuff[32] = 144 ; //1.0w
			m_eep.rfWattBuff[43] = 156 ; //1.0w
			m_eep.rfWattBuff[54] = 154 ; //1.0w
			m_eep.rfWattBuff[65] = 152 ; //1.0w
			m_eep.rfWattBuff[76] = 146 ; //1.0w
#else//NEW BOARD

	m_eep.rfWattBuff[0] = 0;
	m_eep.rfWattBuff[1] = 64 ;//  0.1W
	m_eep.rfWattBuff[2] = 114; // 0.2W
	m_eep.rfWattBuff[3] = 56; // 0.3W
	m_eep.rfWattBuff[4] = 188; // 0.4W
	m_eep.rfWattBuff[5] = 216; // 0.5W
	m_eep.rfWattBuff[6] = 248; // 0.6W
	m_eep.rfWattBuff[7] = 272; // 0.7W
	m_eep.rfWattBuff[8] = 296; // 0.8W
	m_eep.rfWattBuff[9] = 320; // 0.9W
	m_eep.rfWattBuff[10] = 338; // 1.0W
	m_eep.rfWattBuff[11] = 380;    // 1.1W

	m_eep.rfWattBuff[12] = 58 ;//  0.1W
	m_eep.rfWattBuff[13] = 112; // 0.2W
	m_eep.rfWattBuff[14] = 150; // 0.3W
	m_eep.rfWattBuff[15] = 184; // 0.4W
	m_eep.rfWattBuff[16] = 218; // 0.5W
	m_eep.rfWattBuff[17] = 242; // 0.6W
	m_eep.rfWattBuff[18] = 268; // 0.7W
	m_eep.rfWattBuff[19] = 290; // 0.8W
	m_eep.rfWattBuff[20] = 314; // 0.9W
	m_eep.rfWattBuff[21] = 332; // 1.0W
	m_eep.rfWattBuff[22] = 380;    // 1.1W

	m_eep.rfWattBuff[23] = 68 ;//  0.1W
	m_eep.rfWattBuff[24] = 116; // 0.2W
	m_eep.rfWattBuff[25] = 154; // 0.3W
	m_eep.rfWattBuff[26] = 182; // 0.4W
	m_eep.rfWattBuff[27] = 218; // 0.5W
	m_eep.rfWattBuff[28] = 240; // 0.6W
	m_eep.rfWattBuff[29] = 266; // 0.7W
	m_eep.rfWattBuff[30] = 290; // 0.8W
	m_eep.rfWattBuff[31] = 316; // 0.9W
	m_eep.rfWattBuff[32] = 334; // 1.0W
	m_eep.rfWattBuff[33] = 380;    // 1.1W

	m_eep.rfWattBuff[34] = 64 ;//  0.1W
	m_eep.rfWattBuff[35] = 112; // 0.2W
	m_eep.rfWattBuff[36] = 150; // 0.3W
	m_eep.rfWattBuff[37] = 186; // 0.4W
	m_eep.rfWattBuff[38] = 210; // 0.5W
	m_eep.rfWattBuff[39] = 238; // 0.6W
	m_eep.rfWattBuff[40] = 262; // 0.7W
	m_eep.rfWattBuff[41] = 282; // 0.8W
	m_eep.rfWattBuff[42] = 304; // 0.9W
	m_eep.rfWattBuff[43] = 326; // 1.0W
	m_eep.rfWattBuff[44] = 380;    // 1.1W

	m_eep.rfWattBuff[45] = 66 ;//  0.1W
	m_eep.rfWattBuff[46] = 116; // 0.2W
	m_eep.rfWattBuff[47] = 148; // 0.3W
	m_eep.rfWattBuff[48] = 190; // 0.4W
	m_eep.rfWattBuff[49] = 218; // 0.5W
	m_eep.rfWattBuff[50] = 246; // 0.6W
	m_eep.rfWattBuff[51] = 266; // 0.7W
	m_eep.rfWattBuff[52] = 296; // 0.8W
	m_eep.rfWattBuff[53] = 316; // 0.9W
	m_eep.rfWattBuff[54] = 336; // 1.0W
	m_eep.rfWattBuff[55] = 380;    // 1.1W

	m_eep.rfWattBuff[56] = 62 ;//  0.1W
	m_eep.rfWattBuff[57] = 112; // 0.2W
	m_eep.rfWattBuff[58] = 150; // 0.3W
	m_eep.rfWattBuff[59] = 182; // 0.4W
	m_eep.rfWattBuff[60] = 216; // 0.5W
	m_eep.rfWattBuff[61] = 240; // 0.6W
	m_eep.rfWattBuff[62] = 264; // 0.7W
	m_eep.rfWattBuff[63] = 288; // 0.8W
	m_eep.rfWattBuff[64] = 308; // 0.9W
	m_eep.rfWattBuff[65] = 328; // 1.0W
	m_eep.rfWattBuff[66] = 380;    // 1.1W

	m_eep.rfWattBuff[67] = 58 ;//  0.1W
	m_eep.rfWattBuff[68] = 110; // 0.2W
	m_eep.rfWattBuff[69] = 148; // 0.3W
	m_eep.rfWattBuff[70] = 180; // 0.4W
	m_eep.rfWattBuff[71] = 212; // 0.5W
	m_eep.rfWattBuff[72] = 236; // 0.6W
	m_eep.rfWattBuff[73] = 266; // 0.7W
	m_eep.rfWattBuff[74] = 288; // 0.8W
	m_eep.rfWattBuff[75] = 308; // 0.9W
	m_eep.rfWattBuff[76] = 326; // 1.0W
	m_eep.rfWattBuff[77] = 380;    // 1.1W

#endif



}
void Rf_TD_BHB003_Table_260212()//260212
{
	//BHB003
	m_eep.rfFrqBuff[0] = 0;
	m_eep.rfFrqBuff[1] = 11447;
	m_eep.rfFrqBuff[2] = 11285;
	m_eep.rfFrqBuff[3] = 11420;
	m_eep.rfFrqBuff[4] = 11375;
	m_eep.rfFrqBuff[5] = 11360;
	m_eep.rfFrqBuff[6] = 11385;
	m_eep.rfFrqBuff[7] = 11427;

	m_eep.rfWattBuff[10] = 174 ; //1.0w
	m_eep.rfWattBuff[21] = 140 ; //1.0w
	m_eep.rfWattBuff[32] = 170 ; //1.0w
	m_eep.rfWattBuff[43] = 166 ; //1.0w
	m_eep.rfWattBuff[54] = 152 ; //1.0w
	m_eep.rfWattBuff[65] = 162 ; //1.0w
	m_eep.rfWattBuff[76] = 160 ; //1.0w


}





void Rf_TD_BHB003_Table_260212_test()//260212
{
	//BHB003
	m_eep.rfFrqBuff[0] = 0;
	m_eep.rfFrqBuff[1] = 11447;
	m_eep.rfFrqBuff[2] = 11285;
	m_eep.rfFrqBuff[3] = 11420;
	m_eep.rfFrqBuff[4] = 11375;
	m_eep.rfFrqBuff[5] = 11360;
	m_eep.rfFrqBuff[6] = 11385;
	m_eep.rfFrqBuff[7] = 11427;

	m_eep.rfWattBuff[10] = BHB0003_1W_1 ; //1.0w
	m_eep.rfWattBuff[11] = BHB0003_1W_1 ; //1.0w
	for(int i =1 ;i <= 9;i++)
	{
		float ffdata = (BHB0003_1W_1/10.0)*i;
		m_eep.rfWattBuff[i] = ffdata;
	}


	m_eep.rfWattBuff[21] = BHB0003_1W_2 ; //1.0w
	m_eep.rfWattBuff[22] = BHB0003_1W_2 ; //1.0w
	for(int i =1 ;i <= 9;i++)
	{
		m_eep.rfWattBuff[i+11] = (BHB0003_1W_2/10.0)*i;
	}

	m_eep.rfWattBuff[32] = BHB0003_1W_3 ; //1.0w
	m_eep.rfWattBuff[33] = BHB0003_1W_3 ; //1.0w
	for(int i =1 ;i <= 9;i++)
	{
		m_eep.rfWattBuff[i+22] = (BHB0003_1W_3/10.0)*i;
	}


	m_eep.rfWattBuff[43] = BHB0003_1W_4 ; //1.0w
	m_eep.rfWattBuff[44] = BHB0003_1W_4 ; //1.0w
	for(int i =1 ;i <= 9;i++)
	{
		m_eep.rfWattBuff[i+33] = (BHB0003_1W_4/10.0)*i;
	}

	m_eep.rfWattBuff[54] = BHB0003_1W_5 ; //1.0w
	m_eep.rfWattBuff[55] = BHB0003_1W_5 ; //1.0w
	for(int i =1 ;i <= 9;i++)
	{
		m_eep.rfWattBuff[i+44] = (BHB0003_1W_5/10.0)*i;
	}

	m_eep.rfWattBuff[65] = BHB0003_1W_6 ; //1.0w
	m_eep.rfWattBuff[66] = BHB0003_1W_6 ; //1.0w
	for(int i =1 ;i <= 9;i++)
	{
		m_eep.rfWattBuff[i+55] = (BHB0003_1W_6/10.0)*i;
	}

	m_eep.rfWattBuff[76] = BHB0003_1W_7 ; //1.0w
	m_eep.rfWattBuff[77] = BHB0003_1W_7 ; //1.0w
	for(int i =1 ;i <= 9;i++)
	{
		m_eep.rfWattBuff[i+66] = (BHB0003_1W_7/10.0)*i;
	}




}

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

void Rf_TD_BHB005_Table_260212()//260212
{
	//BHB005
	m_eep.rfFrqBuff[0] = 0;
	m_eep.rfFrqBuff[1] = 11402;
	m_eep.rfFrqBuff[2] = 11430;
	m_eep.rfFrqBuff[3] = 11407;
	m_eep.rfFrqBuff[4] = 11367;
	m_eep.rfFrqBuff[5] = 11285;
	m_eep.rfFrqBuff[6] = 11322;
	m_eep.rfFrqBuff[7] = 11307;

#if 0//OLD BOARD
		m_eep.rfWattBuff[10] = 190 ; //1.0w
		m_eep.rfWattBuff[21] = 186 ; //1.0w
		m_eep.rfWattBuff[32] = 180 ; //1.0w
		m_eep.rfWattBuff[43] = 200; //1.0w
		m_eep.rfWattBuff[54] = 176 ; //1.0w
		m_eep.rfWattBuff[65] = 168 ; //1.0w
		m_eep.rfWattBuff[76] = 158 ; //1.0w
#else//NEW BOARD
		m_eep.rfWattBuff[10] = 328 ; //1.0w
		m_eep.rfWattBuff[21] = 396 ; //1.0w
		m_eep.rfWattBuff[32] = 326 ; //1.0w
		m_eep.rfWattBuff[43] = 324; //1.0w
		m_eep.rfWattBuff[54] = 334 ; //1.0w
		m_eep.rfWattBuff[65] = 322 ; //1.0w
		m_eep.rfWattBuff[76] = 322 ; //1.0w

#endif


}

void Rf_TD_BHA001_Table_260306()
{
	//BHB005
	m_eep.rfFrqBuff[0] = 0;
	m_eep.rfFrqBuff[1] = 12065;
	m_eep.rfFrqBuff[2] = 12010;
	m_eep.rfFrqBuff[3] = 12100;
	m_eep.rfFrqBuff[4] = 12155;
	m_eep.rfFrqBuff[5] = 12210;
	m_eep.rfFrqBuff[6] = 12075;
	m_eep.rfFrqBuff[7] = 12055;

	m_eep.rfWattBuff[0] = 0;

	m_eep.rfWattBuff[1] = 19;
	m_eep.rfWattBuff[2] = 59;
	m_eep.rfWattBuff[3] = 91;
	m_eep.rfWattBuff[4] = 119;
	m_eep.rfWattBuff[5] = 147;
	m_eep.rfWattBuff[6] = 177;
	m_eep.rfWattBuff[7] = 205;
	m_eep.rfWattBuff[8] = 225;
	m_eep.rfWattBuff[9] = 247;
	m_eep.rfWattBuff[10] = 265;
	m_eep.rfWattBuff[11] = 290;

	m_eep.rfWattBuff[12] = 23;
	m_eep.rfWattBuff[13] = 61;
	m_eep.rfWattBuff[14] = 93;
	m_eep.rfWattBuff[15] = 121;
	m_eep.rfWattBuff[16] = 149;
	m_eep.rfWattBuff[17] = 177;
	m_eep.rfWattBuff[18] = 199;
	m_eep.rfWattBuff[19] = 221;
	m_eep.rfWattBuff[20] = 241;
	m_eep.rfWattBuff[21] = 261;
	m_eep.rfWattBuff[22] = 290;

	m_eep.rfWattBuff[23] = 23;
	m_eep.rfWattBuff[24] = 65;
	m_eep.rfWattBuff[25] = 97;
	m_eep.rfWattBuff[26] = 127;
	m_eep.rfWattBuff[27] = 153;
	m_eep.rfWattBuff[28] = 181;
	m_eep.rfWattBuff[29] = 203;
	m_eep.rfWattBuff[30] = 225;
	m_eep.rfWattBuff[31] = 245;
	m_eep.rfWattBuff[32] = 267;
	m_eep.rfWattBuff[33] = 290;

	m_eep.rfWattBuff[34] = 19;
	m_eep.rfWattBuff[35] = 63;
	m_eep.rfWattBuff[36] = 99;
	m_eep.rfWattBuff[37] = 129;
	m_eep.rfWattBuff[38] = 159;
	m_eep.rfWattBuff[39] = 187;
	m_eep.rfWattBuff[40] = 211;
	m_eep.rfWattBuff[41] = 235;
	m_eep.rfWattBuff[42] = 257;
	m_eep.rfWattBuff[43] = 277;
	m_eep.rfWattBuff[44] = 290;

	m_eep.rfWattBuff[45] = 21;
	m_eep.rfWattBuff[46] = 65;
	m_eep.rfWattBuff[47] = 99;
	m_eep.rfWattBuff[48] = 125;
	m_eep.rfWattBuff[49] = 157;
	m_eep.rfWattBuff[50] = 183;
	m_eep.rfWattBuff[51] = 209;
	m_eep.rfWattBuff[52] = 233;
	m_eep.rfWattBuff[53] = 251;
	m_eep.rfWattBuff[54] = 269;
	m_eep.rfWattBuff[55] = 290;

	m_eep.rfWattBuff[56] = 27;
	m_eep.rfWattBuff[57] = 75;
	m_eep.rfWattBuff[58] = 109;
	m_eep.rfWattBuff[59] = 139;
	m_eep.rfWattBuff[60] = 163;
	m_eep.rfWattBuff[61] = 189;
	m_eep.rfWattBuff[62] = 213;
	m_eep.rfWattBuff[63] = 235;
	m_eep.rfWattBuff[64] = 255;
	m_eep.rfWattBuff[65] = 275;
	m_eep.rfWattBuff[66] = 290;

	m_eep.rfWattBuff[67] = 35;
	m_eep.rfWattBuff[68] = 73;
	m_eep.rfWattBuff[69] = 105;
	m_eep.rfWattBuff[70] = 131;
	m_eep.rfWattBuff[71] = 159;
	m_eep.rfWattBuff[72] = 187;
	m_eep.rfWattBuff[73] = 213;
	m_eep.rfWattBuff[74] = 237;
	m_eep.rfWattBuff[75] = 259;
	m_eep.rfWattBuff[76] = 279;
	m_eep.rfWattBuff[77] = 290;



}

void Rf_TD_BLS002_Table_Auto_frQ()// ï¿½ï¿½ï¿½Ä¼ï¿½ ï¿½Ù²ã°¡ï¿½é¼­ ï¿½ï¿½ï¿½ï¿½ ï¿½ï¿½ï¿½ï¿½ï¿?ï¿½ï¿½ï¿½ï¿½ ï¿½ï¿½ï¿½Ä¼ï¿½
{

/*

1ï¿½ï¿½Æ®ï¿½ï¿½ ï¿½Ø´ï¿½ï¿½Ï´Â°ï¿½

ACal 0 102 -> 100 99 101 101 100 avg : 100
ACal 1 104 -> 100 101 100 100 99 avg : 100
ACal 2 112 -> 101 102 101 101 101 avg : 101
ACal 3 110 -> 100 101 100 100 100 avg : 100
ACal 4 104 -> 101 101 102 101 101 avg : 101
ACal 5 104 -> 102 104 100 100 101 avg : 101
ACal 6 104 -> 98 96 96 97 121 avg : 102

ï¿½ì¼± 1.0wï¿½ï¿½ Ã£ï¿½ï¿½ ï¿½ï¿½ï¿½ï¿½ï¿½ï¿½ï¿½ï¿½ ï¿½ï¿½ï¿½ï¿½


*/


	//frq
	m_eep.rfFrqBuff[0] = 0;
	m_eep.rfFrqBuff[1] = 10940;
	m_eep.rfFrqBuff[2] = 10930;
	m_eep.rfFrqBuff[3] = 10930;
	m_eep.rfFrqBuff[4] = 10860;
	m_eep.rfFrqBuff[5] = 10950;
	m_eep.rfFrqBuff[6] = 10910;
	m_eep.rfFrqBuff[7] = 10990;

	//no.1
	m_eep.rfWattBuff[0] = 0 ;
	m_eep.rfWattBuff[1] = 1 ; //0.1w
	m_eep.rfWattBuff[2] = 13 ; //0.2w
	m_eep.rfWattBuff[3] = 29 ; //0.3w
	m_eep.rfWattBuff[4] = 43 ; //0.4w
	m_eep.rfWattBuff[5] = 59 ; //0.5w
	m_eep.rfWattBuff[6] = 73 ; //0.6w
	m_eep.rfWattBuff[7] = 89 ; //0.7w
	m_eep.rfWattBuff[8] = 102 ; //0.8w
	m_eep.rfWattBuff[9] = 113 ; //0.9w
	m_eep.rfWattBuff[10] = 102 ; //1.0w
	m_eep.rfWattBuff[11] = 160 ; //1.1w

	//no.2
	m_eep.rfWattBuff[12] = 1 ; //0.1w
	m_eep.rfWattBuff[13] = 16 ; //0.2w
	m_eep.rfWattBuff[14] = 34 ; //0.3w
	m_eep.rfWattBuff[15] = 48 ; //0.4w
	m_eep.rfWattBuff[16] = 60 ; //0.5w
	m_eep.rfWattBuff[17] = 75 ; //0.6w
	m_eep.rfWattBuff[18] = 86 ; //0.7w
	m_eep.rfWattBuff[19] = 100 ; //0.8w
	m_eep.rfWattBuff[20] = 114 ; //0.9w
	m_eep.rfWattBuff[21] = 104 ; //1.0w
	m_eep.rfWattBuff[22] = 160 ; //1.1w

	//no.3
	m_eep.rfWattBuff[23] = 1 ; //0.1w
	m_eep.rfWattBuff[24] = 16 ; //0.2w
	m_eep.rfWattBuff[25] = 30 ; //0.3w
	m_eep.rfWattBuff[26] = 46 ; //0.4w
	m_eep.rfWattBuff[27] = 58 ; //0.5w
	m_eep.rfWattBuff[28] = 73 ; //0.6w
	m_eep.rfWattBuff[29] = 84 ; //0.7w
	m_eep.rfWattBuff[30] = 98 ; //0.8w
	m_eep.rfWattBuff[31] = 110 ; //0.9w
	m_eep.rfWattBuff[32] = 112 ; //1.0w
	m_eep.rfWattBuff[33] = 160 ; //1.1w

	//no.4
	m_eep.rfWattBuff[34] = 1 ; //0.1w
	m_eep.rfWattBuff[35] = 20 ; //0.2w
	m_eep.rfWattBuff[36] = 38 ; //0.3w
	m_eep.rfWattBuff[37] = 50 ; //0.4w
	m_eep.rfWattBuff[38] = 66 ; //0.5w
	m_eep.rfWattBuff[39] = 80 ; //0.6w
	m_eep.rfWattBuff[40] = 94 ; //0.7w
	m_eep.rfWattBuff[41] = 106 ; //0.8w
	m_eep.rfWattBuff[42] = 124 ; //0.9w
	m_eep.rfWattBuff[43] = 110 ; //1.0w
	m_eep.rfWattBuff[44] = 160 ; //1.1w

	//no.5
	m_eep.rfWattBuff[45] = 1 ; //0.1w
	m_eep.rfWattBuff[46] = 22 ; //0.2w
	m_eep.rfWattBuff[47] = 40 ; //0.3w
	m_eep.rfWattBuff[48] = 58 ; //0.4w
	m_eep.rfWattBuff[49] = 72 ; //0.5w
	m_eep.rfWattBuff[50] = 82 ; //0.6w
	m_eep.rfWattBuff[51] = 94 ; //0.7w
	m_eep.rfWattBuff[52] = 108 ; //0.8w
	m_eep.rfWattBuff[53] = 120 ; //0.9w
	m_eep.rfWattBuff[54] = 104 ; //1.0w
	m_eep.rfWattBuff[55] = 160 ; //1.1w

	//no.6
	m_eep.rfWattBuff[56] = 1 ; //0.1w
	m_eep.rfWattBuff[57] = 16 ; //0.2w
	m_eep.rfWattBuff[58] = 30 ; //0.3w
	m_eep.rfWattBuff[59] = 46 ; //0.4w
	m_eep.rfWattBuff[60] = 56 ; //0.5w
	m_eep.rfWattBuff[61] = 70 ; //0.6w
	m_eep.rfWattBuff[62] = 82 ; //0.7w
	m_eep.rfWattBuff[63] = 94 ; //0.8w
	m_eep.rfWattBuff[64] = 107 ; //0.9w
	m_eep.rfWattBuff[65] = 104 ; //1.0w
	m_eep.rfWattBuff[66] = 160 ; //1.1w

	//no.7
	m_eep.rfWattBuff[67] = 1 ; //0.1w
	m_eep.rfWattBuff[68] = 22; //0.2w
	m_eep.rfWattBuff[69] = 38 ; //0.3w
	m_eep.rfWattBuff[70] = 54 ; //0.4w
	m_eep.rfWattBuff[71] = 66 ; //0.5w
	m_eep.rfWattBuff[72] = 80 ; //0.6w
	m_eep.rfWattBuff[73] = 94 ; //0.7w
	m_eep.rfWattBuff[74] = 108 ; //0.8w
	m_eep.rfWattBuff[75] = 120 ; //0.9w
	m_eep.rfWattBuff[76] = 104 ; //1.0w
	m_eep.rfWattBuff[77] = 160 ; //1.1w
}

void Rf_Init()
{
//	HP1_Pwr_ON();
	m_rf.pluseOn = 0;
	m_rf.pluseLevel = PWM_H_LEVEL;
	RF_Pulse_Signal_GPIO_Port_L();
	HAL_Delay(1500);
	RF_Pwr_ON();
	m_rf.frqQ = AUTO_FRQ_MIN;
	m_rf.tranduEnd = 6;
	for(int i =0 ;i < 7;i++)
	{
		m_eep.rfWattBuff[11*(i+1)] = 321 ;//1.1w not Use
		Tx_Hand1_Msg(CMD_TRANDU1_WATT005+(11*i), 321); //ï¿½Ó½ï¿½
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
	m_rf.PulseOption = 2;
	m_rf.interval = 10;
	m_rf.currentShot = 0;
	m_rf.totaEnergy = 0;

	Tx_LCD_Msg(CMD_ENERGY, m_rf.energy);
	Tx_LCD_Msg(CMD_PULSE_DURATION, m_rf.pulseDuration);
	Tx_LCD_Msg(CMD_POST_COOLING, m_rf.postCooling);
	Tx_LCD_Msg(CMD_TEST_PULSE, m_rf.PulseOption);
	Tx_LCD_Msg(CMD_INTERVAL, m_rf.interval);

	Tx_LCD_Msg(CMD_CURRENT_SHOT, m_rf.currentShot);
	Tx_LCD_Msg(CMD_TOTAL_JOULE, m_rf.totaEnergy);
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
	m_rf.txBuff[RF_INDEX_ADDR] = 'B';//ï¿½ï¿½ï¿½Ê·ï¿½ï¿½ï¿½ï¿½ï¿½ B, ï¿½Ã½ï¿½ï¿½ï¿½ b
	m_rf.txBuff[RF_INDEX_CMD] = GEN_STATUS_CHECK;

	m_rf.txBuff[RF_INDEX_DATA] = 0x00;


	for(int i =0 ;i <= RF_INDEX_DATA ;i++)
	{
		m_rf.txBuff[RF_INDEX_DATA+1] ^= m_rf.txBuff[i];
	}

	m_rf.txBuff[RF_INDEX_DATA+2] = ETX;
	Debug_Tx_GenStatus_Check_Printf();
	Tx_RF_Msg(m_rf.txBuff, len);
	memset(m_rf.txBuff, 0, 30);

}
void Tx_RF_Version_Check()
{

	uint8_t len = 0;

	len = RF_NUM_FIX+1;
	m_rf.txBuff[RF_INDEX_STX] = STX;
	m_rf.txBuff[RF_INDEX_LEN] = len;
	m_rf.txBuff[RF_INDEX_ADDR] = 'B';//ï¿½ï¿½ï¿½Ê·ï¿½ï¿½ï¿½ï¿½ï¿½ B, ï¿½Ã½ï¿½ï¿½ï¿½ b
	m_rf.txBuff[RF_INDEX_CMD] = GEN_GET_VERSION;

	m_rf.txBuff[RF_INDEX_DATA] = 0x00;


	for(int i =0 ;i <= RF_INDEX_DATA ;i++)
	{
		m_rf.txBuff[RF_INDEX_DATA+1] ^= m_rf.txBuff[i];
	}

	m_rf.txBuff[RF_INDEX_DATA+2] = ETX;
	Debug_printf_str("[TX_RF] Version Check\r\n");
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
	m_rf.txBuff[RF_INDEX_ADDR] = 'B';//ï¿½ï¿½ï¿½Ê·ï¿½ï¿½ï¿½ï¿½ï¿½ B, ï¿½Ã½ï¿½ï¿½ï¿½ b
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
	m_rf.txBuff[RF_INDEX_ADDR] = 'B';//ï¿½ï¿½ï¿½Ê·ï¿½ï¿½ï¿½ï¿½ï¿½ B, ï¿½Ã½ï¿½ï¿½ï¿½ b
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
	m_rf.txBuff[RF_INDEX_ADDR] = 'B';//ï¿½ï¿½ï¿½Ê·ï¿½ï¿½ï¿½ï¿½ï¿½ B, ï¿½Ã½ï¿½ï¿½ï¿½ b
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
	m_rf.txBuff[RF_INDEX_ADDR] = 'B';//ï¿½ï¿½ï¿½Ê·ï¿½ï¿½ï¿½ï¿½ï¿½ B, ï¿½Ã½ï¿½ï¿½ï¿½ b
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
	m_rf.txBuff[RF_INDEX_ADDR] = 'B';//ï¿½ï¿½ï¿½Ê·ï¿½ï¿½ï¿½ï¿½ï¿½ B, ï¿½Ã½ï¿½ï¿½ï¿½ b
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
	m_rf.txBuff[RF_INDEX_ADDR] = 'B';//ï¿½ï¿½ï¿½Ê·ï¿½ï¿½ï¿½ï¿½ï¿½ B, ï¿½Ã½ï¿½ï¿½ï¿½ b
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
	m_rf.txBuff[RF_INDEX_ADDR] = 'B';//ï¿½ï¿½ï¿½Ê·ï¿½ï¿½ï¿½ï¿½ï¿½ B, ï¿½Ã½ï¿½ï¿½ï¿½ b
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
	Debug_printf_str("Common Watt : %u\r\n",da);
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
	m_rf.txBuff[RF_INDEX_ADDR] = 'B';//ï¿½ï¿½ï¿½Ê·ï¿½ï¿½ï¿½ï¿½ï¿½ B, ï¿½Ã½ï¿½ï¿½ï¿½ b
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
	m_rf.txBuff[RF_INDEX_ADDR] = 'B';//ï¿½ï¿½ï¿½Ê·ï¿½ï¿½ï¿½ï¿½ï¿½ B, ï¿½Ã½ï¿½ï¿½ï¿½ b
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
	m_rf.txBuff[RF_INDEX_ADDR] = 'B';//ï¿½ï¿½ï¿½Ê·ï¿½ï¿½ï¿½ï¿½ï¿½ B, ï¿½Ã½ï¿½ï¿½ï¿½ b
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


void Rx_RF_Get(uint8_t getData) // HAL_UART_RxCpltCallback È£Ãâ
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
		if((m_rf.rxCnt>=5) && m_rf.rxStart)// ¹«Á¶°Ç rxµ¥ÀÌÅÍ´Â ÃÖ¼Ò 5¹ÙÀÌÆ® ÀÌ»óÀº µé¾î¿È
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
	m_rf.rxCnt %= 50;// ÃÖ´ë rx±æÀÌ´Â 30ÀÓ ¾ÈÀü»§À¸·Î 50ÇØ³õÀ½

	if(m_rf.rxStart && m_rf.rxEnd)
	{
		memcpy(m_rf.cpyRxBuff, m_rf.rxBuff, sizeof(m_rf.cpyRxBuff));
		m_rf.cpyRxCnt = m_rf.rxCnt;
		memset(m_rf.rxBuff, 0, sizeof(m_rf.rxBuff));
		m_rf.rxCnt = 0;
	}

	//m_rf.lastTimeStamp = HAL_GetTick();
}

void RF_Buff_Chk() //mainÈ£Ãâ
{

	if(m_rf.rxStart && m_rf.rxEnd)
	{
		m_rf.rxStart = 0;
		m_rf.rxEnd = 0;
		//	m_rf.cpyRxBuff m_rf.cpyRxCnt ÆÄ½Ì

		//ÆÄ½ÌÈÄ °ª¸®¼Â
		memset(m_rf.cpyRxBuff, 0, sizeof(m_rf.cpyRxBuff));
		m_rf.cpyRxCnt = 0;
	}
	if(m_rf.rxErrCnt)
	{
		HAL_UART_Transmit(&huart1,m_rf.rxErrBuff, m_rf.rxErrCnt,100);
		m_rf.rxErrCnt = 0;
	}

}

void RF_Pwm_On()
{
	m_rf.pluseOn = 1;
	m_rf.pluseTimeStamp = HAL_GetTick();
	m_rf.fbTimeStamp = m_rf.pluseTimeStamp;
	Pulse_Trig_TimeSave();
	m_rf.pluseLevel = PWM_H_LEVEL;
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
	Debug_printf_str("Sec");

	if(m_rf.trigCnt>=2)
	{
		for(int i =0 ;i < m_rf.trigCnt-1;i++)
		{
			timeGap = m_rf.trigTemeStamp[i+1] -m_rf.trigTemeStamp[i];
			Debug_printf_str("%d /", timeGap);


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

	Debug_Printf(">>================================",1 );

}


void RF_Pwm_Conter_Common(uint8_t pulseNum)
{
	if(m_rf.pluseOn)
	{
		switch (m_rf.pluseLevel)
		{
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
		m_rf.pluseLevel = PWM_H_LEVEL;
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
	m_rf.pluseLevel = PWM_H_LEVEL;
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
		Debug_printf_str("<%d> : ",i);
		for(int j =0 ;j < 5;j++)
		{
			Debug_printf_str("%u /", m_rf.FBtestBuff[j][i]);
		}
		Debug_printf_str("\r\n");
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

	Debug_printf_str(">>[%u] [%u]\r\n", m_rf.FBbuff[idx][0], m_rf.FBbuff[idx][1]);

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
			totalTime = m_rf.pulseDuration*TIME_100MS + m_rf.postCooling*TIME_100MS + m_rf.interval*TIME_100MS;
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

int compare_32(const void *a, const void *b)    // ï¿½ï¿½ï¿½ï¿½ï¿½ï¿½ï¿½ï¿½ ï¿½ï¿½ ï¿½Ô¼ï¿½ (uint32_t ï¿½ï¿½ï¿½ï¿½)
{
    int num1 = *(int *)a;
    int num2 = *(int *)b;

    if (num1 < num2)    // aï¿½ï¿½ bï¿½ï¿½ï¿½ï¿½ ï¿½ï¿½ï¿½ï¿½ ï¿½ï¿½ï¿½ï¿½
        return -1;      // -1 ï¿½ï¿½È¯

    if (num1 > num2)    // aï¿½ï¿½ bï¿½ï¿½ï¿½ï¿½ Å¬ ï¿½ï¿½ï¿½ï¿½
        return 1;       // 1 ï¿½ï¿½È¯

    return 0;    // aï¿½ï¿½ bï¿½ï¿½ ï¿½ï¿½ï¿½ï¿½ ï¿½ï¿½ï¿½ï¿½ 0 ï¿½ï¿½È¯
}


int tranduOut = 6;
int qsortBuff[5] = {0,};
int qsort10Buff[10] = {0,};

int AutoCal_Avg()// ï¿½ï¿½ï¿½ï¿½ï¿½ï¿½ï¿½ï¿½ï¿½ï¿½ï¿½ï¿½ ï¿½ï¿½ï¿½ï¿½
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
	printf("avg : %d \r\n",avgInt);
	memset(qsortBuff, 0, sizeof(qsortBuff));

	return avg;

}

int AutoCal_10_Avg()// ï¿½ï¿½ï¿½ï¿½ï¿½ï¿½ï¿½ï¿½ï¿½ï¿½ï¿½ï¿½ ï¿½ï¿½ï¿½ï¿½
{
	int sum =0;
	float avg = 0;
	qsort(qsort10Buff, sizeof(qsort10Buff) / sizeof(int), sizeof(int), compare_32);// u32

	for(int i =2 ;i < 8;i++)
	{
		sum += qsort10Buff[i];
	}

	avg = (float)(sum)/6;
	printf(">>avg : %d %.2f \r\n", m_rf.trandu, avg);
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


	AutoCal_Tx_IP_Msg();//ï¿½ï¿½ï¿½Ìµï¿½ 0,2,4,6,8,
	HAL_Delay(500);

	RF_eg_Exp_On(2000);
	HAL_Delay(1500);

	AutoCal_Tx_IP_Msg();//ï¿½ï¿½Æ¼ï¿½ï¿½ 1,3,5,7,9
	HAL_Delay(4000); // ï¿½Þ½ï¿½


	printf("ACal\t%d\t%d",m_rf.trandu, m_rf.wattDa);
	qsortBuff[0] = m_rf.FeedBackWBuff[1] +(-1*m_rf.FeedBackWBuff[0]);
	printf("\t%d \r\n",qsortBuff[0]);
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
    AutoCal_Tx_IP_Msg();//ï¿½ï¿½ï¿½Ìµï¿½ 0,2,4,6,8,
    HAL_Delay(500);

    RF_eg_Exp_On(2000);
    HAL_Delay(1000);

    AutoCal_Tx_IP_Msg();//ï¿½ï¿½Æ¼ï¿½ï¿½ 1,3,5,7,9
    HAL_Delay(4000); // ï¿½Þ½ï¿½

  }

  printf("ACal %d %d -> \r\n",m_rf.trandu, m_rf.wattDa);

  if(m_rf.FeedBackCnt<5)// 10ï¿½ï¿½ï¿½ß¿ï¿½ 5ï¿½ï¿½ ï¿½Ì¸ï¿½ï¿½Ï¶ï¿½ ï¿½ï¿½ÅºÒ·ï¿?
  {
    m_err.autoCalStatus = 1;
    Debug_Printf("AutoCal Commu Err",1);
  }
  else
  {
    m_err.autoCalStatus = 0;
  }

  qsortBuff[0] = m_rf.FeedBackWBuff[1] +(-1*m_rf.FeedBackWBuff[0]);
  printf(">>> %d\r\n",qsortBuff[0]);

  qsortBuff[1] = m_rf.FeedBackWBuff[3] +(-1*m_rf.FeedBackWBuff[2]);
  printf(">>> %d\r\n",qsortBuff[1]);

  qsortBuff[2] = m_rf.FeedBackWBuff[5] +(-1*m_rf.FeedBackWBuff[4]);
  printf(">>> %d\r\n",qsortBuff[2]);

  qsortBuff[3] = m_rf.FeedBackWBuff[7] +(-1*m_rf.FeedBackWBuff[6]);
  printf(">>> %d\r\n",qsortBuff[3]);

  qsortBuff[4] = m_rf.FeedBackWBuff[9] +(-1*m_rf.FeedBackWBuff[8]);
  printf(">>> %d\r\n",qsortBuff[4]);

  AutoCal_Avg();

  m_rf.autoCalFlag = 0;

}
void AutoCal_100ms()// 100ms  ï¿½ï¿½ï¿½ï¿½ ï¿½Ð´ï¿½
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

  AutoCal_Tx_IP_Msg();//ï¿½ï¿½ï¿½Ìµï¿½ 0,2,4,6,8,
  HAL_Delay(500);

  for(int i =0 ;i < 10;i++)
  {
    AutoCal_Tx_IP_Msg();//ï¿½ï¿½Æ¼ï¿½ï¿½ 1,3,5,7,9
	HAL_Delay(100);

  }
  RF_eg_Exp_On(4000);
  for(int i =0 ;i < 40;i++)
  {
    AutoCal_Tx_IP_Msg();//ï¿½ï¿½Æ¼ï¿½ï¿½ 1,3,5,7,9
	HAL_Delay(100);
  }

  for(int i =0 ;i < 10;i++)
  {
    AutoCal_Tx_IP_Msg();//ï¿½ï¿½Æ¼ï¿½ï¿½ 1,3,5,7,9
	HAL_Delay(100);

  }
  HAL_Delay(4000); // ï¿½Þ½ï¿½

  printf("ACal %d %d -> \r\n",m_rf.trandu, m_rf.wattDa);



	for(int i =1 ;i < 60;i++)
	{
		wattLongBuff[i] = m_rf.FeedBackWBuff[i] +(-1*m_rf.FeedBackWBuff[0]);

		printf(">>%d %d\r\n", m_rf.trandu, wattLongBuff[i]);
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
		AutoCal_Tx_IP_Msg();//ï¿½ï¿½ï¿½Ìµï¿½ 0,2,4,6,8,
		HAL_Delay(500);

		RF_eg_Exp_On(2000);
		HAL_Delay(1500);

		AutoCal_Tx_IP_Msg();//ï¿½ï¿½Æ¼ï¿½ï¿½ 1,3,5,7,9
		HAL_Delay(4000); // ï¿½Þ½ï¿½

	}

	printf("ACal %d %d -> ",m_rf.trandu, m_rf.wattDa);


	qsortBuff[0] = m_rf.FeedBackWBuff[1] +(-1*m_rf.FeedBackWBuff[0]);
	printf("%d\r\n",qsortBuff[0]);

	Tx_RF_Watt_Zero_ALL_Module();
	if(m_rf.trandu<tranduOut)
	{
		printf("NEXT !!\r\n");
		m_rf.trandu++;
		m_rf.wattDa = 280;
	}
	else
	{
		printf("OUT TD !!\r\n");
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
		AutoCal_Tx_IP_Msg();//ï¿½ï¿½ï¿½Ìµï¿½ 0,2,4,6,8,
		HAL_Delay(500);

		RF_eg_Exp_On(2000);
		HAL_Delay(1500);

		AutoCal_Tx_IP_Msg();//ï¿½ï¿½Æ¼ï¿½ï¿½ 1,3,5,7,9
		HAL_Delay(4000); // ï¿½Þ½ï¿½

	}

	printf("ACal %d %d -> ",m_rf.trandu, m_rf.wattDa);


	qsortBuff[0] = m_rf.FeedBackWBuff[1] +(-1*m_rf.FeedBackWBuff[0]);
	printf("%d\r\n",qsortBuff[0]);


	avg = qsortBuff[0];

	if(avg >=100)
	{
		Tx_RF_Watt_Zero_ALL_Module();
		if(m_rf.trandu<tranduOut)
		{
			printf("NEXT !!\r\n");
			m_rf.trandu++;
			m_rf.wattDa = 280;
		}
		else
		{
			printf("OUT TD !!\r\n");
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

  printf("ACal\t%d\t%d\t->",m_rf.trandu, m_rf.frqQ);

  for(int i =0 ;i < 1;i++)
  {
    AutoCal_Tx_IP_Msg();//ï¿½ï¿½ï¿½Ìµï¿½ 0,2,4,6,8,
    HAL_Delay(500);

    RF_eg_Exp_On(2000);
    HAL_Delay(1500);

    AutoCal_Tx_IP_Msg();//ï¿½ï¿½Æ¼ï¿½ï¿½ 1,3,5,7,9
    HAL_Delay(4000); // ï¿½Þ½ï¿½

  }

  qsortBuff[0] = m_rf.FeedBackWBuff[1] +(-1*m_rf.FeedBackWBuff[0]);
  printf(">>>\t%d\r\n",qsortBuff[0]);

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
	Debug_printf_str("ACal [%d]maxFrq = %d, maxWatt = %d\r\n", m_rf.trandu, maxFrq, maxWatt);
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
		Debug_printf_str("ACal [%d] Fail\r\n", m_rf.trandu);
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

	AutoCal_Tx_IP_Msg();//ï¿½ï¿½ï¿½Ìµï¿½ 0,2,4,6,8,
	HAL_Delay(500);

	RF_eg_Exp_On(2000);
	HAL_Delay(1500);

	AutoCal_Tx_IP_Msg();//ï¿½ï¿½Æ¼ï¿½ï¿½ 1,3,5,7,9
	HAL_Delay(4000); // ï¿½Þ½ï¿½


	printf("ACal\t%d\t%d",m_rf.trandu, m_eep.rfWattBuff[idxW]);
	qsortBuff[0] = m_rf.FeedBackWBuff[1] +(-1*m_rf.FeedBackWBuff[0]);
	printf("\t%d \r\n",qsortBuff[0]);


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
	Debug_printf_str("wattFB = %.2f\r\n", wattFBf);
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
			Debug_printf_str("%u, %u\r\n", m_rf.FBbuff[i][0], m_rf.FBbuff[i][1]);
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

uint8_t fBCh= 0;
void RF_Borad_FeedBack_Test()
{
	static uint8_t step = STEP0;
	static uint32_t timeStamp;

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

	printf("FtC ");
	for(int i =0 ;i < 7;i++)
	{
		fbVal[i] = (buff[4+i*2]<<8) |buff[4+i*2+1];
		printf("%u /", fbVal[i]);
	}
	printf("(%u)(%u)\r\n",(unsigned int)fbVal[0], (unsigned int)fbVal[6]);

}


void RF_FeedBack_FilterV_Cal(uint8_t* buff)
{
	uint16_t fbVal[7] = {0,};
	printf("FtV ");
	for(int i =0 ;i < 7;i++)
	{
		fbVal[i] = (buff[4+i*2]<<8) |buff[4+i*2+1];
		printf("%u /", fbVal[i]);
	}
	printf("(%u)(%u)\r\n",(unsigned int)fbVal[0], (unsigned int)fbVal[6]);
}



void RF_FeedBack_Cal_Test(uint8_t* buff)
{
	uint16_t fbVal[7] = {0,};
	static uint16_t fbValPre[7] = {0,};
	float diff[7] = {0,};

	printf("FB ");
	for(int i =0 ;i < 7;i++)
	{
		fbVal[i] = (buff[4+i*2]<<8) |buff[4+i*2+1];
		diff[i] = ((float)(fbVal[i] -fbValPre[i])/fbValPre[i])*100.0;
		printf("%u(%.1f) /", fbVal[i], diff[i]);
	}
	printf("\r\n");
	memcpy(fbValPre, fbVal, sizeof(fbVal));
}
void RF_FeedBack_Cal_Engi(uint8_t* buff)
{
	uint16_t fbVal[7] = {0,};
	uint32_t addWatt;

	printf("FB ");
	for(int i =0 ;i < 7;i++)
	{
		fbVal[i] = (buff[4+i*2]<<8) |buff[4+i*2+1];
		printf("%u /", fbVal[i]);

		addWatt = i*1000 + fbVal[i];
		Tx_LCD_Msg(CMD_FEEDBACK_W, addWatt);
		HAL_Delay(10);
	}
	printf("\r\n");
}

void RF_FeedBack_Cal_org(uint8_t* buff)
{
	uint16_t fbVal[7] = {0,};
	uint32_t over1,over2;
	uint32_t overVal = 15 +(m_rf.watt/5);

	printf("FB ");
	for(int i =0 ;i < 7;i++)
	{
		fbVal[i] = (buff[4+i*2]<<8) |buff[4+i*2+1];
		printf("%u /", fbVal[i]);


	}

	if((fbVal[0]==0)||(fbVal[6]==0))
	{
		printf("FB ZeroErr skip\r\n");
		return;
	}

	if (m_rf.rfAreaMode == IDX_RF_AREA_ALL)
	{
		if(/*(fbVal[0]<15)||*/(fbVal[6]<8))
		{
			printf("FB Low skip\r\n");
			return;
		}
	}
	else
	{
		if(fbVal[6]<15)
		{
			printf("FB Low skip\r\n");
			return;
		}
	}


	printf("(%u)(%u)\r\n",(unsigned int)fbVal[0], (unsigned int)fbVal[6]);

	over1 = m_rf.FBavg1+overVal;
	over2 = m_rf.FBavg2+overVal;

	if(m_rf.FBcnt>=3)
	{
		if (m_rf.rfAreaMode == IDX_RF_AREA_ALL)
		{
			if((fbVal[0] > over1) || (fbVal[6] > over2))
			{
				#if 0//ï¿½ì¼± ï¿½Ïºï¿½ï¿½ï¿½ ï¿½ï¿½ï¿½ï¿½ï¿½ï¿½ ï¿½ï¿½ï¿½ï¿½
				Buzzer_ON();
				Tx_LCD_Msg(CMD_CONTECT_CHK, 1);
				RF_Pulse_Signal_GPIO_Port_L();
				m_rf.expStep = STEP3;
				m_rf.expEndFlag = 1;
				m_rf.pluseOn = 0;
				#endif
				printf("FB Over\r\n");
			}
		}
		else
		{
			if(fbVal[6] > over2)
			{
			#if 0//ï¿½ì¼± ï¿½Ïºï¿½ï¿½ï¿½ ï¿½ï¿½ï¿½ï¿½ï¿½ï¿½ ï¿½ï¿½ï¿½ï¿½
				Buzzer_ON();
				Tx_LCD_Msg(CMD_CONTECT_CHK, 1);
				RF_Pulse_Signal_GPIO_Port_L();
				m_rf.expStep = STEP3;
				m_rf.expEndFlag = 1;
				m_rf.pluseOn = 0;
			#endif
				printf("FB Over\r\n");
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

uint32_t ttt1, ttt2, ttt3, ttt4;

void RF_FeedBack_Cal(uint8_t* buff)
{
	int fbVal[7] = {0,};
	static int fbValPre[7] = {0,};
	int overCnt = 0;
	uint32_t overVal = 15 +(m_rf.watt/5);

	printf("FB ");
	for(int i =0 ;i < 7;i++)
	{
		fbVal[i] = (buff[4+i*2]<<8) |buff[4+i*2+1];
		printf("%u /", fbVal[i]);
		if(fbVal[i] > fbValPre[i])
		{
			if(fbVal[i]-fbValPre[i] >overVal)
			{
				overCnt++;
			}
		}
	}
	printf("\r\n");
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
				printf("FB Over t: %u\r\n", ttt4);
			}
		}
		else
		{
			if(m_rf.FBdelCnt)
			{
				printf("FBdelCnt : %u\r\n", m_rf.FBdelCnt);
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

	printf("FBstart ");
	for(int i =0 ;i < 7;i++)
	{
		fbVal[i] = (buff[4+i*2]<<8) |buff[4+i*2+1];
		printf("%u /", fbVal[i]);
	}
	int idx = (m_rf.watt - 28) / 2;

	over1 = m_rf.FBbuff[idx][0];
	over2 = m_rf.FBbuff[idx][1];
	maginVal1 = fbVal[0]+overMagin;
	maginVal2 = fbVal[6]+overMagin;

	printf("(%u)(%u) ",(unsigned int)maginVal1, (unsigned int)maginVal2);

	if((fbVal[0]==0)||(fbVal[6]==0))
	{
		printf("FB Zero Err\r\n");
		Buzzer_ON();
//		RF_PWM_Force_Force_Stop();
		m_rf.FBReTry = 1;
		return;
	}


	printf("< [%u] [%u]\r\n",(unsigned int)over1, (unsigned int)over2);

	if (m_rf.rfAreaMode == IDX_RF_AREA_ALL)
	{
		if((maginVal1 > over1) || (maginVal2 > over2))
		{
			Buzzer_ON();
//			RF_PWM_Force_Force_Stop();
			printf("FB Idel Chk Fail\r\n");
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
			printf("FB Idel Chk Fail\r\n");
			m_rf.FBstartFail = 1;
			return;
		}
	}
	m_rf.FBstartFail = 0;

	printf("FB Idel Chk PASS\r\n");

}

void RF_FeedBack_Cal_Idle_org(uint8_t* buff)
{
	uint16_t fbVal[7] = {0,};

	printf("FB Idle ");
	for(int i =0 ;i < 7;i++)
	{
		fbVal[i] = (buff[4+i*2]<<8) |buff[4+i*2+1];
		printf("%u /", fbVal[i]);
	}
	printf("(%u)(%u)\r\n",fbVal[0], fbVal[6]);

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

	printf("FB Idle ");
	for(int i =0 ;i < 7;i++)
	{
		fbVal[i] = (buff[4+i*2]<<8) |buff[4+i*2+1];
		printf("%u /", fbVal[i]);
	}
	printf("(%u)(%u)\r\n",fbVal[0], fbVal[6]);
	m_rf.FBtestBuff[m_rf.FBtestCnt][0] = fbVal[0];
	m_rf.FBtestBuff[m_rf.FBtestCnt][1] = fbVal[6];

	m_rf.FBtestCnt++;
	m_rf.FBtestCnt %= 5;
}

void RF_Rx_Parssing(uint8_t rxID)
{
	uint32_t timeStamp;
	uint8_t rxCallBackCmd;
	uint8_t rxBuffPassing[30];
	uint8_t rxLen = 0;
	uint8_t crc = 0;

	if(rxID == RF_RX_CALLBACK)
	{
		m_rf.lastTimeStamp = 0;
		timeStamp = HAL_GetTick();
		while (HAL_GetTick() -timeStamp< 100 )
		{
			if(m_rf.lastTimeStamp)
			{
				if(HAL_GetTick() - m_rf.lastTimeStamp>10)break;
			}
		}
		if(m_rf.lastTimeStamp == 0)
		{
			Debug_Printf("C_Gen",1);
			return;
		}
	}

	m_rf.lastTimeStamp = 0;

	memcpy(rxBuffPassing, m_rf.rxBuff, 30);
	memset(m_rf.rxBuff, 0, 30);

	rxCallBackCmd = rxBuffPassing[RF_INDEX_CMD];
	if(
	/*(rxCallBackCmd != GEN_STATUS_CHECK_R) &&*/
	(rxCallBackCmd != GEN_RF_VOLTAGE_REQ_R) &&
	(rxCallBackCmd != GEN_RF_FILLTER_VOLTAGE_REQ_R) &&
	(rxCallBackCmd != GEN_RF_FILLTER_CURRNT_REQ_R))
	{
		Debug_Rx_RF_Printf(rxBuffPassing, m_rf.rxCnt);
	}
	rxLen = m_rf.rxCnt;
	m_rf.rxCnt = 0;
	switch (rxCallBackCmd)
	{
		case GEN_STATUS_CHECK_R:
			for(int i =0 ;i < 9;i++) crc ^= rxBuffPassing[i];

			if((rxBuffPassing[RF_INDEX_STX]==STX) &&
			  (rxBuffPassing[RF_INDEX_LEN]==11) &&
			  (rxBuffPassing[10]==ETX) &&
			  (rxLen== 11) &&
			  (rxBuffPassing[9]==crc))
			{
				m_err.rfTimeout = 0;
				m_err.rfComuErr = 0;
				m_err.rfStatus= rxBuffPassing[RF_INDEX_ERR_STATUS];
				m_err.rfStatusTemp = rxBuffPassing[RF_INDEX_TEMP];
				m_err.rfStatusErrNo = rxBuffPassing[RF_INDEX_ERR_NO];
				Debug_Printf("G_Gen",1);
			}
			else Debug_Printf("F_Gen",1);

		break;

		case GEN_GET_VERSION_R:
			m_rf.liveChkCnt++;
			m_io.infoRfFw = 0;
			m_io.infoRfFw += (rxBuffPassing[RF_INDEX_VER_MAJOR]*10000);
			m_io.infoRfFw += (rxBuffPassing[RF_INDEX_VER_MINOR]*100);
			m_io.infoRfFw += (rxBuffPassing[RF_INDEX_VER_PATCH]);
			Debug_printf_str("Rf Fw Version : %u\r\n",m_io.infoRfFw);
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

//	if(m_rf.pluseLevel == PWM_H_LEVEL)
	{
		if(HAL_GetTick()-timeStamp >= 50)
		{
			Tx_RF_FeedBack_Check(FB_MODE_NOMAL);
//			Tx_RF_FeedBack_Filter_V_Check();
//			Tx_RF_FeedBack_Filter_Curnt_Check();
			timeStamp = HAL_GetTick();
		}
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



void Exp_Config()
{
	uint16_t totalEenerge;


	if(m_rf.readyFlag != READY_ON)
	{
		if(testExpFlag)testExpFlag = 0;
		m_rf.expStep = STEP0;
		return;
	}


	switch (m_rf.expStep)
	{
		case STEP0:
			if(testExpFlag || Exp_Shot_Chk())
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
				RF_Pwm_On();
				m_rf.expStep = STEP1;
			}
		break;

		case STEP1:
//			 if(FeedBack_StartChk())
			 {
			 	 m_rf.readyStayCnt = 0;
				 m_rf.shotChkStep = STEP0;
				 m_rf.totaEnergy = m_rf.totaEnergy + m_rf.energy;
				 totalEenerge = m_rf.totaEnergy;
				 Tx_LCD_Msg(CMD_TOTAL_JOULE, totalEenerge);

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
			FeedBack_UnDetectChk();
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
				m_rf.expStep = STEP0;
			}
		break;

	}

}

void Rf_Config()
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



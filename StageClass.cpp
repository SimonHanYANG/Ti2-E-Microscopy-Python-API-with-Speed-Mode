#include "StageClass.h"
#include "fstream"
#include <chrono>
using namespace std;


Stage::Stage()
{
}

void Stage::ConnectStage()
{
	lx_uint32 uiDeviceCount = 0;

	lx_int32* ppiDeviceTypeList = NULL;



	lx_result hRet = MIC_GetDeviceList(uiDeviceCount, &ppiDeviceTypeList);

	if (hRet != LX_OK) {

		// Failure to MIC_GetDeviceList.;
		//MessageBox(NULL, L"Failure to MIC_DataSet.", L"Err", MB_OK);
		cout << "ERR: Failure to MIC_Dataset" << endl;

	}


	lx_uint64 uiConnectedAccessoryMask = 0;

	lx_uint32 uiErrMsgMaxSize = 255;

	lx_wchar  pwszErrMsg[256] = { 0 };


	if (uiDeviceCount == 0) {

		// Connect to Simulator.

		hRet = MIC_SimulatorOpen(0, uiConnectedAccessoryMask, uiErrMsgMaxSize, pwszErrMsg);

	}
	else {

		// Connect to Ti2."

		hRet = MIC_Open(uiDeviceCount - 1, uiConnectedAccessoryMask, uiErrMsgMaxSize, pwszErrMsg);

	}


	if (hRet != LX_OK) {
		//MessageBox(NULL, L"Failure to MIC_DataSet.", L"Err", MB_OK);
		cout << "Err: Failure to MIC_Dataset" << endl;
	}
	//MessageBox(NULL, L"Serial connected!", L"Notice", MB_OK);
	cout << "Notice: Stage Serial Connected!" << endl;
	// Success;
}

void Stage::MoveXYtoAbsolute(double XPos, double YPos)
{
	MoveXYtoAbsoluteWithSpeed(XPos, YPos, m_defaultXYSpeed, m_defaultXYSpeed);
}

void Stage::MoveZtoAbsolute(double ZPos)
{
	MoveZtoAbsoluteWithSpeed(ZPos, m_defaultZSpeed);
}

void Stage::MoveXYRelative(double dXPos, double dYPos)
{
	MoveXYRelativeWithSpeed(dXPos, dYPos, m_defaultXYSpeed, m_defaultXYSpeed);
}

// 新增：带速度参数的XY绝对移动
void Stage::MoveXYtoAbsoluteWithSpeed(double XPos, double YPos, int XSpeed, int YSpeed)
{
	MIC_Data sInData, sOutData;

	sInData.uiDataUsageMask = MIC_DATA_MASK_XPOSITION | MIC_DATA_MASK_YPOSITION;

	// X Pos --->    指定点
	// iXPOSITION: [ -570,000 ~ 570,000 ]
	MIC_Convert_Phys2Dev(MIC_DATA_MASK_XPOSITION, XPos, sInData.iXPOSITION);

	// [ 1 ~ 19 ]	1:25.00mm/sec,  2:22.00mm/sec	3:17.00mm/sec,  4:12.00mm/sec
	//				5: 5.00mm/sec,  6: 2.50mm/sec	7: 1.00mm/sec,  8: 0.50mm/sec
	//				9: 0.25mm/sec
	//				10~19: Custom --> See 'TI2_DEDICATED_SET_X_CUSTOM_SPEED'
	sInData.iXPOSITIONSpeed = XSpeed;
	sInData.iXPOSITIONTolerance = 0;

	// Y Pos --->   指定点
	// iYPOSITION: [ -375,000 ~ 375,000 ]
	MIC_Convert_Phys2Dev(MIC_DATA_MASK_YPOSITION, YPos, sInData.iYPOSITION);

	// [ 1 ~ 19 ]	1:25.00mm/sec,  2:22.00mm/sec	3:17.00mm/sec,  4:12.00mm/sec
	//				5: 5.00mm/sec,  6: 2.50mm/sec	7: 1.00mm/sec,  8: 0.50mm/sec
	//				9: 0.25mm/sec
	//				10~19: Custom --> See 'TI2_DEDICATED_SET_X_CUSTOM_SPEED'
	sInData.iYPOSITIONSpeed = YSpeed;
	sInData.iYPOSITIONTolerance = 0;

	lx_result hRet = MIC_DataSet(sInData, sOutData, true);
	hRet = MIC_DataSet(sInData, sOutData, true);

	if (hRet != LX_OK) {
		//MessageBox(NULL, L"Failure to MIC_DataSet.", L"Err", MB_OK);
		cout << "Err: Failure to MIC_Dataset." << endl;
	}

	// Success;
}

// 新增：带速度参数的Z绝对移动
void Stage::MoveZtoAbsoluteWithSpeed(double ZPos, int ZSpeed)
{
	MIC_Data sInData, sOutData;

	sInData.uiDataUsageMask = MIC_DATA_MASK_ZPOSITION;

	// Z Pos --->    指定点
	// iZPOSITION: [ 0 ~ 1,000,000 ]  Z position -> one value, metadata described meaning
	//   (obj.z drive = negative close to sample, stage z drive = positive close to sample)
	MIC_Convert_Phys2Dev(MIC_DATA_MASK_ZPOSITION, ZPos, sInData.iZPOSITION);

	// [ 1 ~ 19 ]	1:2.50mm/sec,   2:2.25mm/sec	3:2.00mm/sec,   4:1.70mm/sec
	//				5:1.50mm/sec,   6:1.25mm/sec	7:1.00mm/sec,   8:0.75mm/sec
	//				9:0.50mm/sec
	//				10~19: Custom --> See 'TI2_DEDICATED_SET_Z_CUSTOM_SPEED'
	sInData.iZPOSITIONSpeed = ZSpeed;
	sInData.iZPOSITIONTolerance = 0;

	lx_result hRet = MIC_DataSet(sInData, sOutData, true);
	hRet = MIC_DataSet(sInData, sOutData, true);

	if (hRet != LX_OK) {
		//MessageBox(NULL, L"Failure to MIC_DataSet.", L"Err", MB_OK);
		cout << "Err: Failure to MIC_Dataset." << endl;
	}

	// Success;
}

// 新增：带速度参数的XY相对移动
void Stage::MoveXYRelativeWithSpeed(double dXPos, double dYPos, int XSpeed, int YSpeed)
{
	lx_result nRet;
	MIC_Data cNewData;
	cNewData.uiDataUsageMask = MIC_DATA_MASK_XPOSITION | MIC_DATA_MASK_YPOSITION;
	MIC_DataGet(cNewData);

	MIC_Data cInData, cOutData;
	cInData.uiDataUsageMask = MIC_DATA_MASK_XPOSITION | MIC_DATA_MASK_YPOSITION;
	MIC_Convert_Phys2Dev(MIC_DATA_MASK_XPOSITION, dXPos, cInData.iXPOSITION);
	MIC_Convert_Phys2Dev(MIC_DATA_MASK_YPOSITION, dYPos, cInData.iYPOSITION);

	cInData.iXPOSITION += cNewData.iXPOSITION;
	cInData.iYPOSITION += cNewData.iYPOSITION;
	cInData.iXPOSITIONSpeed = XSpeed;
	cInData.iXPOSITIONTolerance = 0;
	cInData.iYPOSITIONSpeed = YSpeed;
	cInData.iYPOSITIONTolerance = 0;
	nRet = MIC_DataSet(cInData, cOutData, true);
	if (nRet != LX_OK) {
		//MessageBox(NULL, L"Failure to MIC_DataSet.", L"Err", MB_OK);
		cout << "Err: Failure to MIC_Dataset." << endl;
	}
}

// 新增：设置默认XY速度
void Stage::SetDefaultXYSpeed(int speed)
{
	if (speed >= 1 && speed <= 19) {
		m_defaultXYSpeed = speed;
	}
	else {
		cout << "Warning: XY Speed must be between 1-19. Speed not changed." << endl;
	}
}

// 新增：设置默认Z速度
void Stage::SetDefaultZSpeed(int speed)
{
	if (speed >= 1 && speed <= 19) {
		m_defaultZSpeed = speed;
	}
	else {
		cout << "Warning: Z Speed must be between 1-19. Speed not changed." << endl;
	}
}

// 新增：获取默认XY速度
int Stage::GetDefaultXYSpeed()
{
	return m_defaultXYSpeed;
}

// 新增：获取默认Z速度
int Stage::GetDefaultZSpeed()
{
	return m_defaultZSpeed;
}

double Stage::GetZPositionCurrent() {						//  um
	MIC_Data cNewData;
	cNewData.uiDataUsageMask = MIC_DATA_MASK_ZPOSITION;
	MIC_DataGet(cNewData);
	double ZPos = cNewData.iZPOSITION / 100.0;

	//cout << "Current Z Pos is: " << ZPos << "!\n";

	return ZPos;
}


std::pair<double, double> Stage::GetPositionCurrent() {    //  um
	MIC_Data cNewData;
	cNewData.uiDataUsageMask = MIC_DATA_MASK_XPOSITION | MIC_DATA_MASK_YPOSITION;
	MIC_DataGet(cNewData);
	double XPos = cNewData.iXPOSITION / 10.0;
	double YPos = cNewData.iYPOSITION / 10.0;

	//cout << "Current (X, Y) Pos is: (" << XPos << ", " << YPos << ") " << "!\n";

	return { XPos, YPos };
}
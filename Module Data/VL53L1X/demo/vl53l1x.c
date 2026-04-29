#include "vl53l1x.h"
#include "Delay.h"

VL53L1_Dev_t VL53L1_dev[4];	//设备地址
VL53L1_RangingMeasurementData_t VL53L1_data[4];//保存测距结果

//VL53L1X mode param
//0:default, 1: high accuracy, 2: long distance, 3: high speed
mode_data Mode_data[]=
{
	{(FixPoint1616_t)(16384), //its uint32_t, uint16_.uint16_t, 0.25*65536
	 (FixPoint1616_t)(1179648),	 //18*65536
	 33000,
	 14,
	 10},//default
		
	{(FixPoint1616_t)(16384),	//0.25*65536
	 (FixPoint1616_t)(1179648),		//18*65536
	 200000, 
	 14,
	 10},//high accuracy
		
  {(FixPoint1616_t)(6554),		//0.1*65536
	 (FixPoint1616_t)(3932160),		//60*65536
	 33000,
	 18,
	 14},//long distance
	
  {(FixPoint1616_t)(16384),	//0.25*65536
	 (FixPoint1616_t)(2097152),		//32*65536
	 20000,
	 14,
	 10},//high speed
};

//config VL53L1X I2C addr
//dev: I2C param struct
//newaddr: device new I2C addr
VL53L1_Error VL53L1_addr_set(VL53L1_Dev_t *dev, uint8_t newaddr)
{
	uint16_t Id;
	VL53L1_Error Status = VL53L1_Error_NONE;
	
	if(newaddr == dev->I2cDevAddr) //if new addr == old addr, exit
		return VL53L1_Error_NONE;
	
	//try to access a reg with old addr(default 0x52) 
	Status = VL53L1_RdWord(dev, VL53L1_IDENTIFICATION__MODEL_ID, &Id);
	if(Status!=VL53L1_Error_NONE) 
		return Status; 

	if(Id == 0xEACC)
	{
		//set new I2C addr
		Status = VL53L1_SetDeviceAddress(dev,newaddr);
		if(Status!=VL53L1_Error_NONE) 
			return Status; 

		//update struct I2C addr
		dev->I2cDevAddr = newaddr;
		//check new I2C addr
		Status = VL53L1_RdWord(dev, VL53L1_IDENTIFICATION__MODEL_ID, &Id);
	}

	return Status;
}

/**
  * @brief  VL53L1X所用端口初始化
  * @param  无
  * @retval 无
  */
void VL53l1_GPIO_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStruct;
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE);
	GPIO_InitStruct.GPIO_Pin = XShut_Pin | XShut2_Pin | XShut3_Pin | XShut4_Pin;
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB,&GPIO_InitStruct);

	//失能所有使能端口
	XShut_Off;
	XShut2_Off;
	XShut3_Off;
	XShut4_Off;
	Delay_ms(30);
}

//init vl53l1x
//dev: I2C param struct	
//before call this func, set:
// pDev->I2cDevAddr = DevAddr;	//VL53L1X I2C addr (default 0x52 at power on)
// pDev->comms_type = 1;        //I2C comm mode
//pDev->comms_speed_khz = 400; 	//I2C bps
//if resetting device, func(pDev),DevAddr=0x52 
VL53L1_Error VL53L1_init(VL53L1_Dev_t *pDev,uint8_t VL53L1_ID)
{
	VL53L1_Error Status = VL53L1_Error_NONE;
	VL53L1_Dev_t *pMyDevice = pDev;
	pMyDevice->I2cDevAddr = 0x52;		//I2C地址(上电默认0x52)
	pMyDevice->comms_type = 1;           //I2C通信模式
	pMyDevice->comms_speed_khz = 400;    //I2C通信速率

	switch(VL53L1_ID)
	{
		case 1:
			XShut_On;
			Delay_ms(30);	

			Status = VL53L1_WaitDeviceBooted(pMyDevice);
			if(Status!=VL53L1_Error_NONE)
			{
				return Status;
			}
			Delay_ms(2);

			Status = VL53L1_addr_set(pMyDevice, 0x54);//set provious VL53L1X I2C addr
			if(Status!=VL53L1_Error_NONE)
			{
				return Status;
			}
			Delay_ms(2);

			Status = VL53L1_DataInit(pMyDevice);//device init
			if(Status!=VL53L1_Error_NONE) 
			{
				return Status;
			}
			Delay_ms(2);
			Status = VL53L1_StaticInit(pMyDevice);
			if(Status!=VL53L1_Error_NONE) 
			{
				return Status;
			}
			Delay_ms(2);
			Status = VL53L1_SetDistanceMode(pMyDevice, VL53L1_DISTANCEMODE_LONG);	//short,medium,long
			if(Status!=VL53L1_Error_NONE) 
			{
				return Status;
			}
			Delay_ms(2);
			break;
		case 2:
			XShut2_On;
			Delay_ms(30);	

			Status = VL53L1_WaitDeviceBooted(pMyDevice);
			if(Status!=VL53L1_Error_NONE)
			{
				return Status;
			}
			Delay_ms(2);

			Status = VL53L1_addr_set(pMyDevice, 0x56);//set provious VL53L1X I2C addr
			if(Status!=VL53L1_Error_NONE)
			{
				return Status;
			}
			Delay_ms(2);

			Status = VL53L1_DataInit(pMyDevice);//device init
			if(Status!=VL53L1_Error_NONE) 
			{
				return Status;
			}
			Delay_ms(2);
			Status = VL53L1_StaticInit(pMyDevice);
			if(Status!=VL53L1_Error_NONE) 
			{
				return Status;
			}
			Delay_ms(2);
			Status = VL53L1_SetDistanceMode(pMyDevice, VL53L1_DISTANCEMODE_LONG);//short,medium,long
			if(Status!=VL53L1_Error_NONE) 
			{
				return Status;
			}
			Delay_ms(2);
			break;
		case 3:
			XShut3_On;
			Delay_ms(30);	

			Status = VL53L1_WaitDeviceBooted(pMyDevice);
			if(Status!=VL53L1_Error_NONE)
			{
				return Status;
			}
			Delay_ms(2);

			Status = VL53L1_addr_set(pMyDevice, 0x58);//set provious VL53L1X I2C addr
			if(Status!=VL53L1_Error_NONE)
			{
				return Status;
			}
			Delay_ms(2);

			Status = VL53L1_DataInit(pMyDevice);//device init
			if(Status!=VL53L1_Error_NONE) 
			{
				return Status;
			}
			Delay_ms(2);
			Status = VL53L1_StaticInit(pMyDevice);
			if(Status!=VL53L1_Error_NONE) 
			{
				return Status;
			}
			Delay_ms(2);
			Status = VL53L1_SetDistanceMode(pMyDevice, VL53L1_DISTANCEMODE_LONG);//short,medium,long
			if(Status!=VL53L1_Error_NONE) 
			{
				return Status;
			}
			Delay_ms(2);
			break;
		case 4:
			XShut4_On;
			Delay_ms(30);	

			Status = VL53L1_WaitDeviceBooted(pMyDevice);
			if(Status!=VL53L1_Error_NONE)
			{
				return Status;
			}
			Delay_ms(2);

			Status = VL53L1_addr_set(pMyDevice, 0x5A);//set provious VL53L1X I2C addr
			if(Status!=VL53L1_Error_NONE)
			{
				return Status;
			}
			Delay_ms(2);

			Status = VL53L1_DataInit(pMyDevice);//device init
			if(Status!=VL53L1_Error_NONE) 
			{
				return Status;
			}
			Delay_ms(2);
			Status = VL53L1_StaticInit(pMyDevice);
			if(Status!=VL53L1_Error_NONE) 
			{
				return Status;
			}
			Delay_ms(2);
			Status = VL53L1_SetDistanceMode(pMyDevice, VL53L1_DISTANCEMODE_LONG);//short,medium,long
			if(Status!=VL53L1_Error_NONE) 
			{
				return Status;
			}
			Delay_ms(2);
			break;
	}
	return Status;
}

//VL53L1X test mode config
//dev: device I2C param struct
//mode: 0:default, 1:high accuracy, 2:long distance
VL53L1_Error VL53L1_set_mode(VL53L1_Dev_t *dev, uint8_t mode)
{
	VL53L1_Error status = VL53L1_Error_NONE;

	status = VL53L1_PerformRefSpadManagement(dev);//perform ref SPAD management
	if(status!=VL53L1_Error_NONE) 
	{
		return status;
	}
	Delay_ms(2);
	status = VL53L1_SetDistanceMode(dev, VL53L1_DISTANCEMODE_LONG);	//short,medium,long
	if(status!=VL53L1_Error_NONE) 
		return status;
	Delay_ms(30);
	status = VL53L1_SetLimitCheckEnable(dev,VL53L1_CHECKENABLE_SIGMA_FINAL_RANGE,1);//sigma--standard deviation, enable SIGMA limit check
	if(status!=VL53L1_Error_NONE) 
		return status;
	Delay_ms(2);
	status = VL53L1_SetLimitCheckEnable(dev,VL53L1_CHECKENABLE_SIGNAL_RATE_FINAL_RANGE,1);//signal--amplitude of the signal-																																									//-reflected. enable signal rate limit check
	if(status!=VL53L1_Error_NONE) 
		return status;
	Delay_ms(2);
	status = VL53L1_SetLimitCheckValue(dev,VL53L1_CHECKENABLE_SIGMA_FINAL_RANGE,Mode_data[mode].sigmaLimit);//set SIGMA limit
	if(status!=VL53L1_Error_NONE) 
		return status;
	Delay_ms(2);
	status = VL53L1_SetLimitCheckValue(dev,VL53L1_CHECKENABLE_SIGNAL_RATE_FINAL_RANGE,Mode_data[mode].signalLimit);//set signal rate limit
	if(status!=VL53L1_Error_NONE) 
		return status;
	Delay_ms(2);
	status = VL53L1_SetMeasurementTimingBudgetMicroSeconds(dev,Mode_data[mode].timingBudget);//set the max interval for a whole diatance test
	if(status!=VL53L1_Error_NONE) 
		return status;
	Delay_ms(2);
	status = VL53L1_SetInterMeasurementPeriodMilliSeconds(dev, 500);
	if(status!=VL53L1_Error_NONE) 
	{
		return status;
	}
	Delay_ms(2);
	status = VL53L1_StartMeasurement(dev);
	if(status!=VL53L1_Error_NONE) 
	{
		return status;
	}

	return status;
}

//VL53L1X single ranging
//dev: device I2C param struct
//pdata: result struct
VL53L1_Error VL53L1_single_test(VL53L1_Dev_t *dev,VL53L1_RangingMeasurementData_t *pdata)
{
	VL53L1_Error Status = VL53L1_Error_NONE;
	u8 isDataReady = 0;

	Status = VL53L1_GetMeasurementDataReady(dev,&isDataReady);
	if(Status != VL53L1_Error_NONE)
		return Status;
    if(1 == isDataReady)
	{
		Status = VL53L1_GetRangingMeasurementData(dev, pdata);
	}
	Status = VL53L1_ClearInterruptAndStartMeasurement(dev);

	return Status;
}

//start general test. repeatly. not used
//dev:device I2C param struct
//mode0:default, 1:high accuracy, 2:long distance
void VL53L1_general_start(VL53L1_Dev_t *dev,uint8_t mode)
{
	VL53L1_Error Status=VL53L1_Error_NONE;
	uint8_t i=0;
	
	while(VL53L1_set_mode(dev,mode)) //config test mode
	{
		i++;
		if(i==2) 
			return;
	}
	
	while(Status==VL53L1_Error_NONE)
	{
		Status = VL53L1_single_test(dev,&VL53L1_data[0]);//perform a test
	}
	Delay_ms(50);
}

/**
  * @brief  VL53L1X初始化
  * @param  无
  * @retval 无
  */
void VL53L1X_Init(void)
{		
	VL53l1_GPIO_Init();
	VL53L1_I2C_Init();//这里一定注意！在引脚初始化时要先将所有的片选失能，然后在初始化时再逐一使能开启！否则其地址就变成了默认值
	
	VL53L1_init(&VL53L1_dev[0],1);
	VL53L1_set_mode(&VL53L1_dev[0],2);//长距离模式 mode = 2

	VL53L1_init(&VL53L1_dev[1],2);
	VL53L1_set_mode(&VL53L1_dev[1],2);

	VL53L1_init(&VL53L1_dev[2],3);
	VL53L1_set_mode(&VL53L1_dev[2],2);
	
	VL53L1_init(&VL53L1_dev[3],4);
	VL53L1_set_mode(&VL53L1_dev[3],2);
}

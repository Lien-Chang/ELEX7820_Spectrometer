# ELEX7820_Spectrometer
Spectrometer using FreeRTOS

The system uses STM32 Nucleo-F767ZI board, stepper motor driver TMC2209, and phototransistor OP506A.

Connect the stepper motor driver by:
	EN - PD13
	STEP - PD12
	DIR - PD11
	GND - GND pin above PD10
	Connect bench 12V DC power to VM
	Connect bench DC ground to GND, too
	M1A, M1B, M2A, M2B to stepper motor
	VREF 

The OP506A should be setup in a bias circuit and produce 0V ~ 3.3V output.
The output should be buffered an sent to pin PA3.
The ground should be shared to the motor driver and STM32 board.

This project setups the RTOS system as:
	TIM6 -> ST HAL Ticks
	TIM3 -> Data Collection Interrupt | Prescaler  96MHz / 10000 - 1 | Period 99 -> 100Hz, 100 Samples per second
	USART3 -> PD8, PD9, Redirected to USB
	User Button -> PC13 -> Start Measurement Interrupt
	Reset Button -> Start Calibration (Resets the whole system)
	State LED -> PB0, PB7, PB14
	
Photos and test data will be added later.
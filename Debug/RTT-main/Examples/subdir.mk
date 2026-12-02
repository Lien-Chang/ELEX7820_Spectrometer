################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../RTT-main/Examples/Main_RTT_InputEchoApp.c \
../RTT-main/Examples/Main_RTT_MenuApp.c \
../RTT-main/Examples/Main_RTT_PrintfTest.c \
../RTT-main/Examples/Main_RTT_SpeedTestApp.c 

OBJS += \
./RTT-main/Examples/Main_RTT_InputEchoApp.o \
./RTT-main/Examples/Main_RTT_MenuApp.o \
./RTT-main/Examples/Main_RTT_PrintfTest.o \
./RTT-main/Examples/Main_RTT_SpeedTestApp.o 

C_DEPS += \
./RTT-main/Examples/Main_RTT_InputEchoApp.d \
./RTT-main/Examples/Main_RTT_MenuApp.d \
./RTT-main/Examples/Main_RTT_PrintfTest.d \
./RTT-main/Examples/Main_RTT_SpeedTestApp.d 


# Each subdirectory must supply rules for building sources it contributes
RTT-main/Examples/%.o RTT-main/Examples/%.su RTT-main/Examples/%.cyclo: ../RTT-main/Examples/%.c RTT-main/Examples/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m7 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F767xx -c -I../Core/Inc -I"C:/RTOS_Projects/ELEX7820_Spectrometer/RTT-main/RTT" -I"C:/RTOS_Projects/ELEX7820_Spectrometer/RTT-main/Config" -I"C:/RTOS_Projects/ELEX7820_Spectrometer/RTT-main" -I"C:/RTOS_Projects/ELEX7820_Spectrometer/SEGGER/SystemView/SYSVIEW" -I"C:/RTOS_Projects/ELEX7820_Spectrometer/SEGGER/SystemView/SEGGER" -I"C:/RTOS_Projects/ELEX7820_Spectrometer/SEGGER/SystemView/FreeRTOSV11" -I"C:/RTOS_Projects/ELEX7820_Spectrometer/SEGGER/SystemView/Config" -I../Drivers/STM32F7xx_HAL_Driver/Inc -I../Drivers/STM32F7xx_HAL_Driver/Inc/Legacy -I../Middlewares/Third_Party/FreeRTOS/Source/include -I../Middlewares/Third_Party/FreeRTOS/Source/CMSIS_RTOS_V2 -I../Middlewares/Third_Party/FreeRTOS/Source/portable/GCC/ARM_CM7/r0p1 -I../Drivers/CMSIS/Device/ST/STM32F7xx/Include -I../Drivers/CMSIS/Include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-RTT-2d-main-2f-Examples

clean-RTT-2d-main-2f-Examples:
	-$(RM) ./RTT-main/Examples/Main_RTT_InputEchoApp.cyclo ./RTT-main/Examples/Main_RTT_InputEchoApp.d ./RTT-main/Examples/Main_RTT_InputEchoApp.o ./RTT-main/Examples/Main_RTT_InputEchoApp.su ./RTT-main/Examples/Main_RTT_MenuApp.cyclo ./RTT-main/Examples/Main_RTT_MenuApp.d ./RTT-main/Examples/Main_RTT_MenuApp.o ./RTT-main/Examples/Main_RTT_MenuApp.su ./RTT-main/Examples/Main_RTT_PrintfTest.cyclo ./RTT-main/Examples/Main_RTT_PrintfTest.d ./RTT-main/Examples/Main_RTT_PrintfTest.o ./RTT-main/Examples/Main_RTT_PrintfTest.su ./RTT-main/Examples/Main_RTT_SpeedTestApp.cyclo ./RTT-main/Examples/Main_RTT_SpeedTestApp.d ./RTT-main/Examples/Main_RTT_SpeedTestApp.o ./RTT-main/Examples/Main_RTT_SpeedTestApp.su

.PHONY: clean-RTT-2d-main-2f-Examples


################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../SEGGER/SystemView/SYSVIEW/SEGGER_SYSVIEW.c 

OBJS += \
./SEGGER/SystemView/SYSVIEW/SEGGER_SYSVIEW.o 

C_DEPS += \
./SEGGER/SystemView/SYSVIEW/SEGGER_SYSVIEW.d 


# Each subdirectory must supply rules for building sources it contributes
SEGGER/SystemView/SYSVIEW/%.o SEGGER/SystemView/SYSVIEW/%.su SEGGER/SystemView/SYSVIEW/%.cyclo: ../SEGGER/SystemView/SYSVIEW/%.c SEGGER/SystemView/SYSVIEW/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m7 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F767xx -c -I../Core/Inc -I"C:/RTOS_Projects/ELEX7820_Spectrometer/RTT-main/RTT" -I"C:/RTOS_Projects/ELEX7820_Spectrometer/RTT-main/Config" -I"C:/RTOS_Projects/ELEX7820_Spectrometer/RTT-main" -I"C:/RTOS_Projects/ELEX7820_Spectrometer/SEGGER/SystemView/SYSVIEW" -I"C:/RTOS_Projects/ELEX7820_Spectrometer/SEGGER/SystemView/SEGGER" -I"C:/RTOS_Projects/ELEX7820_Spectrometer/SEGGER/SystemView/FreeRTOSV11" -I"C:/RTOS_Projects/ELEX7820_Spectrometer/SEGGER/SystemView/Config" -I../Drivers/STM32F7xx_HAL_Driver/Inc -I../Drivers/STM32F7xx_HAL_Driver/Inc/Legacy -I../Middlewares/Third_Party/FreeRTOS/Source/include -I../Middlewares/Third_Party/FreeRTOS/Source/CMSIS_RTOS_V2 -I../Middlewares/Third_Party/FreeRTOS/Source/portable/GCC/ARM_CM7/r0p1 -I../Drivers/CMSIS/Device/ST/STM32F7xx/Include -I../Drivers/CMSIS/Include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-SEGGER-2f-SystemView-2f-SYSVIEW

clean-SEGGER-2f-SystemView-2f-SYSVIEW:
	-$(RM) ./SEGGER/SystemView/SYSVIEW/SEGGER_SYSVIEW.cyclo ./SEGGER/SystemView/SYSVIEW/SEGGER_SYSVIEW.d ./SEGGER/SystemView/SYSVIEW/SEGGER_SYSVIEW.o ./SEGGER/SystemView/SYSVIEW/SEGGER_SYSVIEW.su

.PHONY: clean-SEGGER-2f-SystemView-2f-SYSVIEW


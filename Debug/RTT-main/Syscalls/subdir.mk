################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../RTT-main/Syscalls/SEGGER_RTT_Syscalls_GCC.c \
../RTT-main/Syscalls/SEGGER_RTT_Syscalls_IAR.c \
../RTT-main/Syscalls/SEGGER_RTT_Syscalls_KEIL.c \
../RTT-main/Syscalls/SEGGER_RTT_Syscalls_SES.c 

OBJS += \
./RTT-main/Syscalls/SEGGER_RTT_Syscalls_GCC.o \
./RTT-main/Syscalls/SEGGER_RTT_Syscalls_IAR.o \
./RTT-main/Syscalls/SEGGER_RTT_Syscalls_KEIL.o \
./RTT-main/Syscalls/SEGGER_RTT_Syscalls_SES.o 

C_DEPS += \
./RTT-main/Syscalls/SEGGER_RTT_Syscalls_GCC.d \
./RTT-main/Syscalls/SEGGER_RTT_Syscalls_IAR.d \
./RTT-main/Syscalls/SEGGER_RTT_Syscalls_KEIL.d \
./RTT-main/Syscalls/SEGGER_RTT_Syscalls_SES.d 


# Each subdirectory must supply rules for building sources it contributes
RTT-main/Syscalls/%.o RTT-main/Syscalls/%.su RTT-main/Syscalls/%.cyclo: ../RTT-main/Syscalls/%.c RTT-main/Syscalls/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m7 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F767xx -c -I../Core/Inc -I"C:/RTOS_Projects/ELEX7820_Spectrometer/RTT-main/RTT" -I"C:/RTOS_Projects/ELEX7820_Spectrometer/RTT-main/Config" -I"C:/RTOS_Projects/ELEX7820_Spectrometer/RTT-main" -I"C:/RTOS_Projects/ELEX7820_Spectrometer/SEGGER/SystemView/SYSVIEW" -I"C:/RTOS_Projects/ELEX7820_Spectrometer/SEGGER/SystemView/SEGGER" -I"C:/RTOS_Projects/ELEX7820_Spectrometer/SEGGER/SystemView/FreeRTOSV11" -I"C:/RTOS_Projects/ELEX7820_Spectrometer/SEGGER/SystemView/Config" -I../Drivers/STM32F7xx_HAL_Driver/Inc -I../Drivers/STM32F7xx_HAL_Driver/Inc/Legacy -I../Middlewares/Third_Party/FreeRTOS/Source/include -I../Middlewares/Third_Party/FreeRTOS/Source/CMSIS_RTOS_V2 -I../Middlewares/Third_Party/FreeRTOS/Source/portable/GCC/ARM_CM7/r0p1 -I../Drivers/CMSIS/Device/ST/STM32F7xx/Include -I../Drivers/CMSIS/Include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@"

clean: clean-RTT-2d-main-2f-Syscalls

clean-RTT-2d-main-2f-Syscalls:
	-$(RM) ./RTT-main/Syscalls/SEGGER_RTT_Syscalls_GCC.cyclo ./RTT-main/Syscalls/SEGGER_RTT_Syscalls_GCC.d ./RTT-main/Syscalls/SEGGER_RTT_Syscalls_GCC.o ./RTT-main/Syscalls/SEGGER_RTT_Syscalls_GCC.su ./RTT-main/Syscalls/SEGGER_RTT_Syscalls_IAR.cyclo ./RTT-main/Syscalls/SEGGER_RTT_Syscalls_IAR.d ./RTT-main/Syscalls/SEGGER_RTT_Syscalls_IAR.o ./RTT-main/Syscalls/SEGGER_RTT_Syscalls_IAR.su ./RTT-main/Syscalls/SEGGER_RTT_Syscalls_KEIL.cyclo ./RTT-main/Syscalls/SEGGER_RTT_Syscalls_KEIL.d ./RTT-main/Syscalls/SEGGER_RTT_Syscalls_KEIL.o ./RTT-main/Syscalls/SEGGER_RTT_Syscalls_KEIL.su ./RTT-main/Syscalls/SEGGER_RTT_Syscalls_SES.cyclo ./RTT-main/Syscalls/SEGGER_RTT_Syscalls_SES.d ./RTT-main/Syscalls/SEGGER_RTT_Syscalls_SES.o ./RTT-main/Syscalls/SEGGER_RTT_Syscalls_SES.su

.PHONY: clean-RTT-2d-main-2f-Syscalls


################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (14.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../RTT-main/RTT/SEGGER_RTT.c \
../RTT-main/RTT/SEGGER_RTT_printf.c 

S_UPPER_SRCS += \
../RTT-main/RTT/SEGGER_RTT_ASM_ARMv7M.S 

OBJS += \
./RTT-main/RTT/SEGGER_RTT.o \
./RTT-main/RTT/SEGGER_RTT_ASM_ARMv7M.o \
./RTT-main/RTT/SEGGER_RTT_printf.o 

S_UPPER_DEPS += \
./RTT-main/RTT/SEGGER_RTT_ASM_ARMv7M.d 

C_DEPS += \
./RTT-main/RTT/SEGGER_RTT.d \
./RTT-main/RTT/SEGGER_RTT_printf.d 


# Each subdirectory must supply rules for building sources it contributes
RTT-main/RTT/%.o RTT-main/RTT/%.su RTT-main/RTT/%.cyclo: ../RTT-main/RTT/%.c RTT-main/RTT/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m7 -std=gnu11 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F767xx -c -I../Core/Inc -I"C:/RTOS_Projects/ELEX7820_Spectrometer/RTT-main/RTT" -I"C:/RTOS_Projects/ELEX7820_Spectrometer/RTT-main/Config" -I"C:/RTOS_Projects/ELEX7820_Spectrometer/RTT-main" -I"C:/RTOS_Projects/ELEX7820_Spectrometer/SEGGER/SystemView/SYSVIEW" -I"C:/RTOS_Projects/ELEX7820_Spectrometer/SEGGER/SystemView/SEGGER" -I"C:/RTOS_Projects/ELEX7820_Spectrometer/SEGGER/SystemView/FreeRTOSV11" -I"C:/RTOS_Projects/ELEX7820_Spectrometer/SEGGER/SystemView/Config" -I../Drivers/STM32F7xx_HAL_Driver/Inc -I../Drivers/STM32F7xx_HAL_Driver/Inc/Legacy -I../Middlewares/Third_Party/FreeRTOS/Source/include -I../Middlewares/Third_Party/FreeRTOS/Source/CMSIS_RTOS_V2 -I../Middlewares/Third_Party/FreeRTOS/Source/portable/GCC/ARM_CM7/r0p1 -I../Drivers/CMSIS/Device/ST/STM32F7xx/Include -I../Drivers/CMSIS/Include -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@"
RTT-main/RTT/%.o: ../RTT-main/RTT/%.S RTT-main/RTT/subdir.mk
	arm-none-eabi-gcc -mcpu=cortex-m7 -g3 -DDEBUG -c -I../Core/Inc -I../Drivers/STM32F7xx_HAL_Driver/Inc -I../Drivers/STM32F7xx_HAL_Driver/Inc/Legacy -I../Middlewares/Third_Party/FreeRTOS/Source/include -I../Middlewares/Third_Party/FreeRTOS/Source/CMSIS_RTOS_V2 -I../Middlewares/Third_Party/FreeRTOS/Source/portable/GCC/ARM_CM7/r0p1 -I../Drivers/CMSIS/Device/ST/STM32F7xx/Include -I../Drivers/CMSIS/Include -x assembler-with-cpp -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfpu=fpv5-d16 -mfloat-abi=hard -mthumb -o "$@" "$<"

clean: clean-RTT-2d-main-2f-RTT

clean-RTT-2d-main-2f-RTT:
	-$(RM) ./RTT-main/RTT/SEGGER_RTT.cyclo ./RTT-main/RTT/SEGGER_RTT.d ./RTT-main/RTT/SEGGER_RTT.o ./RTT-main/RTT/SEGGER_RTT.su ./RTT-main/RTT/SEGGER_RTT_ASM_ARMv7M.d ./RTT-main/RTT/SEGGER_RTT_ASM_ARMv7M.o ./RTT-main/RTT/SEGGER_RTT_printf.cyclo ./RTT-main/RTT/SEGGER_RTT_printf.d ./RTT-main/RTT/SEGGER_RTT_printf.o ./RTT-main/RTT/SEGGER_RTT_printf.su

.PHONY: clean-RTT-2d-main-2f-RTT


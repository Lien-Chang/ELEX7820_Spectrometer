#ifndef __SPECConfig_H__
#define __SPECConfig_H__
// Configuration file for spectormeter project

#define BIN_COUNT 8 //Total number of bins to calculate
#define CALIBRATION 0 // State number of the calibration states
#define MEASURE (BIN_COUNT + 1) // Start number of the measuring states
#define PRT (MEASURE + BIN_COUNT) // Printing state number
#define FIN (PRT +1) // Finish state number, waiting for next number
#define TICKS_PER_BIN 2000 //Ticks the system takes measurements for each bin
#define MOTOR_STEP_SIZE 5 // Motor step count between each bin

// Task sizes by word count
#define DATA_PROCESS_SIZE 256 // 1KB
#define DATA_UPDATE_SIZE 256 // 1KB
#define REPORT_PRINT_SIZE 512 // 2KB
#define MOTOR_CONTROL_SIZE 128 // 0.5KB
#define MOTOR_RETURN_SIZE 128 // 0.5KB

// Task priority settings, all are offsets above taskIdle
#define DATA_PROCESS_PRIO 1 //
#define DATA_UPDATE_PRIO 2 //
#define REPORT_PRINT_PRIO 2 //
#define MOTOR_CONTROL_PRIO 3 //
#define MOTOR_RETURN_PRIO 3 //


#endif

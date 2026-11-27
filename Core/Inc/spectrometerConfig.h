#ifndef __SPECConfig_H__
#define __SPECConfig_H__
// Configuration file for spectormeter project

#define BIN_COUNT 8 //Total number of bins to calculate
#define CALIBRATION 0 // State number of the calibration states
#define WAIT BIN_COUNT // State number after calibraion, waiting  for input
#define MEASURE (BIN_COUNT + 1) // Start number of the measuring states
#define PRT (MEASURE + BIN_COUNT) // Printing state number
/* Current Setup
 * 0 ~ 7 -> Calibration States, moves to WAIT after it finishes
 * 8 -> Waiting
 * 9 ~ 16 -> Measure States (Use [MEASURE - WAIT - 1] to index)
 * 17 -> PRT Print and return to WAIT
 *
 */
#define MEASURES_PER_BIN 50 //Ticks the system takes measurements for each bin
#define MOTOR_STEP_SIZE 5 // Motor step count between each bin
#define MIN_PRINT_DELAY 1 // Minimum logging output delay in ms
#define MIN_MOTOR_DELAY 1 // Motor delay in ms
#define MOTOR_STEP_WIDTH 1 // Duration of motor step pulse in ms
#define MA_FILTER_WEIGHT 0.2 // Moving average filter weight on new sample

// Queue Configurations
#define QUEUE_DEPTH 8

// Task sizes by word count
#define DATA_PROCESS_SIZE 256 // 1KB
#define DATA_UPDATE_SIZE 256 // 1KB
#define REPORT_PRINT_SIZE 512 // 2KB
#define MOTOR_CONTROL_SIZE 128 // 0.5KB
#define MOTOR_RETURN_SIZE 128 // 0.5KB

// Task priority settings, all are offsets above taskIdle
#define DATA_PROCESS_PRIO 1 // Lowest to prevent overtaking other tasks
#define DATA_UPDATE_PRIO 2 //
#define REPORT_PRINT_PRIO 2 //
#define MOTOR_CONTROL_PRIO 3 // Highest to ensure control
#define MOTOR_RETURN_PRIO 3 // Highest to ensure control

#endif

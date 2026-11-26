#ifndef __SPECConfig_H__
#define __SPECConfig_H__
// Configuration file for spectormeter project

#define BIN_COUNT 8 //Total number of bins to calculate
#define CALIBRATION 0 // State number of the calibration states
#define MEASURE BIN_COUNT + 1 // Start number of the measuring states
#define PRT MEASURE + BIN_COUNT // Printing state number
#define FIN PRT +1 // Finish state number, waiting for next number
#define TICKS_PER_BIN 2000 //Ticks the system takes measurements for each bin
#define MOTOR_STEP_SIZE 5 // Motor step count between each bin
#endif

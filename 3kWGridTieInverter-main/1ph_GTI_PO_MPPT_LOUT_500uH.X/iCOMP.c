/* *********************************************************************************
 * PowerSmart Digital Control Library Designer, Version 1.9.15.709
 * *********************************************************************************
 * 3p3z controller function declarations and compensation filter coefficients
 * derived for following operating conditions:
 * *********************************************************************************
 *
 *  Controller Type:    3P3Z - Basic Voltage Mode Compensator
 *  Sampling Frequency: 50000 Hz
 *  Fixed Point Format: Q15
 *  Scaling Mode:       1 - Single Bit-Shift Scaling
 *  Input Gain:         1
 *
 * *********************************************************************************
 * CGS Version:         3.0.11
 * CGS Date:            01/06/2022
 * *********************************************************************************
 * User:                I76319
 * Date/Time:           05/18/2026 18:22:21
 * ********************************************************************************/

#include "iCOMP.h"

/* *********************************************************************************
 * Data Arrays:
 * ============
 *
 * This source file declares the default parameters of the z-domain compensation
 * filter. The NPNZ16b_s data structure contains two pointers to A- and B-
 * coefficient arrays and two pointers to control and error history arrays.
 *
 * For optimized data processing during DSP computations, these arrays must be
 * located in specific memory locations (X-space for coefficient arrays and
 * Y-space for control and error history arrays).
 *
 * The following declarations are used to define the array data contents, their
 * length and memory location. These declarations are made publicly accessible
 * through extern declarations in header file iCOMP.h
 * ********************************************************************************/

volatile struct ICOMP_CONTROL_LOOP_COEFFICIENTS_s __attribute__((space(xmemory), near)) iCOMP_coefficients; // A/B-Coefficients
volatile uint16_t iCOMP_ACoefficients_size = (sizeof(iCOMP_coefficients.ACoefficients)/sizeof(iCOMP_coefficients.ACoefficients[0])); // A-coefficient array size
volatile uint16_t iCOMP_BCoefficients_size = (sizeof(iCOMP_coefficients.BCoefficients)/sizeof(iCOMP_coefficients.BCoefficients[0])); // B-coefficient array size

volatile struct ICOMP_CONTROL_LOOP_HISTORIES_s __attribute__((space(ymemory), far)) iCOMP_histories; // Control/Error Histories
volatile uint16_t iCOMP_ControlHistory_size = (sizeof(iCOMP_histories.ControlHistory)/sizeof(iCOMP_histories.ControlHistory[0])); // Control history array size
volatile uint16_t iCOMP_ErrorHistory_size = (sizeof(iCOMP_histories.ErrorHistory)/sizeof(iCOMP_histories.ErrorHistory[0])); // Error history array size

/* *********************************************************************************
 * Pole&Zero Placement:
 * *********************************************************************************
 *
 *    fP0:    500 Hz
 *    fP1:    10000 Hz
 *    fP2:    25000 Hz
 *    fZ1:    3200 Hz
 *    fZ2:    4900 Hz
 *
 * *********************************************************************************
 * Filter Coefficients and Parameters:
 * ********************************************************************************/

volatile int32_t iCOMP_ACoefficients [3] =
{
    0x00004067, // Coefficient A1 will be multiplied with controller output u(n-1)
    0x000002D9, // Coefficient A2 will be multiplied with controller output u(n-2)
    0x0000FCC2  // Coefficient A3 will be multiplied with controller output u(n-3)
};

volatile int32_t iCOMP_BCoefficients [4] =
{
    0x00000C09, // Coefficient B0 will be multiplied with error input e(n-0)
    0x0000FDAA, // Coefficient B1 will be multiplied with error input e(n-1)
    0x0000F5DE, // Coefficient B2 will be multiplied with error input e(n-2)
    0x0000043D  // Coefficient B3 will be multiplied with error input e(n-3)
};

// Coefficient normalization factors
volatile int16_t iCOMP_pre_shift = 3;             // Bit-shift value used to perform input value normalization
volatile int16_t iCOMP_post_shift_A = -1;         // Bit-shift value A used to perform control output value backward normalization
volatile int16_t iCOMP_post_shift_B = 0;          // Bit-shift value B used to perform control output value backward normalization
volatile fractional iCOMP_post_scaler = 0x0000;   // Q15 fractional factor used to perform control output value backward normalization

// P-Term Coefficient for Plant Measurements
volatile int16_t iCOMP_pterm_factor = 0x4007;     // Q15 fractional of the P-Term factor
volatile int16_t iCOMP_pterm_scaler = 0x0000;     // Bit-shift scaler of the P-Term factor


// User-defined NPNZ16b_s controller data object
volatile struct NPNZ16b_s iCOMP;                  // user-controller data object

/* ********************************************************************************/

/* *********************************************************************************
 * Controller Initialization:
 * ==========================
  *
 * Public controller initialization function loading known default settings
 * into the NPNZ16b data structure.
 *
 * ********************************************************************************/

volatile uint16_t iCOMP_Initialize(volatile struct NPNZ16b_s* controller)
{
    volatile uint16_t i=0;

    // Initialize controller data structure at runtime with pre-defined default values
    controller->status.value = NPNZ_STATUS_CLEAR; // clear all status flag bits (will turn off execution))

    controller->Filter.ptrACoefficients = &iCOMP_coefficients.ACoefficients[0]; // initialize pointer to A-coefficients array
    controller->Filter.ptrBCoefficients = &iCOMP_coefficients.BCoefficients[0]; // initialize pointer to B-coefficients array
    controller->Filter.ptrControlHistory = &iCOMP_histories.ControlHistory[0]; // initialize pointer to control history array
    controller->Filter.ptrErrorHistory = &iCOMP_histories.ErrorHistory[0]; // initialize pointer to error history array
    controller->Filter.normPostShiftA = iCOMP_post_shift_A; // initialize A-coefficients/single bit-shift scaler
    controller->Filter.normPostShiftB = iCOMP_post_shift_B; // initialize B-coefficients/dual/post scale factor bit-shift scaler
    controller->Filter.normPostScaler = iCOMP_post_scaler; // initialize control output value normalization scaling factor
    controller->Filter.normPreShift = iCOMP_pre_shift; // initialize A-coefficients/single bit-shift scaler
    
    controller->Filter.ACoefficientsArraySize = iCOMP_ACoefficients_size; // initialize A-coefficients array size
    controller->Filter.BCoefficientsArraySize = iCOMP_BCoefficients_size; // initialize B-coefficients array size
    controller->Filter.ControlHistoryArraySize = iCOMP_ControlHistory_size; // initialize control history array size
    controller->Filter.ErrorHistoryArraySize = iCOMP_ErrorHistory_size; // initialize error history array size

    // Load default set of A-coefficients from user RAM into controller A-array located in X-Space
    for(i=0; i<controller->Filter.ACoefficientsArraySize; i++)
    {
        iCOMP_coefficients.ACoefficients[i] = iCOMP_ACoefficients[i]; // Load coefficient A(n) value into iCOMP coefficient(i) data space
    }

    // Load default set of B-coefficients from user RAM into controller B-array located in X-Space
    for(i=0; i<controller->Filter.BCoefficientsArraySize; i++)
    {
        iCOMP_coefficients.BCoefficients[i] = iCOMP_BCoefficients[i]; // Load coefficient B(n) value into iCOMP coefficient(i) data space
    }

    // Clear error and control histories of the 3P3Z controller
    iCOMP_Reset(&iCOMP);
    
    // Load P-Term factor and scaler into data structure
    controller->Filter.PTermFactor = iCOMP_pterm_factor;
    controller->Filter.PTermScaler = iCOMP_pterm_scaler;
    
    return(1);
}


//**********************************************************************************
// Download latest version of this tool here:
//      https://www.microchip.com/powersmart
//**********************************************************************************


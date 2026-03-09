/* ============================================================================
 * File Name: DDS24_1.h
 * Version 0.0
 *
 * Description:
 *   DDS24: 24-bit DDS frequency generator component (v 0.0)
 *   Produces two syncronous fractional frequency outputs (out1 and out2)
 *   Outputs out1 and out2 separated by variable 8-bit phase shift [0..255]. 
 *
 * Credits:
 *   based on original IQ_DDS code by <PSoC73>:
 *   http://www.cypress.com/?app=forum&id=2492&rID=88149
 * 
 *   Special thanks to <pavloven>, <vdvorak>, <kabron>
 *
 * Note:
 *   frequency resolution = clock_frequency / 2^24
 *   frequency maximum    = clock_frequency / 2
 *   frequency minimum    = clock_frequency / 2^24
 *
 * ============================================================================
 * PROVIDED AS-IS, NO WARRANTY OF ANY KIND, INCLUDING, BUT NOT LIMITED TO, THE
 * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE.
 * FREE TO SHARE, USE AND MODIFY UNDER TERMS: CREATIVE COMMONS - SHARE ALIKE
 * ============================================================================
*/


#ifndef DDS24_1_H
#define DDS24_1_H

#include <project.h>




#define true  1 // but not True
#define false 0 // but not False
    
    
/***************************************
*   Conditional Compilation Parameters
***************************************/

#define DDS24_1_CLOCK_FREQ (double) 24000000   // input clock frequency
#define DDS24_1_HARDWARE_LOAD       false   // load frequency and phase on hardware digital signal 
#define DDS24_1_OUT2_ENABLED        false   // show out2 terminal
#define DDS24_1_CR_ENABLE           false  // enable mode = SW or SW_&_HW
#define DDS24_1_CONTROL_FREQ_API    true   // use API to set DDS frequency
#define DDS24_1_CONTROL_PHASE_API   true   // use API to set out2 phase
 
    
/***************************************
*           API Constants
***************************************/   

#define DDS24_1_PresetFreq          6400  // preset startup frequency
#define DDS24_1_PresetPhase         0  // preset startup phase


    
/***************************************
*        Function Prototypes
***************************************/

void   DDS24_1_Init();                      // initialize DDS
void   DDS24_1_Start();                     // Init and Enable DDS
void   DDS24_1_Stop();                      // Stop (disable) DDS 
void   DDS24_1_Enable();                    // Enable DDS (must init first) // todo: add _Enabled and _Initialized property
uint8  DDS24_1_SetFrequency( double Freq ); // Set desired output frequency
void   DDS24_1_SetPhase( uint8 Phase );     // set out2 phase
double DDS24_1_GetOutFreq();                // read actual output frequency
double DDS24_1_GetFrequency();              // return current set frequency 
uint8  DDS24_1_GetPhase();                  // read phase 


#endif


/* [] END OF FILE */




/* ========================================
 * Emulated DC Motor for Design Test 2022
 * Measuremnets only
 * 
 *
 * Copyright Univ of Auckland, 2016
 * All Rights Reserved
 * UNPUBLISHED, LICENSED SOFTWARE.
 *
 * CONFIDENTIAL AND PROPRIETARY INFORMATION
 * WHICH IS THE PROPERTY OF Univ of Auckland.
 *
 * ========================================
*/


#include "project.h"
#include "constants.h"
#include <stdio.h>
#include <math.h>
#include <stdlib.h>




// ---------
// DO NOT EDIT
// ---------
extern double motor(double vi);
extern void update_motor();
extern void init_motor(void);
extern double ts, tau, DEADBAND, sf, va;
extern int16 vi;
extern uint8 dac_value; 
double shaft_speed = 0;
extern uint8 flag_ts;

//-----------------------------

double vdc = 2.048;
uint16 dc = 200;
#define PWM_PERIOD 500

int parse(char *line);
int handle_command(void);
//-----------------------------

//-----------------------------
int main(void)
{
    
    CyGlobalIntEnable; /* Enable global interrupts. */
    

//-----------------------------
// DO NOT EDIT
    init_motor();
//-----------------------------
   
    PWM_1_Start();
    dc = vdc / 5 * PWM_PERIOD;
    PWM_1_WriteCompare(dc);
    

    
    
    for(;;)
    {
//-----------------------------        
// DO NOT EDIT        
        update_motor();
//-----------------------------        
        
    }
}


//* ========================================
/* [] END OF FILE */

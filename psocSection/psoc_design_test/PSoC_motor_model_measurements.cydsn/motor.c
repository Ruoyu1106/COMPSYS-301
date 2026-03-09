/* ========================================
 *
 * Copyright YOUR COMPANY, THE YEAR
 * All Rights Reserved
 * UNPUBLISHED, LICENSED SOFTWARE.
 *
 * CONFIDENTIAL AND PROPRIETARY INFORMATION
 * WHICH IS THE PROPERTY OF your company.
 *
 * ========================================
*/
#include "project.h"
#include <math.h>
#include "constants.h"

double ts = TS;
double tau = TAU;
double DEADBAND = 0.1;
double sf = 1;
int16 vi;
uint8 dac_value;
double va;
extern double shaft_speed;
uint8 flag_ts = 0;
uint16 ticks = 0;

double motor(double vi);
void update_motor(void);


//* ========================================
void init_motor(void)
{
 

    VDAC_Start();
    VDAC_SetValue(127);

    Opamp_1_Start();
    Opamp_2_Start();

    TIMER_Start();
    TIMER_WritePeriod((uint16)(TIMER_PERIOD));
   
    ADC_SAR_Start();
    
    isr_TS_Start();
   
    sf = 2.048/(2.048-DEADBAND);    
}
//* ========================================
void update_motor(void)
{
    if (flag_ts == 1)
    {
        
        va = ADC_SAR_CountsTo_Volts(ADC_SAR_GetResult16())-2.048;
        shaft_speed = motor(va);
        dac_value = (uint8) ((shaft_speed)*127/2.048+127);
        VDAC_SetValue(dac_value);
        flag_ts = 0;
    }
}

//* ========================================
double motor(double vi)
//volatile double v;
// % vc = vci + (vi-vci)*(1-exp(-Ts/(R*C)));
{
    static double v = 0;
    if (vi>DEADBAND)
        vi -= DEADBAND;
    else
    {
    if (vi<-DEADBAND)
        vi += DEADBAND;
    else
        vi = 0;
    }
    
    vi = vi * sf;
    v = v + (vi-v)*(1-exp(-ts/(tau)));
    
    if (v > 2.048) 
        v = 2.048;
    if (v < -2.048)
        v = -2.048;
    
    return v;
}
//* ========================================
/* [] END OF FILE */

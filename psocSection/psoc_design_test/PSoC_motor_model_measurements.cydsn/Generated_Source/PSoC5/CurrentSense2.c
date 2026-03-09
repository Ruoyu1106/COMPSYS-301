/*******************************************************************************
* File Name: CurrentSense2.c
* Version 3.10
*
* Description:
*  This file provides the source code to the API for the Successive
*  approximation ADC Component.
*
* Note:
*
********************************************************************************
* Copyright 2008-2015, Cypress Semiconductor Corporation.  All rights reserved.
* You may use this file only in accordance with the license, terms, conditions,
* disclaimers, and limitations in the end user license agreement accompanying
* the software package with which this file was provided.
*******************************************************************************/

#include "CyLib.h"
#include "CurrentSense2.h"

#if(CurrentSense2_DEFAULT_INTERNAL_CLK)
    #include "CurrentSense2_theACLK.h"
#endif /* End CurrentSense2_DEFAULT_INTERNAL_CLK */


/***************************************
* Forward function references
***************************************/
static void CurrentSense2_CalcGain(uint8 resolution);


/***************************************
* Global data allocation
***************************************/
uint8 CurrentSense2_initVar = 0u;
volatile int16 CurrentSense2_offset;
volatile int16 CurrentSense2_countsPerVolt;     /* Obsolete Gain compensation */
volatile int32 CurrentSense2_countsPer10Volt;   /* Gain compensation */
volatile int16 CurrentSense2_shift;


/*******************************************************************************
* Function Name: CurrentSense2_Start
********************************************************************************
*
* Summary:
*  This is the preferred method to begin component operation.
*  CurrentSense2_Start() sets the initVar variable, calls the
*  CurrentSense2_Init() function, and then calls the
*  CurrentSense2_Enable() function.
*
* Parameters:
*  None.
*
* Return:
*  None.
*
* Global variables:
*  The CurrentSense2_initVar variable is used to indicate when/if initial
*  configuration of this component has happened. The variable is initialized to
*  zero and set to 1 the first time ADC_Start() is called. This allows for
*  component Re-Start without re-initialization in all subsequent calls to the
*  CurrentSense2_Start() routine.
*  If re-initialization of the component is required the variable should be set
*  to zero before call of CurrentSense2_Start() routine, or the user may call
*  CurrentSense2_Init() and CurrentSense2_Enable() as done in the
*  CurrentSense2_Start() routine.
*
* Side Effect:
*  If the initVar variable is already set, this function only calls the
*  CurrentSense2_Enable() function.
*
*******************************************************************************/
void CurrentSense2_Start(void)
{

    /* If not Initialized then initialize all required hardware and software */
    if(CurrentSense2_initVar == 0u)
    {
        CurrentSense2_Init();
        CurrentSense2_initVar = 1u;
    }
    CurrentSense2_Enable();
}


/*******************************************************************************
* Function Name: CurrentSense2_Init
********************************************************************************
*
* Summary:
*  Initialize component's parameters to the parameters set by user in the
*  customizer of the component placed onto schematic. Usually called in
*  CurrentSense2_Start().
*
* Parameters:
*  None.
*
* Return:
*  None.
*
* Global variables:
*  The CurrentSense2_offset variable is initialized to 0.
*
*******************************************************************************/
void CurrentSense2_Init(void)
{

    /* This is only valid if there is an internal clock */
    #if(CurrentSense2_DEFAULT_INTERNAL_CLK)
        CurrentSense2_theACLK_SetMode(CYCLK_DUTY);
    #endif /* End CurrentSense2_DEFAULT_INTERNAL_CLK */

    #if(CurrentSense2_IRQ_REMOVE == 0u)
        /* Start and set interrupt vector */
        CyIntSetPriority(CurrentSense2_INTC_NUMBER, CurrentSense2_INTC_PRIOR_NUMBER);
        (void)CyIntSetVector(CurrentSense2_INTC_NUMBER, &CurrentSense2_ISR);
    #endif   /* End CurrentSense2_IRQ_REMOVE */

    /* Enable IRQ mode*/
    CurrentSense2_SAR_CSR1_REG |= CurrentSense2_SAR_IRQ_MASK_EN | CurrentSense2_SAR_IRQ_MODE_EDGE;

    /*Set SAR ADC resolution ADC */
    CurrentSense2_SetResolution(CurrentSense2_DEFAULT_RESOLUTION);
    CurrentSense2_offset = 0;
}


/*******************************************************************************
* Function Name: CurrentSense2_Enable
********************************************************************************
*
* Summary:
*  Enables the reference, clock and power for SAR ADC.
*
* Parameters:
*  None.
*
* Return:
*  None.
*
*******************************************************************************/
void CurrentSense2_Enable(void)
{
    uint8 tmpReg;
    uint8 enableInterrupts;
    enableInterrupts = CyEnterCriticalSection();

    /* Enable the SAR ADC block in Active Power Mode */
    CurrentSense2_PWRMGR_SAR_REG |= CurrentSense2_ACT_PWR_SAR_EN;

     /* Enable the SAR ADC in Standby Power Mode*/
    CurrentSense2_STBY_PWRMGR_SAR_REG |= CurrentSense2_STBY_PWR_SAR_EN;

    /* This is only valid if there is an internal clock */
    #if(CurrentSense2_DEFAULT_INTERNAL_CLK)
        CurrentSense2_PWRMGR_CLK_REG |= CurrentSense2_ACT_PWR_CLK_EN;
        CurrentSense2_STBY_PWRMGR_CLK_REG |= CurrentSense2_STBY_PWR_CLK_EN;
    #endif /* End CurrentSense2_DEFAULT_INTERNAL_CLK */

    /* Enable VCM buffer and Enable Int Ref Amp */
    tmpReg = CurrentSense2_SAR_CSR3_REG;
    tmpReg |= CurrentSense2_SAR_EN_BUF_VCM_EN;
    /* PD_BUF_VREF is OFF in External reference or Vdda reference mode */
    #if((CurrentSense2_DEFAULT_REFERENCE == CurrentSense2__EXT_REF) || \
        (CurrentSense2_DEFAULT_RANGE == CurrentSense2__VNEG_VDDA_DIFF))
        tmpReg &= (uint8)~CurrentSense2_SAR_EN_BUF_VREF_EN;
    #else /* In INTREF or INTREF Bypassed this buffer is ON */
        tmpReg |= CurrentSense2_SAR_EN_BUF_VREF_EN;
    #endif /* CurrentSense2_DEFAULT_REFERENCE == CurrentSense2__EXT_REF */
    CurrentSense2_SAR_CSR3_REG = tmpReg;

    /* Set reference for ADC */
    #if(CurrentSense2_DEFAULT_RANGE == CurrentSense2__VNEG_VDDA_DIFF)
        #if(CurrentSense2_DEFAULT_REFERENCE == CurrentSense2__EXT_REF)
            CurrentSense2_SAR_CSR6_REG = CurrentSense2_INT_BYPASS_EXT_VREF; /* S2 */
        #else /* Internal Vdda reference or obsolete bypass mode */
            CurrentSense2_SAR_CSR6_REG = CurrentSense2_VDDA_VREF;           /* S7 */
        #endif /* CurrentSense2_DEFAULT_REFERENCE == CurrentSense2__EXT_REF */
    #else  /* Reference goes through internal buffer */
        #if(CurrentSense2_DEFAULT_REFERENCE == CurrentSense2__INT_REF_NOT_BYPASSED)
            CurrentSense2_SAR_CSR6_REG = CurrentSense2_INT_VREF;            /* S3 + S4 */
        #else /* INTREF Bypassed of External */
            CurrentSense2_SAR_CSR6_REG = CurrentSense2_INT_BYPASS_EXT_VREF; /* S2 */
        #endif /* CurrentSense2_DEFAULT_REFERENCE == CurrentSense2__INT_REF_NOT_BYPASSED */
    #endif /* VNEG_VDDA_DIFF */

    /* Low non-overlap delay for sampling clock signals (for 1MSPS) */
    #if(CurrentSense2_HIGH_POWER_PULSE == 0u) /* MinPulseWidth <= 50 ns */
        CurrentSense2_SAR_CSR5_REG &= (uint8)~CurrentSense2_SAR_DLY_INC;
    #else /* Set High non-overlap delay for sampling clock signals (for <500KSPS)*/
        CurrentSense2_SAR_CSR5_REG |= CurrentSense2_SAR_DLY_INC;
    #endif /* CurrentSense2_HIGH_POWER_PULSE == 0u */

    /* Increase comparator latch enable delay by 20%, 
    *  Increase comparator bias current by 30% without impacting delaysDelay 
    *  Default for 1MSPS) 
    */
    #if(CurrentSense2_HIGH_POWER_PULSE == 0u)    /* MinPulseWidth <= 50 ns */
        CurrentSense2_SAR_CSR5_REG |= CurrentSense2_SAR_SEL_CSEL_DFT_CHAR;
    #else /* for <500ksps */
        CurrentSense2_SAR_CSR5_REG &= (uint8)~CurrentSense2_SAR_SEL_CSEL_DFT_CHAR;
    #endif /* CurrentSense2_HIGH_POWER_PULSE == 0u */

    /* Set default power and other configurations for control register 0 in multiple lines */
    CurrentSense2_SAR_CSR0_REG = (uint8)((uint8)CurrentSense2_DEFAULT_POWER << CurrentSense2_SAR_POWER_SHIFT)
    /* SAR_HIZ_CLEAR:   Should not be used for LP */
    #if ((CY_PSOC5LP) || (CurrentSense2_DEFAULT_REFERENCE != CurrentSense2__EXT_REF))
        | CurrentSense2_SAR_HIZ_CLEAR
    #endif /* SAR_HIZ_CLEAR */
    /*Set Convertion mode */
    #if(CurrentSense2_DEFAULT_CONV_MODE != CurrentSense2__FREE_RUNNING)      /* If triggered mode */
        | CurrentSense2_SAR_MX_SOF_UDB           /* source: UDB */
        | CurrentSense2_SAR_SOF_MODE_EDGE        /* Set edge-sensitive sof source */
    #endif /* CurrentSense2_DEFAULT_CONV_MODE */
    ; /* end of multiple line initialization */

    CurrentSense2_SAR_TR0_REG = CurrentSense2_SAR_CAP_TRIM_2;

    /* Enable clock for SAR ADC*/
    CurrentSense2_SAR_CLK_REG |= CurrentSense2_SAR_MX_CLK_EN;

    CyDelayUs(10u); /* The block is ready to use 10 us after the enable signal is set high. */

    #if(CurrentSense2_IRQ_REMOVE == 0u)
        /* Clear a pending interrupt */
        CyIntClearPending(CurrentSense2_INTC_NUMBER);
    #endif   /* End CurrentSense2_IRQ_REMOVE */

    CyExitCriticalSection(enableInterrupts);
}


/*******************************************************************************
* Function Name: CurrentSense2_Stop
********************************************************************************
*
* Summary:
*  Stops ADC conversions and puts the ADC into its lowest power mode.
*
* Parameters:
*  None.
*
* Return:
*  None.
*
*******************************************************************************/
void CurrentSense2_Stop(void)
{
    uint8 enableInterrupts;
    enableInterrupts = CyEnterCriticalSection();

    /* Stop all conversions */
    CurrentSense2_SAR_CSR0_REG &= (uint8)~CurrentSense2_SAR_SOF_START_CONV;
    /* Disable the SAR ADC block in Active Power Mode */
    CurrentSense2_PWRMGR_SAR_REG &= (uint8)~CurrentSense2_ACT_PWR_SAR_EN;
    /* Disable the SAR ADC in Standby Power Mode */
    CurrentSense2_STBY_PWRMGR_SAR_REG &= (uint8)~CurrentSense2_STBY_PWR_SAR_EN;

    /* This is only valid if there is an internal clock */
    #if(CurrentSense2_DEFAULT_INTERNAL_CLK)
        CurrentSense2_PWRMGR_CLK_REG &= (uint8)~CurrentSense2_ACT_PWR_CLK_EN;
        CurrentSense2_STBY_PWRMGR_CLK_REG &= (uint8)~CurrentSense2_STBY_PWR_CLK_EN;
    #endif /* End CurrentSense2_DEFAULT_INTERNAL_CLK */

    CyExitCriticalSection(enableInterrupts);

}


/*******************************************************************************
* Function Name: CurrentSense2_SetPower
********************************************************************************
*
* Summary:
*  Sets the operational power of the ADC. You should use the higher power
*  settings with faster clock speeds.
*
* Parameters:
*  power:  Power setting for ADC
*  0 ->    Normal
*  1 ->    Medium power
*  2 ->    1.25 power
*  3 ->    Minimum power.
*
* Return:
*  None.
*
*******************************************************************************/
void CurrentSense2_SetPower(uint8 power)
{
    uint8 tmpReg;

    /* mask off invalid power settings */
    power &= CurrentSense2_SAR_API_POWER_MASK;

    /* Set Power parameter  */
    tmpReg = CurrentSense2_SAR_CSR0_REG & (uint8)~CurrentSense2_SAR_POWER_MASK;
    tmpReg |= (uint8)(power << CurrentSense2_SAR_POWER_SHIFT);
    CurrentSense2_SAR_CSR0_REG = tmpReg;
}


/*******************************************************************************
* Function Name: CurrentSense2_SetResolution
********************************************************************************
*
* Summary:
*  Sets the Relution of the SAR.
*
* Parameters:
*  resolution:
*  12 ->    RES12
*  10 ->    RES10
*  8  ->    RES8
*
* Return:
*  None.
*
* Side Effects:
*  The ADC resolution cannot be changed during a conversion cycle. The
*  recommended best practice is to stop conversions with
*  ADC_StopConvert(), change the resolution, then restart the
*  conversions with ADC_StartConvert().
*  If you decide not to stop conversions before calling this API, you
*  should use ADC_IsEndConversion() to wait until conversion is complete
*  before changing the resolution.
*  If you call ADC_SetResolution() during a conversion, the resolution will
*  not be changed until the current conversion is complete. Data will not be
*  available in the new resolution for another 6 + "New Resolution(in bits)"
*  clock cycles.
*  You may need add a delay of this number of clock cycles after
*  ADC_SetResolution() is called before data is valid again.
*  Affects ADC_CountsTo_Volts(), ADC_CountsTo_mVolts(), and
*  ADC_CountsTo_uVolts() by calculating the correct conversion between ADC
*  counts and the applied input voltage. Calculation depends on resolution,
*  input range, and voltage reference.
*
*******************************************************************************/
void CurrentSense2_SetResolution(uint8 resolution)
{
    uint8 tmpReg;

    /* Set SAR ADC resolution and sample width: 18 conversion cycles at 12bits + 1 gap */
    switch (resolution)
    {
        case (uint8)CurrentSense2__BITS_12:
            tmpReg = CurrentSense2_SAR_RESOLUTION_12BIT | CurrentSense2_SAR_SAMPLE_WIDTH;
            break;
        case (uint8)CurrentSense2__BITS_10:
            tmpReg = CurrentSense2_SAR_RESOLUTION_10BIT | CurrentSense2_SAR_SAMPLE_WIDTH;
            break;
        case (uint8)CurrentSense2__BITS_8:
            tmpReg = CurrentSense2_SAR_RESOLUTION_8BIT | CurrentSense2_SAR_SAMPLE_WIDTH;
            break;
        default:
            tmpReg = CurrentSense2_SAR_RESOLUTION_12BIT | CurrentSense2_SAR_SAMPLE_WIDTH;
            /* Halt CPU in debug mode if resolution is out of valid range */
            CYASSERT(0u != 0u);
            break;
    }
    CurrentSense2_SAR_CSR2_REG = tmpReg;

     /* Calculate gain for convert counts to volts */
    CurrentSense2_CalcGain(resolution);
}


#if(CurrentSense2_DEFAULT_CONV_MODE != CurrentSense2__HARDWARE_TRIGGER)


    /*******************************************************************************
    * Function Name: CurrentSense2_StartConvert
    ********************************************************************************
    *
    * Summary:
    *  Forces the ADC to initiate a conversion. In free-running mode, the ADC runs
    *  continuously. In software trigger mode, the function also acts as a software
    *  version of the SOC and every conversion must be triggered by
    *  CurrentSense2_StartConvert(). This function is not available when the
    *  Hardware Trigger sample mode is selected.
    *
    * Parameters:
    *  None.
    *
    * Return:
    *  None.
    *
    * Theory:
    *  Forces the ADC to initiate a conversion. In Free Running mode, the ADC will
    *  run continuously. In a software trigger mode the function also acts as a
    *  software version of the SOC. Here every conversion has to be triggered by
    *  the routine. This writes into the SOC bit in SAR_CTRL reg.
    *
    * Side Effects:
    *  In a software trigger mode the function switches source for SOF from the
    *  external pin to the internal SOF generation. Application should not call
    *  StartConvert if external source used for SOF.
    *
    *******************************************************************************/
    void CurrentSense2_StartConvert(void)
    {
        #if(CurrentSense2_DEFAULT_CONV_MODE != CurrentSense2__FREE_RUNNING)  /* If software triggered mode */
            CurrentSense2_SAR_CSR0_REG &= (uint8)~CurrentSense2_SAR_MX_SOF_UDB;   /* source: SOF bit */
        #endif /* End CurrentSense2_DEFAULT_CONV_MODE */

        /* Start the conversion */
        CurrentSense2_SAR_CSR0_REG |= CurrentSense2_SAR_SOF_START_CONV;
    }


    /*******************************************************************************
    * Function Name: CurrentSense2_StopConvert
    ********************************************************************************
    *
    * Summary:
    *  Forces the ADC to stop conversions. If a conversion is currently executing,
    *  that conversion will complete, but no further conversions will occur. This
    *  function is not available when the Hardware Trigger sample mode is selected.
    *
    * Parameters:
    *  None.
    *
    * Return:
    *  None.
    *
    * Theory:
    *  Stops ADC conversion in Free Running mode.
    *
    * Side Effects:
    *  In Software Trigger sample mode, this function sets a software version of the
    *  SOC to low level and switches the SOC source to hardware SOC input.
    *
    *******************************************************************************/
    void CurrentSense2_StopConvert(void)
    {
        /* Stop all conversions */
        CurrentSense2_SAR_CSR0_REG &= (uint8)~CurrentSense2_SAR_SOF_START_CONV;

        #if(CurrentSense2_DEFAULT_CONV_MODE != CurrentSense2__FREE_RUNNING)  /* If software triggered mode */
            /* Return source to UDB for hardware SOF signal */
            CurrentSense2_SAR_CSR0_REG |= CurrentSense2_SAR_MX_SOF_UDB;    /* source: UDB */
        #endif /* End CurrentSense2_DEFAULT_CONV_MODE */

    }

#endif /* End CurrentSense2_DEFAULT_CONV_MODE != CurrentSense2__HARDWARE_TRIGGER */


/*******************************************************************************
* Function Name: CurrentSense2_IsEndConversion
********************************************************************************
*
* Summary:
*  Immediately returns the status of the conversion or does not return
*  (blocking) until the conversion completes, depending on the retMode
*  parameter.
*
* Parameters:
*  retMode:  Check conversion return mode.
*   CurrentSense2_RETURN_STATUS: Immediately returns the status. If the
*     value returned is zero, the conversion is not complete, and this function
*     should be retried until a nonzero result is returned.
*   CurrentSense2_WAIT_FOR_RESULT: Does not return a result until the ADC
*     conversion is complete.
*
* Return:
*  (uint8)  0 =>  The ADC is still calculating the last result.
*           1 =>  The last conversion is complete.
*
* Side Effects:
*  This function reads the end of conversion status, which is cleared on read.
*
*******************************************************************************/
uint8 CurrentSense2_IsEndConversion(uint8 retMode)
{
    uint8 status;

    do
    {
        status = CurrentSense2_SAR_CSR1_REG & CurrentSense2_SAR_EOF_1;
    } while ((status != CurrentSense2_SAR_EOF_1) && (retMode == CurrentSense2_WAIT_FOR_RESULT));
    /* If convertion complete, wait until EOF bit released */
    if(status == CurrentSense2_SAR_EOF_1)
    {
        /* wait one ADC clock to let the EOC status bit release */
        CyDelayUs(1u);
        /* Do the unconditional read operation of the CSR1 register to make sure the EOC bit has been cleared */
        CY_GET_REG8(CurrentSense2_SAR_CSR1_PTR);
    }

    return(status);
}


/*******************************************************************************
* Function Name: CurrentSense2_GetResult8
********************************************************************************
*
* Summary:
*  Returns the result of an 8-bit conversion. If the resolution is set greater
*  than 8 bits, the function returns the LSB of the result.
*  CurrentSense2_IsEndConversion() should be called to verify that the data
*   sample is ready.
*
* Parameters:
*  None.
*
* Return:
*  The LSB of the last ADC conversion.
*
* Global Variables:
*  CurrentSense2_shift - used to convert the ADC counts to the 2s
*  compliment form.
*
* Side Effects:
*  Converts the ADC counts to the 2s complement form.
*
*******************************************************************************/
int8 CurrentSense2_GetResult8( void )
{
    return( (int8)CurrentSense2_SAR_WRK0_REG - (int8)CurrentSense2_shift);
}


/*******************************************************************************
* Function Name: CurrentSense2_GetResult16
********************************************************************************
*
* Summary:
*  Returns a 16-bit result for a conversion with a result that has a resolution
*  of 8 to 12 bits.
*  CurrentSense2_IsEndConversion() should be called to verify that the data
*   sample is ready
*
* Parameters:
*  None.
*
* Return:
*  The 16-bit result of the last ADC conversion
*
* Global Variables:
*  CurrentSense2_shift - used to convert the ADC counts to the 2s
*  compliment form.
*
* Side Effects:
*  Converts the ADC counts to the 2s complement form.
*
*******************************************************************************/
int16 CurrentSense2_GetResult16( void )
{
    uint16 res;

    res = CY_GET_REG16(CurrentSense2_SAR_WRK_PTR);

    return( (int16)res - CurrentSense2_shift );
}


/*******************************************************************************
* Function Name: CurrentSense2_SetOffset
********************************************************************************
*
* Summary:
*  Sets the ADC offset, which is used by CurrentSense2_CountsTo_Volts(),
*  CurrentSense2_CountsTo_mVolts(), and CurrentSense2_CountsTo_uVolts()
*  to subtract the offset from the given reading before calculating the voltage
*  conversion.
*
* Parameters:
*  int16: This value is measured when the inputs are shorted or connected to
   the same input voltage.
*
* Return:
*  None.
*
* Global Variables:
*  The CurrentSense2_offset variable modified. This variable is used for
*  offset calibration purpose.
*  Affects the CurrentSense2_CountsTo_Volts,
*  CurrentSense2_CountsTo_mVolts, CurrentSense2_CountsTo_uVolts functions
*  by subtracting the given offset.
*
*******************************************************************************/
void CurrentSense2_SetOffset(int16 offset)
{
    CurrentSense2_offset = offset;
}


/*******************************************************************************
* Function Name: CurrentSense2_CalcGain
********************************************************************************
*
* Summary:
*  This function calculates the ADC gain in counts per 10 volt.
*
* Parameters:
*  uint8: resolution
*
* Return:
*  None.
*
* Global Variables:
*  CurrentSense2_shift variable initialized. This variable is used to
*  convert the ADC counts to the 2s compliment form.
*  CurrentSense2_countsPer10Volt variable initialized. This variable is used
*  for gain calibration purpose.
*
*******************************************************************************/
static void CurrentSense2_CalcGain( uint8 resolution )
{
    int32 counts;
    #if(!((CurrentSense2_DEFAULT_RANGE == CurrentSense2__VSS_TO_VREF) || \
         (CurrentSense2_DEFAULT_RANGE == CurrentSense2__VSSA_TO_VDDA) || \
         (CurrentSense2_DEFAULT_RANGE == CurrentSense2__VSSA_TO_VDAC)) )
        uint16 diff_zero;
    #endif /* End CurrentSense2_DEFAULT_RANGE */

    switch (resolution)
    {
        case (uint8)CurrentSense2__BITS_12:
            counts = (int32)CurrentSense2_SAR_WRK_MAX_12BIT;
            #if(!((CurrentSense2_DEFAULT_RANGE == CurrentSense2__VSS_TO_VREF) || \
                 (CurrentSense2_DEFAULT_RANGE == CurrentSense2__VSSA_TO_VDDA) || \
                 (CurrentSense2_DEFAULT_RANGE == CurrentSense2__VSSA_TO_VDAC)) )
                diff_zero = CurrentSense2_SAR_DIFF_SHIFT;
            #endif /* End CurrentSense2_DEFAULT_RANGE */
            break;
        case (uint8)CurrentSense2__BITS_10:
            counts = (int32)CurrentSense2_SAR_WRK_MAX_10BIT;
            #if(!((CurrentSense2_DEFAULT_RANGE == CurrentSense2__VSS_TO_VREF) || \
                 (CurrentSense2_DEFAULT_RANGE == CurrentSense2__VSSA_TO_VDDA) || \
                 (CurrentSense2_DEFAULT_RANGE == CurrentSense2__VSSA_TO_VDAC)) )
                diff_zero = CurrentSense2_SAR_DIFF_SHIFT >> 2u;
            #endif /* End CurrentSense2_DEFAULT_RANGE */
            break;
        case (uint8)CurrentSense2__BITS_8:
            counts = (int32)CurrentSense2_SAR_WRK_MAX_8BIT;
            #if(!((CurrentSense2_DEFAULT_RANGE == CurrentSense2__VSS_TO_VREF) || \
                 (CurrentSense2_DEFAULT_RANGE == CurrentSense2__VSSA_TO_VDDA) || \
                 (CurrentSense2_DEFAULT_RANGE == CurrentSense2__VSSA_TO_VDAC)) )
                diff_zero = CurrentSense2_SAR_DIFF_SHIFT >> 4u;
            #endif /* End CurrentSense2_DEFAULT_RANGE */
            break;
        default: /* Halt CPU in debug mode if resolution is out of valid range */
            counts = 0;
            #if(!((CurrentSense2_DEFAULT_RANGE == CurrentSense2__VSS_TO_VREF) || \
                 (CurrentSense2_DEFAULT_RANGE == CurrentSense2__VSSA_TO_VDDA) || \
                 (CurrentSense2_DEFAULT_RANGE == CurrentSense2__VSSA_TO_VDAC)) )
                diff_zero = 0u;
            #endif /* End CurrentSense2_DEFAULT_RANGE */
            CYASSERT(0u != 0u);
            break;
    }
    CurrentSense2_countsPerVolt = 0; /* Clear obsolete variable */
    /* Calculate gain in counts per 10 volts with rounding */
    CurrentSense2_countsPer10Volt = (((counts * CurrentSense2_10MV_COUNTS) +
                        CurrentSense2_DEFAULT_REF_VOLTAGE_MV) / (CurrentSense2_DEFAULT_REF_VOLTAGE_MV * 2));

    #if( (CurrentSense2_DEFAULT_RANGE == CurrentSense2__VSS_TO_VREF) || \
         (CurrentSense2_DEFAULT_RANGE == CurrentSense2__VSSA_TO_VDDA) || \
         (CurrentSense2_DEFAULT_RANGE == CurrentSense2__VSSA_TO_VDAC) )
        CurrentSense2_shift = 0;
    #else
        CurrentSense2_shift = diff_zero;
    #endif /* End CurrentSense2_DEFAULT_RANGE */
}


/*******************************************************************************
* Function Name: CurrentSense2_SetGain
********************************************************************************
*
* Summary:
*  Sets the ADC gain in counts per volt for the voltage conversion functions
*  that follow. This value is set by default by the reference and input range
*  settings. It should only be used to further calibrate the ADC with a known
*  input or if the ADC is using an external reference.
*
* Parameters:
*  int16 adcGain counts per volt
*
* Return:
*  None.
*
* Global Variables:
*  CurrentSense2_countsPer10Volt variable modified. This variable is used
*  for gain calibration purpose.
*
*******************************************************************************/
void CurrentSense2_SetGain(int16 adcGain)
{
    CurrentSense2_countsPer10Volt = (int32)adcGain * 10;
}


/*******************************************************************************
* Function Name: CurrentSense2_SetScaledGain
********************************************************************************
*
* Summary:
*  Sets the ADC gain in counts per 10 volt for the voltage conversion functions
*  that follow. This value is set by default by the reference and input range
*  settings. It should only be used to further calibrate the ADC with a known
*  input or if the ADC is using an external reference.
*
* Parameters:
*  int32 adcGain  counts per 10 volt
*
* Return:
*  None.
*
* Global Variables:
*  CurrentSense2_countsPer10Volt variable modified. This variable is used
*  for gain calibration purpose.
*
*******************************************************************************/
void CurrentSense2_SetScaledGain(int32 adcGain)
{
    CurrentSense2_countsPer10Volt = adcGain;
}


/*******************************************************************************
* Function Name: CurrentSense2_CountsTo_mVolts
********************************************************************************
*
* Summary:
*  Converts the ADC output to millivolts as a 16-bit integer.
*
* Parameters:
*  int16 adcCounts:  Result from the ADC conversion
*
* Return:
*  int16 Result in mVolts
*
* Global Variables:
*  CurrentSense2_offset variable used.
*  CurrentSense2_countsPer10Volt variable used.
*
*******************************************************************************/
int16 CurrentSense2_CountsTo_mVolts(int16 adcCounts)
{
    int16 mVolts;
    int32 countsPer10Volt;

    if(CurrentSense2_countsPerVolt != 0)
    {   /* Support obsolete method */
        countsPer10Volt = (int32)CurrentSense2_countsPerVolt * 10;
    }
    else
    {
        countsPer10Volt = CurrentSense2_countsPer10Volt;
    }

    /* Subtract ADC offset */
    adcCounts -= CurrentSense2_offset;
    /* Convert to millivolts with rounding */
    mVolts = (int16)( (( (int32)adcCounts * CurrentSense2_10MV_COUNTS ) + ( (adcCounts > 0) ?
                       (countsPer10Volt / 2) : (-(countsPer10Volt / 2)) )) / countsPer10Volt);

    return( mVolts );
}


/*******************************************************************************
* Function Name: CurrentSense2_CountsTo_uVolts
********************************************************************************
*
* Summary:
*  Converts the ADC output to microvolts as a 32-bit integer.
*
* Parameters:
*  int16 adcCounts: Result from the ADC conversion
*
* Return:
*  int32 Result in micro Volts
*
* Global Variables:
*  CurrentSense2_offset variable used.
*  CurrentSense2_countsPer10Volt used to convert ADC counts to uVolts.
*
*******************************************************************************/
int32 CurrentSense2_CountsTo_uVolts(int16 adcCounts)
{

    int64 uVolts;
    int32 countsPer10Volt;

    if(CurrentSense2_countsPerVolt != 0)
    {   /* Support obsolete method */
        countsPer10Volt = (int32)CurrentSense2_countsPerVolt * 10;
    }
    else
    {
        countsPer10Volt = CurrentSense2_countsPer10Volt;
    }

    /* Subtract ADC offset */
    adcCounts -= CurrentSense2_offset;
    /* To convert adcCounts to microVolts it is required to be multiplied
    *  on 10 million and later divide on gain in counts per 10V.
    */
    uVolts = (( (int64)adcCounts * CurrentSense2_10UV_COUNTS ) / countsPer10Volt);

    return((int32) uVolts );
}


/*******************************************************************************
* Function Name: CurrentSense2_CountsTo_Volts
********************************************************************************
*
* Summary:
*  Converts the ADC output to volts as a floating-point number.
*
* Parameters:
*  int16 adcCounts: Result from the ADC conversion
*
* Return:
*  float Result in Volts
*
* Global Variables:
*  CurrentSense2_offset variable used.
*  CurrentSense2_countsPer10Volt used to convert ADC counts to Volts.
*
*******************************************************************************/
float32 CurrentSense2_CountsTo_Volts(int16 adcCounts)
{
    float32 volts;
    int32 countsPer10Volt;

    if(CurrentSense2_countsPerVolt != 0)
    {   /* Support obsolete method */
        countsPer10Volt = (int32)CurrentSense2_countsPerVolt * 10;
    }
    else
    {
        countsPer10Volt = CurrentSense2_countsPer10Volt;
    }

    /* Subtract ADC offset */
    adcCounts -= CurrentSense2_offset;

    volts = ((float32)adcCounts * CurrentSense2_10V_COUNTS) / (float32)countsPer10Volt;

    return( volts );
}


/* [] END OF FILE */

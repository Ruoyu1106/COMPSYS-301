/*******************************************************************************
* File Name: PROBE.c  
* Version 1.90
*
* Description:
*  This file provides the source code to the API for the 8-bit Voltage DAC 
*  (VDAC8) User Module.
*
* Note:
*  Any unusual or non-standard behavior should be noted here. Other-
*  wise, this section should remain blank.
*
********************************************************************************
* Copyright 2008-2012, Cypress Semiconductor Corporation.  All rights reserved.
* You may use this file only in accordance with the license, terms, conditions, 
* disclaimers, and limitations in the end user license agreement accompanying 
* the software package with which this file was provided.
*******************************************************************************/

#include "cytypes.h"
#include "PROBE.h"

#if (CY_PSOC5A)
#include <CyLib.h>
#endif /* CY_PSOC5A */

uint8 PROBE_initVar = 0u;

#if (CY_PSOC5A)
    static uint8 PROBE_restoreVal = 0u;
#endif /* CY_PSOC5A */

#if (CY_PSOC5A)
    static PROBE_backupStruct PROBE_backup;
#endif /* CY_PSOC5A */


/*******************************************************************************
* Function Name: PROBE_Init
********************************************************************************
* Summary:
*  Initialize to the schematic state.
* 
* Parameters:
*  void:
*
* Return:
*  void
*
* Theory:
*
* Side Effects:
*
*******************************************************************************/
void PROBE_Init(void) 
{
    PROBE_CR0 = (PROBE_MODE_V );

    /* Set default data source */
    #if(PROBE_DEFAULT_DATA_SRC != 0 )
        PROBE_CR1 = (PROBE_DEFAULT_CNTL | PROBE_DACBUS_ENABLE) ;
    #else
        PROBE_CR1 = (PROBE_DEFAULT_CNTL | PROBE_DACBUS_DISABLE) ;
    #endif /* (PROBE_DEFAULT_DATA_SRC != 0 ) */

    /* Set default strobe mode */
    #if(PROBE_DEFAULT_STRB != 0)
        PROBE_Strobe |= PROBE_STRB_EN ;
    #endif/* (PROBE_DEFAULT_STRB != 0) */

    /* Set default range */
    PROBE_SetRange(PROBE_DEFAULT_RANGE); 

    /* Set default speed */
    PROBE_SetSpeed(PROBE_DEFAULT_SPEED);
}


/*******************************************************************************
* Function Name: PROBE_Enable
********************************************************************************
* Summary:
*  Enable the VDAC8
* 
* Parameters:
*  void
*
* Return:
*  void
*
* Theory:
*
* Side Effects:
*
*******************************************************************************/
void PROBE_Enable(void) 
{
    PROBE_PWRMGR |= PROBE_ACT_PWR_EN;
    PROBE_STBY_PWRMGR |= PROBE_STBY_PWR_EN;

    /*This is to restore the value of register CR0 ,
    which is modified  in Stop API , this prevents misbehaviour of VDAC */
    #if (CY_PSOC5A)
        if(PROBE_restoreVal == 1u) 
        {
             PROBE_CR0 = PROBE_backup.data_value;
             PROBE_restoreVal = 0u;
        }
    #endif /* CY_PSOC5A */
}


/*******************************************************************************
* Function Name: PROBE_Start
********************************************************************************
*
* Summary:
*  The start function initializes the voltage DAC with the default values, 
*  and sets the power to the given level.  A power level of 0, is the same as
*  executing the stop function.
*
* Parameters:
*  Power: Sets power level between off (0) and (3) high power
*
* Return:
*  void 
*
* Global variables:
*  PROBE_initVar: Is modified when this function is called for the 
*  first time. Is used to ensure that initialization happens only once.
*
*******************************************************************************/
void PROBE_Start(void)  
{
    /* Hardware initiazation only needs to occure the first time */
    if(PROBE_initVar == 0u)
    { 
        PROBE_Init();
        PROBE_initVar = 1u;
    }

    /* Enable power to DAC */
    PROBE_Enable();

    /* Set default value */
    PROBE_SetValue(PROBE_DEFAULT_DATA); 
}


/*******************************************************************************
* Function Name: PROBE_Stop
********************************************************************************
*
* Summary:
*  Powers down DAC to lowest power state.
*
* Parameters:
*  void
*
* Return:
*  void
*
* Theory:
*
* Side Effects:
*
*******************************************************************************/
void PROBE_Stop(void) 
{
    /* Disble power to DAC */
    PROBE_PWRMGR &= (uint8)(~PROBE_ACT_PWR_EN);
    PROBE_STBY_PWRMGR &= (uint8)(~PROBE_STBY_PWR_EN);

    /* This is a work around for PSoC5A  ,
    this sets VDAC to current mode with output off */
    #if (CY_PSOC5A)
        PROBE_backup.data_value = PROBE_CR0;
        PROBE_CR0 = PROBE_CUR_MODE_OUT_OFF;
        PROBE_restoreVal = 1u;
    #endif /* CY_PSOC5A */
}


/*******************************************************************************
* Function Name: PROBE_SetSpeed
********************************************************************************
*
* Summary:
*  Set DAC speed
*
* Parameters:
*  power: Sets speed value
*
* Return:
*  void
*
* Theory:
*
* Side Effects:
*
*******************************************************************************/
void PROBE_SetSpeed(uint8 speed) 
{
    /* Clear power mask then write in new value */
    PROBE_CR0 &= (uint8)(~PROBE_HS_MASK);
    PROBE_CR0 |=  (speed & PROBE_HS_MASK);
}


/*******************************************************************************
* Function Name: PROBE_SetRange
********************************************************************************
*
* Summary:
*  Set one of three current ranges.
*
* Parameters:
*  Range: Sets one of Three valid ranges.
*
* Return:
*  void 
*
* Theory:
*
* Side Effects:
*
*******************************************************************************/
void PROBE_SetRange(uint8 range) 
{
    PROBE_CR0 &= (uint8)(~PROBE_RANGE_MASK);      /* Clear existing mode */
    PROBE_CR0 |= (range & PROBE_RANGE_MASK);      /*  Set Range  */
    PROBE_DacTrim();
}


/*******************************************************************************
* Function Name: PROBE_SetValue
********************************************************************************
*
* Summary:
*  Set 8-bit DAC value
*
* Parameters:  
*  value:  Sets DAC value between 0 and 255.
*
* Return: 
*  void 
*
* Theory: 
*
* Side Effects:
*
*******************************************************************************/
void PROBE_SetValue(uint8 value) 
{
    #if (CY_PSOC5A)
        uint8 PROBE_intrStatus = CyEnterCriticalSection();
    #endif /* CY_PSOC5A */

    PROBE_Data = value;                /*  Set Value  */

    /* PSOC5A requires a double write */
    /* Exit Critical Section */
    #if (CY_PSOC5A)
        PROBE_Data = value;
        CyExitCriticalSection(PROBE_intrStatus);
    #endif /* CY_PSOC5A */
}


/*******************************************************************************
* Function Name: PROBE_DacTrim
********************************************************************************
*
* Summary:
*  Set the trim value for the given range.
*
* Parameters:
*  range:  1V or 4V range.  See constants.
*
* Return:
*  void
*
* Theory: 
*
* Side Effects:
*
*******************************************************************************/
void PROBE_DacTrim(void) 
{
    uint8 mode;

    mode = (uint8)((PROBE_CR0 & PROBE_RANGE_MASK) >> 2) + PROBE_TRIM_M7_1V_RNG_OFFSET;
    PROBE_TR = CY_GET_XTND_REG8((uint8 *)(PROBE_DAC_TRIM_BASE + mode));
}


/* [] END OF FILE */

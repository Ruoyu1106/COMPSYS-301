/*******************************************************************************
* File Name: VGND2.c  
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
#include "VGND2.h"

#if (CY_PSOC5A)
#include <CyLib.h>
#endif /* CY_PSOC5A */

uint8 VGND2_initVar = 0u;

#if (CY_PSOC5A)
    static uint8 VGND2_restoreVal = 0u;
#endif /* CY_PSOC5A */

#if (CY_PSOC5A)
    static VGND2_backupStruct VGND2_backup;
#endif /* CY_PSOC5A */


/*******************************************************************************
* Function Name: VGND2_Init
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
void VGND2_Init(void) 
{
    VGND2_CR0 = (VGND2_MODE_V );

    /* Set default data source */
    #if(VGND2_DEFAULT_DATA_SRC != 0 )
        VGND2_CR1 = (VGND2_DEFAULT_CNTL | VGND2_DACBUS_ENABLE) ;
    #else
        VGND2_CR1 = (VGND2_DEFAULT_CNTL | VGND2_DACBUS_DISABLE) ;
    #endif /* (VGND2_DEFAULT_DATA_SRC != 0 ) */

    /* Set default strobe mode */
    #if(VGND2_DEFAULT_STRB != 0)
        VGND2_Strobe |= VGND2_STRB_EN ;
    #endif/* (VGND2_DEFAULT_STRB != 0) */

    /* Set default range */
    VGND2_SetRange(VGND2_DEFAULT_RANGE); 

    /* Set default speed */
    VGND2_SetSpeed(VGND2_DEFAULT_SPEED);
}


/*******************************************************************************
* Function Name: VGND2_Enable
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
void VGND2_Enable(void) 
{
    VGND2_PWRMGR |= VGND2_ACT_PWR_EN;
    VGND2_STBY_PWRMGR |= VGND2_STBY_PWR_EN;

    /*This is to restore the value of register CR0 ,
    which is modified  in Stop API , this prevents misbehaviour of VDAC */
    #if (CY_PSOC5A)
        if(VGND2_restoreVal == 1u) 
        {
             VGND2_CR0 = VGND2_backup.data_value;
             VGND2_restoreVal = 0u;
        }
    #endif /* CY_PSOC5A */
}


/*******************************************************************************
* Function Name: VGND2_Start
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
*  VGND2_initVar: Is modified when this function is called for the 
*  first time. Is used to ensure that initialization happens only once.
*
*******************************************************************************/
void VGND2_Start(void)  
{
    /* Hardware initiazation only needs to occure the first time */
    if(VGND2_initVar == 0u)
    { 
        VGND2_Init();
        VGND2_initVar = 1u;
    }

    /* Enable power to DAC */
    VGND2_Enable();

    /* Set default value */
    VGND2_SetValue(VGND2_DEFAULT_DATA); 
}


/*******************************************************************************
* Function Name: VGND2_Stop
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
void VGND2_Stop(void) 
{
    /* Disble power to DAC */
    VGND2_PWRMGR &= (uint8)(~VGND2_ACT_PWR_EN);
    VGND2_STBY_PWRMGR &= (uint8)(~VGND2_STBY_PWR_EN);

    /* This is a work around for PSoC5A  ,
    this sets VDAC to current mode with output off */
    #if (CY_PSOC5A)
        VGND2_backup.data_value = VGND2_CR0;
        VGND2_CR0 = VGND2_CUR_MODE_OUT_OFF;
        VGND2_restoreVal = 1u;
    #endif /* CY_PSOC5A */
}


/*******************************************************************************
* Function Name: VGND2_SetSpeed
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
void VGND2_SetSpeed(uint8 speed) 
{
    /* Clear power mask then write in new value */
    VGND2_CR0 &= (uint8)(~VGND2_HS_MASK);
    VGND2_CR0 |=  (speed & VGND2_HS_MASK);
}


/*******************************************************************************
* Function Name: VGND2_SetRange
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
void VGND2_SetRange(uint8 range) 
{
    VGND2_CR0 &= (uint8)(~VGND2_RANGE_MASK);      /* Clear existing mode */
    VGND2_CR0 |= (range & VGND2_RANGE_MASK);      /*  Set Range  */
    VGND2_DacTrim();
}


/*******************************************************************************
* Function Name: VGND2_SetValue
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
void VGND2_SetValue(uint8 value) 
{
    #if (CY_PSOC5A)
        uint8 VGND2_intrStatus = CyEnterCriticalSection();
    #endif /* CY_PSOC5A */

    VGND2_Data = value;                /*  Set Value  */

    /* PSOC5A requires a double write */
    /* Exit Critical Section */
    #if (CY_PSOC5A)
        VGND2_Data = value;
        CyExitCriticalSection(VGND2_intrStatus);
    #endif /* CY_PSOC5A */
}


/*******************************************************************************
* Function Name: VGND2_DacTrim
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
void VGND2_DacTrim(void) 
{
    uint8 mode;

    mode = (uint8)((VGND2_CR0 & VGND2_RANGE_MASK) >> 2) + VGND2_TRIM_M7_1V_RNG_OFFSET;
    VGND2_TR = CY_GET_XTND_REG8((uint8 *)(VGND2_DAC_TRIM_BASE + mode));
}


/* [] END OF FILE */

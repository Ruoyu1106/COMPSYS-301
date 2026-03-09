/*******************************************************************************
* File Name: VGND.c  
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
#include "VGND.h"

#if (CY_PSOC5A)
#include <CyLib.h>
#endif /* CY_PSOC5A */

uint8 VGND_initVar = 0u;

#if (CY_PSOC5A)
    static uint8 VGND_restoreVal = 0u;
#endif /* CY_PSOC5A */

#if (CY_PSOC5A)
    static VGND_backupStruct VGND_backup;
#endif /* CY_PSOC5A */


/*******************************************************************************
* Function Name: VGND_Init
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
void VGND_Init(void) 
{
    VGND_CR0 = (VGND_MODE_V );

    /* Set default data source */
    #if(VGND_DEFAULT_DATA_SRC != 0 )
        VGND_CR1 = (VGND_DEFAULT_CNTL | VGND_DACBUS_ENABLE) ;
    #else
        VGND_CR1 = (VGND_DEFAULT_CNTL | VGND_DACBUS_DISABLE) ;
    #endif /* (VGND_DEFAULT_DATA_SRC != 0 ) */

    /* Set default strobe mode */
    #if(VGND_DEFAULT_STRB != 0)
        VGND_Strobe |= VGND_STRB_EN ;
    #endif/* (VGND_DEFAULT_STRB != 0) */

    /* Set default range */
    VGND_SetRange(VGND_DEFAULT_RANGE); 

    /* Set default speed */
    VGND_SetSpeed(VGND_DEFAULT_SPEED);
}


/*******************************************************************************
* Function Name: VGND_Enable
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
void VGND_Enable(void) 
{
    VGND_PWRMGR |= VGND_ACT_PWR_EN;
    VGND_STBY_PWRMGR |= VGND_STBY_PWR_EN;

    /*This is to restore the value of register CR0 ,
    which is modified  in Stop API , this prevents misbehaviour of VDAC */
    #if (CY_PSOC5A)
        if(VGND_restoreVal == 1u) 
        {
             VGND_CR0 = VGND_backup.data_value;
             VGND_restoreVal = 0u;
        }
    #endif /* CY_PSOC5A */
}


/*******************************************************************************
* Function Name: VGND_Start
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
*  VGND_initVar: Is modified when this function is called for the 
*  first time. Is used to ensure that initialization happens only once.
*
*******************************************************************************/
void VGND_Start(void)  
{
    /* Hardware initiazation only needs to occure the first time */
    if(VGND_initVar == 0u)
    { 
        VGND_Init();
        VGND_initVar = 1u;
    }

    /* Enable power to DAC */
    VGND_Enable();

    /* Set default value */
    VGND_SetValue(VGND_DEFAULT_DATA); 
}


/*******************************************************************************
* Function Name: VGND_Stop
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
void VGND_Stop(void) 
{
    /* Disble power to DAC */
    VGND_PWRMGR &= (uint8)(~VGND_ACT_PWR_EN);
    VGND_STBY_PWRMGR &= (uint8)(~VGND_STBY_PWR_EN);

    /* This is a work around for PSoC5A  ,
    this sets VDAC to current mode with output off */
    #if (CY_PSOC5A)
        VGND_backup.data_value = VGND_CR0;
        VGND_CR0 = VGND_CUR_MODE_OUT_OFF;
        VGND_restoreVal = 1u;
    #endif /* CY_PSOC5A */
}


/*******************************************************************************
* Function Name: VGND_SetSpeed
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
void VGND_SetSpeed(uint8 speed) 
{
    /* Clear power mask then write in new value */
    VGND_CR0 &= (uint8)(~VGND_HS_MASK);
    VGND_CR0 |=  (speed & VGND_HS_MASK);
}


/*******************************************************************************
* Function Name: VGND_SetRange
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
void VGND_SetRange(uint8 range) 
{
    VGND_CR0 &= (uint8)(~VGND_RANGE_MASK);      /* Clear existing mode */
    VGND_CR0 |= (range & VGND_RANGE_MASK);      /*  Set Range  */
    VGND_DacTrim();
}


/*******************************************************************************
* Function Name: VGND_SetValue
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
void VGND_SetValue(uint8 value) 
{
    #if (CY_PSOC5A)
        uint8 VGND_intrStatus = CyEnterCriticalSection();
    #endif /* CY_PSOC5A */

    VGND_Data = value;                /*  Set Value  */

    /* PSOC5A requires a double write */
    /* Exit Critical Section */
    #if (CY_PSOC5A)
        VGND_Data = value;
        CyExitCriticalSection(VGND_intrStatus);
    #endif /* CY_PSOC5A */
}


/*******************************************************************************
* Function Name: VGND_DacTrim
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
void VGND_DacTrim(void) 
{
    uint8 mode;

    mode = (uint8)((VGND_CR0 & VGND_RANGE_MASK) >> 2) + VGND_TRIM_M7_1V_RNG_OFFSET;
    VGND_TR = CY_GET_XTND_REG8((uint8 *)(VGND_DAC_TRIM_BASE + mode));
}


/* [] END OF FILE */

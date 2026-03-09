/*******************************************************************************
* File Name: VGND1.c  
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
#include "VGND1.h"

#if (CY_PSOC5A)
#include <CyLib.h>
#endif /* CY_PSOC5A */

uint8 VGND1_initVar = 0u;

#if (CY_PSOC5A)
    static uint8 VGND1_restoreVal = 0u;
#endif /* CY_PSOC5A */

#if (CY_PSOC5A)
    static VGND1_backupStruct VGND1_backup;
#endif /* CY_PSOC5A */


/*******************************************************************************
* Function Name: VGND1_Init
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
void VGND1_Init(void) 
{
    VGND1_CR0 = (VGND1_MODE_V );

    /* Set default data source */
    #if(VGND1_DEFAULT_DATA_SRC != 0 )
        VGND1_CR1 = (VGND1_DEFAULT_CNTL | VGND1_DACBUS_ENABLE) ;
    #else
        VGND1_CR1 = (VGND1_DEFAULT_CNTL | VGND1_DACBUS_DISABLE) ;
    #endif /* (VGND1_DEFAULT_DATA_SRC != 0 ) */

    /* Set default strobe mode */
    #if(VGND1_DEFAULT_STRB != 0)
        VGND1_Strobe |= VGND1_STRB_EN ;
    #endif/* (VGND1_DEFAULT_STRB != 0) */

    /* Set default range */
    VGND1_SetRange(VGND1_DEFAULT_RANGE); 

    /* Set default speed */
    VGND1_SetSpeed(VGND1_DEFAULT_SPEED);
}


/*******************************************************************************
* Function Name: VGND1_Enable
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
void VGND1_Enable(void) 
{
    VGND1_PWRMGR |= VGND1_ACT_PWR_EN;
    VGND1_STBY_PWRMGR |= VGND1_STBY_PWR_EN;

    /*This is to restore the value of register CR0 ,
    which is modified  in Stop API , this prevents misbehaviour of VDAC */
    #if (CY_PSOC5A)
        if(VGND1_restoreVal == 1u) 
        {
             VGND1_CR0 = VGND1_backup.data_value;
             VGND1_restoreVal = 0u;
        }
    #endif /* CY_PSOC5A */
}


/*******************************************************************************
* Function Name: VGND1_Start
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
*  VGND1_initVar: Is modified when this function is called for the 
*  first time. Is used to ensure that initialization happens only once.
*
*******************************************************************************/
void VGND1_Start(void)  
{
    /* Hardware initiazation only needs to occure the first time */
    if(VGND1_initVar == 0u)
    { 
        VGND1_Init();
        VGND1_initVar = 1u;
    }

    /* Enable power to DAC */
    VGND1_Enable();

    /* Set default value */
    VGND1_SetValue(VGND1_DEFAULT_DATA); 
}


/*******************************************************************************
* Function Name: VGND1_Stop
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
void VGND1_Stop(void) 
{
    /* Disble power to DAC */
    VGND1_PWRMGR &= (uint8)(~VGND1_ACT_PWR_EN);
    VGND1_STBY_PWRMGR &= (uint8)(~VGND1_STBY_PWR_EN);

    /* This is a work around for PSoC5A  ,
    this sets VDAC to current mode with output off */
    #if (CY_PSOC5A)
        VGND1_backup.data_value = VGND1_CR0;
        VGND1_CR0 = VGND1_CUR_MODE_OUT_OFF;
        VGND1_restoreVal = 1u;
    #endif /* CY_PSOC5A */
}


/*******************************************************************************
* Function Name: VGND1_SetSpeed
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
void VGND1_SetSpeed(uint8 speed) 
{
    /* Clear power mask then write in new value */
    VGND1_CR0 &= (uint8)(~VGND1_HS_MASK);
    VGND1_CR0 |=  (speed & VGND1_HS_MASK);
}


/*******************************************************************************
* Function Name: VGND1_SetRange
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
void VGND1_SetRange(uint8 range) 
{
    VGND1_CR0 &= (uint8)(~VGND1_RANGE_MASK);      /* Clear existing mode */
    VGND1_CR0 |= (range & VGND1_RANGE_MASK);      /*  Set Range  */
    VGND1_DacTrim();
}


/*******************************************************************************
* Function Name: VGND1_SetValue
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
void VGND1_SetValue(uint8 value) 
{
    #if (CY_PSOC5A)
        uint8 VGND1_intrStatus = CyEnterCriticalSection();
    #endif /* CY_PSOC5A */

    VGND1_Data = value;                /*  Set Value  */

    /* PSOC5A requires a double write */
    /* Exit Critical Section */
    #if (CY_PSOC5A)
        VGND1_Data = value;
        CyExitCriticalSection(VGND1_intrStatus);
    #endif /* CY_PSOC5A */
}


/*******************************************************************************
* Function Name: VGND1_DacTrim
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
void VGND1_DacTrim(void) 
{
    uint8 mode;

    mode = (uint8)((VGND1_CR0 & VGND1_RANGE_MASK) >> 2) + VGND1_TRIM_M7_1V_RNG_OFFSET;
    VGND1_TR = CY_GET_XTND_REG8((uint8 *)(VGND1_DAC_TRIM_BASE + mode));
}


/* [] END OF FILE */

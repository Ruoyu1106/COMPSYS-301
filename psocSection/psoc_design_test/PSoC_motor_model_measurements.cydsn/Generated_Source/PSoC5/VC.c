/*******************************************************************************
* File Name: VC.c  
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
#include "VC.h"

#if (CY_PSOC5A)
#include <CyLib.h>
#endif /* CY_PSOC5A */

uint8 VC_initVar = 0u;

#if (CY_PSOC5A)
    static uint8 VC_restoreVal = 0u;
#endif /* CY_PSOC5A */

#if (CY_PSOC5A)
    static VC_backupStruct VC_backup;
#endif /* CY_PSOC5A */


/*******************************************************************************
* Function Name: VC_Init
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
void VC_Init(void) 
{
    VC_CR0 = (VC_MODE_V );

    /* Set default data source */
    #if(VC_DEFAULT_DATA_SRC != 0 )
        VC_CR1 = (VC_DEFAULT_CNTL | VC_DACBUS_ENABLE) ;
    #else
        VC_CR1 = (VC_DEFAULT_CNTL | VC_DACBUS_DISABLE) ;
    #endif /* (VC_DEFAULT_DATA_SRC != 0 ) */

    /* Set default strobe mode */
    #if(VC_DEFAULT_STRB != 0)
        VC_Strobe |= VC_STRB_EN ;
    #endif/* (VC_DEFAULT_STRB != 0) */

    /* Set default range */
    VC_SetRange(VC_DEFAULT_RANGE); 

    /* Set default speed */
    VC_SetSpeed(VC_DEFAULT_SPEED);
}


/*******************************************************************************
* Function Name: VC_Enable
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
void VC_Enable(void) 
{
    VC_PWRMGR |= VC_ACT_PWR_EN;
    VC_STBY_PWRMGR |= VC_STBY_PWR_EN;

    /*This is to restore the value of register CR0 ,
    which is modified  in Stop API , this prevents misbehaviour of VDAC */
    #if (CY_PSOC5A)
        if(VC_restoreVal == 1u) 
        {
             VC_CR0 = VC_backup.data_value;
             VC_restoreVal = 0u;
        }
    #endif /* CY_PSOC5A */
}


/*******************************************************************************
* Function Name: VC_Start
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
*  VC_initVar: Is modified when this function is called for the 
*  first time. Is used to ensure that initialization happens only once.
*
*******************************************************************************/
void VC_Start(void)  
{
    /* Hardware initiazation only needs to occure the first time */
    if(VC_initVar == 0u)
    { 
        VC_Init();
        VC_initVar = 1u;
    }

    /* Enable power to DAC */
    VC_Enable();

    /* Set default value */
    VC_SetValue(VC_DEFAULT_DATA); 
}


/*******************************************************************************
* Function Name: VC_Stop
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
void VC_Stop(void) 
{
    /* Disble power to DAC */
    VC_PWRMGR &= (uint8)(~VC_ACT_PWR_EN);
    VC_STBY_PWRMGR &= (uint8)(~VC_STBY_PWR_EN);

    /* This is a work around for PSoC5A  ,
    this sets VDAC to current mode with output off */
    #if (CY_PSOC5A)
        VC_backup.data_value = VC_CR0;
        VC_CR0 = VC_CUR_MODE_OUT_OFF;
        VC_restoreVal = 1u;
    #endif /* CY_PSOC5A */
}


/*******************************************************************************
* Function Name: VC_SetSpeed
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
void VC_SetSpeed(uint8 speed) 
{
    /* Clear power mask then write in new value */
    VC_CR0 &= (uint8)(~VC_HS_MASK);
    VC_CR0 |=  (speed & VC_HS_MASK);
}


/*******************************************************************************
* Function Name: VC_SetRange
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
void VC_SetRange(uint8 range) 
{
    VC_CR0 &= (uint8)(~VC_RANGE_MASK);      /* Clear existing mode */
    VC_CR0 |= (range & VC_RANGE_MASK);      /*  Set Range  */
    VC_DacTrim();
}


/*******************************************************************************
* Function Name: VC_SetValue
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
void VC_SetValue(uint8 value) 
{
    #if (CY_PSOC5A)
        uint8 VC_intrStatus = CyEnterCriticalSection();
    #endif /* CY_PSOC5A */

    VC_Data = value;                /*  Set Value  */

    /* PSOC5A requires a double write */
    /* Exit Critical Section */
    #if (CY_PSOC5A)
        VC_Data = value;
        CyExitCriticalSection(VC_intrStatus);
    #endif /* CY_PSOC5A */
}


/*******************************************************************************
* Function Name: VC_DacTrim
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
void VC_DacTrim(void) 
{
    uint8 mode;

    mode = (uint8)((VC_CR0 & VC_RANGE_MASK) >> 2) + VC_TRIM_M7_1V_RNG_OFFSET;
    VC_TR = CY_GET_XTND_REG8((uint8 *)(VC_DAC_TRIM_BASE + mode));
}


/* [] END OF FILE */

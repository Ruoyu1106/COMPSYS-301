/*******************************************************************************
* File Name: VB.c  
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
#include "VB.h"

#if (CY_PSOC5A)
#include <CyLib.h>
#endif /* CY_PSOC5A */

uint8 VB_initVar = 0u;

#if (CY_PSOC5A)
    static uint8 VB_restoreVal = 0u;
#endif /* CY_PSOC5A */

#if (CY_PSOC5A)
    static VB_backupStruct VB_backup;
#endif /* CY_PSOC5A */


/*******************************************************************************
* Function Name: VB_Init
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
void VB_Init(void) 
{
    VB_CR0 = (VB_MODE_V );

    /* Set default data source */
    #if(VB_DEFAULT_DATA_SRC != 0 )
        VB_CR1 = (VB_DEFAULT_CNTL | VB_DACBUS_ENABLE) ;
    #else
        VB_CR1 = (VB_DEFAULT_CNTL | VB_DACBUS_DISABLE) ;
    #endif /* (VB_DEFAULT_DATA_SRC != 0 ) */

    /* Set default strobe mode */
    #if(VB_DEFAULT_STRB != 0)
        VB_Strobe |= VB_STRB_EN ;
    #endif/* (VB_DEFAULT_STRB != 0) */

    /* Set default range */
    VB_SetRange(VB_DEFAULT_RANGE); 

    /* Set default speed */
    VB_SetSpeed(VB_DEFAULT_SPEED);
}


/*******************************************************************************
* Function Name: VB_Enable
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
void VB_Enable(void) 
{
    VB_PWRMGR |= VB_ACT_PWR_EN;
    VB_STBY_PWRMGR |= VB_STBY_PWR_EN;

    /*This is to restore the value of register CR0 ,
    which is modified  in Stop API , this prevents misbehaviour of VDAC */
    #if (CY_PSOC5A)
        if(VB_restoreVal == 1u) 
        {
             VB_CR0 = VB_backup.data_value;
             VB_restoreVal = 0u;
        }
    #endif /* CY_PSOC5A */
}


/*******************************************************************************
* Function Name: VB_Start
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
*  VB_initVar: Is modified when this function is called for the 
*  first time. Is used to ensure that initialization happens only once.
*
*******************************************************************************/
void VB_Start(void)  
{
    /* Hardware initiazation only needs to occure the first time */
    if(VB_initVar == 0u)
    { 
        VB_Init();
        VB_initVar = 1u;
    }

    /* Enable power to DAC */
    VB_Enable();

    /* Set default value */
    VB_SetValue(VB_DEFAULT_DATA); 
}


/*******************************************************************************
* Function Name: VB_Stop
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
void VB_Stop(void) 
{
    /* Disble power to DAC */
    VB_PWRMGR &= (uint8)(~VB_ACT_PWR_EN);
    VB_STBY_PWRMGR &= (uint8)(~VB_STBY_PWR_EN);

    /* This is a work around for PSoC5A  ,
    this sets VDAC to current mode with output off */
    #if (CY_PSOC5A)
        VB_backup.data_value = VB_CR0;
        VB_CR0 = VB_CUR_MODE_OUT_OFF;
        VB_restoreVal = 1u;
    #endif /* CY_PSOC5A */
}


/*******************************************************************************
* Function Name: VB_SetSpeed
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
void VB_SetSpeed(uint8 speed) 
{
    /* Clear power mask then write in new value */
    VB_CR0 &= (uint8)(~VB_HS_MASK);
    VB_CR0 |=  (speed & VB_HS_MASK);
}


/*******************************************************************************
* Function Name: VB_SetRange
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
void VB_SetRange(uint8 range) 
{
    VB_CR0 &= (uint8)(~VB_RANGE_MASK);      /* Clear existing mode */
    VB_CR0 |= (range & VB_RANGE_MASK);      /*  Set Range  */
    VB_DacTrim();
}


/*******************************************************************************
* Function Name: VB_SetValue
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
void VB_SetValue(uint8 value) 
{
    #if (CY_PSOC5A)
        uint8 VB_intrStatus = CyEnterCriticalSection();
    #endif /* CY_PSOC5A */

    VB_Data = value;                /*  Set Value  */

    /* PSOC5A requires a double write */
    /* Exit Critical Section */
    #if (CY_PSOC5A)
        VB_Data = value;
        CyExitCriticalSection(VB_intrStatus);
    #endif /* CY_PSOC5A */
}


/*******************************************************************************
* Function Name: VB_DacTrim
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
void VB_DacTrim(void) 
{
    uint8 mode;

    mode = (uint8)((VB_CR0 & VB_RANGE_MASK) >> 2) + VB_TRIM_M7_1V_RNG_OFFSET;
    VB_TR = CY_GET_XTND_REG8((uint8 *)(VB_DAC_TRIM_BASE + mode));
}


/* [] END OF FILE */

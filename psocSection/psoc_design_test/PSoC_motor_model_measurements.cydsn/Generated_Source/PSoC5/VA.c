/*******************************************************************************
* File Name: VA.c  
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
#include "VA.h"

#if (CY_PSOC5A)
#include <CyLib.h>
#endif /* CY_PSOC5A */

uint8 VA_initVar = 0u;

#if (CY_PSOC5A)
    static uint8 VA_restoreVal = 0u;
#endif /* CY_PSOC5A */

#if (CY_PSOC5A)
    static VA_backupStruct VA_backup;
#endif /* CY_PSOC5A */


/*******************************************************************************
* Function Name: VA_Init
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
void VA_Init(void) 
{
    VA_CR0 = (VA_MODE_V );

    /* Set default data source */
    #if(VA_DEFAULT_DATA_SRC != 0 )
        VA_CR1 = (VA_DEFAULT_CNTL | VA_DACBUS_ENABLE) ;
    #else
        VA_CR1 = (VA_DEFAULT_CNTL | VA_DACBUS_DISABLE) ;
    #endif /* (VA_DEFAULT_DATA_SRC != 0 ) */

    /* Set default strobe mode */
    #if(VA_DEFAULT_STRB != 0)
        VA_Strobe |= VA_STRB_EN ;
    #endif/* (VA_DEFAULT_STRB != 0) */

    /* Set default range */
    VA_SetRange(VA_DEFAULT_RANGE); 

    /* Set default speed */
    VA_SetSpeed(VA_DEFAULT_SPEED);
}


/*******************************************************************************
* Function Name: VA_Enable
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
void VA_Enable(void) 
{
    VA_PWRMGR |= VA_ACT_PWR_EN;
    VA_STBY_PWRMGR |= VA_STBY_PWR_EN;

    /*This is to restore the value of register CR0 ,
    which is modified  in Stop API , this prevents misbehaviour of VDAC */
    #if (CY_PSOC5A)
        if(VA_restoreVal == 1u) 
        {
             VA_CR0 = VA_backup.data_value;
             VA_restoreVal = 0u;
        }
    #endif /* CY_PSOC5A */
}


/*******************************************************************************
* Function Name: VA_Start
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
*  VA_initVar: Is modified when this function is called for the 
*  first time. Is used to ensure that initialization happens only once.
*
*******************************************************************************/
void VA_Start(void)  
{
    /* Hardware initiazation only needs to occure the first time */
    if(VA_initVar == 0u)
    { 
        VA_Init();
        VA_initVar = 1u;
    }

    /* Enable power to DAC */
    VA_Enable();

    /* Set default value */
    VA_SetValue(VA_DEFAULT_DATA); 
}


/*******************************************************************************
* Function Name: VA_Stop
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
void VA_Stop(void) 
{
    /* Disble power to DAC */
    VA_PWRMGR &= (uint8)(~VA_ACT_PWR_EN);
    VA_STBY_PWRMGR &= (uint8)(~VA_STBY_PWR_EN);

    /* This is a work around for PSoC5A  ,
    this sets VDAC to current mode with output off */
    #if (CY_PSOC5A)
        VA_backup.data_value = VA_CR0;
        VA_CR0 = VA_CUR_MODE_OUT_OFF;
        VA_restoreVal = 1u;
    #endif /* CY_PSOC5A */
}


/*******************************************************************************
* Function Name: VA_SetSpeed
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
void VA_SetSpeed(uint8 speed) 
{
    /* Clear power mask then write in new value */
    VA_CR0 &= (uint8)(~VA_HS_MASK);
    VA_CR0 |=  (speed & VA_HS_MASK);
}


/*******************************************************************************
* Function Name: VA_SetRange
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
void VA_SetRange(uint8 range) 
{
    VA_CR0 &= (uint8)(~VA_RANGE_MASK);      /* Clear existing mode */
    VA_CR0 |= (range & VA_RANGE_MASK);      /*  Set Range  */
    VA_DacTrim();
}


/*******************************************************************************
* Function Name: VA_SetValue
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
void VA_SetValue(uint8 value) 
{
    #if (CY_PSOC5A)
        uint8 VA_intrStatus = CyEnterCriticalSection();
    #endif /* CY_PSOC5A */

    VA_Data = value;                /*  Set Value  */

    /* PSOC5A requires a double write */
    /* Exit Critical Section */
    #if (CY_PSOC5A)
        VA_Data = value;
        CyExitCriticalSection(VA_intrStatus);
    #endif /* CY_PSOC5A */
}


/*******************************************************************************
* Function Name: VA_DacTrim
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
void VA_DacTrim(void) 
{
    uint8 mode;

    mode = (uint8)((VA_CR0 & VA_RANGE_MASK) >> 2) + VA_TRIM_M7_1V_RNG_OFFSET;
    VA_TR = CY_GET_XTND_REG8((uint8 *)(VA_DAC_TRIM_BASE + mode));
}


/* [] END OF FILE */

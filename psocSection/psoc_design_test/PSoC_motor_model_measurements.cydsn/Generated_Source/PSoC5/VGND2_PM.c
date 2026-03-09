/*******************************************************************************
* File Name: VGND2_PM.c  
* Version 1.90
*
* Description:
*  This file provides the power management source code to API for the
*  VDAC8.  
*
* Note:
*  None
*
********************************************************************************
* Copyright 2008-2012, Cypress Semiconductor Corporation.  All rights reserved.
* You may use this file only in accordance with the license, terms, conditions, 
* disclaimers, and limitations in the end user license agreement accompanying 
* the software package with which this file was provided.
*******************************************************************************/

#include "VGND2.h"

static VGND2_backupStruct VGND2_backup;


/*******************************************************************************
* Function Name: VGND2_SaveConfig
********************************************************************************
* Summary:
*  Save the current user configuration
*
* Parameters:  
*  void  
*
* Return: 
*  void
*
*******************************************************************************/
void VGND2_SaveConfig(void) 
{
    if (!((VGND2_CR1 & VGND2_SRC_MASK) == VGND2_SRC_UDB))
    {
        VGND2_backup.data_value = VGND2_Data;
    }
}


/*******************************************************************************
* Function Name: VGND2_RestoreConfig
********************************************************************************
*
* Summary:
*  Restores the current user configuration.
*
* Parameters:  
*  void
*
* Return: 
*  void
*
*******************************************************************************/
void VGND2_RestoreConfig(void) 
{
    if (!((VGND2_CR1 & VGND2_SRC_MASK) == VGND2_SRC_UDB))
    {
        if((VGND2_Strobe & VGND2_STRB_MASK) == VGND2_STRB_EN)
        {
            VGND2_Strobe &= (uint8)(~VGND2_STRB_MASK);
            VGND2_Data = VGND2_backup.data_value;
            VGND2_Strobe |= VGND2_STRB_EN;
        }
        else
        {
            VGND2_Data = VGND2_backup.data_value;
        }
    }
}


/*******************************************************************************
* Function Name: VGND2_Sleep
********************************************************************************
* Summary:
*  Stop and Save the user configuration
*
* Parameters:  
*  void:  
*
* Return: 
*  void
*
* Global variables:
*  VGND2_backup.enableState:  Is modified depending on the enable 
*  state  of the block before entering sleep mode.
*
*******************************************************************************/
void VGND2_Sleep(void) 
{
    /* Save VDAC8's enable state */    
    if(VGND2_ACT_PWR_EN == (VGND2_PWRMGR & VGND2_ACT_PWR_EN))
    {
        /* VDAC8 is enabled */
        VGND2_backup.enableState = 1u;
    }
    else
    {
        /* VDAC8 is disabled */
        VGND2_backup.enableState = 0u;
    }
    
    VGND2_Stop();
    VGND2_SaveConfig();
}


/*******************************************************************************
* Function Name: VGND2_Wakeup
********************************************************************************
*
* Summary:
*  Restores and enables the user configuration
*  
* Parameters:  
*  void
*
* Return: 
*  void
*
* Global variables:
*  VGND2_backup.enableState:  Is used to restore the enable state of 
*  block on wakeup from sleep mode.
*
*******************************************************************************/
void VGND2_Wakeup(void) 
{
    VGND2_RestoreConfig();
    
    if(VGND2_backup.enableState == 1u)
    {
        /* Enable VDAC8's operation */
        VGND2_Enable();

        /* Restore the data register */
        VGND2_SetValue(VGND2_Data);
    } /* Do nothing if VDAC8 was disabled before */    
}


/* [] END OF FILE */

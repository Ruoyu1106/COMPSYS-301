/*******************************************************************************
* File Name: VGND_PM.c  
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

#include "VGND.h"

static VGND_backupStruct VGND_backup;


/*******************************************************************************
* Function Name: VGND_SaveConfig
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
void VGND_SaveConfig(void) 
{
    if (!((VGND_CR1 & VGND_SRC_MASK) == VGND_SRC_UDB))
    {
        VGND_backup.data_value = VGND_Data;
    }
}


/*******************************************************************************
* Function Name: VGND_RestoreConfig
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
void VGND_RestoreConfig(void) 
{
    if (!((VGND_CR1 & VGND_SRC_MASK) == VGND_SRC_UDB))
    {
        if((VGND_Strobe & VGND_STRB_MASK) == VGND_STRB_EN)
        {
            VGND_Strobe &= (uint8)(~VGND_STRB_MASK);
            VGND_Data = VGND_backup.data_value;
            VGND_Strobe |= VGND_STRB_EN;
        }
        else
        {
            VGND_Data = VGND_backup.data_value;
        }
    }
}


/*******************************************************************************
* Function Name: VGND_Sleep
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
*  VGND_backup.enableState:  Is modified depending on the enable 
*  state  of the block before entering sleep mode.
*
*******************************************************************************/
void VGND_Sleep(void) 
{
    /* Save VDAC8's enable state */    
    if(VGND_ACT_PWR_EN == (VGND_PWRMGR & VGND_ACT_PWR_EN))
    {
        /* VDAC8 is enabled */
        VGND_backup.enableState = 1u;
    }
    else
    {
        /* VDAC8 is disabled */
        VGND_backup.enableState = 0u;
    }
    
    VGND_Stop();
    VGND_SaveConfig();
}


/*******************************************************************************
* Function Name: VGND_Wakeup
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
*  VGND_backup.enableState:  Is used to restore the enable state of 
*  block on wakeup from sleep mode.
*
*******************************************************************************/
void VGND_Wakeup(void) 
{
    VGND_RestoreConfig();
    
    if(VGND_backup.enableState == 1u)
    {
        /* Enable VDAC8's operation */
        VGND_Enable();

        /* Restore the data register */
        VGND_SetValue(VGND_Data);
    } /* Do nothing if VDAC8 was disabled before */    
}


/* [] END OF FILE */

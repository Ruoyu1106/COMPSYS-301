/*******************************************************************************
* File Name: VB_PM.c  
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

#include "VB.h"

static VB_backupStruct VB_backup;


/*******************************************************************************
* Function Name: VB_SaveConfig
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
void VB_SaveConfig(void) 
{
    if (!((VB_CR1 & VB_SRC_MASK) == VB_SRC_UDB))
    {
        VB_backup.data_value = VB_Data;
    }
}


/*******************************************************************************
* Function Name: VB_RestoreConfig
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
void VB_RestoreConfig(void) 
{
    if (!((VB_CR1 & VB_SRC_MASK) == VB_SRC_UDB))
    {
        if((VB_Strobe & VB_STRB_MASK) == VB_STRB_EN)
        {
            VB_Strobe &= (uint8)(~VB_STRB_MASK);
            VB_Data = VB_backup.data_value;
            VB_Strobe |= VB_STRB_EN;
        }
        else
        {
            VB_Data = VB_backup.data_value;
        }
    }
}


/*******************************************************************************
* Function Name: VB_Sleep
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
*  VB_backup.enableState:  Is modified depending on the enable 
*  state  of the block before entering sleep mode.
*
*******************************************************************************/
void VB_Sleep(void) 
{
    /* Save VDAC8's enable state */    
    if(VB_ACT_PWR_EN == (VB_PWRMGR & VB_ACT_PWR_EN))
    {
        /* VDAC8 is enabled */
        VB_backup.enableState = 1u;
    }
    else
    {
        /* VDAC8 is disabled */
        VB_backup.enableState = 0u;
    }
    
    VB_Stop();
    VB_SaveConfig();
}


/*******************************************************************************
* Function Name: VB_Wakeup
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
*  VB_backup.enableState:  Is used to restore the enable state of 
*  block on wakeup from sleep mode.
*
*******************************************************************************/
void VB_Wakeup(void) 
{
    VB_RestoreConfig();
    
    if(VB_backup.enableState == 1u)
    {
        /* Enable VDAC8's operation */
        VB_Enable();

        /* Restore the data register */
        VB_SetValue(VB_Data);
    } /* Do nothing if VDAC8 was disabled before */    
}


/* [] END OF FILE */

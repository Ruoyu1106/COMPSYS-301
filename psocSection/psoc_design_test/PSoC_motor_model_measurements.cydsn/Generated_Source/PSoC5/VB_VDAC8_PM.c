/*******************************************************************************
* File Name: VB_VDAC8_PM.c  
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

#include "VB_VDAC8.h"

static VB_VDAC8_backupStruct VB_VDAC8_backup;


/*******************************************************************************
* Function Name: VB_VDAC8_SaveConfig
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
void VB_VDAC8_SaveConfig(void) 
{
    if (!((VB_VDAC8_CR1 & VB_VDAC8_SRC_MASK) == VB_VDAC8_SRC_UDB))
    {
        VB_VDAC8_backup.data_value = VB_VDAC8_Data;
    }
}


/*******************************************************************************
* Function Name: VB_VDAC8_RestoreConfig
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
void VB_VDAC8_RestoreConfig(void) 
{
    if (!((VB_VDAC8_CR1 & VB_VDAC8_SRC_MASK) == VB_VDAC8_SRC_UDB))
    {
        if((VB_VDAC8_Strobe & VB_VDAC8_STRB_MASK) == VB_VDAC8_STRB_EN)
        {
            VB_VDAC8_Strobe &= (uint8)(~VB_VDAC8_STRB_MASK);
            VB_VDAC8_Data = VB_VDAC8_backup.data_value;
            VB_VDAC8_Strobe |= VB_VDAC8_STRB_EN;
        }
        else
        {
            VB_VDAC8_Data = VB_VDAC8_backup.data_value;
        }
    }
}


/*******************************************************************************
* Function Name: VB_VDAC8_Sleep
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
*  VB_VDAC8_backup.enableState:  Is modified depending on the enable 
*  state  of the block before entering sleep mode.
*
*******************************************************************************/
void VB_VDAC8_Sleep(void) 
{
    /* Save VDAC8's enable state */    
    if(VB_VDAC8_ACT_PWR_EN == (VB_VDAC8_PWRMGR & VB_VDAC8_ACT_PWR_EN))
    {
        /* VDAC8 is enabled */
        VB_VDAC8_backup.enableState = 1u;
    }
    else
    {
        /* VDAC8 is disabled */
        VB_VDAC8_backup.enableState = 0u;
    }
    
    VB_VDAC8_Stop();
    VB_VDAC8_SaveConfig();
}


/*******************************************************************************
* Function Name: VB_VDAC8_Wakeup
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
*  VB_VDAC8_backup.enableState:  Is used to restore the enable state of 
*  block on wakeup from sleep mode.
*
*******************************************************************************/
void VB_VDAC8_Wakeup(void) 
{
    VB_VDAC8_RestoreConfig();
    
    if(VB_VDAC8_backup.enableState == 1u)
    {
        /* Enable VDAC8's operation */
        VB_VDAC8_Enable();

        /* Restore the data register */
        VB_VDAC8_SetValue(VB_VDAC8_Data);
    } /* Do nothing if VDAC8 was disabled before */    
}


/* [] END OF FILE */

/*******************************************************************************
* File Name: VC_PM.c  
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

#include "VC.h"

static VC_backupStruct VC_backup;


/*******************************************************************************
* Function Name: VC_SaveConfig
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
void VC_SaveConfig(void) 
{
    if (!((VC_CR1 & VC_SRC_MASK) == VC_SRC_UDB))
    {
        VC_backup.data_value = VC_Data;
    }
}


/*******************************************************************************
* Function Name: VC_RestoreConfig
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
void VC_RestoreConfig(void) 
{
    if (!((VC_CR1 & VC_SRC_MASK) == VC_SRC_UDB))
    {
        if((VC_Strobe & VC_STRB_MASK) == VC_STRB_EN)
        {
            VC_Strobe &= (uint8)(~VC_STRB_MASK);
            VC_Data = VC_backup.data_value;
            VC_Strobe |= VC_STRB_EN;
        }
        else
        {
            VC_Data = VC_backup.data_value;
        }
    }
}


/*******************************************************************************
* Function Name: VC_Sleep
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
*  VC_backup.enableState:  Is modified depending on the enable 
*  state  of the block before entering sleep mode.
*
*******************************************************************************/
void VC_Sleep(void) 
{
    /* Save VDAC8's enable state */    
    if(VC_ACT_PWR_EN == (VC_PWRMGR & VC_ACT_PWR_EN))
    {
        /* VDAC8 is enabled */
        VC_backup.enableState = 1u;
    }
    else
    {
        /* VDAC8 is disabled */
        VC_backup.enableState = 0u;
    }
    
    VC_Stop();
    VC_SaveConfig();
}


/*******************************************************************************
* Function Name: VC_Wakeup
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
*  VC_backup.enableState:  Is used to restore the enable state of 
*  block on wakeup from sleep mode.
*
*******************************************************************************/
void VC_Wakeup(void) 
{
    VC_RestoreConfig();
    
    if(VC_backup.enableState == 1u)
    {
        /* Enable VDAC8's operation */
        VC_Enable();

        /* Restore the data register */
        VC_SetValue(VC_Data);
    } /* Do nothing if VDAC8 was disabled before */    
}


/* [] END OF FILE */

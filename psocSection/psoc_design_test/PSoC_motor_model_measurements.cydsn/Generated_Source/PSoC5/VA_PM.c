/*******************************************************************************
* File Name: VA_PM.c  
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

#include "VA.h"

static VA_backupStruct VA_backup;


/*******************************************************************************
* Function Name: VA_SaveConfig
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
void VA_SaveConfig(void) 
{
    if (!((VA_CR1 & VA_SRC_MASK) == VA_SRC_UDB))
    {
        VA_backup.data_value = VA_Data;
    }
}


/*******************************************************************************
* Function Name: VA_RestoreConfig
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
void VA_RestoreConfig(void) 
{
    if (!((VA_CR1 & VA_SRC_MASK) == VA_SRC_UDB))
    {
        if((VA_Strobe & VA_STRB_MASK) == VA_STRB_EN)
        {
            VA_Strobe &= (uint8)(~VA_STRB_MASK);
            VA_Data = VA_backup.data_value;
            VA_Strobe |= VA_STRB_EN;
        }
        else
        {
            VA_Data = VA_backup.data_value;
        }
    }
}


/*******************************************************************************
* Function Name: VA_Sleep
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
*  VA_backup.enableState:  Is modified depending on the enable 
*  state  of the block before entering sleep mode.
*
*******************************************************************************/
void VA_Sleep(void) 
{
    /* Save VDAC8's enable state */    
    if(VA_ACT_PWR_EN == (VA_PWRMGR & VA_ACT_PWR_EN))
    {
        /* VDAC8 is enabled */
        VA_backup.enableState = 1u;
    }
    else
    {
        /* VDAC8 is disabled */
        VA_backup.enableState = 0u;
    }
    
    VA_Stop();
    VA_SaveConfig();
}


/*******************************************************************************
* Function Name: VA_Wakeup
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
*  VA_backup.enableState:  Is used to restore the enable state of 
*  block on wakeup from sleep mode.
*
*******************************************************************************/
void VA_Wakeup(void) 
{
    VA_RestoreConfig();
    
    if(VA_backup.enableState == 1u)
    {
        /* Enable VDAC8's operation */
        VA_Enable();

        /* Restore the data register */
        VA_SetValue(VA_Data);
    } /* Do nothing if VDAC8 was disabled before */    
}


/* [] END OF FILE */

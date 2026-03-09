/*******************************************************************************
* File Name: PROBE_PM.c  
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

#include "PROBE.h"

static PROBE_backupStruct PROBE_backup;


/*******************************************************************************
* Function Name: PROBE_SaveConfig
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
void PROBE_SaveConfig(void) 
{
    if (!((PROBE_CR1 & PROBE_SRC_MASK) == PROBE_SRC_UDB))
    {
        PROBE_backup.data_value = PROBE_Data;
    }
}


/*******************************************************************************
* Function Name: PROBE_RestoreConfig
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
void PROBE_RestoreConfig(void) 
{
    if (!((PROBE_CR1 & PROBE_SRC_MASK) == PROBE_SRC_UDB))
    {
        if((PROBE_Strobe & PROBE_STRB_MASK) == PROBE_STRB_EN)
        {
            PROBE_Strobe &= (uint8)(~PROBE_STRB_MASK);
            PROBE_Data = PROBE_backup.data_value;
            PROBE_Strobe |= PROBE_STRB_EN;
        }
        else
        {
            PROBE_Data = PROBE_backup.data_value;
        }
    }
}


/*******************************************************************************
* Function Name: PROBE_Sleep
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
*  PROBE_backup.enableState:  Is modified depending on the enable 
*  state  of the block before entering sleep mode.
*
*******************************************************************************/
void PROBE_Sleep(void) 
{
    /* Save VDAC8's enable state */    
    if(PROBE_ACT_PWR_EN == (PROBE_PWRMGR & PROBE_ACT_PWR_EN))
    {
        /* VDAC8 is enabled */
        PROBE_backup.enableState = 1u;
    }
    else
    {
        /* VDAC8 is disabled */
        PROBE_backup.enableState = 0u;
    }
    
    PROBE_Stop();
    PROBE_SaveConfig();
}


/*******************************************************************************
* Function Name: PROBE_Wakeup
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
*  PROBE_backup.enableState:  Is used to restore the enable state of 
*  block on wakeup from sleep mode.
*
*******************************************************************************/
void PROBE_Wakeup(void) 
{
    PROBE_RestoreConfig();
    
    if(PROBE_backup.enableState == 1u)
    {
        /* Enable VDAC8's operation */
        PROBE_Enable();

        /* Restore the data register */
        PROBE_SetValue(PROBE_Data);
    } /* Do nothing if VDAC8 was disabled before */    
}


/* [] END OF FILE */

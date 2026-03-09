/*******************************************************************************
* File Name: VGND1_PM.c  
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

#include "VGND1.h"

static VGND1_backupStruct VGND1_backup;


/*******************************************************************************
* Function Name: VGND1_SaveConfig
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
void VGND1_SaveConfig(void) 
{
    if (!((VGND1_CR1 & VGND1_SRC_MASK) == VGND1_SRC_UDB))
    {
        VGND1_backup.data_value = VGND1_Data;
    }
}


/*******************************************************************************
* Function Name: VGND1_RestoreConfig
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
void VGND1_RestoreConfig(void) 
{
    if (!((VGND1_CR1 & VGND1_SRC_MASK) == VGND1_SRC_UDB))
    {
        if((VGND1_Strobe & VGND1_STRB_MASK) == VGND1_STRB_EN)
        {
            VGND1_Strobe &= (uint8)(~VGND1_STRB_MASK);
            VGND1_Data = VGND1_backup.data_value;
            VGND1_Strobe |= VGND1_STRB_EN;
        }
        else
        {
            VGND1_Data = VGND1_backup.data_value;
        }
    }
}


/*******************************************************************************
* Function Name: VGND1_Sleep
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
*  VGND1_backup.enableState:  Is modified depending on the enable 
*  state  of the block before entering sleep mode.
*
*******************************************************************************/
void VGND1_Sleep(void) 
{
    /* Save VDAC8's enable state */    
    if(VGND1_ACT_PWR_EN == (VGND1_PWRMGR & VGND1_ACT_PWR_EN))
    {
        /* VDAC8 is enabled */
        VGND1_backup.enableState = 1u;
    }
    else
    {
        /* VDAC8 is disabled */
        VGND1_backup.enableState = 0u;
    }
    
    VGND1_Stop();
    VGND1_SaveConfig();
}


/*******************************************************************************
* Function Name: VGND1_Wakeup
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
*  VGND1_backup.enableState:  Is used to restore the enable state of 
*  block on wakeup from sleep mode.
*
*******************************************************************************/
void VGND1_Wakeup(void) 
{
    VGND1_RestoreConfig();
    
    if(VGND1_backup.enableState == 1u)
    {
        /* Enable VDAC8's operation */
        VGND1_Enable();

        /* Restore the data register */
        VGND1_SetValue(VGND1_Data);
    } /* Do nothing if VDAC8 was disabled before */    
}


/* [] END OF FILE */

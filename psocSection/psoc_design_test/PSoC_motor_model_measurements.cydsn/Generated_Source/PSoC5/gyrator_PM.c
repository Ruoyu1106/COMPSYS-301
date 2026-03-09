/*******************************************************************************
* File Name: gyrator_PM.c
* Version 2.30
*
* Description:
*  This file provides the power managaer API source code for the FILT component.
*
* Note:
*  
*******************************************************************************
* Copyright 2008-2013, Cypress Semiconductor Corporation.  All rights reserved.
* You may use this file only in accordance with the license, terms, conditions, 
* disclaimers, and limitations in the end user license agreement accompanying 
* the software package with which this file was provided.
********************************************************************************/

#include "gyrator_PVT.h"

static gyrator_backupStruct  gyrator_backup = 
{
    gyrator_DISABLED,
    gyrator_RUN_MASK,
    
};


/*******************************************************************************
* Function Name: gyrator_SaveConfig
********************************************************************************
*
* Summary:
*  Saves the current user configuration.
*  
* Parameters:  
*  void
*
* Return: 
*  void
*
* Global variables:
*  gyrator_backup:  This global structure variable is used to store 
*  configuration registers which are non retention whenever user wants to go 
*  sleep mode by calling Sleep() API.
*
*******************************************************************************/
void gyrator_SaveConfig(void) 
{
    gyrator_backup.sr = gyrator_SR_REG;
    gyrator_backup.sema = gyrator_SEMA_REG;

    /* Put DFB RAM on the bus */
    gyrator_RAM_DIR_REG = gyrator_RAM_DIR_BUS;

    /* Save the ACU RAM as this is not retension */
    (void)memcpy(gyrator_backup.saveAcu,
        gyrator_ACU_RAM, gyrator_ACU_RAM_SIZE); 

    /* Take DFB RAM off the bus */
    gyrator_RAM_DIR_REG = gyrator_RAM_DIR_DFB;
}


/*******************************************************************************
* Function Name: gyrator_RestoreConfig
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
* Global variables:
*  gyrator_backup:  This global structure variable is used to restore 
*  configuration registers which are non retention whenever user wants to switch 
*  to active power mode by calling Wakeup() API.
*
*******************************************************************************/
void gyrator_RestoreConfig(void) 
{
    gyrator_SR_REG = gyrator_backup.sr;
    gyrator_SEMA_REG = gyrator_backup.sema;
    
    /* Power on DFB before initializing the RAMs */
    gyrator_PM_ACT_CFG_REG |= gyrator_PM_ACT_MSK;

    /* Put DFB RAM on the bus */
    gyrator_RAM_DIR_REG = gyrator_RAM_DIR_BUS;

    /* Restore ACU RAM as this is not retension */
    (void)memcpy(gyrator_ACU_RAM,
        gyrator_backup.saveAcu, gyrator_ACU_RAM_SIZE); 

    /* Take DFB RAM off the bus */
    gyrator_RAM_DIR_REG = gyrator_RAM_DIR_DFB;
}


/*******************************************************************************
* Function Name: gyrator_Sleep
********************************************************************************
*
* Summary:
*  Disables block's operation and saves its configuration. Should be called 
*  just prior to entering sleep.
*  
* Parameters:  
*  void
*
* Return: 
*  void
*
* Global variables:
*  gyrator_backup:  The structure field 'enableState' is modified 
*  depending on the enable state of the block before entering to sleep mode.
*
*******************************************************************************/
void gyrator_Sleep(void) 
{
    /* Save Filter enable state */
    if(gyrator_PM_ACT_MSK == (gyrator_PM_ACT_CFG_REG & gyrator_PM_ACT_MSK))
    {
        /* Component is enabled */
        gyrator_backup.enableState = gyrator_ENABLED;
    }
    else
    {
        /* Component is disabled */
        gyrator_backup.enableState = gyrator_DISABLED;
    }

    /* Save the configuration */
    gyrator_SaveConfig();
    
    /* Stop the component */
    gyrator_Stop();
}


/*******************************************************************************
* Function Name: gyrator_Wakeup
********************************************************************************
*
* Summary:
*  Enables block's operation and restores its configuration. Should be called
*  just after awaking from sleep.
*  
* Parameters:  
*  void
*
* Return: 
*  void
*
* Global variables:
*  gyrator_backup:  The structure field 'enableState' is used to 
*  restore the enable state of block after wakeup from sleep mode.
*
*******************************************************************************/
void gyrator_Wakeup(void) 
{
    /* Restore the configuration */
    gyrator_RestoreConfig();
    
    /* Enable's the component operation */
    if(gyrator_backup.enableState == gyrator_ENABLED)
    {
        gyrator_Enable();
    } /* Do nothing if component was disable before */
}


/* [] END OF FILE */

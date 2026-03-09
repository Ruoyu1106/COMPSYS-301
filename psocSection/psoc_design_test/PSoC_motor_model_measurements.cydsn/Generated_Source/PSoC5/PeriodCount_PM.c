/*******************************************************************************
* File Name: PeriodCount_PM.c
* Version 2.80
*
*  Description:
*     This file provides the power management source code to API for the
*     Timer.
*
*   Note:
*     None
*
*******************************************************************************
* Copyright 2008-2017, Cypress Semiconductor Corporation.  All rights reserved.
* You may use this file only in accordance with the license, terms, conditions,
* disclaimers, and limitations in the end user license agreement accompanying
* the software package with which this file was provided.
********************************************************************************/

#include "PeriodCount.h"

static PeriodCount_backupStruct PeriodCount_backup;


/*******************************************************************************
* Function Name: PeriodCount_SaveConfig
********************************************************************************
*
* Summary:
*     Save the current user configuration
*
* Parameters:
*  void
*
* Return:
*  void
*
* Global variables:
*  PeriodCount_backup:  Variables of this global structure are modified to
*  store the values of non retention configuration registers when Sleep() API is
*  called.
*
*******************************************************************************/
void PeriodCount_SaveConfig(void) 
{
    #if (!PeriodCount_UsingFixedFunction)
        PeriodCount_backup.TimerUdb = PeriodCount_ReadCounter();
        PeriodCount_backup.InterruptMaskValue = PeriodCount_STATUS_MASK;
        #if (PeriodCount_UsingHWCaptureCounter)
            PeriodCount_backup.TimerCaptureCounter = PeriodCount_ReadCaptureCount();
        #endif /* Back Up capture counter register  */

        #if(!PeriodCount_UDB_CONTROL_REG_REMOVED)
            PeriodCount_backup.TimerControlRegister = PeriodCount_ReadControlRegister();
        #endif /* Backup the enable state of the Timer component */
    #endif /* Backup non retention registers in UDB implementation. All fixed function registers are retention */
}


/*******************************************************************************
* Function Name: PeriodCount_RestoreConfig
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
*  PeriodCount_backup:  Variables of this global structure are used to
*  restore the values of non retention registers on wakeup from sleep mode.
*
*******************************************************************************/
void PeriodCount_RestoreConfig(void) 
{   
    #if (!PeriodCount_UsingFixedFunction)

        PeriodCount_WriteCounter(PeriodCount_backup.TimerUdb);
        PeriodCount_STATUS_MASK =PeriodCount_backup.InterruptMaskValue;
        #if (PeriodCount_UsingHWCaptureCounter)
            PeriodCount_SetCaptureCount(PeriodCount_backup.TimerCaptureCounter);
        #endif /* Restore Capture counter register*/

        #if(!PeriodCount_UDB_CONTROL_REG_REMOVED)
            PeriodCount_WriteControlRegister(PeriodCount_backup.TimerControlRegister);
        #endif /* Restore the enable state of the Timer component */
    #endif /* Restore non retention registers in the UDB implementation only */
}


/*******************************************************************************
* Function Name: PeriodCount_Sleep
********************************************************************************
*
* Summary:
*     Stop and Save the user configuration
*
* Parameters:
*  void
*
* Return:
*  void
*
* Global variables:
*  PeriodCount_backup.TimerEnableState:  Is modified depending on the
*  enable state of the block before entering sleep mode.
*
*******************************************************************************/
void PeriodCount_Sleep(void) 
{
    #if(!PeriodCount_UDB_CONTROL_REG_REMOVED)
        /* Save Counter's enable state */
        if(PeriodCount_CTRL_ENABLE == (PeriodCount_CONTROL & PeriodCount_CTRL_ENABLE))
        {
            /* Timer is enabled */
            PeriodCount_backup.TimerEnableState = 1u;
        }
        else
        {
            /* Timer is disabled */
            PeriodCount_backup.TimerEnableState = 0u;
        }
    #endif /* Back up enable state from the Timer control register */
    PeriodCount_Stop();
    PeriodCount_SaveConfig();
}


/*******************************************************************************
* Function Name: PeriodCount_Wakeup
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
*  PeriodCount_backup.enableState:  Is used to restore the enable state of
*  block on wakeup from sleep mode.
*
*******************************************************************************/
void PeriodCount_Wakeup(void) 
{
    PeriodCount_RestoreConfig();
    #if(!PeriodCount_UDB_CONTROL_REG_REMOVED)
        if(PeriodCount_backup.TimerEnableState == 1u)
        {     /* Enable Timer's operation */
                PeriodCount_Enable();
        } /* Do nothing if Timer was disabled before */
    #endif /* Remove this code section if Control register is removed */
}


/* [] END OF FILE */

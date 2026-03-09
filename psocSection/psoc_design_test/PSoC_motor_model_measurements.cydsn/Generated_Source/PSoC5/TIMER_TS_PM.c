/*******************************************************************************
* File Name: TIMER_TS_PM.c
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

#include "TIMER_TS.h"

static TIMER_TS_backupStruct TIMER_TS_backup;


/*******************************************************************************
* Function Name: TIMER_TS_SaveConfig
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
*  TIMER_TS_backup:  Variables of this global structure are modified to
*  store the values of non retention configuration registers when Sleep() API is
*  called.
*
*******************************************************************************/
void TIMER_TS_SaveConfig(void) 
{
    #if (!TIMER_TS_UsingFixedFunction)
        TIMER_TS_backup.TimerUdb = TIMER_TS_ReadCounter();
        TIMER_TS_backup.InterruptMaskValue = TIMER_TS_STATUS_MASK;
        #if (TIMER_TS_UsingHWCaptureCounter)
            TIMER_TS_backup.TimerCaptureCounter = TIMER_TS_ReadCaptureCount();
        #endif /* Back Up capture counter register  */

        #if(!TIMER_TS_UDB_CONTROL_REG_REMOVED)
            TIMER_TS_backup.TimerControlRegister = TIMER_TS_ReadControlRegister();
        #endif /* Backup the enable state of the Timer component */
    #endif /* Backup non retention registers in UDB implementation. All fixed function registers are retention */
}


/*******************************************************************************
* Function Name: TIMER_TS_RestoreConfig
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
*  TIMER_TS_backup:  Variables of this global structure are used to
*  restore the values of non retention registers on wakeup from sleep mode.
*
*******************************************************************************/
void TIMER_TS_RestoreConfig(void) 
{   
    #if (!TIMER_TS_UsingFixedFunction)

        TIMER_TS_WriteCounter(TIMER_TS_backup.TimerUdb);
        TIMER_TS_STATUS_MASK =TIMER_TS_backup.InterruptMaskValue;
        #if (TIMER_TS_UsingHWCaptureCounter)
            TIMER_TS_SetCaptureCount(TIMER_TS_backup.TimerCaptureCounter);
        #endif /* Restore Capture counter register*/

        #if(!TIMER_TS_UDB_CONTROL_REG_REMOVED)
            TIMER_TS_WriteControlRegister(TIMER_TS_backup.TimerControlRegister);
        #endif /* Restore the enable state of the Timer component */
    #endif /* Restore non retention registers in the UDB implementation only */
}


/*******************************************************************************
* Function Name: TIMER_TS_Sleep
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
*  TIMER_TS_backup.TimerEnableState:  Is modified depending on the
*  enable state of the block before entering sleep mode.
*
*******************************************************************************/
void TIMER_TS_Sleep(void) 
{
    #if(!TIMER_TS_UDB_CONTROL_REG_REMOVED)
        /* Save Counter's enable state */
        if(TIMER_TS_CTRL_ENABLE == (TIMER_TS_CONTROL & TIMER_TS_CTRL_ENABLE))
        {
            /* Timer is enabled */
            TIMER_TS_backup.TimerEnableState = 1u;
        }
        else
        {
            /* Timer is disabled */
            TIMER_TS_backup.TimerEnableState = 0u;
        }
    #endif /* Back up enable state from the Timer control register */
    TIMER_TS_Stop();
    TIMER_TS_SaveConfig();
}


/*******************************************************************************
* Function Name: TIMER_TS_Wakeup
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
*  TIMER_TS_backup.enableState:  Is used to restore the enable state of
*  block on wakeup from sleep mode.
*
*******************************************************************************/
void TIMER_TS_Wakeup(void) 
{
    TIMER_TS_RestoreConfig();
    #if(!TIMER_TS_UDB_CONTROL_REG_REMOVED)
        if(TIMER_TS_backup.TimerEnableState == 1u)
        {     /* Enable Timer's operation */
                TIMER_TS_Enable();
        } /* Do nothing if Timer was disabled before */
    #endif /* Remove this code section if Control register is removed */
}


/* [] END OF FILE */

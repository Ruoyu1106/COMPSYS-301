/*******************************************************************************
* File Name: CurrentSense_PM.c
* Version 3.10
*
* Description:
*  This file provides Sleep/WakeUp APIs functionality.
*
* Note:
*
********************************************************************************
* Copyright 2008-2015, Cypress Semiconductor Corporation.  All rights reserved.
* You may use this file only in accordance with the license, terms, conditions,
* disclaimers, and limitations in the end user license agreement accompanying
* the software package with which this file was provided.
*******************************************************************************/

#include "CurrentSense.h"


/***************************************
* Local data allocation
***************************************/

static CurrentSense_BACKUP_STRUCT  CurrentSense_backup =
{
    CurrentSense_DISABLED
};


/*******************************************************************************
* Function Name: CurrentSense_SaveConfig
********************************************************************************
*
* Summary:
*  Saves the current user configuration.
*
* Parameters:
*  None.
*
* Return:
*  None.
*
*******************************************************************************/
void CurrentSense_SaveConfig(void)
{
    /* All configuration registers are marked as [reset_all_retention] */
}


/*******************************************************************************
* Function Name: CurrentSense_RestoreConfig
********************************************************************************
*
* Summary:
*  Restores the current user configuration.
*
* Parameters:
*  None.
*
* Return:
*  None.
*
*******************************************************************************/
void CurrentSense_RestoreConfig(void)
{
    /* All congiguration registers are marked as [reset_all_retention] */
}


/*******************************************************************************
* Function Name: CurrentSense_Sleep
********************************************************************************
*
* Summary:
*  This is the preferred routine to prepare the component for sleep.
*  The CurrentSense_Sleep() routine saves the current component state,
*  then it calls the ADC_Stop() function.
*
* Parameters:
*  None.
*
* Return:
*  None.
*
* Global Variables:
*  CurrentSense_backup - The structure field 'enableState' is modified
*  depending on the enable state of the block before entering to sleep mode.
*
*******************************************************************************/
void CurrentSense_Sleep(void)
{
    if((CurrentSense_PWRMGR_SAR_REG  & CurrentSense_ACT_PWR_SAR_EN) != 0u)
    {
        if((CurrentSense_SAR_CSR0_REG & CurrentSense_SAR_SOF_START_CONV) != 0u)
        {
            CurrentSense_backup.enableState = CurrentSense_ENABLED | CurrentSense_STARTED;
        }
        else
        {
            CurrentSense_backup.enableState = CurrentSense_ENABLED;
        }
        CurrentSense_Stop();
    }
    else
    {
        CurrentSense_backup.enableState = CurrentSense_DISABLED;
    }
}


/*******************************************************************************
* Function Name: CurrentSense_Wakeup
********************************************************************************
*
* Summary:
*  This is the preferred routine to restore the component to the state when
*  CurrentSense_Sleep() was called. If the component was enabled before the
*  CurrentSense_Sleep() function was called, the
*  CurrentSense_Wakeup() function also re-enables the component.
*
* Parameters:
*  None.
*
* Return:
*  None.
*
* Global Variables:
*  CurrentSense_backup - The structure field 'enableState' is used to
*  restore the enable state of block after wakeup from sleep mode.
*
*******************************************************************************/
void CurrentSense_Wakeup(void)
{
    if(CurrentSense_backup.enableState != CurrentSense_DISABLED)
    {
        CurrentSense_Enable();
        #if(CurrentSense_DEFAULT_CONV_MODE != CurrentSense__HARDWARE_TRIGGER)
            if((CurrentSense_backup.enableState & CurrentSense_STARTED) != 0u)
            {
                CurrentSense_StartConvert();
            }
        #endif /* End CurrentSense_DEFAULT_CONV_MODE != CurrentSense__HARDWARE_TRIGGER */
    }
}


/* [] END OF FILE */

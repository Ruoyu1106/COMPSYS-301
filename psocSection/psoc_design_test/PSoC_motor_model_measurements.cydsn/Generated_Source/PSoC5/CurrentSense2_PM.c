/*******************************************************************************
* File Name: CurrentSense2_PM.c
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

#include "CurrentSense2.h"


/***************************************
* Local data allocation
***************************************/

static CurrentSense2_BACKUP_STRUCT  CurrentSense2_backup =
{
    CurrentSense2_DISABLED
};


/*******************************************************************************
* Function Name: CurrentSense2_SaveConfig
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
void CurrentSense2_SaveConfig(void)
{
    /* All configuration registers are marked as [reset_all_retention] */
}


/*******************************************************************************
* Function Name: CurrentSense2_RestoreConfig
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
void CurrentSense2_RestoreConfig(void)
{
    /* All congiguration registers are marked as [reset_all_retention] */
}


/*******************************************************************************
* Function Name: CurrentSense2_Sleep
********************************************************************************
*
* Summary:
*  This is the preferred routine to prepare the component for sleep.
*  The CurrentSense2_Sleep() routine saves the current component state,
*  then it calls the ADC_Stop() function.
*
* Parameters:
*  None.
*
* Return:
*  None.
*
* Global Variables:
*  CurrentSense2_backup - The structure field 'enableState' is modified
*  depending on the enable state of the block before entering to sleep mode.
*
*******************************************************************************/
void CurrentSense2_Sleep(void)
{
    if((CurrentSense2_PWRMGR_SAR_REG  & CurrentSense2_ACT_PWR_SAR_EN) != 0u)
    {
        if((CurrentSense2_SAR_CSR0_REG & CurrentSense2_SAR_SOF_START_CONV) != 0u)
        {
            CurrentSense2_backup.enableState = CurrentSense2_ENABLED | CurrentSense2_STARTED;
        }
        else
        {
            CurrentSense2_backup.enableState = CurrentSense2_ENABLED;
        }
        CurrentSense2_Stop();
    }
    else
    {
        CurrentSense2_backup.enableState = CurrentSense2_DISABLED;
    }
}


/*******************************************************************************
* Function Name: CurrentSense2_Wakeup
********************************************************************************
*
* Summary:
*  This is the preferred routine to restore the component to the state when
*  CurrentSense2_Sleep() was called. If the component was enabled before the
*  CurrentSense2_Sleep() function was called, the
*  CurrentSense2_Wakeup() function also re-enables the component.
*
* Parameters:
*  None.
*
* Return:
*  None.
*
* Global Variables:
*  CurrentSense2_backup - The structure field 'enableState' is used to
*  restore the enable state of block after wakeup from sleep mode.
*
*******************************************************************************/
void CurrentSense2_Wakeup(void)
{
    if(CurrentSense2_backup.enableState != CurrentSense2_DISABLED)
    {
        CurrentSense2_Enable();
        #if(CurrentSense2_DEFAULT_CONV_MODE != CurrentSense2__HARDWARE_TRIGGER)
            if((CurrentSense2_backup.enableState & CurrentSense2_STARTED) != 0u)
            {
                CurrentSense2_StartConvert();
            }
        #endif /* End CurrentSense2_DEFAULT_CONV_MODE != CurrentSense2__HARDWARE_TRIGGER */
    }
}


/* [] END OF FILE */

/*******************************************************************************
* File Name: CurrentSense2_Bypass.h  
* Version 2.20
*
* Description:
*  This file contains the Alias definitions for Per-Pin APIs in cypins.h. 
*  Information on using these APIs can be found in the System Reference Guide.
*
* Note:
*
********************************************************************************
* Copyright 2008-2015, Cypress Semiconductor Corporation.  All rights reserved.
* You may use this file only in accordance with the license, terms, conditions, 
* disclaimers, and limitations in the end user license agreement accompanying 
* the software package with which this file was provided.
*******************************************************************************/

#if !defined(CY_PINS_CurrentSense2_Bypass_ALIASES_H) /* Pins CurrentSense2_Bypass_ALIASES_H */
#define CY_PINS_CurrentSense2_Bypass_ALIASES_H

#include "cytypes.h"
#include "cyfitter.h"


/***************************************
*              Constants        
***************************************/
#define CurrentSense2_Bypass_0			(CurrentSense2_Bypass__0__PC)
#define CurrentSense2_Bypass_0_INTR	((uint16)((uint16)0x0001u << CurrentSense2_Bypass__0__SHIFT))

#define CurrentSense2_Bypass_INTR_ALL	 ((uint16)(CurrentSense2_Bypass_0_INTR))

#endif /* End Pins CurrentSense2_Bypass_ALIASES_H */


/* [] END OF FILE */

/*******************************************************************************
* File Name: ProbePin.h  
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

#if !defined(CY_PINS_ProbePin_ALIASES_H) /* Pins ProbePin_ALIASES_H */
#define CY_PINS_ProbePin_ALIASES_H

#include "cytypes.h"
#include "cyfitter.h"


/***************************************
*              Constants        
***************************************/
#define ProbePin_0			(ProbePin__0__PC)
#define ProbePin_0_INTR	((uint16)((uint16)0x0001u << ProbePin__0__SHIFT))

#define ProbePin_INTR_ALL	 ((uint16)(ProbePin_0_INTR))

#endif /* End Pins ProbePin_ALIASES_H */


/* [] END OF FILE */

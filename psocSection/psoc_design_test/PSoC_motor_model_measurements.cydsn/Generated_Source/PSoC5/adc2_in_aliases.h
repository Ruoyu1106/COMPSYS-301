/*******************************************************************************
* File Name: adc2_in.h  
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

#if !defined(CY_PINS_adc2_in_ALIASES_H) /* Pins adc2_in_ALIASES_H */
#define CY_PINS_adc2_in_ALIASES_H

#include "cytypes.h"
#include "cyfitter.h"


/***************************************
*              Constants        
***************************************/
#define adc2_in_0			(adc2_in__0__PC)
#define adc2_in_0_INTR	((uint16)((uint16)0x0001u << adc2_in__0__SHIFT))

#define adc2_in_INTR_ALL	 ((uint16)(adc2_in_0_INTR))

#endif /* End Pins adc2_in_ALIASES_H */


/* [] END OF FILE */

/*******************************************************************************
* File Name: R_SG1.h  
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

#if !defined(CY_PINS_R_SG1_ALIASES_H) /* Pins R_SG1_ALIASES_H */
#define CY_PINS_R_SG1_ALIASES_H

#include "cytypes.h"
#include "cyfitter.h"


/***************************************
*              Constants        
***************************************/
#define R_SG1_0			(R_SG1__0__PC)
#define R_SG1_0_INTR	((uint16)((uint16)0x0001u << R_SG1__0__SHIFT))

#define R_SG1_INTR_ALL	 ((uint16)(R_SG1_0_INTR))

#endif /* End Pins R_SG1_ALIASES_H */


/* [] END OF FILE */

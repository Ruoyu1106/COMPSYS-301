/*******************************************************************************
* File Name: CurrentSense2_Bypass.h  
* Version 2.20
*
* Description:
*  This file contains Pin function prototypes and register defines
*
* Note:
*
********************************************************************************
* Copyright 2008-2015, Cypress Semiconductor Corporation.  All rights reserved.
* You may use this file only in accordance with the license, terms, conditions, 
* disclaimers, and limitations in the end user license agreement accompanying 
* the software package with which this file was provided.
*******************************************************************************/

#if !defined(CY_PINS_CurrentSense2_Bypass_H) /* Pins CurrentSense2_Bypass_H */
#define CY_PINS_CurrentSense2_Bypass_H

#include "cytypes.h"
#include "cyfitter.h"
#include "cypins.h"
#include "CurrentSense2_Bypass_aliases.h"

/* APIs are not generated for P15[7:6] */
#if !(CY_PSOC5A &&\
	 CurrentSense2_Bypass__PORT == 15 && ((CurrentSense2_Bypass__MASK & 0xC0) != 0))


/***************************************
*        Function Prototypes             
***************************************/    

/**
* \addtogroup group_general
* @{
*/
void    CurrentSense2_Bypass_Write(uint8 value);
void    CurrentSense2_Bypass_SetDriveMode(uint8 mode);
uint8   CurrentSense2_Bypass_ReadDataReg(void);
uint8   CurrentSense2_Bypass_Read(void);
void    CurrentSense2_Bypass_SetInterruptMode(uint16 position, uint16 mode);
uint8   CurrentSense2_Bypass_ClearInterrupt(void);
/** @} general */

/***************************************
*           API Constants        
***************************************/
/**
* \addtogroup group_constants
* @{
*/
    /** \addtogroup driveMode Drive mode constants
     * \brief Constants to be passed as "mode" parameter in the CurrentSense2_Bypass_SetDriveMode() function.
     *  @{
     */
        #define CurrentSense2_Bypass_DM_ALG_HIZ         PIN_DM_ALG_HIZ
        #define CurrentSense2_Bypass_DM_DIG_HIZ         PIN_DM_DIG_HIZ
        #define CurrentSense2_Bypass_DM_RES_UP          PIN_DM_RES_UP
        #define CurrentSense2_Bypass_DM_RES_DWN         PIN_DM_RES_DWN
        #define CurrentSense2_Bypass_DM_OD_LO           PIN_DM_OD_LO
        #define CurrentSense2_Bypass_DM_OD_HI           PIN_DM_OD_HI
        #define CurrentSense2_Bypass_DM_STRONG          PIN_DM_STRONG
        #define CurrentSense2_Bypass_DM_RES_UPDWN       PIN_DM_RES_UPDWN
    /** @} driveMode */
/** @} group_constants */
    
/* Digital Port Constants */
#define CurrentSense2_Bypass_MASK               CurrentSense2_Bypass__MASK
#define CurrentSense2_Bypass_SHIFT              CurrentSense2_Bypass__SHIFT
#define CurrentSense2_Bypass_WIDTH              1u

/* Interrupt constants */
#if defined(CurrentSense2_Bypass__INTSTAT)
/**
* \addtogroup group_constants
* @{
*/
    /** \addtogroup intrMode Interrupt constants
     * \brief Constants to be passed as "mode" parameter in CurrentSense2_Bypass_SetInterruptMode() function.
     *  @{
     */
        #define CurrentSense2_Bypass_INTR_NONE      (uint16)(0x0000u)
        #define CurrentSense2_Bypass_INTR_RISING    (uint16)(0x0001u)
        #define CurrentSense2_Bypass_INTR_FALLING   (uint16)(0x0002u)
        #define CurrentSense2_Bypass_INTR_BOTH      (uint16)(0x0003u) 
    /** @} intrMode */
/** @} group_constants */

    #define CurrentSense2_Bypass_INTR_MASK      (0x01u) 
#endif /* (CurrentSense2_Bypass__INTSTAT) */


/***************************************
*             Registers        
***************************************/

/* Main Port Registers */
/* Pin State */
#define CurrentSense2_Bypass_PS                     (* (reg8 *) CurrentSense2_Bypass__PS)
/* Data Register */
#define CurrentSense2_Bypass_DR                     (* (reg8 *) CurrentSense2_Bypass__DR)
/* Port Number */
#define CurrentSense2_Bypass_PRT_NUM                (* (reg8 *) CurrentSense2_Bypass__PRT) 
/* Connect to Analog Globals */                                                  
#define CurrentSense2_Bypass_AG                     (* (reg8 *) CurrentSense2_Bypass__AG)                       
/* Analog MUX bux enable */
#define CurrentSense2_Bypass_AMUX                   (* (reg8 *) CurrentSense2_Bypass__AMUX) 
/* Bidirectional Enable */                                                        
#define CurrentSense2_Bypass_BIE                    (* (reg8 *) CurrentSense2_Bypass__BIE)
/* Bit-mask for Aliased Register Access */
#define CurrentSense2_Bypass_BIT_MASK               (* (reg8 *) CurrentSense2_Bypass__BIT_MASK)
/* Bypass Enable */
#define CurrentSense2_Bypass_BYP                    (* (reg8 *) CurrentSense2_Bypass__BYP)
/* Port wide control signals */                                                   
#define CurrentSense2_Bypass_CTL                    (* (reg8 *) CurrentSense2_Bypass__CTL)
/* Drive Modes */
#define CurrentSense2_Bypass_DM0                    (* (reg8 *) CurrentSense2_Bypass__DM0) 
#define CurrentSense2_Bypass_DM1                    (* (reg8 *) CurrentSense2_Bypass__DM1)
#define CurrentSense2_Bypass_DM2                    (* (reg8 *) CurrentSense2_Bypass__DM2) 
/* Input Buffer Disable Override */
#define CurrentSense2_Bypass_INP_DIS                (* (reg8 *) CurrentSense2_Bypass__INP_DIS)
/* LCD Common or Segment Drive */
#define CurrentSense2_Bypass_LCD_COM_SEG            (* (reg8 *) CurrentSense2_Bypass__LCD_COM_SEG)
/* Enable Segment LCD */
#define CurrentSense2_Bypass_LCD_EN                 (* (reg8 *) CurrentSense2_Bypass__LCD_EN)
/* Slew Rate Control */
#define CurrentSense2_Bypass_SLW                    (* (reg8 *) CurrentSense2_Bypass__SLW)

/* DSI Port Registers */
/* Global DSI Select Register */
#define CurrentSense2_Bypass_PRTDSI__CAPS_SEL       (* (reg8 *) CurrentSense2_Bypass__PRTDSI__CAPS_SEL) 
/* Double Sync Enable */
#define CurrentSense2_Bypass_PRTDSI__DBL_SYNC_IN    (* (reg8 *) CurrentSense2_Bypass__PRTDSI__DBL_SYNC_IN) 
/* Output Enable Select Drive Strength */
#define CurrentSense2_Bypass_PRTDSI__OE_SEL0        (* (reg8 *) CurrentSense2_Bypass__PRTDSI__OE_SEL0) 
#define CurrentSense2_Bypass_PRTDSI__OE_SEL1        (* (reg8 *) CurrentSense2_Bypass__PRTDSI__OE_SEL1) 
/* Port Pin Output Select Registers */
#define CurrentSense2_Bypass_PRTDSI__OUT_SEL0       (* (reg8 *) CurrentSense2_Bypass__PRTDSI__OUT_SEL0) 
#define CurrentSense2_Bypass_PRTDSI__OUT_SEL1       (* (reg8 *) CurrentSense2_Bypass__PRTDSI__OUT_SEL1) 
/* Sync Output Enable Registers */
#define CurrentSense2_Bypass_PRTDSI__SYNC_OUT       (* (reg8 *) CurrentSense2_Bypass__PRTDSI__SYNC_OUT) 

/* SIO registers */
#if defined(CurrentSense2_Bypass__SIO_CFG)
    #define CurrentSense2_Bypass_SIO_HYST_EN        (* (reg8 *) CurrentSense2_Bypass__SIO_HYST_EN)
    #define CurrentSense2_Bypass_SIO_REG_HIFREQ     (* (reg8 *) CurrentSense2_Bypass__SIO_REG_HIFREQ)
    #define CurrentSense2_Bypass_SIO_CFG            (* (reg8 *) CurrentSense2_Bypass__SIO_CFG)
    #define CurrentSense2_Bypass_SIO_DIFF           (* (reg8 *) CurrentSense2_Bypass__SIO_DIFF)
#endif /* (CurrentSense2_Bypass__SIO_CFG) */

/* Interrupt Registers */
#if defined(CurrentSense2_Bypass__INTSTAT)
    #define CurrentSense2_Bypass_INTSTAT            (* (reg8 *) CurrentSense2_Bypass__INTSTAT)
    #define CurrentSense2_Bypass_SNAP               (* (reg8 *) CurrentSense2_Bypass__SNAP)
    
	#define CurrentSense2_Bypass_0_INTTYPE_REG 		(* (reg8 *) CurrentSense2_Bypass__0__INTTYPE)
#endif /* (CurrentSense2_Bypass__INTSTAT) */

#endif /* CY_PSOC5A... */

#endif /*  CY_PINS_CurrentSense2_Bypass_H */


/* [] END OF FILE */

/*******************************************************************************
* File Name: Pin_INCR.h  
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

#if !defined(CY_PINS_Pin_INCR_H) /* Pins Pin_INCR_H */
#define CY_PINS_Pin_INCR_H

#include "cytypes.h"
#include "cyfitter.h"
#include "cypins.h"
#include "Pin_INCR_aliases.h"

/* APIs are not generated for P15[7:6] */
#if !(CY_PSOC5A &&\
	 Pin_INCR__PORT == 15 && ((Pin_INCR__MASK & 0xC0) != 0))


/***************************************
*        Function Prototypes             
***************************************/    

/**
* \addtogroup group_general
* @{
*/
void    Pin_INCR_Write(uint8 value);
void    Pin_INCR_SetDriveMode(uint8 mode);
uint8   Pin_INCR_ReadDataReg(void);
uint8   Pin_INCR_Read(void);
void    Pin_INCR_SetInterruptMode(uint16 position, uint16 mode);
uint8   Pin_INCR_ClearInterrupt(void);
/** @} general */

/***************************************
*           API Constants        
***************************************/
/**
* \addtogroup group_constants
* @{
*/
    /** \addtogroup driveMode Drive mode constants
     * \brief Constants to be passed as "mode" parameter in the Pin_INCR_SetDriveMode() function.
     *  @{
     */
        #define Pin_INCR_DM_ALG_HIZ         PIN_DM_ALG_HIZ
        #define Pin_INCR_DM_DIG_HIZ         PIN_DM_DIG_HIZ
        #define Pin_INCR_DM_RES_UP          PIN_DM_RES_UP
        #define Pin_INCR_DM_RES_DWN         PIN_DM_RES_DWN
        #define Pin_INCR_DM_OD_LO           PIN_DM_OD_LO
        #define Pin_INCR_DM_OD_HI           PIN_DM_OD_HI
        #define Pin_INCR_DM_STRONG          PIN_DM_STRONG
        #define Pin_INCR_DM_RES_UPDWN       PIN_DM_RES_UPDWN
    /** @} driveMode */
/** @} group_constants */
    
/* Digital Port Constants */
#define Pin_INCR_MASK               Pin_INCR__MASK
#define Pin_INCR_SHIFT              Pin_INCR__SHIFT
#define Pin_INCR_WIDTH              1u

/* Interrupt constants */
#if defined(Pin_INCR__INTSTAT)
/**
* \addtogroup group_constants
* @{
*/
    /** \addtogroup intrMode Interrupt constants
     * \brief Constants to be passed as "mode" parameter in Pin_INCR_SetInterruptMode() function.
     *  @{
     */
        #define Pin_INCR_INTR_NONE      (uint16)(0x0000u)
        #define Pin_INCR_INTR_RISING    (uint16)(0x0001u)
        #define Pin_INCR_INTR_FALLING   (uint16)(0x0002u)
        #define Pin_INCR_INTR_BOTH      (uint16)(0x0003u) 
    /** @} intrMode */
/** @} group_constants */

    #define Pin_INCR_INTR_MASK      (0x01u) 
#endif /* (Pin_INCR__INTSTAT) */


/***************************************
*             Registers        
***************************************/

/* Main Port Registers */
/* Pin State */
#define Pin_INCR_PS                     (* (reg8 *) Pin_INCR__PS)
/* Data Register */
#define Pin_INCR_DR                     (* (reg8 *) Pin_INCR__DR)
/* Port Number */
#define Pin_INCR_PRT_NUM                (* (reg8 *) Pin_INCR__PRT) 
/* Connect to Analog Globals */                                                  
#define Pin_INCR_AG                     (* (reg8 *) Pin_INCR__AG)                       
/* Analog MUX bux enable */
#define Pin_INCR_AMUX                   (* (reg8 *) Pin_INCR__AMUX) 
/* Bidirectional Enable */                                                        
#define Pin_INCR_BIE                    (* (reg8 *) Pin_INCR__BIE)
/* Bit-mask for Aliased Register Access */
#define Pin_INCR_BIT_MASK               (* (reg8 *) Pin_INCR__BIT_MASK)
/* Bypass Enable */
#define Pin_INCR_BYP                    (* (reg8 *) Pin_INCR__BYP)
/* Port wide control signals */                                                   
#define Pin_INCR_CTL                    (* (reg8 *) Pin_INCR__CTL)
/* Drive Modes */
#define Pin_INCR_DM0                    (* (reg8 *) Pin_INCR__DM0) 
#define Pin_INCR_DM1                    (* (reg8 *) Pin_INCR__DM1)
#define Pin_INCR_DM2                    (* (reg8 *) Pin_INCR__DM2) 
/* Input Buffer Disable Override */
#define Pin_INCR_INP_DIS                (* (reg8 *) Pin_INCR__INP_DIS)
/* LCD Common or Segment Drive */
#define Pin_INCR_LCD_COM_SEG            (* (reg8 *) Pin_INCR__LCD_COM_SEG)
/* Enable Segment LCD */
#define Pin_INCR_LCD_EN                 (* (reg8 *) Pin_INCR__LCD_EN)
/* Slew Rate Control */
#define Pin_INCR_SLW                    (* (reg8 *) Pin_INCR__SLW)

/* DSI Port Registers */
/* Global DSI Select Register */
#define Pin_INCR_PRTDSI__CAPS_SEL       (* (reg8 *) Pin_INCR__PRTDSI__CAPS_SEL) 
/* Double Sync Enable */
#define Pin_INCR_PRTDSI__DBL_SYNC_IN    (* (reg8 *) Pin_INCR__PRTDSI__DBL_SYNC_IN) 
/* Output Enable Select Drive Strength */
#define Pin_INCR_PRTDSI__OE_SEL0        (* (reg8 *) Pin_INCR__PRTDSI__OE_SEL0) 
#define Pin_INCR_PRTDSI__OE_SEL1        (* (reg8 *) Pin_INCR__PRTDSI__OE_SEL1) 
/* Port Pin Output Select Registers */
#define Pin_INCR_PRTDSI__OUT_SEL0       (* (reg8 *) Pin_INCR__PRTDSI__OUT_SEL0) 
#define Pin_INCR_PRTDSI__OUT_SEL1       (* (reg8 *) Pin_INCR__PRTDSI__OUT_SEL1) 
/* Sync Output Enable Registers */
#define Pin_INCR_PRTDSI__SYNC_OUT       (* (reg8 *) Pin_INCR__PRTDSI__SYNC_OUT) 

/* SIO registers */
#if defined(Pin_INCR__SIO_CFG)
    #define Pin_INCR_SIO_HYST_EN        (* (reg8 *) Pin_INCR__SIO_HYST_EN)
    #define Pin_INCR_SIO_REG_HIFREQ     (* (reg8 *) Pin_INCR__SIO_REG_HIFREQ)
    #define Pin_INCR_SIO_CFG            (* (reg8 *) Pin_INCR__SIO_CFG)
    #define Pin_INCR_SIO_DIFF           (* (reg8 *) Pin_INCR__SIO_DIFF)
#endif /* (Pin_INCR__SIO_CFG) */

/* Interrupt Registers */
#if defined(Pin_INCR__INTSTAT)
    #define Pin_INCR_INTSTAT            (* (reg8 *) Pin_INCR__INTSTAT)
    #define Pin_INCR_SNAP               (* (reg8 *) Pin_INCR__SNAP)
    
	#define Pin_INCR_0_INTTYPE_REG 		(* (reg8 *) Pin_INCR__0__INTTYPE)
#endif /* (Pin_INCR__INTSTAT) */

#endif /* CY_PSOC5A... */

#endif /*  CY_PINS_Pin_INCR_H */


/* [] END OF FILE */

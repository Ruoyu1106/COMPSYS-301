/*******************************************************************************
* File Name: ProbePin.h  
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

#if !defined(CY_PINS_ProbePin_H) /* Pins ProbePin_H */
#define CY_PINS_ProbePin_H

#include "cytypes.h"
#include "cyfitter.h"
#include "cypins.h"
#include "ProbePin_aliases.h"

/* APIs are not generated for P15[7:6] */
#if !(CY_PSOC5A &&\
	 ProbePin__PORT == 15 && ((ProbePin__MASK & 0xC0) != 0))


/***************************************
*        Function Prototypes             
***************************************/    

/**
* \addtogroup group_general
* @{
*/
void    ProbePin_Write(uint8 value);
void    ProbePin_SetDriveMode(uint8 mode);
uint8   ProbePin_ReadDataReg(void);
uint8   ProbePin_Read(void);
void    ProbePin_SetInterruptMode(uint16 position, uint16 mode);
uint8   ProbePin_ClearInterrupt(void);
/** @} general */

/***************************************
*           API Constants        
***************************************/
/**
* \addtogroup group_constants
* @{
*/
    /** \addtogroup driveMode Drive mode constants
     * \brief Constants to be passed as "mode" parameter in the ProbePin_SetDriveMode() function.
     *  @{
     */
        #define ProbePin_DM_ALG_HIZ         PIN_DM_ALG_HIZ
        #define ProbePin_DM_DIG_HIZ         PIN_DM_DIG_HIZ
        #define ProbePin_DM_RES_UP          PIN_DM_RES_UP
        #define ProbePin_DM_RES_DWN         PIN_DM_RES_DWN
        #define ProbePin_DM_OD_LO           PIN_DM_OD_LO
        #define ProbePin_DM_OD_HI           PIN_DM_OD_HI
        #define ProbePin_DM_STRONG          PIN_DM_STRONG
        #define ProbePin_DM_RES_UPDWN       PIN_DM_RES_UPDWN
    /** @} driveMode */
/** @} group_constants */
    
/* Digital Port Constants */
#define ProbePin_MASK               ProbePin__MASK
#define ProbePin_SHIFT              ProbePin__SHIFT
#define ProbePin_WIDTH              1u

/* Interrupt constants */
#if defined(ProbePin__INTSTAT)
/**
* \addtogroup group_constants
* @{
*/
    /** \addtogroup intrMode Interrupt constants
     * \brief Constants to be passed as "mode" parameter in ProbePin_SetInterruptMode() function.
     *  @{
     */
        #define ProbePin_INTR_NONE      (uint16)(0x0000u)
        #define ProbePin_INTR_RISING    (uint16)(0x0001u)
        #define ProbePin_INTR_FALLING   (uint16)(0x0002u)
        #define ProbePin_INTR_BOTH      (uint16)(0x0003u) 
    /** @} intrMode */
/** @} group_constants */

    #define ProbePin_INTR_MASK      (0x01u) 
#endif /* (ProbePin__INTSTAT) */


/***************************************
*             Registers        
***************************************/

/* Main Port Registers */
/* Pin State */
#define ProbePin_PS                     (* (reg8 *) ProbePin__PS)
/* Data Register */
#define ProbePin_DR                     (* (reg8 *) ProbePin__DR)
/* Port Number */
#define ProbePin_PRT_NUM                (* (reg8 *) ProbePin__PRT) 
/* Connect to Analog Globals */                                                  
#define ProbePin_AG                     (* (reg8 *) ProbePin__AG)                       
/* Analog MUX bux enable */
#define ProbePin_AMUX                   (* (reg8 *) ProbePin__AMUX) 
/* Bidirectional Enable */                                                        
#define ProbePin_BIE                    (* (reg8 *) ProbePin__BIE)
/* Bit-mask for Aliased Register Access */
#define ProbePin_BIT_MASK               (* (reg8 *) ProbePin__BIT_MASK)
/* Bypass Enable */
#define ProbePin_BYP                    (* (reg8 *) ProbePin__BYP)
/* Port wide control signals */                                                   
#define ProbePin_CTL                    (* (reg8 *) ProbePin__CTL)
/* Drive Modes */
#define ProbePin_DM0                    (* (reg8 *) ProbePin__DM0) 
#define ProbePin_DM1                    (* (reg8 *) ProbePin__DM1)
#define ProbePin_DM2                    (* (reg8 *) ProbePin__DM2) 
/* Input Buffer Disable Override */
#define ProbePin_INP_DIS                (* (reg8 *) ProbePin__INP_DIS)
/* LCD Common or Segment Drive */
#define ProbePin_LCD_COM_SEG            (* (reg8 *) ProbePin__LCD_COM_SEG)
/* Enable Segment LCD */
#define ProbePin_LCD_EN                 (* (reg8 *) ProbePin__LCD_EN)
/* Slew Rate Control */
#define ProbePin_SLW                    (* (reg8 *) ProbePin__SLW)

/* DSI Port Registers */
/* Global DSI Select Register */
#define ProbePin_PRTDSI__CAPS_SEL       (* (reg8 *) ProbePin__PRTDSI__CAPS_SEL) 
/* Double Sync Enable */
#define ProbePin_PRTDSI__DBL_SYNC_IN    (* (reg8 *) ProbePin__PRTDSI__DBL_SYNC_IN) 
/* Output Enable Select Drive Strength */
#define ProbePin_PRTDSI__OE_SEL0        (* (reg8 *) ProbePin__PRTDSI__OE_SEL0) 
#define ProbePin_PRTDSI__OE_SEL1        (* (reg8 *) ProbePin__PRTDSI__OE_SEL1) 
/* Port Pin Output Select Registers */
#define ProbePin_PRTDSI__OUT_SEL0       (* (reg8 *) ProbePin__PRTDSI__OUT_SEL0) 
#define ProbePin_PRTDSI__OUT_SEL1       (* (reg8 *) ProbePin__PRTDSI__OUT_SEL1) 
/* Sync Output Enable Registers */
#define ProbePin_PRTDSI__SYNC_OUT       (* (reg8 *) ProbePin__PRTDSI__SYNC_OUT) 

/* SIO registers */
#if defined(ProbePin__SIO_CFG)
    #define ProbePin_SIO_HYST_EN        (* (reg8 *) ProbePin__SIO_HYST_EN)
    #define ProbePin_SIO_REG_HIFREQ     (* (reg8 *) ProbePin__SIO_REG_HIFREQ)
    #define ProbePin_SIO_CFG            (* (reg8 *) ProbePin__SIO_CFG)
    #define ProbePin_SIO_DIFF           (* (reg8 *) ProbePin__SIO_DIFF)
#endif /* (ProbePin__SIO_CFG) */

/* Interrupt Registers */
#if defined(ProbePin__INTSTAT)
    #define ProbePin_INTSTAT            (* (reg8 *) ProbePin__INTSTAT)
    #define ProbePin_SNAP               (* (reg8 *) ProbePin__SNAP)
    
	#define ProbePin_0_INTTYPE_REG 		(* (reg8 *) ProbePin__0__INTTYPE)
#endif /* (ProbePin__INTSTAT) */

#endif /* CY_PSOC5A... */

#endif /*  CY_PINS_ProbePin_H */


/* [] END OF FILE */

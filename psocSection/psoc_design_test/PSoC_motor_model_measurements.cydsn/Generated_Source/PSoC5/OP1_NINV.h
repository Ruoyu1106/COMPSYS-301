/*******************************************************************************
* File Name: OP1_NINV.h  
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

#if !defined(CY_PINS_OP1_NINV_H) /* Pins OP1_NINV_H */
#define CY_PINS_OP1_NINV_H

#include "cytypes.h"
#include "cyfitter.h"
#include "cypins.h"
#include "OP1_NINV_aliases.h"

/* APIs are not generated for P15[7:6] */
#if !(CY_PSOC5A &&\
	 OP1_NINV__PORT == 15 && ((OP1_NINV__MASK & 0xC0) != 0))


/***************************************
*        Function Prototypes             
***************************************/    

/**
* \addtogroup group_general
* @{
*/
void    OP1_NINV_Write(uint8 value);
void    OP1_NINV_SetDriveMode(uint8 mode);
uint8   OP1_NINV_ReadDataReg(void);
uint8   OP1_NINV_Read(void);
void    OP1_NINV_SetInterruptMode(uint16 position, uint16 mode);
uint8   OP1_NINV_ClearInterrupt(void);
/** @} general */

/***************************************
*           API Constants        
***************************************/
/**
* \addtogroup group_constants
* @{
*/
    /** \addtogroup driveMode Drive mode constants
     * \brief Constants to be passed as "mode" parameter in the OP1_NINV_SetDriveMode() function.
     *  @{
     */
        #define OP1_NINV_DM_ALG_HIZ         PIN_DM_ALG_HIZ
        #define OP1_NINV_DM_DIG_HIZ         PIN_DM_DIG_HIZ
        #define OP1_NINV_DM_RES_UP          PIN_DM_RES_UP
        #define OP1_NINV_DM_RES_DWN         PIN_DM_RES_DWN
        #define OP1_NINV_DM_OD_LO           PIN_DM_OD_LO
        #define OP1_NINV_DM_OD_HI           PIN_DM_OD_HI
        #define OP1_NINV_DM_STRONG          PIN_DM_STRONG
        #define OP1_NINV_DM_RES_UPDWN       PIN_DM_RES_UPDWN
    /** @} driveMode */
/** @} group_constants */
    
/* Digital Port Constants */
#define OP1_NINV_MASK               OP1_NINV__MASK
#define OP1_NINV_SHIFT              OP1_NINV__SHIFT
#define OP1_NINV_WIDTH              1u

/* Interrupt constants */
#if defined(OP1_NINV__INTSTAT)
/**
* \addtogroup group_constants
* @{
*/
    /** \addtogroup intrMode Interrupt constants
     * \brief Constants to be passed as "mode" parameter in OP1_NINV_SetInterruptMode() function.
     *  @{
     */
        #define OP1_NINV_INTR_NONE      (uint16)(0x0000u)
        #define OP1_NINV_INTR_RISING    (uint16)(0x0001u)
        #define OP1_NINV_INTR_FALLING   (uint16)(0x0002u)
        #define OP1_NINV_INTR_BOTH      (uint16)(0x0003u) 
    /** @} intrMode */
/** @} group_constants */

    #define OP1_NINV_INTR_MASK      (0x01u) 
#endif /* (OP1_NINV__INTSTAT) */


/***************************************
*             Registers        
***************************************/

/* Main Port Registers */
/* Pin State */
#define OP1_NINV_PS                     (* (reg8 *) OP1_NINV__PS)
/* Data Register */
#define OP1_NINV_DR                     (* (reg8 *) OP1_NINV__DR)
/* Port Number */
#define OP1_NINV_PRT_NUM                (* (reg8 *) OP1_NINV__PRT) 
/* Connect to Analog Globals */                                                  
#define OP1_NINV_AG                     (* (reg8 *) OP1_NINV__AG)                       
/* Analog MUX bux enable */
#define OP1_NINV_AMUX                   (* (reg8 *) OP1_NINV__AMUX) 
/* Bidirectional Enable */                                                        
#define OP1_NINV_BIE                    (* (reg8 *) OP1_NINV__BIE)
/* Bit-mask for Aliased Register Access */
#define OP1_NINV_BIT_MASK               (* (reg8 *) OP1_NINV__BIT_MASK)
/* Bypass Enable */
#define OP1_NINV_BYP                    (* (reg8 *) OP1_NINV__BYP)
/* Port wide control signals */                                                   
#define OP1_NINV_CTL                    (* (reg8 *) OP1_NINV__CTL)
/* Drive Modes */
#define OP1_NINV_DM0                    (* (reg8 *) OP1_NINV__DM0) 
#define OP1_NINV_DM1                    (* (reg8 *) OP1_NINV__DM1)
#define OP1_NINV_DM2                    (* (reg8 *) OP1_NINV__DM2) 
/* Input Buffer Disable Override */
#define OP1_NINV_INP_DIS                (* (reg8 *) OP1_NINV__INP_DIS)
/* LCD Common or Segment Drive */
#define OP1_NINV_LCD_COM_SEG            (* (reg8 *) OP1_NINV__LCD_COM_SEG)
/* Enable Segment LCD */
#define OP1_NINV_LCD_EN                 (* (reg8 *) OP1_NINV__LCD_EN)
/* Slew Rate Control */
#define OP1_NINV_SLW                    (* (reg8 *) OP1_NINV__SLW)

/* DSI Port Registers */
/* Global DSI Select Register */
#define OP1_NINV_PRTDSI__CAPS_SEL       (* (reg8 *) OP1_NINV__PRTDSI__CAPS_SEL) 
/* Double Sync Enable */
#define OP1_NINV_PRTDSI__DBL_SYNC_IN    (* (reg8 *) OP1_NINV__PRTDSI__DBL_SYNC_IN) 
/* Output Enable Select Drive Strength */
#define OP1_NINV_PRTDSI__OE_SEL0        (* (reg8 *) OP1_NINV__PRTDSI__OE_SEL0) 
#define OP1_NINV_PRTDSI__OE_SEL1        (* (reg8 *) OP1_NINV__PRTDSI__OE_SEL1) 
/* Port Pin Output Select Registers */
#define OP1_NINV_PRTDSI__OUT_SEL0       (* (reg8 *) OP1_NINV__PRTDSI__OUT_SEL0) 
#define OP1_NINV_PRTDSI__OUT_SEL1       (* (reg8 *) OP1_NINV__PRTDSI__OUT_SEL1) 
/* Sync Output Enable Registers */
#define OP1_NINV_PRTDSI__SYNC_OUT       (* (reg8 *) OP1_NINV__PRTDSI__SYNC_OUT) 

/* SIO registers */
#if defined(OP1_NINV__SIO_CFG)
    #define OP1_NINV_SIO_HYST_EN        (* (reg8 *) OP1_NINV__SIO_HYST_EN)
    #define OP1_NINV_SIO_REG_HIFREQ     (* (reg8 *) OP1_NINV__SIO_REG_HIFREQ)
    #define OP1_NINV_SIO_CFG            (* (reg8 *) OP1_NINV__SIO_CFG)
    #define OP1_NINV_SIO_DIFF           (* (reg8 *) OP1_NINV__SIO_DIFF)
#endif /* (OP1_NINV__SIO_CFG) */

/* Interrupt Registers */
#if defined(OP1_NINV__INTSTAT)
    #define OP1_NINV_INTSTAT            (* (reg8 *) OP1_NINV__INTSTAT)
    #define OP1_NINV_SNAP               (* (reg8 *) OP1_NINV__SNAP)
    
	#define OP1_NINV_0_INTTYPE_REG 		(* (reg8 *) OP1_NINV__0__INTTYPE)
#endif /* (OP1_NINV__INTSTAT) */

#endif /* CY_PSOC5A... */

#endif /*  CY_PINS_OP1_NINV_H */


/* [] END OF FILE */

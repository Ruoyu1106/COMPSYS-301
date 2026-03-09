/*******************************************************************************
* File Name: VO_1.h  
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

#if !defined(CY_PINS_VO_1_H) /* Pins VO_1_H */
#define CY_PINS_VO_1_H

#include "cytypes.h"
#include "cyfitter.h"
#include "cypins.h"
#include "VO_1_aliases.h"

/* APIs are not generated for P15[7:6] */
#if !(CY_PSOC5A &&\
	 VO_1__PORT == 15 && ((VO_1__MASK & 0xC0) != 0))


/***************************************
*        Function Prototypes             
***************************************/    

/**
* \addtogroup group_general
* @{
*/
void    VO_1_Write(uint8 value);
void    VO_1_SetDriveMode(uint8 mode);
uint8   VO_1_ReadDataReg(void);
uint8   VO_1_Read(void);
void    VO_1_SetInterruptMode(uint16 position, uint16 mode);
uint8   VO_1_ClearInterrupt(void);
/** @} general */

/***************************************
*           API Constants        
***************************************/
/**
* \addtogroup group_constants
* @{
*/
    /** \addtogroup driveMode Drive mode constants
     * \brief Constants to be passed as "mode" parameter in the VO_1_SetDriveMode() function.
     *  @{
     */
        #define VO_1_DM_ALG_HIZ         PIN_DM_ALG_HIZ
        #define VO_1_DM_DIG_HIZ         PIN_DM_DIG_HIZ
        #define VO_1_DM_RES_UP          PIN_DM_RES_UP
        #define VO_1_DM_RES_DWN         PIN_DM_RES_DWN
        #define VO_1_DM_OD_LO           PIN_DM_OD_LO
        #define VO_1_DM_OD_HI           PIN_DM_OD_HI
        #define VO_1_DM_STRONG          PIN_DM_STRONG
        #define VO_1_DM_RES_UPDWN       PIN_DM_RES_UPDWN
    /** @} driveMode */
/** @} group_constants */
    
/* Digital Port Constants */
#define VO_1_MASK               VO_1__MASK
#define VO_1_SHIFT              VO_1__SHIFT
#define VO_1_WIDTH              1u

/* Interrupt constants */
#if defined(VO_1__INTSTAT)
/**
* \addtogroup group_constants
* @{
*/
    /** \addtogroup intrMode Interrupt constants
     * \brief Constants to be passed as "mode" parameter in VO_1_SetInterruptMode() function.
     *  @{
     */
        #define VO_1_INTR_NONE      (uint16)(0x0000u)
        #define VO_1_INTR_RISING    (uint16)(0x0001u)
        #define VO_1_INTR_FALLING   (uint16)(0x0002u)
        #define VO_1_INTR_BOTH      (uint16)(0x0003u) 
    /** @} intrMode */
/** @} group_constants */

    #define VO_1_INTR_MASK      (0x01u) 
#endif /* (VO_1__INTSTAT) */


/***************************************
*             Registers        
***************************************/

/* Main Port Registers */
/* Pin State */
#define VO_1_PS                     (* (reg8 *) VO_1__PS)
/* Data Register */
#define VO_1_DR                     (* (reg8 *) VO_1__DR)
/* Port Number */
#define VO_1_PRT_NUM                (* (reg8 *) VO_1__PRT) 
/* Connect to Analog Globals */                                                  
#define VO_1_AG                     (* (reg8 *) VO_1__AG)                       
/* Analog MUX bux enable */
#define VO_1_AMUX                   (* (reg8 *) VO_1__AMUX) 
/* Bidirectional Enable */                                                        
#define VO_1_BIE                    (* (reg8 *) VO_1__BIE)
/* Bit-mask for Aliased Register Access */
#define VO_1_BIT_MASK               (* (reg8 *) VO_1__BIT_MASK)
/* Bypass Enable */
#define VO_1_BYP                    (* (reg8 *) VO_1__BYP)
/* Port wide control signals */                                                   
#define VO_1_CTL                    (* (reg8 *) VO_1__CTL)
/* Drive Modes */
#define VO_1_DM0                    (* (reg8 *) VO_1__DM0) 
#define VO_1_DM1                    (* (reg8 *) VO_1__DM1)
#define VO_1_DM2                    (* (reg8 *) VO_1__DM2) 
/* Input Buffer Disable Override */
#define VO_1_INP_DIS                (* (reg8 *) VO_1__INP_DIS)
/* LCD Common or Segment Drive */
#define VO_1_LCD_COM_SEG            (* (reg8 *) VO_1__LCD_COM_SEG)
/* Enable Segment LCD */
#define VO_1_LCD_EN                 (* (reg8 *) VO_1__LCD_EN)
/* Slew Rate Control */
#define VO_1_SLW                    (* (reg8 *) VO_1__SLW)

/* DSI Port Registers */
/* Global DSI Select Register */
#define VO_1_PRTDSI__CAPS_SEL       (* (reg8 *) VO_1__PRTDSI__CAPS_SEL) 
/* Double Sync Enable */
#define VO_1_PRTDSI__DBL_SYNC_IN    (* (reg8 *) VO_1__PRTDSI__DBL_SYNC_IN) 
/* Output Enable Select Drive Strength */
#define VO_1_PRTDSI__OE_SEL0        (* (reg8 *) VO_1__PRTDSI__OE_SEL0) 
#define VO_1_PRTDSI__OE_SEL1        (* (reg8 *) VO_1__PRTDSI__OE_SEL1) 
/* Port Pin Output Select Registers */
#define VO_1_PRTDSI__OUT_SEL0       (* (reg8 *) VO_1__PRTDSI__OUT_SEL0) 
#define VO_1_PRTDSI__OUT_SEL1       (* (reg8 *) VO_1__PRTDSI__OUT_SEL1) 
/* Sync Output Enable Registers */
#define VO_1_PRTDSI__SYNC_OUT       (* (reg8 *) VO_1__PRTDSI__SYNC_OUT) 

/* SIO registers */
#if defined(VO_1__SIO_CFG)
    #define VO_1_SIO_HYST_EN        (* (reg8 *) VO_1__SIO_HYST_EN)
    #define VO_1_SIO_REG_HIFREQ     (* (reg8 *) VO_1__SIO_REG_HIFREQ)
    #define VO_1_SIO_CFG            (* (reg8 *) VO_1__SIO_CFG)
    #define VO_1_SIO_DIFF           (* (reg8 *) VO_1__SIO_DIFF)
#endif /* (VO_1__SIO_CFG) */

/* Interrupt Registers */
#if defined(VO_1__INTSTAT)
    #define VO_1_INTSTAT            (* (reg8 *) VO_1__INTSTAT)
    #define VO_1_SNAP               (* (reg8 *) VO_1__SNAP)
    
	#define VO_1_0_INTTYPE_REG 		(* (reg8 *) VO_1__0__INTTYPE)
#endif /* (VO_1__INTSTAT) */

#endif /* CY_PSOC5A... */

#endif /*  CY_PINS_VO_1_H */


/* [] END OF FILE */

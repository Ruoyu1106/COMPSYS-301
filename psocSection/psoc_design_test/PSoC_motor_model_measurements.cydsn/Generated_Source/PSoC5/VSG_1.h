/*******************************************************************************
* File Name: VSG_1.h  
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

#if !defined(CY_PINS_VSG_1_H) /* Pins VSG_1_H */
#define CY_PINS_VSG_1_H

#include "cytypes.h"
#include "cyfitter.h"
#include "cypins.h"
#include "VSG_1_aliases.h"

/* APIs are not generated for P15[7:6] */
#if !(CY_PSOC5A &&\
	 VSG_1__PORT == 15 && ((VSG_1__MASK & 0xC0) != 0))


/***************************************
*        Function Prototypes             
***************************************/    

/**
* \addtogroup group_general
* @{
*/
void    VSG_1_Write(uint8 value);
void    VSG_1_SetDriveMode(uint8 mode);
uint8   VSG_1_ReadDataReg(void);
uint8   VSG_1_Read(void);
void    VSG_1_SetInterruptMode(uint16 position, uint16 mode);
uint8   VSG_1_ClearInterrupt(void);
/** @} general */

/***************************************
*           API Constants        
***************************************/
/**
* \addtogroup group_constants
* @{
*/
    /** \addtogroup driveMode Drive mode constants
     * \brief Constants to be passed as "mode" parameter in the VSG_1_SetDriveMode() function.
     *  @{
     */
        #define VSG_1_DM_ALG_HIZ         PIN_DM_ALG_HIZ
        #define VSG_1_DM_DIG_HIZ         PIN_DM_DIG_HIZ
        #define VSG_1_DM_RES_UP          PIN_DM_RES_UP
        #define VSG_1_DM_RES_DWN         PIN_DM_RES_DWN
        #define VSG_1_DM_OD_LO           PIN_DM_OD_LO
        #define VSG_1_DM_OD_HI           PIN_DM_OD_HI
        #define VSG_1_DM_STRONG          PIN_DM_STRONG
        #define VSG_1_DM_RES_UPDWN       PIN_DM_RES_UPDWN
    /** @} driveMode */
/** @} group_constants */
    
/* Digital Port Constants */
#define VSG_1_MASK               VSG_1__MASK
#define VSG_1_SHIFT              VSG_1__SHIFT
#define VSG_1_WIDTH              1u

/* Interrupt constants */
#if defined(VSG_1__INTSTAT)
/**
* \addtogroup group_constants
* @{
*/
    /** \addtogroup intrMode Interrupt constants
     * \brief Constants to be passed as "mode" parameter in VSG_1_SetInterruptMode() function.
     *  @{
     */
        #define VSG_1_INTR_NONE      (uint16)(0x0000u)
        #define VSG_1_INTR_RISING    (uint16)(0x0001u)
        #define VSG_1_INTR_FALLING   (uint16)(0x0002u)
        #define VSG_1_INTR_BOTH      (uint16)(0x0003u) 
    /** @} intrMode */
/** @} group_constants */

    #define VSG_1_INTR_MASK      (0x01u) 
#endif /* (VSG_1__INTSTAT) */


/***************************************
*             Registers        
***************************************/

/* Main Port Registers */
/* Pin State */
#define VSG_1_PS                     (* (reg8 *) VSG_1__PS)
/* Data Register */
#define VSG_1_DR                     (* (reg8 *) VSG_1__DR)
/* Port Number */
#define VSG_1_PRT_NUM                (* (reg8 *) VSG_1__PRT) 
/* Connect to Analog Globals */                                                  
#define VSG_1_AG                     (* (reg8 *) VSG_1__AG)                       
/* Analog MUX bux enable */
#define VSG_1_AMUX                   (* (reg8 *) VSG_1__AMUX) 
/* Bidirectional Enable */                                                        
#define VSG_1_BIE                    (* (reg8 *) VSG_1__BIE)
/* Bit-mask for Aliased Register Access */
#define VSG_1_BIT_MASK               (* (reg8 *) VSG_1__BIT_MASK)
/* Bypass Enable */
#define VSG_1_BYP                    (* (reg8 *) VSG_1__BYP)
/* Port wide control signals */                                                   
#define VSG_1_CTL                    (* (reg8 *) VSG_1__CTL)
/* Drive Modes */
#define VSG_1_DM0                    (* (reg8 *) VSG_1__DM0) 
#define VSG_1_DM1                    (* (reg8 *) VSG_1__DM1)
#define VSG_1_DM2                    (* (reg8 *) VSG_1__DM2) 
/* Input Buffer Disable Override */
#define VSG_1_INP_DIS                (* (reg8 *) VSG_1__INP_DIS)
/* LCD Common or Segment Drive */
#define VSG_1_LCD_COM_SEG            (* (reg8 *) VSG_1__LCD_COM_SEG)
/* Enable Segment LCD */
#define VSG_1_LCD_EN                 (* (reg8 *) VSG_1__LCD_EN)
/* Slew Rate Control */
#define VSG_1_SLW                    (* (reg8 *) VSG_1__SLW)

/* DSI Port Registers */
/* Global DSI Select Register */
#define VSG_1_PRTDSI__CAPS_SEL       (* (reg8 *) VSG_1__PRTDSI__CAPS_SEL) 
/* Double Sync Enable */
#define VSG_1_PRTDSI__DBL_SYNC_IN    (* (reg8 *) VSG_1__PRTDSI__DBL_SYNC_IN) 
/* Output Enable Select Drive Strength */
#define VSG_1_PRTDSI__OE_SEL0        (* (reg8 *) VSG_1__PRTDSI__OE_SEL0) 
#define VSG_1_PRTDSI__OE_SEL1        (* (reg8 *) VSG_1__PRTDSI__OE_SEL1) 
/* Port Pin Output Select Registers */
#define VSG_1_PRTDSI__OUT_SEL0       (* (reg8 *) VSG_1__PRTDSI__OUT_SEL0) 
#define VSG_1_PRTDSI__OUT_SEL1       (* (reg8 *) VSG_1__PRTDSI__OUT_SEL1) 
/* Sync Output Enable Registers */
#define VSG_1_PRTDSI__SYNC_OUT       (* (reg8 *) VSG_1__PRTDSI__SYNC_OUT) 

/* SIO registers */
#if defined(VSG_1__SIO_CFG)
    #define VSG_1_SIO_HYST_EN        (* (reg8 *) VSG_1__SIO_HYST_EN)
    #define VSG_1_SIO_REG_HIFREQ     (* (reg8 *) VSG_1__SIO_REG_HIFREQ)
    #define VSG_1_SIO_CFG            (* (reg8 *) VSG_1__SIO_CFG)
    #define VSG_1_SIO_DIFF           (* (reg8 *) VSG_1__SIO_DIFF)
#endif /* (VSG_1__SIO_CFG) */

/* Interrupt Registers */
#if defined(VSG_1__INTSTAT)
    #define VSG_1_INTSTAT            (* (reg8 *) VSG_1__INTSTAT)
    #define VSG_1_SNAP               (* (reg8 *) VSG_1__SNAP)
    
	#define VSG_1_0_INTTYPE_REG 		(* (reg8 *) VSG_1__0__INTTYPE)
#endif /* (VSG_1__INTSTAT) */

#endif /* CY_PSOC5A... */

#endif /*  CY_PINS_VSG_1_H */


/* [] END OF FILE */

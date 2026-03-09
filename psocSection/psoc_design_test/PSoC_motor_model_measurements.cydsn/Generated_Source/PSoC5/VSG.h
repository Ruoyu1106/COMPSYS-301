/*******************************************************************************
* File Name: VSG.h  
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

#if !defined(CY_PINS_VSG_H) /* Pins VSG_H */
#define CY_PINS_VSG_H

#include "cytypes.h"
#include "cyfitter.h"
#include "cypins.h"
#include "VSG_aliases.h"

/* APIs are not generated for P15[7:6] */
#if !(CY_PSOC5A &&\
	 VSG__PORT == 15 && ((VSG__MASK & 0xC0) != 0))


/***************************************
*        Function Prototypes             
***************************************/    

/**
* \addtogroup group_general
* @{
*/
void    VSG_Write(uint8 value);
void    VSG_SetDriveMode(uint8 mode);
uint8   VSG_ReadDataReg(void);
uint8   VSG_Read(void);
void    VSG_SetInterruptMode(uint16 position, uint16 mode);
uint8   VSG_ClearInterrupt(void);
/** @} general */

/***************************************
*           API Constants        
***************************************/
/**
* \addtogroup group_constants
* @{
*/
    /** \addtogroup driveMode Drive mode constants
     * \brief Constants to be passed as "mode" parameter in the VSG_SetDriveMode() function.
     *  @{
     */
        #define VSG_DM_ALG_HIZ         PIN_DM_ALG_HIZ
        #define VSG_DM_DIG_HIZ         PIN_DM_DIG_HIZ
        #define VSG_DM_RES_UP          PIN_DM_RES_UP
        #define VSG_DM_RES_DWN         PIN_DM_RES_DWN
        #define VSG_DM_OD_LO           PIN_DM_OD_LO
        #define VSG_DM_OD_HI           PIN_DM_OD_HI
        #define VSG_DM_STRONG          PIN_DM_STRONG
        #define VSG_DM_RES_UPDWN       PIN_DM_RES_UPDWN
    /** @} driveMode */
/** @} group_constants */
    
/* Digital Port Constants */
#define VSG_MASK               VSG__MASK
#define VSG_SHIFT              VSG__SHIFT
#define VSG_WIDTH              1u

/* Interrupt constants */
#if defined(VSG__INTSTAT)
/**
* \addtogroup group_constants
* @{
*/
    /** \addtogroup intrMode Interrupt constants
     * \brief Constants to be passed as "mode" parameter in VSG_SetInterruptMode() function.
     *  @{
     */
        #define VSG_INTR_NONE      (uint16)(0x0000u)
        #define VSG_INTR_RISING    (uint16)(0x0001u)
        #define VSG_INTR_FALLING   (uint16)(0x0002u)
        #define VSG_INTR_BOTH      (uint16)(0x0003u) 
    /** @} intrMode */
/** @} group_constants */

    #define VSG_INTR_MASK      (0x01u) 
#endif /* (VSG__INTSTAT) */


/***************************************
*             Registers        
***************************************/

/* Main Port Registers */
/* Pin State */
#define VSG_PS                     (* (reg8 *) VSG__PS)
/* Data Register */
#define VSG_DR                     (* (reg8 *) VSG__DR)
/* Port Number */
#define VSG_PRT_NUM                (* (reg8 *) VSG__PRT) 
/* Connect to Analog Globals */                                                  
#define VSG_AG                     (* (reg8 *) VSG__AG)                       
/* Analog MUX bux enable */
#define VSG_AMUX                   (* (reg8 *) VSG__AMUX) 
/* Bidirectional Enable */                                                        
#define VSG_BIE                    (* (reg8 *) VSG__BIE)
/* Bit-mask for Aliased Register Access */
#define VSG_BIT_MASK               (* (reg8 *) VSG__BIT_MASK)
/* Bypass Enable */
#define VSG_BYP                    (* (reg8 *) VSG__BYP)
/* Port wide control signals */                                                   
#define VSG_CTL                    (* (reg8 *) VSG__CTL)
/* Drive Modes */
#define VSG_DM0                    (* (reg8 *) VSG__DM0) 
#define VSG_DM1                    (* (reg8 *) VSG__DM1)
#define VSG_DM2                    (* (reg8 *) VSG__DM2) 
/* Input Buffer Disable Override */
#define VSG_INP_DIS                (* (reg8 *) VSG__INP_DIS)
/* LCD Common or Segment Drive */
#define VSG_LCD_COM_SEG            (* (reg8 *) VSG__LCD_COM_SEG)
/* Enable Segment LCD */
#define VSG_LCD_EN                 (* (reg8 *) VSG__LCD_EN)
/* Slew Rate Control */
#define VSG_SLW                    (* (reg8 *) VSG__SLW)

/* DSI Port Registers */
/* Global DSI Select Register */
#define VSG_PRTDSI__CAPS_SEL       (* (reg8 *) VSG__PRTDSI__CAPS_SEL) 
/* Double Sync Enable */
#define VSG_PRTDSI__DBL_SYNC_IN    (* (reg8 *) VSG__PRTDSI__DBL_SYNC_IN) 
/* Output Enable Select Drive Strength */
#define VSG_PRTDSI__OE_SEL0        (* (reg8 *) VSG__PRTDSI__OE_SEL0) 
#define VSG_PRTDSI__OE_SEL1        (* (reg8 *) VSG__PRTDSI__OE_SEL1) 
/* Port Pin Output Select Registers */
#define VSG_PRTDSI__OUT_SEL0       (* (reg8 *) VSG__PRTDSI__OUT_SEL0) 
#define VSG_PRTDSI__OUT_SEL1       (* (reg8 *) VSG__PRTDSI__OUT_SEL1) 
/* Sync Output Enable Registers */
#define VSG_PRTDSI__SYNC_OUT       (* (reg8 *) VSG__PRTDSI__SYNC_OUT) 

/* SIO registers */
#if defined(VSG__SIO_CFG)
    #define VSG_SIO_HYST_EN        (* (reg8 *) VSG__SIO_HYST_EN)
    #define VSG_SIO_REG_HIFREQ     (* (reg8 *) VSG__SIO_REG_HIFREQ)
    #define VSG_SIO_CFG            (* (reg8 *) VSG__SIO_CFG)
    #define VSG_SIO_DIFF           (* (reg8 *) VSG__SIO_DIFF)
#endif /* (VSG__SIO_CFG) */

/* Interrupt Registers */
#if defined(VSG__INTSTAT)
    #define VSG_INTSTAT            (* (reg8 *) VSG__INTSTAT)
    #define VSG_SNAP               (* (reg8 *) VSG__SNAP)
    
	#define VSG_0_INTTYPE_REG 		(* (reg8 *) VSG__0__INTTYPE)
#endif /* (VSG__INTSTAT) */

#endif /* CY_PSOC5A... */

#endif /*  CY_PINS_VSG_H */


/* [] END OF FILE */

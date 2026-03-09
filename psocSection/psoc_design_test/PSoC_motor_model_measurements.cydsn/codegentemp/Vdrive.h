/*******************************************************************************
* File Name: Vdrive.h  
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

#if !defined(CY_PINS_Vdrive_H) /* Pins Vdrive_H */
#define CY_PINS_Vdrive_H

#include "cytypes.h"
#include "cyfitter.h"
#include "cypins.h"
#include "Vdrive_aliases.h"

/* APIs are not generated for P15[7:6] */
#if !(CY_PSOC5A &&\
	 Vdrive__PORT == 15 && ((Vdrive__MASK & 0xC0) != 0))


/***************************************
*        Function Prototypes             
***************************************/    

/**
* \addtogroup group_general
* @{
*/
void    Vdrive_Write(uint8 value);
void    Vdrive_SetDriveMode(uint8 mode);
uint8   Vdrive_ReadDataReg(void);
uint8   Vdrive_Read(void);
void    Vdrive_SetInterruptMode(uint16 position, uint16 mode);
uint8   Vdrive_ClearInterrupt(void);
/** @} general */

/***************************************
*           API Constants        
***************************************/
/**
* \addtogroup group_constants
* @{
*/
    /** \addtogroup driveMode Drive mode constants
     * \brief Constants to be passed as "mode" parameter in the Vdrive_SetDriveMode() function.
     *  @{
     */
        #define Vdrive_DM_ALG_HIZ         PIN_DM_ALG_HIZ
        #define Vdrive_DM_DIG_HIZ         PIN_DM_DIG_HIZ
        #define Vdrive_DM_RES_UP          PIN_DM_RES_UP
        #define Vdrive_DM_RES_DWN         PIN_DM_RES_DWN
        #define Vdrive_DM_OD_LO           PIN_DM_OD_LO
        #define Vdrive_DM_OD_HI           PIN_DM_OD_HI
        #define Vdrive_DM_STRONG          PIN_DM_STRONG
        #define Vdrive_DM_RES_UPDWN       PIN_DM_RES_UPDWN
    /** @} driveMode */
/** @} group_constants */
    
/* Digital Port Constants */
#define Vdrive_MASK               Vdrive__MASK
#define Vdrive_SHIFT              Vdrive__SHIFT
#define Vdrive_WIDTH              1u

/* Interrupt constants */
#if defined(Vdrive__INTSTAT)
/**
* \addtogroup group_constants
* @{
*/
    /** \addtogroup intrMode Interrupt constants
     * \brief Constants to be passed as "mode" parameter in Vdrive_SetInterruptMode() function.
     *  @{
     */
        #define Vdrive_INTR_NONE      (uint16)(0x0000u)
        #define Vdrive_INTR_RISING    (uint16)(0x0001u)
        #define Vdrive_INTR_FALLING   (uint16)(0x0002u)
        #define Vdrive_INTR_BOTH      (uint16)(0x0003u) 
    /** @} intrMode */
/** @} group_constants */

    #define Vdrive_INTR_MASK      (0x01u) 
#endif /* (Vdrive__INTSTAT) */


/***************************************
*             Registers        
***************************************/

/* Main Port Registers */
/* Pin State */
#define Vdrive_PS                     (* (reg8 *) Vdrive__PS)
/* Data Register */
#define Vdrive_DR                     (* (reg8 *) Vdrive__DR)
/* Port Number */
#define Vdrive_PRT_NUM                (* (reg8 *) Vdrive__PRT) 
/* Connect to Analog Globals */                                                  
#define Vdrive_AG                     (* (reg8 *) Vdrive__AG)                       
/* Analog MUX bux enable */
#define Vdrive_AMUX                   (* (reg8 *) Vdrive__AMUX) 
/* Bidirectional Enable */                                                        
#define Vdrive_BIE                    (* (reg8 *) Vdrive__BIE)
/* Bit-mask for Aliased Register Access */
#define Vdrive_BIT_MASK               (* (reg8 *) Vdrive__BIT_MASK)
/* Bypass Enable */
#define Vdrive_BYP                    (* (reg8 *) Vdrive__BYP)
/* Port wide control signals */                                                   
#define Vdrive_CTL                    (* (reg8 *) Vdrive__CTL)
/* Drive Modes */
#define Vdrive_DM0                    (* (reg8 *) Vdrive__DM0) 
#define Vdrive_DM1                    (* (reg8 *) Vdrive__DM1)
#define Vdrive_DM2                    (* (reg8 *) Vdrive__DM2) 
/* Input Buffer Disable Override */
#define Vdrive_INP_DIS                (* (reg8 *) Vdrive__INP_DIS)
/* LCD Common or Segment Drive */
#define Vdrive_LCD_COM_SEG            (* (reg8 *) Vdrive__LCD_COM_SEG)
/* Enable Segment LCD */
#define Vdrive_LCD_EN                 (* (reg8 *) Vdrive__LCD_EN)
/* Slew Rate Control */
#define Vdrive_SLW                    (* (reg8 *) Vdrive__SLW)

/* DSI Port Registers */
/* Global DSI Select Register */
#define Vdrive_PRTDSI__CAPS_SEL       (* (reg8 *) Vdrive__PRTDSI__CAPS_SEL) 
/* Double Sync Enable */
#define Vdrive_PRTDSI__DBL_SYNC_IN    (* (reg8 *) Vdrive__PRTDSI__DBL_SYNC_IN) 
/* Output Enable Select Drive Strength */
#define Vdrive_PRTDSI__OE_SEL0        (* (reg8 *) Vdrive__PRTDSI__OE_SEL0) 
#define Vdrive_PRTDSI__OE_SEL1        (* (reg8 *) Vdrive__PRTDSI__OE_SEL1) 
/* Port Pin Output Select Registers */
#define Vdrive_PRTDSI__OUT_SEL0       (* (reg8 *) Vdrive__PRTDSI__OUT_SEL0) 
#define Vdrive_PRTDSI__OUT_SEL1       (* (reg8 *) Vdrive__PRTDSI__OUT_SEL1) 
/* Sync Output Enable Registers */
#define Vdrive_PRTDSI__SYNC_OUT       (* (reg8 *) Vdrive__PRTDSI__SYNC_OUT) 

/* SIO registers */
#if defined(Vdrive__SIO_CFG)
    #define Vdrive_SIO_HYST_EN        (* (reg8 *) Vdrive__SIO_HYST_EN)
    #define Vdrive_SIO_REG_HIFREQ     (* (reg8 *) Vdrive__SIO_REG_HIFREQ)
    #define Vdrive_SIO_CFG            (* (reg8 *) Vdrive__SIO_CFG)
    #define Vdrive_SIO_DIFF           (* (reg8 *) Vdrive__SIO_DIFF)
#endif /* (Vdrive__SIO_CFG) */

/* Interrupt Registers */
#if defined(Vdrive__INTSTAT)
    #define Vdrive_INTSTAT            (* (reg8 *) Vdrive__INTSTAT)
    #define Vdrive_SNAP               (* (reg8 *) Vdrive__SNAP)
    
	#define Vdrive_0_INTTYPE_REG 		(* (reg8 *) Vdrive__0__INTTYPE)
#endif /* (Vdrive__INTSTAT) */

#endif /* CY_PSOC5A... */

#endif /*  CY_PINS_Vdrive_H */


/* [] END OF FILE */

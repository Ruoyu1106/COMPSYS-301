/*******************************************************************************
* File Name: DBC.h  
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

#if !defined(CY_PINS_DBC_H) /* Pins DBC_H */
#define CY_PINS_DBC_H

#include "cytypes.h"
#include "cyfitter.h"
#include "cypins.h"
#include "DBC_aliases.h"

/* APIs are not generated for P15[7:6] */
#if !(CY_PSOC5A &&\
	 DBC__PORT == 15 && ((DBC__MASK & 0xC0) != 0))


/***************************************
*        Function Prototypes             
***************************************/    

/**
* \addtogroup group_general
* @{
*/
void    DBC_Write(uint8 value);
void    DBC_SetDriveMode(uint8 mode);
uint8   DBC_ReadDataReg(void);
uint8   DBC_Read(void);
void    DBC_SetInterruptMode(uint16 position, uint16 mode);
uint8   DBC_ClearInterrupt(void);
/** @} general */

/***************************************
*           API Constants        
***************************************/
/**
* \addtogroup group_constants
* @{
*/
    /** \addtogroup driveMode Drive mode constants
     * \brief Constants to be passed as "mode" parameter in the DBC_SetDriveMode() function.
     *  @{
     */
        #define DBC_DM_ALG_HIZ         PIN_DM_ALG_HIZ
        #define DBC_DM_DIG_HIZ         PIN_DM_DIG_HIZ
        #define DBC_DM_RES_UP          PIN_DM_RES_UP
        #define DBC_DM_RES_DWN         PIN_DM_RES_DWN
        #define DBC_DM_OD_LO           PIN_DM_OD_LO
        #define DBC_DM_OD_HI           PIN_DM_OD_HI
        #define DBC_DM_STRONG          PIN_DM_STRONG
        #define DBC_DM_RES_UPDWN       PIN_DM_RES_UPDWN
    /** @} driveMode */
/** @} group_constants */
    
/* Digital Port Constants */
#define DBC_MASK               DBC__MASK
#define DBC_SHIFT              DBC__SHIFT
#define DBC_WIDTH              1u

/* Interrupt constants */
#if defined(DBC__INTSTAT)
/**
* \addtogroup group_constants
* @{
*/
    /** \addtogroup intrMode Interrupt constants
     * \brief Constants to be passed as "mode" parameter in DBC_SetInterruptMode() function.
     *  @{
     */
        #define DBC_INTR_NONE      (uint16)(0x0000u)
        #define DBC_INTR_RISING    (uint16)(0x0001u)
        #define DBC_INTR_FALLING   (uint16)(0x0002u)
        #define DBC_INTR_BOTH      (uint16)(0x0003u) 
    /** @} intrMode */
/** @} group_constants */

    #define DBC_INTR_MASK      (0x01u) 
#endif /* (DBC__INTSTAT) */


/***************************************
*             Registers        
***************************************/

/* Main Port Registers */
/* Pin State */
#define DBC_PS                     (* (reg8 *) DBC__PS)
/* Data Register */
#define DBC_DR                     (* (reg8 *) DBC__DR)
/* Port Number */
#define DBC_PRT_NUM                (* (reg8 *) DBC__PRT) 
/* Connect to Analog Globals */                                                  
#define DBC_AG                     (* (reg8 *) DBC__AG)                       
/* Analog MUX bux enable */
#define DBC_AMUX                   (* (reg8 *) DBC__AMUX) 
/* Bidirectional Enable */                                                        
#define DBC_BIE                    (* (reg8 *) DBC__BIE)
/* Bit-mask for Aliased Register Access */
#define DBC_BIT_MASK               (* (reg8 *) DBC__BIT_MASK)
/* Bypass Enable */
#define DBC_BYP                    (* (reg8 *) DBC__BYP)
/* Port wide control signals */                                                   
#define DBC_CTL                    (* (reg8 *) DBC__CTL)
/* Drive Modes */
#define DBC_DM0                    (* (reg8 *) DBC__DM0) 
#define DBC_DM1                    (* (reg8 *) DBC__DM1)
#define DBC_DM2                    (* (reg8 *) DBC__DM2) 
/* Input Buffer Disable Override */
#define DBC_INP_DIS                (* (reg8 *) DBC__INP_DIS)
/* LCD Common or Segment Drive */
#define DBC_LCD_COM_SEG            (* (reg8 *) DBC__LCD_COM_SEG)
/* Enable Segment LCD */
#define DBC_LCD_EN                 (* (reg8 *) DBC__LCD_EN)
/* Slew Rate Control */
#define DBC_SLW                    (* (reg8 *) DBC__SLW)

/* DSI Port Registers */
/* Global DSI Select Register */
#define DBC_PRTDSI__CAPS_SEL       (* (reg8 *) DBC__PRTDSI__CAPS_SEL) 
/* Double Sync Enable */
#define DBC_PRTDSI__DBL_SYNC_IN    (* (reg8 *) DBC__PRTDSI__DBL_SYNC_IN) 
/* Output Enable Select Drive Strength */
#define DBC_PRTDSI__OE_SEL0        (* (reg8 *) DBC__PRTDSI__OE_SEL0) 
#define DBC_PRTDSI__OE_SEL1        (* (reg8 *) DBC__PRTDSI__OE_SEL1) 
/* Port Pin Output Select Registers */
#define DBC_PRTDSI__OUT_SEL0       (* (reg8 *) DBC__PRTDSI__OUT_SEL0) 
#define DBC_PRTDSI__OUT_SEL1       (* (reg8 *) DBC__PRTDSI__OUT_SEL1) 
/* Sync Output Enable Registers */
#define DBC_PRTDSI__SYNC_OUT       (* (reg8 *) DBC__PRTDSI__SYNC_OUT) 

/* SIO registers */
#if defined(DBC__SIO_CFG)
    #define DBC_SIO_HYST_EN        (* (reg8 *) DBC__SIO_HYST_EN)
    #define DBC_SIO_REG_HIFREQ     (* (reg8 *) DBC__SIO_REG_HIFREQ)
    #define DBC_SIO_CFG            (* (reg8 *) DBC__SIO_CFG)
    #define DBC_SIO_DIFF           (* (reg8 *) DBC__SIO_DIFF)
#endif /* (DBC__SIO_CFG) */

/* Interrupt Registers */
#if defined(DBC__INTSTAT)
    #define DBC_INTSTAT            (* (reg8 *) DBC__INTSTAT)
    #define DBC_SNAP               (* (reg8 *) DBC__SNAP)
    
	#define DBC_0_INTTYPE_REG 		(* (reg8 *) DBC__0__INTTYPE)
#endif /* (DBC__INTSTAT) */

#endif /* CY_PSOC5A... */

#endif /*  CY_PINS_DBC_H */


/* [] END OF FILE */

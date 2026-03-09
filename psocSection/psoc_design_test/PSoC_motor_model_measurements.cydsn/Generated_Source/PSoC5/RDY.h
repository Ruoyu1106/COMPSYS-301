/*******************************************************************************
* File Name: RDY.h  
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

#if !defined(CY_PINS_RDY_H) /* Pins RDY_H */
#define CY_PINS_RDY_H

#include "cytypes.h"
#include "cyfitter.h"
#include "cypins.h"
#include "RDY_aliases.h"

/* APIs are not generated for P15[7:6] */
#if !(CY_PSOC5A &&\
	 RDY__PORT == 15 && ((RDY__MASK & 0xC0) != 0))


/***************************************
*        Function Prototypes             
***************************************/    

/**
* \addtogroup group_general
* @{
*/
void    RDY_Write(uint8 value);
void    RDY_SetDriveMode(uint8 mode);
uint8   RDY_ReadDataReg(void);
uint8   RDY_Read(void);
void    RDY_SetInterruptMode(uint16 position, uint16 mode);
uint8   RDY_ClearInterrupt(void);
/** @} general */

/***************************************
*           API Constants        
***************************************/
/**
* \addtogroup group_constants
* @{
*/
    /** \addtogroup driveMode Drive mode constants
     * \brief Constants to be passed as "mode" parameter in the RDY_SetDriveMode() function.
     *  @{
     */
        #define RDY_DM_ALG_HIZ         PIN_DM_ALG_HIZ
        #define RDY_DM_DIG_HIZ         PIN_DM_DIG_HIZ
        #define RDY_DM_RES_UP          PIN_DM_RES_UP
        #define RDY_DM_RES_DWN         PIN_DM_RES_DWN
        #define RDY_DM_OD_LO           PIN_DM_OD_LO
        #define RDY_DM_OD_HI           PIN_DM_OD_HI
        #define RDY_DM_STRONG          PIN_DM_STRONG
        #define RDY_DM_RES_UPDWN       PIN_DM_RES_UPDWN
    /** @} driveMode */
/** @} group_constants */
    
/* Digital Port Constants */
#define RDY_MASK               RDY__MASK
#define RDY_SHIFT              RDY__SHIFT
#define RDY_WIDTH              1u

/* Interrupt constants */
#if defined(RDY__INTSTAT)
/**
* \addtogroup group_constants
* @{
*/
    /** \addtogroup intrMode Interrupt constants
     * \brief Constants to be passed as "mode" parameter in RDY_SetInterruptMode() function.
     *  @{
     */
        #define RDY_INTR_NONE      (uint16)(0x0000u)
        #define RDY_INTR_RISING    (uint16)(0x0001u)
        #define RDY_INTR_FALLING   (uint16)(0x0002u)
        #define RDY_INTR_BOTH      (uint16)(0x0003u) 
    /** @} intrMode */
/** @} group_constants */

    #define RDY_INTR_MASK      (0x01u) 
#endif /* (RDY__INTSTAT) */


/***************************************
*             Registers        
***************************************/

/* Main Port Registers */
/* Pin State */
#define RDY_PS                     (* (reg8 *) RDY__PS)
/* Data Register */
#define RDY_DR                     (* (reg8 *) RDY__DR)
/* Port Number */
#define RDY_PRT_NUM                (* (reg8 *) RDY__PRT) 
/* Connect to Analog Globals */                                                  
#define RDY_AG                     (* (reg8 *) RDY__AG)                       
/* Analog MUX bux enable */
#define RDY_AMUX                   (* (reg8 *) RDY__AMUX) 
/* Bidirectional Enable */                                                        
#define RDY_BIE                    (* (reg8 *) RDY__BIE)
/* Bit-mask for Aliased Register Access */
#define RDY_BIT_MASK               (* (reg8 *) RDY__BIT_MASK)
/* Bypass Enable */
#define RDY_BYP                    (* (reg8 *) RDY__BYP)
/* Port wide control signals */                                                   
#define RDY_CTL                    (* (reg8 *) RDY__CTL)
/* Drive Modes */
#define RDY_DM0                    (* (reg8 *) RDY__DM0) 
#define RDY_DM1                    (* (reg8 *) RDY__DM1)
#define RDY_DM2                    (* (reg8 *) RDY__DM2) 
/* Input Buffer Disable Override */
#define RDY_INP_DIS                (* (reg8 *) RDY__INP_DIS)
/* LCD Common or Segment Drive */
#define RDY_LCD_COM_SEG            (* (reg8 *) RDY__LCD_COM_SEG)
/* Enable Segment LCD */
#define RDY_LCD_EN                 (* (reg8 *) RDY__LCD_EN)
/* Slew Rate Control */
#define RDY_SLW                    (* (reg8 *) RDY__SLW)

/* DSI Port Registers */
/* Global DSI Select Register */
#define RDY_PRTDSI__CAPS_SEL       (* (reg8 *) RDY__PRTDSI__CAPS_SEL) 
/* Double Sync Enable */
#define RDY_PRTDSI__DBL_SYNC_IN    (* (reg8 *) RDY__PRTDSI__DBL_SYNC_IN) 
/* Output Enable Select Drive Strength */
#define RDY_PRTDSI__OE_SEL0        (* (reg8 *) RDY__PRTDSI__OE_SEL0) 
#define RDY_PRTDSI__OE_SEL1        (* (reg8 *) RDY__PRTDSI__OE_SEL1) 
/* Port Pin Output Select Registers */
#define RDY_PRTDSI__OUT_SEL0       (* (reg8 *) RDY__PRTDSI__OUT_SEL0) 
#define RDY_PRTDSI__OUT_SEL1       (* (reg8 *) RDY__PRTDSI__OUT_SEL1) 
/* Sync Output Enable Registers */
#define RDY_PRTDSI__SYNC_OUT       (* (reg8 *) RDY__PRTDSI__SYNC_OUT) 

/* SIO registers */
#if defined(RDY__SIO_CFG)
    #define RDY_SIO_HYST_EN        (* (reg8 *) RDY__SIO_HYST_EN)
    #define RDY_SIO_REG_HIFREQ     (* (reg8 *) RDY__SIO_REG_HIFREQ)
    #define RDY_SIO_CFG            (* (reg8 *) RDY__SIO_CFG)
    #define RDY_SIO_DIFF           (* (reg8 *) RDY__SIO_DIFF)
#endif /* (RDY__SIO_CFG) */

/* Interrupt Registers */
#if defined(RDY__INTSTAT)
    #define RDY_INTSTAT            (* (reg8 *) RDY__INTSTAT)
    #define RDY_SNAP               (* (reg8 *) RDY__SNAP)
    
	#define RDY_0_INTTYPE_REG 		(* (reg8 *) RDY__0__INTTYPE)
#endif /* (RDY__INTSTAT) */

#endif /* CY_PSOC5A... */

#endif /*  CY_PINS_RDY_H */


/* [] END OF FILE */

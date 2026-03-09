/*******************************************************************************
* File Name: VI.h  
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

#if !defined(CY_PINS_VI_H) /* Pins VI_H */
#define CY_PINS_VI_H

#include "cytypes.h"
#include "cyfitter.h"
#include "cypins.h"
#include "VI_aliases.h"

/* APIs are not generated for P15[7:6] */
#if !(CY_PSOC5A &&\
	 VI__PORT == 15 && ((VI__MASK & 0xC0) != 0))


/***************************************
*        Function Prototypes             
***************************************/    

/**
* \addtogroup group_general
* @{
*/
void    VI_Write(uint8 value);
void    VI_SetDriveMode(uint8 mode);
uint8   VI_ReadDataReg(void);
uint8   VI_Read(void);
void    VI_SetInterruptMode(uint16 position, uint16 mode);
uint8   VI_ClearInterrupt(void);
/** @} general */

/***************************************
*           API Constants        
***************************************/
/**
* \addtogroup group_constants
* @{
*/
    /** \addtogroup driveMode Drive mode constants
     * \brief Constants to be passed as "mode" parameter in the VI_SetDriveMode() function.
     *  @{
     */
        #define VI_DM_ALG_HIZ         PIN_DM_ALG_HIZ
        #define VI_DM_DIG_HIZ         PIN_DM_DIG_HIZ
        #define VI_DM_RES_UP          PIN_DM_RES_UP
        #define VI_DM_RES_DWN         PIN_DM_RES_DWN
        #define VI_DM_OD_LO           PIN_DM_OD_LO
        #define VI_DM_OD_HI           PIN_DM_OD_HI
        #define VI_DM_STRONG          PIN_DM_STRONG
        #define VI_DM_RES_UPDWN       PIN_DM_RES_UPDWN
    /** @} driveMode */
/** @} group_constants */
    
/* Digital Port Constants */
#define VI_MASK               VI__MASK
#define VI_SHIFT              VI__SHIFT
#define VI_WIDTH              1u

/* Interrupt constants */
#if defined(VI__INTSTAT)
/**
* \addtogroup group_constants
* @{
*/
    /** \addtogroup intrMode Interrupt constants
     * \brief Constants to be passed as "mode" parameter in VI_SetInterruptMode() function.
     *  @{
     */
        #define VI_INTR_NONE      (uint16)(0x0000u)
        #define VI_INTR_RISING    (uint16)(0x0001u)
        #define VI_INTR_FALLING   (uint16)(0x0002u)
        #define VI_INTR_BOTH      (uint16)(0x0003u) 
    /** @} intrMode */
/** @} group_constants */

    #define VI_INTR_MASK      (0x01u) 
#endif /* (VI__INTSTAT) */


/***************************************
*             Registers        
***************************************/

/* Main Port Registers */
/* Pin State */
#define VI_PS                     (* (reg8 *) VI__PS)
/* Data Register */
#define VI_DR                     (* (reg8 *) VI__DR)
/* Port Number */
#define VI_PRT_NUM                (* (reg8 *) VI__PRT) 
/* Connect to Analog Globals */                                                  
#define VI_AG                     (* (reg8 *) VI__AG)                       
/* Analog MUX bux enable */
#define VI_AMUX                   (* (reg8 *) VI__AMUX) 
/* Bidirectional Enable */                                                        
#define VI_BIE                    (* (reg8 *) VI__BIE)
/* Bit-mask for Aliased Register Access */
#define VI_BIT_MASK               (* (reg8 *) VI__BIT_MASK)
/* Bypass Enable */
#define VI_BYP                    (* (reg8 *) VI__BYP)
/* Port wide control signals */                                                   
#define VI_CTL                    (* (reg8 *) VI__CTL)
/* Drive Modes */
#define VI_DM0                    (* (reg8 *) VI__DM0) 
#define VI_DM1                    (* (reg8 *) VI__DM1)
#define VI_DM2                    (* (reg8 *) VI__DM2) 
/* Input Buffer Disable Override */
#define VI_INP_DIS                (* (reg8 *) VI__INP_DIS)
/* LCD Common or Segment Drive */
#define VI_LCD_COM_SEG            (* (reg8 *) VI__LCD_COM_SEG)
/* Enable Segment LCD */
#define VI_LCD_EN                 (* (reg8 *) VI__LCD_EN)
/* Slew Rate Control */
#define VI_SLW                    (* (reg8 *) VI__SLW)

/* DSI Port Registers */
/* Global DSI Select Register */
#define VI_PRTDSI__CAPS_SEL       (* (reg8 *) VI__PRTDSI__CAPS_SEL) 
/* Double Sync Enable */
#define VI_PRTDSI__DBL_SYNC_IN    (* (reg8 *) VI__PRTDSI__DBL_SYNC_IN) 
/* Output Enable Select Drive Strength */
#define VI_PRTDSI__OE_SEL0        (* (reg8 *) VI__PRTDSI__OE_SEL0) 
#define VI_PRTDSI__OE_SEL1        (* (reg8 *) VI__PRTDSI__OE_SEL1) 
/* Port Pin Output Select Registers */
#define VI_PRTDSI__OUT_SEL0       (* (reg8 *) VI__PRTDSI__OUT_SEL0) 
#define VI_PRTDSI__OUT_SEL1       (* (reg8 *) VI__PRTDSI__OUT_SEL1) 
/* Sync Output Enable Registers */
#define VI_PRTDSI__SYNC_OUT       (* (reg8 *) VI__PRTDSI__SYNC_OUT) 

/* SIO registers */
#if defined(VI__SIO_CFG)
    #define VI_SIO_HYST_EN        (* (reg8 *) VI__SIO_HYST_EN)
    #define VI_SIO_REG_HIFREQ     (* (reg8 *) VI__SIO_REG_HIFREQ)
    #define VI_SIO_CFG            (* (reg8 *) VI__SIO_CFG)
    #define VI_SIO_DIFF           (* (reg8 *) VI__SIO_DIFF)
#endif /* (VI__SIO_CFG) */

/* Interrupt Registers */
#if defined(VI__INTSTAT)
    #define VI_INTSTAT            (* (reg8 *) VI__INTSTAT)
    #define VI_SNAP               (* (reg8 *) VI__SNAP)
    
	#define VI_0_INTTYPE_REG 		(* (reg8 *) VI__0__INTTYPE)
#endif /* (VI__INTSTAT) */

#endif /* CY_PSOC5A... */

#endif /*  CY_PINS_VI_H */


/* [] END OF FILE */

/*******************************************************************************
* File Name: VGND_EXT.h  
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

#if !defined(CY_PINS_VGND_EXT_H) /* Pins VGND_EXT_H */
#define CY_PINS_VGND_EXT_H

#include "cytypes.h"
#include "cyfitter.h"
#include "cypins.h"
#include "VGND_EXT_aliases.h"

/* APIs are not generated for P15[7:6] */
#if !(CY_PSOC5A &&\
	 VGND_EXT__PORT == 15 && ((VGND_EXT__MASK & 0xC0) != 0))


/***************************************
*        Function Prototypes             
***************************************/    

/**
* \addtogroup group_general
* @{
*/
void    VGND_EXT_Write(uint8 value);
void    VGND_EXT_SetDriveMode(uint8 mode);
uint8   VGND_EXT_ReadDataReg(void);
uint8   VGND_EXT_Read(void);
void    VGND_EXT_SetInterruptMode(uint16 position, uint16 mode);
uint8   VGND_EXT_ClearInterrupt(void);
/** @} general */

/***************************************
*           API Constants        
***************************************/
/**
* \addtogroup group_constants
* @{
*/
    /** \addtogroup driveMode Drive mode constants
     * \brief Constants to be passed as "mode" parameter in the VGND_EXT_SetDriveMode() function.
     *  @{
     */
        #define VGND_EXT_DM_ALG_HIZ         PIN_DM_ALG_HIZ
        #define VGND_EXT_DM_DIG_HIZ         PIN_DM_DIG_HIZ
        #define VGND_EXT_DM_RES_UP          PIN_DM_RES_UP
        #define VGND_EXT_DM_RES_DWN         PIN_DM_RES_DWN
        #define VGND_EXT_DM_OD_LO           PIN_DM_OD_LO
        #define VGND_EXT_DM_OD_HI           PIN_DM_OD_HI
        #define VGND_EXT_DM_STRONG          PIN_DM_STRONG
        #define VGND_EXT_DM_RES_UPDWN       PIN_DM_RES_UPDWN
    /** @} driveMode */
/** @} group_constants */
    
/* Digital Port Constants */
#define VGND_EXT_MASK               VGND_EXT__MASK
#define VGND_EXT_SHIFT              VGND_EXT__SHIFT
#define VGND_EXT_WIDTH              1u

/* Interrupt constants */
#if defined(VGND_EXT__INTSTAT)
/**
* \addtogroup group_constants
* @{
*/
    /** \addtogroup intrMode Interrupt constants
     * \brief Constants to be passed as "mode" parameter in VGND_EXT_SetInterruptMode() function.
     *  @{
     */
        #define VGND_EXT_INTR_NONE      (uint16)(0x0000u)
        #define VGND_EXT_INTR_RISING    (uint16)(0x0001u)
        #define VGND_EXT_INTR_FALLING   (uint16)(0x0002u)
        #define VGND_EXT_INTR_BOTH      (uint16)(0x0003u) 
    /** @} intrMode */
/** @} group_constants */

    #define VGND_EXT_INTR_MASK      (0x01u) 
#endif /* (VGND_EXT__INTSTAT) */


/***************************************
*             Registers        
***************************************/

/* Main Port Registers */
/* Pin State */
#define VGND_EXT_PS                     (* (reg8 *) VGND_EXT__PS)
/* Data Register */
#define VGND_EXT_DR                     (* (reg8 *) VGND_EXT__DR)
/* Port Number */
#define VGND_EXT_PRT_NUM                (* (reg8 *) VGND_EXT__PRT) 
/* Connect to Analog Globals */                                                  
#define VGND_EXT_AG                     (* (reg8 *) VGND_EXT__AG)                       
/* Analog MUX bux enable */
#define VGND_EXT_AMUX                   (* (reg8 *) VGND_EXT__AMUX) 
/* Bidirectional Enable */                                                        
#define VGND_EXT_BIE                    (* (reg8 *) VGND_EXT__BIE)
/* Bit-mask for Aliased Register Access */
#define VGND_EXT_BIT_MASK               (* (reg8 *) VGND_EXT__BIT_MASK)
/* Bypass Enable */
#define VGND_EXT_BYP                    (* (reg8 *) VGND_EXT__BYP)
/* Port wide control signals */                                                   
#define VGND_EXT_CTL                    (* (reg8 *) VGND_EXT__CTL)
/* Drive Modes */
#define VGND_EXT_DM0                    (* (reg8 *) VGND_EXT__DM0) 
#define VGND_EXT_DM1                    (* (reg8 *) VGND_EXT__DM1)
#define VGND_EXT_DM2                    (* (reg8 *) VGND_EXT__DM2) 
/* Input Buffer Disable Override */
#define VGND_EXT_INP_DIS                (* (reg8 *) VGND_EXT__INP_DIS)
/* LCD Common or Segment Drive */
#define VGND_EXT_LCD_COM_SEG            (* (reg8 *) VGND_EXT__LCD_COM_SEG)
/* Enable Segment LCD */
#define VGND_EXT_LCD_EN                 (* (reg8 *) VGND_EXT__LCD_EN)
/* Slew Rate Control */
#define VGND_EXT_SLW                    (* (reg8 *) VGND_EXT__SLW)

/* DSI Port Registers */
/* Global DSI Select Register */
#define VGND_EXT_PRTDSI__CAPS_SEL       (* (reg8 *) VGND_EXT__PRTDSI__CAPS_SEL) 
/* Double Sync Enable */
#define VGND_EXT_PRTDSI__DBL_SYNC_IN    (* (reg8 *) VGND_EXT__PRTDSI__DBL_SYNC_IN) 
/* Output Enable Select Drive Strength */
#define VGND_EXT_PRTDSI__OE_SEL0        (* (reg8 *) VGND_EXT__PRTDSI__OE_SEL0) 
#define VGND_EXT_PRTDSI__OE_SEL1        (* (reg8 *) VGND_EXT__PRTDSI__OE_SEL1) 
/* Port Pin Output Select Registers */
#define VGND_EXT_PRTDSI__OUT_SEL0       (* (reg8 *) VGND_EXT__PRTDSI__OUT_SEL0) 
#define VGND_EXT_PRTDSI__OUT_SEL1       (* (reg8 *) VGND_EXT__PRTDSI__OUT_SEL1) 
/* Sync Output Enable Registers */
#define VGND_EXT_PRTDSI__SYNC_OUT       (* (reg8 *) VGND_EXT__PRTDSI__SYNC_OUT) 

/* SIO registers */
#if defined(VGND_EXT__SIO_CFG)
    #define VGND_EXT_SIO_HYST_EN        (* (reg8 *) VGND_EXT__SIO_HYST_EN)
    #define VGND_EXT_SIO_REG_HIFREQ     (* (reg8 *) VGND_EXT__SIO_REG_HIFREQ)
    #define VGND_EXT_SIO_CFG            (* (reg8 *) VGND_EXT__SIO_CFG)
    #define VGND_EXT_SIO_DIFF           (* (reg8 *) VGND_EXT__SIO_DIFF)
#endif /* (VGND_EXT__SIO_CFG) */

/* Interrupt Registers */
#if defined(VGND_EXT__INTSTAT)
    #define VGND_EXT_INTSTAT            (* (reg8 *) VGND_EXT__INTSTAT)
    #define VGND_EXT_SNAP               (* (reg8 *) VGND_EXT__SNAP)
    
	#define VGND_EXT_0_INTTYPE_REG 		(* (reg8 *) VGND_EXT__0__INTTYPE)
#endif /* (VGND_EXT__INTSTAT) */

#endif /* CY_PSOC5A... */

#endif /*  CY_PINS_VGND_EXT_H */


/* [] END OF FILE */

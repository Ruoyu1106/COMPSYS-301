/*******************************************************************************
* File Name: CurrentSense_theACLK.h
* Version 2.20
*
*  Description:
*   Provides the function and constant definitions for the clock component.
*
*  Note:
*
********************************************************************************
* Copyright 2008-2012, Cypress Semiconductor Corporation.  All rights reserved.
* You may use this file only in accordance with the license, terms, conditions, 
* disclaimers, and limitations in the end user license agreement accompanying 
* the software package with which this file was provided.
*******************************************************************************/

#if !defined(CY_CLOCK_CurrentSense_theACLK_H)
#define CY_CLOCK_CurrentSense_theACLK_H

#include <cytypes.h>
#include <cyfitter.h>


/***************************************
* Conditional Compilation Parameters
***************************************/

/* Check to see if required defines such as CY_PSOC5LP are available */
/* They are defined starting with cy_boot v3.0 */
#if !defined (CY_PSOC5LP)
    #error Component cy_clock_v2_20 requires cy_boot v3.0 or later
#endif /* (CY_PSOC5LP) */


/***************************************
*        Function Prototypes
***************************************/

void CurrentSense_theACLK_Start(void) ;
void CurrentSense_theACLK_Stop(void) ;

#if(CY_PSOC3 || CY_PSOC5LP)
void CurrentSense_theACLK_StopBlock(void) ;
#endif /* (CY_PSOC3 || CY_PSOC5LP) */

void CurrentSense_theACLK_StandbyPower(uint8 state) ;
void CurrentSense_theACLK_SetDividerRegister(uint16 clkDivider, uint8 restart) 
                                ;
uint16 CurrentSense_theACLK_GetDividerRegister(void) ;
void CurrentSense_theACLK_SetModeRegister(uint8 modeBitMask) ;
void CurrentSense_theACLK_ClearModeRegister(uint8 modeBitMask) ;
uint8 CurrentSense_theACLK_GetModeRegister(void) ;
void CurrentSense_theACLK_SetSourceRegister(uint8 clkSource) ;
uint8 CurrentSense_theACLK_GetSourceRegister(void) ;
#if defined(CurrentSense_theACLK__CFG3)
void CurrentSense_theACLK_SetPhaseRegister(uint8 clkPhase) ;
uint8 CurrentSense_theACLK_GetPhaseRegister(void) ;
#endif /* defined(CurrentSense_theACLK__CFG3) */

#define CurrentSense_theACLK_Enable()                       CurrentSense_theACLK_Start()
#define CurrentSense_theACLK_Disable()                      CurrentSense_theACLK_Stop()
#define CurrentSense_theACLK_SetDivider(clkDivider)         CurrentSense_theACLK_SetDividerRegister(clkDivider, 1u)
#define CurrentSense_theACLK_SetDividerValue(clkDivider)    CurrentSense_theACLK_SetDividerRegister((clkDivider) - 1u, 1u)
#define CurrentSense_theACLK_SetMode(clkMode)               CurrentSense_theACLK_SetModeRegister(clkMode)
#define CurrentSense_theACLK_SetSource(clkSource)           CurrentSense_theACLK_SetSourceRegister(clkSource)
#if defined(CurrentSense_theACLK__CFG3)
#define CurrentSense_theACLK_SetPhase(clkPhase)             CurrentSense_theACLK_SetPhaseRegister(clkPhase)
#define CurrentSense_theACLK_SetPhaseValue(clkPhase)        CurrentSense_theACLK_SetPhaseRegister((clkPhase) + 1u)
#endif /* defined(CurrentSense_theACLK__CFG3) */


/***************************************
*             Registers
***************************************/

/* Register to enable or disable the clock */
#define CurrentSense_theACLK_CLKEN              (* (reg8 *) CurrentSense_theACLK__PM_ACT_CFG)
#define CurrentSense_theACLK_CLKEN_PTR          ((reg8 *) CurrentSense_theACLK__PM_ACT_CFG)

/* Register to enable or disable the clock */
#define CurrentSense_theACLK_CLKSTBY            (* (reg8 *) CurrentSense_theACLK__PM_STBY_CFG)
#define CurrentSense_theACLK_CLKSTBY_PTR        ((reg8 *) CurrentSense_theACLK__PM_STBY_CFG)

/* Clock LSB divider configuration register. */
#define CurrentSense_theACLK_DIV_LSB            (* (reg8 *) CurrentSense_theACLK__CFG0)
#define CurrentSense_theACLK_DIV_LSB_PTR        ((reg8 *) CurrentSense_theACLK__CFG0)
#define CurrentSense_theACLK_DIV_PTR            ((reg16 *) CurrentSense_theACLK__CFG0)

/* Clock MSB divider configuration register. */
#define CurrentSense_theACLK_DIV_MSB            (* (reg8 *) CurrentSense_theACLK__CFG1)
#define CurrentSense_theACLK_DIV_MSB_PTR        ((reg8 *) CurrentSense_theACLK__CFG1)

/* Mode and source configuration register */
#define CurrentSense_theACLK_MOD_SRC            (* (reg8 *) CurrentSense_theACLK__CFG2)
#define CurrentSense_theACLK_MOD_SRC_PTR        ((reg8 *) CurrentSense_theACLK__CFG2)

#if defined(CurrentSense_theACLK__CFG3)
/* Analog clock phase configuration register */
#define CurrentSense_theACLK_PHASE              (* (reg8 *) CurrentSense_theACLK__CFG3)
#define CurrentSense_theACLK_PHASE_PTR          ((reg8 *) CurrentSense_theACLK__CFG3)
#endif /* defined(CurrentSense_theACLK__CFG3) */


/**************************************
*       Register Constants
**************************************/

/* Power manager register masks */
#define CurrentSense_theACLK_CLKEN_MASK         CurrentSense_theACLK__PM_ACT_MSK
#define CurrentSense_theACLK_CLKSTBY_MASK       CurrentSense_theACLK__PM_STBY_MSK

/* CFG2 field masks */
#define CurrentSense_theACLK_SRC_SEL_MSK        CurrentSense_theACLK__CFG2_SRC_SEL_MASK
#define CurrentSense_theACLK_MODE_MASK          (~(CurrentSense_theACLK_SRC_SEL_MSK))

#if defined(CurrentSense_theACLK__CFG3)
/* CFG3 phase mask */
#define CurrentSense_theACLK_PHASE_MASK         CurrentSense_theACLK__CFG3_PHASE_DLY_MASK
#endif /* defined(CurrentSense_theACLK__CFG3) */

#endif /* CY_CLOCK_CurrentSense_theACLK_H */


/* [] END OF FILE */

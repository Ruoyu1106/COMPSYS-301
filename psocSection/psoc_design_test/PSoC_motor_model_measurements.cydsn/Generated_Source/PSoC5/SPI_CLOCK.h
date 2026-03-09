/*******************************************************************************
* File Name: SPI_CLOCK.h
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

#if !defined(CY_CLOCK_SPI_CLOCK_H)
#define CY_CLOCK_SPI_CLOCK_H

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

void SPI_CLOCK_Start(void) ;
void SPI_CLOCK_Stop(void) ;

#if(CY_PSOC3 || CY_PSOC5LP)
void SPI_CLOCK_StopBlock(void) ;
#endif /* (CY_PSOC3 || CY_PSOC5LP) */

void SPI_CLOCK_StandbyPower(uint8 state) ;
void SPI_CLOCK_SetDividerRegister(uint16 clkDivider, uint8 restart) 
                                ;
uint16 SPI_CLOCK_GetDividerRegister(void) ;
void SPI_CLOCK_SetModeRegister(uint8 modeBitMask) ;
void SPI_CLOCK_ClearModeRegister(uint8 modeBitMask) ;
uint8 SPI_CLOCK_GetModeRegister(void) ;
void SPI_CLOCK_SetSourceRegister(uint8 clkSource) ;
uint8 SPI_CLOCK_GetSourceRegister(void) ;
#if defined(SPI_CLOCK__CFG3)
void SPI_CLOCK_SetPhaseRegister(uint8 clkPhase) ;
uint8 SPI_CLOCK_GetPhaseRegister(void) ;
#endif /* defined(SPI_CLOCK__CFG3) */

#define SPI_CLOCK_Enable()                       SPI_CLOCK_Start()
#define SPI_CLOCK_Disable()                      SPI_CLOCK_Stop()
#define SPI_CLOCK_SetDivider(clkDivider)         SPI_CLOCK_SetDividerRegister(clkDivider, 1u)
#define SPI_CLOCK_SetDividerValue(clkDivider)    SPI_CLOCK_SetDividerRegister((clkDivider) - 1u, 1u)
#define SPI_CLOCK_SetMode(clkMode)               SPI_CLOCK_SetModeRegister(clkMode)
#define SPI_CLOCK_SetSource(clkSource)           SPI_CLOCK_SetSourceRegister(clkSource)
#if defined(SPI_CLOCK__CFG3)
#define SPI_CLOCK_SetPhase(clkPhase)             SPI_CLOCK_SetPhaseRegister(clkPhase)
#define SPI_CLOCK_SetPhaseValue(clkPhase)        SPI_CLOCK_SetPhaseRegister((clkPhase) + 1u)
#endif /* defined(SPI_CLOCK__CFG3) */


/***************************************
*             Registers
***************************************/

/* Register to enable or disable the clock */
#define SPI_CLOCK_CLKEN              (* (reg8 *) SPI_CLOCK__PM_ACT_CFG)
#define SPI_CLOCK_CLKEN_PTR          ((reg8 *) SPI_CLOCK__PM_ACT_CFG)

/* Register to enable or disable the clock */
#define SPI_CLOCK_CLKSTBY            (* (reg8 *) SPI_CLOCK__PM_STBY_CFG)
#define SPI_CLOCK_CLKSTBY_PTR        ((reg8 *) SPI_CLOCK__PM_STBY_CFG)

/* Clock LSB divider configuration register. */
#define SPI_CLOCK_DIV_LSB            (* (reg8 *) SPI_CLOCK__CFG0)
#define SPI_CLOCK_DIV_LSB_PTR        ((reg8 *) SPI_CLOCK__CFG0)
#define SPI_CLOCK_DIV_PTR            ((reg16 *) SPI_CLOCK__CFG0)

/* Clock MSB divider configuration register. */
#define SPI_CLOCK_DIV_MSB            (* (reg8 *) SPI_CLOCK__CFG1)
#define SPI_CLOCK_DIV_MSB_PTR        ((reg8 *) SPI_CLOCK__CFG1)

/* Mode and source configuration register */
#define SPI_CLOCK_MOD_SRC            (* (reg8 *) SPI_CLOCK__CFG2)
#define SPI_CLOCK_MOD_SRC_PTR        ((reg8 *) SPI_CLOCK__CFG2)

#if defined(SPI_CLOCK__CFG3)
/* Analog clock phase configuration register */
#define SPI_CLOCK_PHASE              (* (reg8 *) SPI_CLOCK__CFG3)
#define SPI_CLOCK_PHASE_PTR          ((reg8 *) SPI_CLOCK__CFG3)
#endif /* defined(SPI_CLOCK__CFG3) */


/**************************************
*       Register Constants
**************************************/

/* Power manager register masks */
#define SPI_CLOCK_CLKEN_MASK         SPI_CLOCK__PM_ACT_MSK
#define SPI_CLOCK_CLKSTBY_MASK       SPI_CLOCK__PM_STBY_MSK

/* CFG2 field masks */
#define SPI_CLOCK_SRC_SEL_MSK        SPI_CLOCK__CFG2_SRC_SEL_MASK
#define SPI_CLOCK_MODE_MASK          (~(SPI_CLOCK_SRC_SEL_MSK))

#if defined(SPI_CLOCK__CFG3)
/* CFG3 phase mask */
#define SPI_CLOCK_PHASE_MASK         SPI_CLOCK__CFG3_PHASE_DLY_MASK
#endif /* defined(SPI_CLOCK__CFG3) */

#endif /* CY_CLOCK_SPI_CLOCK_H */


/* [] END OF FILE */

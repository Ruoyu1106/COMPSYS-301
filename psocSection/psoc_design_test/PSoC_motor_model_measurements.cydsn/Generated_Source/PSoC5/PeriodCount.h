/*******************************************************************************
* File Name: PeriodCount.h
* Version 2.80
*
*  Description:
*     Contains the function prototypes and constants available to the timer
*     user module.
*
*   Note:
*     None
*
********************************************************************************
* Copyright 2008-2017, Cypress Semiconductor Corporation.  All rights reserved.
* You may use this file only in accordance with the license, terms, conditions,
* disclaimers, and limitations in the end user license agreement accompanying
* the software package with which this file was provided.
********************************************************************************/

#if !defined(CY_TIMER_PeriodCount_H)
#define CY_TIMER_PeriodCount_H

#include "cytypes.h"
#include "cyfitter.h"
#include "CyLib.h" /* For CyEnterCriticalSection() and CyExitCriticalSection() functions */

extern uint8 PeriodCount_initVar;

/* Check to see if required defines such as CY_PSOC5LP are available */
/* They are defined starting with cy_boot v3.0 */
#if !defined (CY_PSOC5LP)
    #error Component Timer_v2_80 requires cy_boot v3.0 or later
#endif /* (CY_ PSOC5LP) */


/**************************************
*           Parameter Defaults
**************************************/

#define PeriodCount_Resolution                 24u
#define PeriodCount_UsingFixedFunction         0u
#define PeriodCount_UsingHWCaptureCounter      0u
#define PeriodCount_SoftwareCaptureMode        0u
#define PeriodCount_SoftwareTriggerMode        0u
#define PeriodCount_UsingHWEnable              1u
#define PeriodCount_EnableTriggerMode          0u
#define PeriodCount_InterruptOnCaptureCount    0u
#define PeriodCount_RunModeUsed                0u
#define PeriodCount_ControlRegRemoved          0u

#if defined(PeriodCount_TimerUDB_sCTRLReg_SyncCtl_ctrlreg__CONTROL_REG)
    #define PeriodCount_UDB_CONTROL_REG_REMOVED            (0u)
#elif  (PeriodCount_UsingFixedFunction)
    #define PeriodCount_UDB_CONTROL_REG_REMOVED            (0u)
#else 
    #define PeriodCount_UDB_CONTROL_REG_REMOVED            (1u)
#endif /* End PeriodCount_TimerUDB_sCTRLReg_SyncCtl_ctrlreg__CONTROL_REG */


/***************************************
*       Type defines
***************************************/


/**************************************************************************
 * Sleep Wakeup Backup structure for Timer Component
 *************************************************************************/
typedef struct
{
    uint8 TimerEnableState;
    #if(!PeriodCount_UsingFixedFunction)

        uint32 TimerUdb;
        uint8 InterruptMaskValue;
        #if (PeriodCount_UsingHWCaptureCounter)
            uint8 TimerCaptureCounter;
        #endif /* variable declarations for backing up non retention registers in CY_UDB_V1 */

        #if (!PeriodCount_UDB_CONTROL_REG_REMOVED)
            uint8 TimerControlRegister;
        #endif /* variable declaration for backing up enable state of the Timer */
    #endif /* define backup variables only for UDB implementation. Fixed function registers are all retention */

}PeriodCount_backupStruct;


/***************************************
*       Function Prototypes
***************************************/

void    PeriodCount_Start(void) ;
void    PeriodCount_Stop(void) ;

void    PeriodCount_SetInterruptMode(uint8 interruptMode) ;
uint8   PeriodCount_ReadStatusRegister(void) ;
/* Deprecated function. Do not use this in future. Retained for backward compatibility */
#define PeriodCount_GetInterruptSource() PeriodCount_ReadStatusRegister()

#if(!PeriodCount_UDB_CONTROL_REG_REMOVED)
    uint8   PeriodCount_ReadControlRegister(void) ;
    void    PeriodCount_WriteControlRegister(uint8 control) ;
#endif /* (!PeriodCount_UDB_CONTROL_REG_REMOVED) */

uint32  PeriodCount_ReadPeriod(void) ;
void    PeriodCount_WritePeriod(uint32 period) ;
uint32  PeriodCount_ReadCounter(void) ;
void    PeriodCount_WriteCounter(uint32 counter) ;
uint32  PeriodCount_ReadCapture(void) ;
void    PeriodCount_SoftwareCapture(void) ;

#if(!PeriodCount_UsingFixedFunction) /* UDB Prototypes */
    #if (PeriodCount_SoftwareCaptureMode)
        void    PeriodCount_SetCaptureMode(uint8 captureMode) ;
    #endif /* (!PeriodCount_UsingFixedFunction) */

    #if (PeriodCount_SoftwareTriggerMode)
        void    PeriodCount_SetTriggerMode(uint8 triggerMode) ;
    #endif /* (PeriodCount_SoftwareTriggerMode) */

    #if (PeriodCount_EnableTriggerMode)
        void    PeriodCount_EnableTrigger(void) ;
        void    PeriodCount_DisableTrigger(void) ;
    #endif /* (PeriodCount_EnableTriggerMode) */


    #if(PeriodCount_InterruptOnCaptureCount)
        void    PeriodCount_SetInterruptCount(uint8 interruptCount) ;
    #endif /* (PeriodCount_InterruptOnCaptureCount) */

    #if (PeriodCount_UsingHWCaptureCounter)
        void    PeriodCount_SetCaptureCount(uint8 captureCount) ;
        uint8   PeriodCount_ReadCaptureCount(void) ;
    #endif /* (PeriodCount_UsingHWCaptureCounter) */

    void PeriodCount_ClearFIFO(void) ;
#endif /* UDB Prototypes */

/* Sleep Retention APIs */
void PeriodCount_Init(void)          ;
void PeriodCount_Enable(void)        ;
void PeriodCount_SaveConfig(void)    ;
void PeriodCount_RestoreConfig(void) ;
void PeriodCount_Sleep(void)         ;
void PeriodCount_Wakeup(void)        ;


/***************************************
*   Enumerated Types and Parameters
***************************************/

/* Enumerated Type B_Timer__CaptureModes, Used in Capture Mode */
#define PeriodCount__B_TIMER__CM_NONE 0
#define PeriodCount__B_TIMER__CM_RISINGEDGE 1
#define PeriodCount__B_TIMER__CM_FALLINGEDGE 2
#define PeriodCount__B_TIMER__CM_EITHEREDGE 3
#define PeriodCount__B_TIMER__CM_SOFTWARE 4



/* Enumerated Type B_Timer__TriggerModes, Used in Trigger Mode */
#define PeriodCount__B_TIMER__TM_NONE 0x00u
#define PeriodCount__B_TIMER__TM_RISINGEDGE 0x04u
#define PeriodCount__B_TIMER__TM_FALLINGEDGE 0x08u
#define PeriodCount__B_TIMER__TM_EITHEREDGE 0x0Cu
#define PeriodCount__B_TIMER__TM_SOFTWARE 0x10u


/***************************************
*    Initialial Parameter Constants
***************************************/

#define PeriodCount_INIT_PERIOD             6399u
#define PeriodCount_INIT_CAPTURE_MODE       ((uint8)((uint8)0u << PeriodCount_CTRL_CAP_MODE_SHIFT))
#define PeriodCount_INIT_TRIGGER_MODE       ((uint8)((uint8)0u << PeriodCount_CTRL_TRIG_MODE_SHIFT))
#if (PeriodCount_UsingFixedFunction)
    #define PeriodCount_INIT_INTERRUPT_MODE (((uint8)((uint8)0u << PeriodCount_STATUS_TC_INT_MASK_SHIFT)) | \
                                                  ((uint8)((uint8)0 << PeriodCount_STATUS_CAPTURE_INT_MASK_SHIFT)))
#else
    #define PeriodCount_INIT_INTERRUPT_MODE (((uint8)((uint8)0u << PeriodCount_STATUS_TC_INT_MASK_SHIFT)) | \
                                                 ((uint8)((uint8)0 << PeriodCount_STATUS_CAPTURE_INT_MASK_SHIFT)) | \
                                                 ((uint8)((uint8)0 << PeriodCount_STATUS_FIFOFULL_INT_MASK_SHIFT)))
#endif /* (PeriodCount_UsingFixedFunction) */
#define PeriodCount_INIT_CAPTURE_COUNT      (3u)
#define PeriodCount_INIT_INT_CAPTURE_COUNT  ((uint8)((uint8)(1u - 1u) << PeriodCount_CTRL_INTCNT_SHIFT))


/***************************************
*           Registers
***************************************/

#if (PeriodCount_UsingFixedFunction) /* Implementation Specific Registers and Register Constants */


    /***************************************
    *    Fixed Function Registers
    ***************************************/

    #define PeriodCount_STATUS         (*(reg8 *) PeriodCount_TimerHW__SR0 )
    /* In Fixed Function Block Status and Mask are the same register */
    #define PeriodCount_STATUS_MASK    (*(reg8 *) PeriodCount_TimerHW__SR0 )
    #define PeriodCount_CONTROL        (*(reg8 *) PeriodCount_TimerHW__CFG0)
    #define PeriodCount_CONTROL2       (*(reg8 *) PeriodCount_TimerHW__CFG1)
    #define PeriodCount_CONTROL2_PTR   ( (reg8 *) PeriodCount_TimerHW__CFG1)
    #define PeriodCount_RT1            (*(reg8 *) PeriodCount_TimerHW__RT1)
    #define PeriodCount_RT1_PTR        ( (reg8 *) PeriodCount_TimerHW__RT1)

    #if (CY_PSOC3 || CY_PSOC5LP)
        #define PeriodCount_CONTROL3       (*(reg8 *) PeriodCount_TimerHW__CFG2)
        #define PeriodCount_CONTROL3_PTR   ( (reg8 *) PeriodCount_TimerHW__CFG2)
    #endif /* (CY_PSOC3 || CY_PSOC5LP) */
    #define PeriodCount_GLOBAL_ENABLE  (*(reg8 *) PeriodCount_TimerHW__PM_ACT_CFG)
    #define PeriodCount_GLOBAL_STBY_ENABLE  (*(reg8 *) PeriodCount_TimerHW__PM_STBY_CFG)

    #define PeriodCount_CAPTURE_LSB         (* (reg16 *) PeriodCount_TimerHW__CAP0 )
    #define PeriodCount_CAPTURE_LSB_PTR       ((reg16 *) PeriodCount_TimerHW__CAP0 )
    #define PeriodCount_PERIOD_LSB          (* (reg16 *) PeriodCount_TimerHW__PER0 )
    #define PeriodCount_PERIOD_LSB_PTR        ((reg16 *) PeriodCount_TimerHW__PER0 )
    #define PeriodCount_COUNTER_LSB         (* (reg16 *) PeriodCount_TimerHW__CNT_CMP0 )
    #define PeriodCount_COUNTER_LSB_PTR       ((reg16 *) PeriodCount_TimerHW__CNT_CMP0 )


    /***************************************
    *    Register Constants
    ***************************************/

    /* Fixed Function Block Chosen */
    #define PeriodCount_BLOCK_EN_MASK                     PeriodCount_TimerHW__PM_ACT_MSK
    #define PeriodCount_BLOCK_STBY_EN_MASK                PeriodCount_TimerHW__PM_STBY_MSK

    /* Control Register Bit Locations */
    /* Interrupt Count - Not valid for Fixed Function Block */
    #define PeriodCount_CTRL_INTCNT_SHIFT                  0x00u
    /* Trigger Polarity - Not valid for Fixed Function Block */
    #define PeriodCount_CTRL_TRIG_MODE_SHIFT               0x00u
    /* Trigger Enable - Not valid for Fixed Function Block */
    #define PeriodCount_CTRL_TRIG_EN_SHIFT                 0x00u
    /* Capture Polarity - Not valid for Fixed Function Block */
    #define PeriodCount_CTRL_CAP_MODE_SHIFT                0x00u
    /* Timer Enable - As defined in Register Map, part of TMRX_CFG0 register */
    #define PeriodCount_CTRL_ENABLE_SHIFT                  0x00u

    /* Control Register Bit Masks */
    #define PeriodCount_CTRL_ENABLE                        ((uint8)((uint8)0x01u << PeriodCount_CTRL_ENABLE_SHIFT))

    /* Control2 Register Bit Masks */
    /* As defined in Register Map, Part of the TMRX_CFG1 register */
    #define PeriodCount_CTRL2_IRQ_SEL_SHIFT                 0x00u
    #define PeriodCount_CTRL2_IRQ_SEL                      ((uint8)((uint8)0x01u << PeriodCount_CTRL2_IRQ_SEL_SHIFT))

    #if (CY_PSOC5A)
        /* Use CFG1 Mode bits to set run mode */
        /* As defined by Verilog Implementation */
        #define PeriodCount_CTRL_MODE_SHIFT                 0x01u
        #define PeriodCount_CTRL_MODE_MASK                 ((uint8)((uint8)0x07u << PeriodCount_CTRL_MODE_SHIFT))
    #endif /* (CY_PSOC5A) */
    #if (CY_PSOC3 || CY_PSOC5LP)
        /* Control3 Register Bit Locations */
        #define PeriodCount_CTRL_RCOD_SHIFT        0x02u
        #define PeriodCount_CTRL_ENBL_SHIFT        0x00u
        #define PeriodCount_CTRL_MODE_SHIFT        0x00u

        /* Control3 Register Bit Masks */
        #define PeriodCount_CTRL_RCOD_MASK  ((uint8)((uint8)0x03u << PeriodCount_CTRL_RCOD_SHIFT)) /* ROD and COD bit masks */
        #define PeriodCount_CTRL_ENBL_MASK  ((uint8)((uint8)0x80u << PeriodCount_CTRL_ENBL_SHIFT)) /* HW_EN bit mask */
        #define PeriodCount_CTRL_MODE_MASK  ((uint8)((uint8)0x03u << PeriodCount_CTRL_MODE_SHIFT)) /* Run mode bit mask */

        #define PeriodCount_CTRL_RCOD       ((uint8)((uint8)0x03u << PeriodCount_CTRL_RCOD_SHIFT))
        #define PeriodCount_CTRL_ENBL       ((uint8)((uint8)0x80u << PeriodCount_CTRL_ENBL_SHIFT))
    #endif /* (CY_PSOC3 || CY_PSOC5LP) */

    /*RT1 Synch Constants: Applicable for PSoC3 and PSoC5LP */
    #define PeriodCount_RT1_SHIFT                       0x04u
    /* Sync TC and CMP bit masks */
    #define PeriodCount_RT1_MASK                        ((uint8)((uint8)0x03u << PeriodCount_RT1_SHIFT))
    #define PeriodCount_SYNC                            ((uint8)((uint8)0x03u << PeriodCount_RT1_SHIFT))
    #define PeriodCount_SYNCDSI_SHIFT                   0x00u
    /* Sync all DSI inputs with Mask  */
    #define PeriodCount_SYNCDSI_MASK                    ((uint8)((uint8)0x0Fu << PeriodCount_SYNCDSI_SHIFT))
    /* Sync all DSI inputs */
    #define PeriodCount_SYNCDSI_EN                      ((uint8)((uint8)0x0Fu << PeriodCount_SYNCDSI_SHIFT))

    #define PeriodCount_CTRL_MODE_PULSEWIDTH            ((uint8)((uint8)0x01u << PeriodCount_CTRL_MODE_SHIFT))
    #define PeriodCount_CTRL_MODE_PERIOD                ((uint8)((uint8)0x02u << PeriodCount_CTRL_MODE_SHIFT))
    #define PeriodCount_CTRL_MODE_CONTINUOUS            ((uint8)((uint8)0x00u << PeriodCount_CTRL_MODE_SHIFT))

    /* Status Register Bit Locations */
    /* As defined in Register Map, part of TMRX_SR0 register */
    #define PeriodCount_STATUS_TC_SHIFT                 0x07u
    /* As defined in Register Map, part of TMRX_SR0 register, Shared with Compare Status */
    #define PeriodCount_STATUS_CAPTURE_SHIFT            0x06u
    /* As defined in Register Map, part of TMRX_SR0 register */
    #define PeriodCount_STATUS_TC_INT_MASK_SHIFT        (PeriodCount_STATUS_TC_SHIFT - 0x04u)
    /* As defined in Register Map, part of TMRX_SR0 register, Shared with Compare Status */
    #define PeriodCount_STATUS_CAPTURE_INT_MASK_SHIFT   (PeriodCount_STATUS_CAPTURE_SHIFT - 0x04u)

    /* Status Register Bit Masks */
    #define PeriodCount_STATUS_TC                       ((uint8)((uint8)0x01u << PeriodCount_STATUS_TC_SHIFT))
    #define PeriodCount_STATUS_CAPTURE                  ((uint8)((uint8)0x01u << PeriodCount_STATUS_CAPTURE_SHIFT))
    /* Interrupt Enable Bit-Mask for interrupt on TC */
    #define PeriodCount_STATUS_TC_INT_MASK              ((uint8)((uint8)0x01u << PeriodCount_STATUS_TC_INT_MASK_SHIFT))
    /* Interrupt Enable Bit-Mask for interrupt on Capture */
    #define PeriodCount_STATUS_CAPTURE_INT_MASK         ((uint8)((uint8)0x01u << PeriodCount_STATUS_CAPTURE_INT_MASK_SHIFT))

#else   /* UDB Registers and Register Constants */


    /***************************************
    *           UDB Registers
    ***************************************/

    #define PeriodCount_STATUS              (* (reg8 *) PeriodCount_TimerUDB_rstSts_stsreg__STATUS_REG )
    #define PeriodCount_STATUS_MASK         (* (reg8 *) PeriodCount_TimerUDB_rstSts_stsreg__MASK_REG)
    #define PeriodCount_STATUS_AUX_CTRL     (* (reg8 *) PeriodCount_TimerUDB_rstSts_stsreg__STATUS_AUX_CTL_REG)
    #define PeriodCount_CONTROL             (* (reg8 *) PeriodCount_TimerUDB_sCTRLReg_SyncCtl_ctrlreg__CONTROL_REG )
    
    #if(PeriodCount_Resolution <= 8u) /* 8-bit Timer */
        #define PeriodCount_CAPTURE_LSB         (* (reg8 *) PeriodCount_TimerUDB_sT24_timerdp_u0__F0_REG )
        #define PeriodCount_CAPTURE_LSB_PTR       ((reg8 *) PeriodCount_TimerUDB_sT24_timerdp_u0__F0_REG )
        #define PeriodCount_PERIOD_LSB          (* (reg8 *) PeriodCount_TimerUDB_sT24_timerdp_u0__D0_REG )
        #define PeriodCount_PERIOD_LSB_PTR        ((reg8 *) PeriodCount_TimerUDB_sT24_timerdp_u0__D0_REG )
        #define PeriodCount_COUNTER_LSB         (* (reg8 *) PeriodCount_TimerUDB_sT24_timerdp_u0__A0_REG )
        #define PeriodCount_COUNTER_LSB_PTR       ((reg8 *) PeriodCount_TimerUDB_sT24_timerdp_u0__A0_REG )
    #elif(PeriodCount_Resolution <= 16u) /* 8-bit Timer */
        #if(CY_PSOC3) /* 8-bit addres space */
            #define PeriodCount_CAPTURE_LSB         (* (reg16 *) PeriodCount_TimerUDB_sT24_timerdp_u0__F0_REG )
            #define PeriodCount_CAPTURE_LSB_PTR       ((reg16 *) PeriodCount_TimerUDB_sT24_timerdp_u0__F0_REG )
            #define PeriodCount_PERIOD_LSB          (* (reg16 *) PeriodCount_TimerUDB_sT24_timerdp_u0__D0_REG )
            #define PeriodCount_PERIOD_LSB_PTR        ((reg16 *) PeriodCount_TimerUDB_sT24_timerdp_u0__D0_REG )
            #define PeriodCount_COUNTER_LSB         (* (reg16 *) PeriodCount_TimerUDB_sT24_timerdp_u0__A0_REG )
            #define PeriodCount_COUNTER_LSB_PTR       ((reg16 *) PeriodCount_TimerUDB_sT24_timerdp_u0__A0_REG )
        #else /* 16-bit address space */
            #define PeriodCount_CAPTURE_LSB         (* (reg16 *) PeriodCount_TimerUDB_sT24_timerdp_u0__16BIT_F0_REG )
            #define PeriodCount_CAPTURE_LSB_PTR       ((reg16 *) PeriodCount_TimerUDB_sT24_timerdp_u0__16BIT_F0_REG )
            #define PeriodCount_PERIOD_LSB          (* (reg16 *) PeriodCount_TimerUDB_sT24_timerdp_u0__16BIT_D0_REG )
            #define PeriodCount_PERIOD_LSB_PTR        ((reg16 *) PeriodCount_TimerUDB_sT24_timerdp_u0__16BIT_D0_REG )
            #define PeriodCount_COUNTER_LSB         (* (reg16 *) PeriodCount_TimerUDB_sT24_timerdp_u0__16BIT_A0_REG )
            #define PeriodCount_COUNTER_LSB_PTR       ((reg16 *) PeriodCount_TimerUDB_sT24_timerdp_u0__16BIT_A0_REG )
        #endif /* CY_PSOC3 */
    #elif(PeriodCount_Resolution <= 24u)/* 24-bit Timer */
        #define PeriodCount_CAPTURE_LSB         (* (reg32 *) PeriodCount_TimerUDB_sT24_timerdp_u0__F0_REG )
        #define PeriodCount_CAPTURE_LSB_PTR       ((reg32 *) PeriodCount_TimerUDB_sT24_timerdp_u0__F0_REG )
        #define PeriodCount_PERIOD_LSB          (* (reg32 *) PeriodCount_TimerUDB_sT24_timerdp_u0__D0_REG )
        #define PeriodCount_PERIOD_LSB_PTR        ((reg32 *) PeriodCount_TimerUDB_sT24_timerdp_u0__D0_REG )
        #define PeriodCount_COUNTER_LSB         (* (reg32 *) PeriodCount_TimerUDB_sT24_timerdp_u0__A0_REG )
        #define PeriodCount_COUNTER_LSB_PTR       ((reg32 *) PeriodCount_TimerUDB_sT24_timerdp_u0__A0_REG )
    #else /* 32-bit Timer */
        #if(CY_PSOC3 || CY_PSOC5) /* 8-bit address space */
            #define PeriodCount_CAPTURE_LSB         (* (reg32 *) PeriodCount_TimerUDB_sT24_timerdp_u0__F0_REG )
            #define PeriodCount_CAPTURE_LSB_PTR       ((reg32 *) PeriodCount_TimerUDB_sT24_timerdp_u0__F0_REG )
            #define PeriodCount_PERIOD_LSB          (* (reg32 *) PeriodCount_TimerUDB_sT24_timerdp_u0__D0_REG )
            #define PeriodCount_PERIOD_LSB_PTR        ((reg32 *) PeriodCount_TimerUDB_sT24_timerdp_u0__D0_REG )
            #define PeriodCount_COUNTER_LSB         (* (reg32 *) PeriodCount_TimerUDB_sT24_timerdp_u0__A0_REG )
            #define PeriodCount_COUNTER_LSB_PTR       ((reg32 *) PeriodCount_TimerUDB_sT24_timerdp_u0__A0_REG )
        #else /* 32-bit address space */
            #define PeriodCount_CAPTURE_LSB         (* (reg32 *) PeriodCount_TimerUDB_sT24_timerdp_u0__32BIT_F0_REG )
            #define PeriodCount_CAPTURE_LSB_PTR       ((reg32 *) PeriodCount_TimerUDB_sT24_timerdp_u0__32BIT_F0_REG )
            #define PeriodCount_PERIOD_LSB          (* (reg32 *) PeriodCount_TimerUDB_sT24_timerdp_u0__32BIT_D0_REG )
            #define PeriodCount_PERIOD_LSB_PTR        ((reg32 *) PeriodCount_TimerUDB_sT24_timerdp_u0__32BIT_D0_REG )
            #define PeriodCount_COUNTER_LSB         (* (reg32 *) PeriodCount_TimerUDB_sT24_timerdp_u0__32BIT_A0_REG )
            #define PeriodCount_COUNTER_LSB_PTR       ((reg32 *) PeriodCount_TimerUDB_sT24_timerdp_u0__32BIT_A0_REG )
        #endif /* CY_PSOC3 || CY_PSOC5 */ 
    #endif

    #define PeriodCount_COUNTER_LSB_PTR_8BIT       ((reg8 *) PeriodCount_TimerUDB_sT24_timerdp_u0__A0_REG )
    
    #if (PeriodCount_UsingHWCaptureCounter)
        #define PeriodCount_CAP_COUNT              (*(reg8 *) PeriodCount_TimerUDB_sCapCount_counter__PERIOD_REG )
        #define PeriodCount_CAP_COUNT_PTR          ( (reg8 *) PeriodCount_TimerUDB_sCapCount_counter__PERIOD_REG )
        #define PeriodCount_CAPTURE_COUNT_CTRL     (*(reg8 *) PeriodCount_TimerUDB_sCapCount_counter__CONTROL_AUX_CTL_REG )
        #define PeriodCount_CAPTURE_COUNT_CTRL_PTR ( (reg8 *) PeriodCount_TimerUDB_sCapCount_counter__CONTROL_AUX_CTL_REG )
    #endif /* (PeriodCount_UsingHWCaptureCounter) */


    /***************************************
    *       Register Constants
    ***************************************/

    /* Control Register Bit Locations */
    #define PeriodCount_CTRL_INTCNT_SHIFT              0x00u       /* As defined by Verilog Implementation */
    #define PeriodCount_CTRL_TRIG_MODE_SHIFT           0x02u       /* As defined by Verilog Implementation */
    #define PeriodCount_CTRL_TRIG_EN_SHIFT             0x04u       /* As defined by Verilog Implementation */
    #define PeriodCount_CTRL_CAP_MODE_SHIFT            0x05u       /* As defined by Verilog Implementation */
    #define PeriodCount_CTRL_ENABLE_SHIFT              0x07u       /* As defined by Verilog Implementation */

    /* Control Register Bit Masks */
    #define PeriodCount_CTRL_INTCNT_MASK               ((uint8)((uint8)0x03u << PeriodCount_CTRL_INTCNT_SHIFT))
    #define PeriodCount_CTRL_TRIG_MODE_MASK            ((uint8)((uint8)0x03u << PeriodCount_CTRL_TRIG_MODE_SHIFT))
    #define PeriodCount_CTRL_TRIG_EN                   ((uint8)((uint8)0x01u << PeriodCount_CTRL_TRIG_EN_SHIFT))
    #define PeriodCount_CTRL_CAP_MODE_MASK             ((uint8)((uint8)0x03u << PeriodCount_CTRL_CAP_MODE_SHIFT))
    #define PeriodCount_CTRL_ENABLE                    ((uint8)((uint8)0x01u << PeriodCount_CTRL_ENABLE_SHIFT))

    /* Bit Counter (7-bit) Control Register Bit Definitions */
    /* As defined by the Register map for the AUX Control Register */
    #define PeriodCount_CNTR_ENABLE                    0x20u

    /* Status Register Bit Locations */
    #define PeriodCount_STATUS_TC_SHIFT                0x00u  /* As defined by Verilog Implementation */
    #define PeriodCount_STATUS_CAPTURE_SHIFT           0x01u  /* As defined by Verilog Implementation */
    #define PeriodCount_STATUS_TC_INT_MASK_SHIFT       PeriodCount_STATUS_TC_SHIFT
    #define PeriodCount_STATUS_CAPTURE_INT_MASK_SHIFT  PeriodCount_STATUS_CAPTURE_SHIFT
    #define PeriodCount_STATUS_FIFOFULL_SHIFT          0x02u  /* As defined by Verilog Implementation */
    #define PeriodCount_STATUS_FIFONEMP_SHIFT          0x03u  /* As defined by Verilog Implementation */
    #define PeriodCount_STATUS_FIFOFULL_INT_MASK_SHIFT PeriodCount_STATUS_FIFOFULL_SHIFT

    /* Status Register Bit Masks */
    /* Sticky TC Event Bit-Mask */
    #define PeriodCount_STATUS_TC                      ((uint8)((uint8)0x01u << PeriodCount_STATUS_TC_SHIFT))
    /* Sticky Capture Event Bit-Mask */
    #define PeriodCount_STATUS_CAPTURE                 ((uint8)((uint8)0x01u << PeriodCount_STATUS_CAPTURE_SHIFT))
    /* Interrupt Enable Bit-Mask */
    #define PeriodCount_STATUS_TC_INT_MASK             ((uint8)((uint8)0x01u << PeriodCount_STATUS_TC_SHIFT))
    /* Interrupt Enable Bit-Mask */
    #define PeriodCount_STATUS_CAPTURE_INT_MASK        ((uint8)((uint8)0x01u << PeriodCount_STATUS_CAPTURE_SHIFT))
    /* NOT-Sticky FIFO Full Bit-Mask */
    #define PeriodCount_STATUS_FIFOFULL                ((uint8)((uint8)0x01u << PeriodCount_STATUS_FIFOFULL_SHIFT))
    /* NOT-Sticky FIFO Not Empty Bit-Mask */
    #define PeriodCount_STATUS_FIFONEMP                ((uint8)((uint8)0x01u << PeriodCount_STATUS_FIFONEMP_SHIFT))
    /* Interrupt Enable Bit-Mask */
    #define PeriodCount_STATUS_FIFOFULL_INT_MASK       ((uint8)((uint8)0x01u << PeriodCount_STATUS_FIFOFULL_SHIFT))

    #define PeriodCount_STATUS_ACTL_INT_EN             0x10u   /* As defined for the ACTL Register */

    /* Datapath Auxillary Control Register definitions */
    #define PeriodCount_AUX_CTRL_FIFO0_CLR             0x01u   /* As defined by Register map */
    #define PeriodCount_AUX_CTRL_FIFO1_CLR             0x02u   /* As defined by Register map */
    #define PeriodCount_AUX_CTRL_FIFO0_LVL             0x04u   /* As defined by Register map */
    #define PeriodCount_AUX_CTRL_FIFO1_LVL             0x08u   /* As defined by Register map */
    #define PeriodCount_STATUS_ACTL_INT_EN_MASK        0x10u   /* As defined for the ACTL Register */

#endif /* Implementation Specific Registers and Register Constants */

#endif  /* CY_TIMER_PeriodCount_H */


/* [] END OF FILE */

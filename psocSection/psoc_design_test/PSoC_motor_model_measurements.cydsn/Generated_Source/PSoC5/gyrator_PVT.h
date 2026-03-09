/*******************************************************************************
* File Name: gyrator_PVT.h
* Version 2.30
*
* Description:
*  This header file contains internal definitions for the FILT component.
*  It must be included after gyrator.h.
*
* Note:
* 
********************************************************************************
* Copyright 2008-2013, Cypress Semiconductor Corporation.  All rights reserved.
* You may use this file only in accordance with the license, terms, conditions, 
* disclaimers, and limitations in the end user license agreement accompanying 
* the software package with which this file was provided.
********************************************************************************/

#if !defined(gyrator_PVT_H) /* FILT Header File */
#define gyrator_PVT_H

#include "gyrator.H"


/*******************************************************************************
* FILT component internal function prototypes.
*******************************************************************************/

extern void gyrator_SetInterruptMode(uint8 events) ;
extern void gyrator_SetDMAMode(uint8 events) ;


/*******************************************************************************
* FILT component internal variables.
*******************************************************************************/

extern const uint8 CYCODE gyrator_control[gyrator_CSA_RAM_SIZE_CUR]; 
extern const uint8 CYCODE gyrator_data_a[gyrator_DA_RAM_SIZE_CUR];
extern const uint8 CYCODE gyrator_data_b[gyrator_DB_RAM_SIZE_CUR];
extern const uint8 CYCODE gyrator_cfsm[gyrator_CFSM_RAM_SIZE_CUR];
extern const uint8 CYCODE gyrator_acu[gyrator_ACU_RAM_SIZE_CUR];


/*******************************************************************************
* FILT component internal constants.
*******************************************************************************/

/* Parameters */
#define gyrator_INIT_INTERRUPT_MODE    (0u)
#define gyrator_INIT_DMA_MODE          (1u)
#define gyrator_INIT_COHER             (0x00u)
#define gyrator_INIT_DALIGN            (0x0Fu)

/* RAM memory map offsets */
#define gyrator_DA_RAM                 (void XDATA *) (gyrator_DFB__DPA_SRAM_DATA)
#define gyrator_DB_RAM                 (void XDATA *) (gyrator_DFB__DPB_SRAM_DATA)
#define gyrator_CSA_RAM                (void XDATA *) (gyrator_DFB__CSA_SRAM_DATA)
#define gyrator_CSB_RAM                (void XDATA *) (gyrator_DFB__CSB_SRAM_DATA)
#define gyrator_CFSM_RAM               (void XDATA *) (gyrator_DFB__FSM_SRAM_DATA)
#define gyrator_ACU_RAM                (void XDATA *) (gyrator_DFB__ACU_SRAM_DATA)

/* RAM register space sizes in bytes. */
#if (CY_PSOC3)
    #define gyrator_DA_RAM_SIZE            ((int16)0x0200)
    #define gyrator_DB_RAM_SIZE            ((int16)0x0200)
    #define gyrator_CSA_RAM_SIZE           ((int16)0x0100)
    #define gyrator_CSB_RAM_SIZE           ((int16)0x0100)
    #define gyrator_CFSM_RAM_SIZE          ((int16)0x0100)
    #define gyrator_ACU_RAM_SIZE           ((int16)0x0040)
#else
    #define gyrator_DA_RAM_SIZE            ((uint16)0x0200u)
    #define gyrator_DB_RAM_SIZE            ((uint16)0x0200u)
    #define gyrator_CSA_RAM_SIZE           ((uint16)0x0100u)
    #define gyrator_CSB_RAM_SIZE           ((uint16)0x0100u)
    #define gyrator_CFSM_RAM_SIZE          ((uint16)0x0100u)
    #define gyrator_ACU_RAM_SIZE           ((uint16)0x0040u)
#endif /* (CY_PSOC3) */


/*******************************************************************************
* FILT component internal register contents.
*******************************************************************************/

#define gyrator_PM_ACT_MSK             gyrator_DFB__PM_ACT_MSK 
#define gyrator_PM_STBY_MSK            gyrator_DFB__PM_STBY_MSK 

#define gyrator_RUN_MASK               (0x01u)
#define gyrator_EVENT_MASK             (0x1Fu)
#define gyrator_SR_EVENT_SHIFT         (0x03u)
#define gyrator_DMA_CTRL_MASK          (0x0Fu)
#define gyrator_RAM_DIR_BUS            (0x3Fu)
#define gyrator_RAM_DIR_DFB            (0x00u)


/*******************************************************************************
* FILT component internal DFB registers.
*******************************************************************************/

/* DFB interrupt control register */
#define gyrator_INT_CTRL_REG           (* (reg8 *) gyrator_DFB__INT_CTRL)
#define gyrator_INT_CTRL_PTR           (  (reg8 *) gyrator_DFB__INT_CTRL)

/* DFB DMA control register */
#define gyrator_DMA_CTRL_REG           (* (reg8 *) gyrator_DFB__DMA_CTRL)
#define gyrator_DMA_CTRL_PTR           (  (reg8 *) gyrator_DFB__DMA_CTRL)

/* DFB ram direction register */
#define gyrator_RAM_DIR_REG            (* (reg8 *) gyrator_DFB__RAM_DIR)
#define gyrator_RAM_DIR_PTR            (  (reg8 *) gyrator_DFB__RAM_DIR)

/* DFB DSI control register */
#define gyrator_DSI_CTRL_REG           (* (reg8 *) gyrator_DFB__DSI_CTRL)
#define gyrator_DSI_CTRL_PTR           (  (reg8 *) gyrator_DFB__DSI_CTRL)

/* DFB HOLDA(Output LSB) register */
#define gyrator_HOLDA_REG              (* (reg8 *) gyrator_DFB__HOLDA)
#define gyrator_HOLDA_PTR              (  (reg8 *) gyrator_DFB__HOLDA)

/* DFB HOLDAH(Output MSB) register */
#define gyrator_HOLDAH_REG             (* (reg8 *) gyrator_DFB__HOLDAH)
#define gyrator_HOLDAH_PTR             (  (reg8 *) gyrator_DFB__HOLDAH)

/* DFB HOLDAM(Output middle) register */
#define gyrator_HOLDAM_REG             (* (reg8 *) gyrator_DFB__HOLDAM)
#define gyrator_HOLDAM_PTR             (  (reg8 *) gyrator_DFB__HOLDAM)

/* DFB HOLDB(Output LSB) register */
#define gyrator_HOLDB_REG              (* (reg8 *) gyrator_DFB__HOLDB)
#define gyrator_HOLDB_PTR              (  (reg8 *) gyrator_DFB__HOLDB)

/* DFB HOLDBH(Output MSB) register */
#define gyrator_HOLDBH_REG             (* (reg8 *) gyrator_DFB__HOLDBH)
#define gyrator_HOLDBH_PTR             (  (reg8 *) gyrator_DFB__HOLDBH)

/* DFB HOLDBM(Output middle) register */
#define gyrator_HOLDBM_REG             (* (reg8 *) gyrator_DFB__HOLDBM)
#define gyrator_HOLDBM_PTR             (  (reg8 *) gyrator_DFB__HOLDBM)

/* Active mode power control register */
#define gyrator_PM_ACT_CFG_REG         (* (reg8 *) gyrator_DFB__PM_ACT_CFG)
#define gyrator_PM_ACT_CFG_PTR         (  (reg8 *) gyrator_DFB__PM_ACT_CFG)

/* Alternative active mode power control register */
#define gyrator_PM_STBY_CFG_REG        (* (reg8 *) gyrator_DFB__PM_STBY_CFG)
#define gyrator_PM_STBY_CFG_PTR        (  (reg8 *) gyrator_DFB__PM_STBY_CFG)

/* DFB ram enable register */
#define gyrator_RAM_EN_REG             (* (reg8 *) gyrator_DFB__RAM_EN)
#define gyrator_RAM_EN_PTR             (  (reg8 *) gyrator_DFB__RAM_EN)

/* DFB STAGEA(Input LSB) register */
#define gyrator_STAGEA_REG             (* (reg8 *) gyrator_DFB__STAGEA)
#define gyrator_STAGEA_PTR             (  (reg8 *) gyrator_DFB__STAGEA)

/* DFB STAGEAH(Input MSB) register */
#define gyrator_STAGEAH_REG            (* (reg8 *) gyrator_DFB__STAGEAH)
#define gyrator_STAGEAH_PTR            (  (reg8 *) gyrator_DFB__STAGEAH)

/* DFB STAGEAM(Input middle) register */
#define gyrator_STAGEAM_REG            (* (reg8 *) gyrator_DFB__STAGEAM)
#define gyrator_STAGEAM_PTR            (  (reg8 *) gyrator_DFB__STAGEAM)

/* DFB STAGEB(Input LSB) register */
#define gyrator_STAGEB_REG             (* (reg8 *) gyrator_DFB__STAGEB )
#define gyrator_STAGEB_PTR             (  (reg8 *) gyrator_DFB__STAGEB )

/* DFB STAGEBH(Input MSB) register */
#define gyrator_STAGEBH_REG            (* (reg8 *) gyrator_DFB__STAGEBH)
#define gyrator_STAGEBH_PTR            (  (reg8 *) gyrator_DFB__STAGEBH)

/* DFB STAGEBM(Input middle) register */
#define gyrator_STAGEBM_REG            (* (reg8 *) gyrator_DFB__STAGEBM)
#define gyrator_STAGEBM_PTR            (  (reg8 *) gyrator_DFB__STAGEBM)

/* DFB coherence register */
#define gyrator_COHER_REG              (* (reg8 *) gyrator_DFB__COHER)
#define gyrator_COHER_PTR              (  (reg8 *) gyrator_DFB__COHER)

/* DFB data align register */
#define gyrator_DALIGN_REG             (* (reg8 *) gyrator_DFB__DALIGN)
#define gyrator_DALIGN_PTR             (  (reg8 *) gyrator_DFB__DALIGN)

/* DFB semaphore register */
#define gyrator_SEMA_REG               (* (reg8 *) gyrator_DFB__SEMA)
#define gyrator_SEMA_PTR               (  (reg8 *) gyrator_DFB__SEMA)

/* DFB output register which are 16 bit aligned */
#define gyrator_HOLDA16_REG            (* (reg16 *) gyrator_DFB__HOLDAM)
#define gyrator_HOLDA16_PTR            (  (reg16 *) gyrator_DFB__HOLDAM)

#define gyrator_HOLDB16_REG            (* (reg16 *) gyrator_DFB__HOLDBM)
#define gyrator_HOLDB16_PTR            (  (reg16 *) gyrator_DFB__HOLDBM)

/* DFB input register which are 16 bit aligned */
#define gyrator_STAGEA16_REG           (* (reg16 *) gyrator_DFB__STAGEAM)
#define gyrator_STAGEA16_PTR           (  (reg16 *) gyrator_DFB__STAGEAM)

#define gyrator_STAGEB16_REG           (* (reg16 *) gyrator_DFB__STAGEBM)
#define gyrator_STAGEB16_PTR           (  (reg16 *) gyrator_DFB__STAGEBM)

/* DFB output registers which are 24 bit aligned */
#define gyrator_HOLDA24_REG            (* (reg32 *) gyrator_DFB__HOLDA)
#define gyrator_HOLDA24_PTR            (  (reg32 *) gyrator_DFB__HOLDA)

#define gyrator_HOLDB24_REG            (* (reg32 *) gyrator_DFB__HOLDB)
#define gyrator_HOLDB24_PTR            (  (reg32 *) gyrator_DFB__HOLDB)

/* DFB input registers which are 24 bit aligned */
#define gyrator_STAGEA24_REG           (* (reg32 *) gyrator_DFB__STAGEA)
#define gyrator_STAGEA24_PTR           (  (reg32 *) gyrator_DFB__STAGEA)

#define gyrator_STAGEB24_REG           (* (reg32 *) gyrator_DFB__STAGEB)
#define gyrator_STAGEB24_PTR           (  (reg32 *) gyrator_DFB__STAGEB)

#endif /* End gyrator_PVT_H Header File */


/* [] END OF FILE */

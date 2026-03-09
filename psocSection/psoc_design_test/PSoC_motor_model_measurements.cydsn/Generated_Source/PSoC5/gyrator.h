/*******************************************************************************
* File Name: gyrator.h
* Version 2.30
*
* Description:
*  This header file contains definitions associated with the FILT component.
*
* Note:
* 
********************************************************************************
* Copyright 2008-2013, Cypress Semiconductor Corporation.  All rights reserved.
* You may use this file only in accordance with the license, terms, conditions, 
* disclaimers, and limitations in the end user license agreement accompanying 
* the software package with which this file was provided.
*******************************************************************************/

#if !defined(gyrator_H) /* FILT Header File */
#define gyrator_H

#include "cyfitter.h"
#include "CyLib.h"

extern uint8 gyrator_initVar;


/***************************************
*   Conditional Compilation Parameters
***************************************/
#define gyrator_DA_RAM_SIZE_CUR        (0x200u)
#define gyrator_DB_RAM_SIZE_CUR        (0x200u)
#define gyrator_CSA_RAM_SIZE_CUR       (0x100u)
#define gyrator_CSB_RAM_SIZE_CUR       (0x100u)
#define gyrator_CFSM_RAM_SIZE_CUR      (0x100u)
#define gyrator_ACU_RAM_SIZE_CUR       (0x40u)

#define gyrator_BIQUAD_A_SIZE    (20u)
	
extern const uint8 CYCODE gyrator_ChannelABiquadCoefficients[gyrator_BIQUAD_A_SIZE];


/***************************************
*     Data Struct Definition
***************************************/

/* Low power Mode API Support */
typedef struct 
{
    uint8 enableState;
    uint8 cr;
    uint8 sr;
    uint8 sema;
    uint8 saveAcu[gyrator_ACU_RAM_SIZE_CUR];
}   gyrator_backupStruct;


/***************************************
* FILT component function prototypes.
****************************************/

void   gyrator_Start(void) ;
void   gyrator_Stop(void) ;
uint8 gyrator_Read8(uint8 channel) ;
uint16 gyrator_Read16(uint8 channel) ;
uint32 gyrator_Read24(uint8 channel) ;
void gyrator_Write8(uint8 channel, uint8 sample) ;
void gyrator_Write16(uint8 channel, uint16 sample) ;
void gyrator_Write24(uint8 channel, uint32 sample) ;
void gyrator_Sleep(void) ;
void gyrator_Wakeup(void) ;
void gyrator_SaveConfig(void) ;
void gyrator_RestoreConfig(void) ;
void gyrator_Init(void) ;
void gyrator_Enable(void) ;
void gyrator_SetCoherency(uint8 channel, uint8 byteSelect) ;
void gyrator_SetCoherencyEx(uint8 regSelect, uint8 key) ;
void gyrator_SetDalign(uint8 regSelect, uint8 state) ;

/*****************************************
* FILT component API Constants.
******************************************/

/* Channel Definitions */
#define gyrator_CHANNEL_A             (0u)
#define gyrator_CHANNEL_B             (1u)

#define gyrator_CHANNEL_A_INTR        (0x08u)
#define gyrator_CHANNEL_B_INTR        (0x10u)

#define gyrator_ALL_INTR              (0xf8u)

#define gyrator_SIGN_BIT              ((uint32)0x00800000u)
#define gyrator_SIGN_BYTE             ((uint32)0xFF000000u)

/* Component's enable/disable state */
#define gyrator_ENABLED               (0x01u)
#define gyrator_DISABLED              (0x00u)

/* SetCoherency API constants */
#define gyrator_KEY_LOW               (0x00u)
#define gyrator_KEY_MID               (0x01u)
#define gyrator_KEY_HIGH              (0x02u)


/*******************************************************************************
* FILT component macros.
*******************************************************************************/

#define gyrator_ClearInterruptSource() \
   (gyrator_SR_REG = gyrator_ALL_INTR )

#define gyrator_IsInterruptChannelA() \
    (gyrator_SR_REG & gyrator_CHANNEL_A_INTR)

#define gyrator_IsInterruptChannelB() \
    (gyrator_SR_REG & gyrator_CHANNEL_B_INTR)


/*******************************************************************************
* FILT component DFB registers.
*******************************************************************************/

/* DFB Status register */
#define gyrator_SR_REG             (* (reg8 *) gyrator_DFB__SR)
#define gyrator_SR_PTR             (  (reg8 *) gyrator_DFB__SR)

/* DFB Control register */
#define gyrator_CR_REG             (* (reg8 *) gyrator_DFB__CR)
#define gyrator_CR_PTR             (  (reg8 *) gyrator_DFB__CR)


/*******************************************************************************
* DFB.COHER bit field defines.
*******************************************************************************/

/* STAGEA key coherency mask */
#define gyrator_STAGEA_COHER_MASK    (0x03u)
#define gyrator_STAGEA_COHER         gyrator_STAGEA_COHER_MASK

/* HOLDA key coherency mask */
#define gyrator_HOLDA_COHER_MASK     ((uint8)((uint8)0x03u << 4u))
#define gyrator_HOLDA_COHER          gyrator_HOLDA_COHER_MASK

/* STAGEB key coherency mask */
#define gyrator_STAGEB_COHER_MASK    (0x0Cu)
#define gyrator_STAGEB_COHER         gyrator_STAGEB_COHER_MASK

/* HOLDB key coherency mask */
#define gyrator_HOLDB_COHER_MASK     ((uint8)((uint8)0x0Cu << 4u))
#define gyrator_HOLDB_COHER          gyrator_HOLDB_COHER_MASK


/*******************************************************************************
* DFB.DALIGN bit field defines.
*******************************************************************************/

/* STAGEA dalign mask */
#define gyrator_STAGEA_DALIGN    (0x01u)

/* HOLDA dalign mask */
#define gyrator_HOLDA_DALIGN     (0x04u)

/* STAGEB dalign mask */
#define gyrator_STAGEB_DALIGN    (0x02u)

/* HOLDB dalign mask */
#define gyrator_HOLDB_DALIGN     (0x08u)


#endif /* End FILT Header File */


/* [] END OF FILE */

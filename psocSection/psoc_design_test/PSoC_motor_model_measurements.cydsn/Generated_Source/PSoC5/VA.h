/*******************************************************************************
* File Name: VA.h  
* Version 1.90
*
*  Description:
*    This file contains the function prototypes and constants used in
*    the 8-bit Voltage DAC (vDAC8) User Module.
*
*   Note:
*     
*
********************************************************************************
* Copyright 2008-2012, Cypress Semiconductor Corporation.  All rights reserved.
* You may use this file only in accordance with the license, terms, conditions, 
* disclaimers, and limitations in the end user license agreement accompanying 
* the software package with which this file was provided.
*******************************************************************************/

#if !defined(CY_VDAC8_VA_H) 
#define CY_VDAC8_VA_H

#include "cytypes.h"
#include "cyfitter.h"

/* Check to see if required defines such as CY_PSOC5LP are available */
/* They are defined starting with cy_boot v3.0 */
#if !defined (CY_PSOC5LP)
    #error Component VDAC8_v1_90 requires cy_boot v3.0 or later
#endif /* (CY_ PSOC5LP) */


/***************************************
*       Type defines
***************************************/

/* Sleep Mode API Support */
typedef struct
{
    uint8 enableState; 
    uint8 data_value;
}VA_backupStruct;

/* component init state */
extern uint8 VA_initVar;


/***************************************
*        Function Prototypes 
***************************************/

void VA_Start(void)           ;
void VA_Stop(void)            ;
void VA_SetSpeed(uint8 speed) ;
void VA_SetRange(uint8 range) ;
void VA_SetValue(uint8 value) ;
void VA_DacTrim(void)         ;
void VA_Init(void)            ;
void VA_Enable(void)          ;
void VA_SaveConfig(void)      ;
void VA_RestoreConfig(void)   ;
void VA_Sleep(void)           ;
void VA_Wakeup(void)          ;


/***************************************
*            API Constants
***************************************/

/* SetRange constants */

#define VA_RANGE_1V       0x00u
#define VA_RANGE_4V       0x04u


/* Power setting for Start API  */
#define VA_LOWSPEED       0x00u
#define VA_HIGHSPEED      0x02u


/***************************************
*  Initialization Parameter Constants
***************************************/

 /* Default DAC range */
#define VA_DEFAULT_RANGE    0u
 /* Default DAC speed */
#define VA_DEFAULT_SPEED    2u
 /* Default Control */
#define VA_DEFAULT_CNTL      0x00u
/* Default Strobe mode */
#define VA_DEFAULT_STRB     0u
 /* Initial DAC value */
#define VA_DEFAULT_DATA     100u
 /* Default Data Source */
#define VA_DEFAULT_DATA_SRC 0u


/***************************************
*              Registers        
***************************************/
#define VA_CR0_REG            (* (reg8 *) VA_viDAC8__CR0 )
#define VA_CR0_PTR            (  (reg8 *) VA_viDAC8__CR0 )
#define VA_CR1_REG            (* (reg8 *) VA_viDAC8__CR1 )
#define VA_CR1_PTR            (  (reg8 *) VA_viDAC8__CR1 )
#define VA_Data_REG           (* (reg8 *) VA_viDAC8__D )
#define VA_Data_PTR           (  (reg8 *) VA_viDAC8__D )
#define VA_Strobe_REG         (* (reg8 *) VA_viDAC8__STROBE )
#define VA_Strobe_PTR         (  (reg8 *) VA_viDAC8__STROBE )
#define VA_SW0_REG            (* (reg8 *) VA_viDAC8__SW0 )
#define VA_SW0_PTR            (  (reg8 *) VA_viDAC8__SW0 )
#define VA_SW2_REG            (* (reg8 *) VA_viDAC8__SW2 )
#define VA_SW2_PTR            (  (reg8 *) VA_viDAC8__SW2 )
#define VA_SW3_REG            (* (reg8 *) VA_viDAC8__SW3 )
#define VA_SW3_PTR            (  (reg8 *) VA_viDAC8__SW3 )
#define VA_SW4_REG            (* (reg8 *) VA_viDAC8__SW4 )
#define VA_SW4_PTR            (  (reg8 *) VA_viDAC8__SW4 )
#define VA_TR_REG             (* (reg8 *) VA_viDAC8__TR )
#define VA_TR_PTR             (  (reg8 *) VA_viDAC8__TR )
/* Power manager */
#define VA_PWRMGR_REG         (* (reg8 *) VA_viDAC8__PM_ACT_CFG )
#define VA_PWRMGR_PTR         (  (reg8 *) VA_viDAC8__PM_ACT_CFG )
  /* Standby Power manager */
#define VA_STBY_PWRMGR_REG    (* (reg8 *) VA_viDAC8__PM_STBY_CFG )
#define VA_STBY_PWRMGR_PTR    (  (reg8 *) VA_viDAC8__PM_STBY_CFG )

/***************************************
*  Registers definitions
* for backward capability        
***************************************/
#define VA_CR0         (* (reg8 *) VA_viDAC8__CR0 )
#define VA_CR1         (* (reg8 *) VA_viDAC8__CR1 )
#define VA_Data        (* (reg8 *) VA_viDAC8__D )
#define VA_Data_PTR    (  (reg8 *) VA_viDAC8__D )
#define VA_Strobe      (* (reg8 *) VA_viDAC8__STROBE )
#define VA_SW0         (* (reg8 *) VA_viDAC8__SW0 )
#define VA_SW2         (* (reg8 *) VA_viDAC8__SW2 )
#define VA_SW3         (* (reg8 *) VA_viDAC8__SW3 )
#define VA_SW4         (* (reg8 *) VA_viDAC8__SW4 )
#define VA_TR          (* (reg8 *) VA_viDAC8__TR )
/* Power manager */
#define VA_PWRMGR      (* (reg8 *) VA_viDAC8__PM_ACT_CFG )
  /* Standby Power manager */
#define VA_STBY_PWRMGR (* (reg8 *) VA_viDAC8__PM_STBY_CFG )


/***************************************
*         Register Constants       
***************************************/

/* CR0 vDac Control Register 0 definitions */

/* Bit Field  DAC_HS_MODE                  */
#define VA_HS_MASK        0x02u
#define VA_HS_LOWPOWER    0x00u
#define VA_HS_HIGHSPEED   0x02u

/* Bit Field  DAC_MODE                  */
#define VA_MODE_MASK      0x10u
#define VA_MODE_V         0x00u
#define VA_MODE_I         0x10u

/* Bit Field  DAC_RANGE                  */
#define VA_RANGE_MASK     0x0Cu
#define VA_RANGE_0        0x00u
#define VA_RANGE_1        0x04u

/* CR1 iDac Control Register 1 definitions */

/* Bit Field  DAC_MX_DATA                  */
#define VA_SRC_MASK       0x20u
#define VA_SRC_REG        0x00u
#define VA_SRC_UDB        0x20u

/* This bit enable reset from UDB array      */
#define VA_RESET_MASK     0x10u
#define VA_RESET_ENABLE   0x10u
#define VA_RESET_DISABLE  0x00u

/* This bit enables data from DAC bus      */
#define VA_DACBUS_MASK     0x20u
#define VA_DACBUS_ENABLE   0x20u
#define VA_DACBUS_DISABLE  0x00u

/* DAC STROBE Strobe Control Register definitions */

/* Bit Field  DAC_MX_STROBE                  */
#define VA_STRB_MASK     0x08u
#define VA_STRB_EN       0x08u
#define VA_STRB_DIS      0x00u

/* PM_ACT_CFG (Active Power Mode CFG Register)     */ 
#define VA_ACT_PWR_EN   VA_viDAC8__PM_ACT_MSK
  /* Standby Power enable mask */
#define VA_STBY_PWR_EN  VA_viDAC8__PM_STBY_MSK


/*******************************************************************************
*              Trim    
* Note - VDAC trim values are stored in the "Customer Table" area in * Row 1 of
*the Hidden Flash.  There are 8 bytes of trim data for each VDAC block.
* The values are:
*       I Gain offset, min range, Sourcing
*       I Gain offset, min range, Sinking
*       I Gain offset, med range, Sourcing
*       I Gain offset, med range, Sinking
*       I Gain offset, max range, Sourcing
*       I Gain offset, max range, Sinking
*       V Gain offset, 1V range
*       V Gain offset, 4V range
*
* The data set for the 4 VDACs are arranged using a left side/right side
* approach:
*   Left 0, Left 1, Right 0, Right 1.
* When mapped to the VDAC0 thru VDAC3 as:
*   VDAC 0, VDAC 2, VDAC 1, VDAC 3
*******************************************************************************/
#define VA_TRIM_M7_1V_RNG_OFFSET  0x06u
#define VA_TRIM_M8_4V_RNG_OFFSET  0x07u
/*Constatnt to set DAC in current mode and turnoff output */
#define VA_CUR_MODE_OUT_OFF       0x1Eu 
#define VA_DAC_TRIM_BASE          (VA_viDAC8__TRIM__M1)

#endif /* CY_VDAC8_VA_H  */


/* [] END OF FILE */



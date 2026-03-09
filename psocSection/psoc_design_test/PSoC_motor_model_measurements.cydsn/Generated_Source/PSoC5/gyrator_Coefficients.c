#include "gyrator.h"
#include "gyrator_PVT.h"


/*******************************************************************************
* ChannelA filter coefficients.
* Filter Type is: Biquad
*******************************************************************************/

/* Renamed array for backward compatibility.
*  Should not be used in new designs.
*/
#define ChannelABiquadCoefficients gyrator_ChannelABiquadCoefficients

/* Number of Biquad sections are: 1 */

const uint8 CYCODE gyrator_ChannelABiquadCoefficients[gyrator_BIQUAD_A_SIZE] = 
{
 /* Coefficients of Section 0 */
 0x00u, 0x00u, 0x00u, 0x00u, /* Section(0)_A0, 0 */

 0x00u, 0x00u, 0x00u, 0x00u, /* Section(0)_A1, 0 */

 0x91u, 0x02u, 0x00u, 0x00u, /* Section(0)_A2, 0.000156641006469727 */

 0xCBu, 0x5Cu, 0x7Fu, 0x00u, /* Section(0)_B1, -1.99003863334656 */

 0x72u, 0x05u, 0xC0u, 0x00u, /* Section(0)_B2, 0.999667644500732 */
};


/*****************************************************************************
*                                                                            *
*				4490 Test Program											 *		
*				ETS-364 Solution											 *
*			Single Phase Pre-Driver											 *
*        Description:	Input THreshold Logic test header file				 *
*         Written by:   Terry McCann                                         *
*            Created:   5/08/07 	                                         *
*   Last Modified by:												         *
*                                                                            *
*****************************************************************************/

// Sub selection for input threshold plots
#define		IN_THRESH_VBBMIN_VDDMIN			 0
#define		IN_THRESH_VBBMIN_VDDMAX			 1
#define		IN_THRESH_VBBMAX_VDDMIN			 2
#define		IN_THRESH_VBBMAX_VDDMAX			 3

#define		IN_THRESH_NUM_PLOTS				 4

int	In_Thresh_which_plots[IN_THRESH_NUM_PLOTS];

/* 
 * This program is free software: you can redistribute it and/or modify  
 * it under the terms of the GNU General Public License as published by  
 * the Free Software Foundation, version 3.
 *
 * This program is distributed in the hope that it will be useful, but 
 * WITHOUT ANY WARRANTY; without even the implied warranty of 
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU 
 * General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License 
 * along with this program. If not, see <http://www.gnu.org/licenses/>.
 *
 * Project : A_os
*/
/*
 * peltier.h
 *
 *  Created on: Oct 20, 2026
 *      Author: fil
 */

#ifndef PELTIER_H_
#define PELTIER_H_

#define	UART_RX_BUF_SIZE	64
#define	UART_TX_BUF_SIZE	64

#include "peltier_functions.h"
#include "serial_parser.h"

typedef struct
{
	uint8_t		peltier_flags;
	uint8_t		peltier_0_value;
	uint8_t		peltier_1_value;

	uint8_t		rx_flags;
	uint8_t		rx_buf_index;
	uint8_t 	rx_buf_len;
}Peltier_Struct_t;
/* peltier_flags */
#define		PELTIER_FLAGS_0_ENABLE		0x01
#define		PELTIER_FLAGS_1_ENABLE		0x02

/* rx_flags */
#define		RX_FLAGS_HEADEROK		0x01
#define		RX_FLAGS_PKTCOMPLETE	0x02

extern	UART_HandleTypeDef huart3;
extern	ADC_HandleTypeDef hadc1;
extern	TIM_HandleTypeDef htim6;

extern	uint8_t		peltier_status;
extern	int	peltier_channel,peltier_temp;
extern	uint8_t	peltier0_enable , peltier1_enable;


#endif /* PELTIER_H_ */

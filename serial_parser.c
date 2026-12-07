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
 * serial_parser.c
 *
 *  Created on: Nov 29, 2026
 *      Author: fil
 */
#include "main.h"
#include "A_os_includes.h"
#ifndef	SAMPLE_PROCESSES_ENABLED
#include "peltier.h"

#define	FLAGS_HEADEROK		0x01
#define	FLAGS_PKTCOMPLETE	0x02
uint8_t	rx_flags=0,rx_buf_index=0,rx_buf_len = 0;
uint8_t	packed_rx_buf[UART_RX_BUF_SIZE];

uint8_t pack_packet(uint8_t *rx_buf,uint8_t len)
{
uint32_t	i;

	for(i=0;i<len;i++)
	{
		i &= (UART_RX_BUF_SIZE-1);
		if (rx_flags == 0 )
		{
			if ( rx_buf[i] == '<')
			{
				packed_rx_buf[0] = rx_buf[i];
				rx_buf_index = 1;
				rx_flags = FLAGS_HEADEROK;
			}
		}
		else
		{
			packed_rx_buf[rx_buf_index] = rx_buf[i];
			if ( packed_rx_buf[rx_buf_index] == '>')
			{
				rx_flags |= FLAGS_PKTCOMPLETE;
				rx_flags &= ~FLAGS_HEADEROK;
				rx_buf_len = rx_buf_index;
				rx_buf_index = 0;
				return	rx_buf_len;
			}
			rx_buf_index++;
		}
	}
	return 0;
}
/*
< P 0 0 10 >
< P 0 0 5 >
< P 0 0 1 >
< P 0 0 0 >
< P 0 1 10 >
< P 0 1 5 >
< P 0 1 1 >
< P 0 1 0 >
*/

uint32_t parse_packet(uint8_t* Buf,uint8_t len)
{
uint32_t 	ret_val = 1;
uint16_t	pnum;

	if ( pack_packet(Buf,len) == 0 )
		return 1;
	pnum = sscanf((char * )packed_rx_buf,"< P 0 %d %d >", &peltier_channel,&peltier_temp);
	if ( pnum != 2)
		return 1;
	if ( peltier_temp == 0 )
	{
		peltier_disable(peltier_channel);
		if ( peltier_channel == 0 )
			peltier0_enable = 0;
		if ( peltier_channel == 1 )
			peltier1_enable = 0;
		pump_off();
		ret_val = 0;
	}
	else if ( peltier_temp <= 10 )
	{
		peltier_enable(peltier_channel);
		if ( peltier_channel == 0 )
			peltier0_enable = 1;
		if ( peltier_channel == 1 )
			peltier1_enable = 1;
		peltier_set_cool(peltier_channel);
		pump_on();
		ret_val = 0;
	}
	else
	{
		peltier_disable(peltier_channel);
		if ( peltier_channel == 0 )
			peltier0_enable = 0;
		if ( peltier_channel == 1 )
			peltier1_enable = 0;
		pump_off();
		ret_val = 1;
	}
 	return ret_val;
}

#endif //#ifndef	SAMPLE_PROCESSES_ENABLED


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
 * process1.c
 *
 *  Created on: Sep 29, 2026
 *      Author: fil
 */
#include "main.h"
#include "A_os_includes.h"
#ifndef	SAMPLE_PROCESSES_ENABLED
#include "peltier.h"


uint8_t	uart_rx_buffer[UART_RX_BUF_SIZE];
uint8_t	uart_tx_buffer[UART_TX_BUF_SIZE];
int	peltier_channel,peltier_temp;
uint8_t	peltier0_enable=0 , peltier1_enable=0;

UART_DriverStruct_t Uart_Drv =
{
	.data = uart_rx_buffer,
	.rx_max_len = UART_RX_BUF_SIZE,
	.uart = &huart3,
	.wakeup_id = WAKEUP_FROM_UART3_IRQ,
	.timeout = 100,
	.flags = UART_USES_DMA_TX | UART_USES_DMA_RX | UART_WAKEUP_ON_RXFULL | UART_WAKEUP_ON_TIMEOUT,
};
#define	ADCVAL_SAMPLES	7
uint16_t	adc_data[ADCVAL_SAMPLES];
/* 184 = -1 gradi */
/* 205 = 0  gradi 274 = 7 gradi 331 = 10 gradi 381 = 14 gradi -> */
/* circa 7 adcval per grado */
/* Comandi
 * < P channel value > 	: sets channel at value ch_value, where ch_value is ( 205 + (value * 12 ))
 * < P channel 0 >		: sets channel at value 0 so off
 */

ADC_DriverStruct_t	ADC_Drv =
{
	.adc = &hadc1,
	.adc_buffer = adc_data,
	.num_channels = ADCVAL_SAMPLES,
	.adc_timer = &htim6,
	.wakeup_id = WAKEUP_FROM_ADC1_IRQ,
	.flags = ADC_FLAGS_FULL_WAKEUP | ADC_FLAGS_CALIBRATE,
};

uint32_t 	sample_led_cntr = 0;
uint8_t		peltier_status = 0;
void process_led(void)
{
	switch(sample_led_cntr)
	{
	case 7:
	case 9:
		HAL_GPIO_WritePin(LED_GPIO_Port, LED_Pin,GPIO_PIN_RESET);
		break;
	default :
		HAL_GPIO_WritePin(LED_GPIO_Port, LED_Pin,GPIO_PIN_SET);
		break;
	}
	sample_led_cntr++;
	if ( sample_led_cntr >= 10 )
		sample_led_cntr = 0;
}

uint32_t	counter = 0,pre_counter = 0;
void test_peltier(void)
{
	/*
	HAL_GPIO_TogglePin(WPUMP_GPIO_Port, WPUMP_Pin);
	return;
	*/
	switch ( counter )
	{
	case 0:
		counter++;
		break;
	case 1:
		pump_on();
		break;
	case 2:
		peltier_enable(0);
		peltier_set_cool(0);
		break;
	case 3:
		peltier_set_heat(0);
		break;
	case 4:
		peltier_disable(0);
		break;
	case 5:
		peltier_enable(1);
		peltier_set_cool(1);
		break;
	case 6:
		peltier_set_heat(1);
		break;
	case 7:
		peltier_disable(1);
		break;
	case 8:
		pump_off();
		break;
	case 9:
		counter = 0;
		break;
	}
	counter++;
	if ( counter == 10 )
		counter = 0;
}

uint16_t temp_data[] =
{
		165,
		170,
		178,
		177,
		186,
		190,
		196,
		204,
		212,
		224,
};

void peltier_pid(void)
{
	if ( peltier_channel == 0 )
	{
		if ( peltier0_enable == 1 )
		{
			if ( adc_data[2]  < temp_data[peltier_temp-1] )
				peltier_ch_disable(peltier_channel);
			else
				peltier_ch_enable(peltier_channel);
		}
	}
	if ( peltier_channel == 1 )
	{
		if ( peltier1_enable == 1 )
		{
			if ( adc_data[3]  < temp_data[peltier_temp-1] )
				peltier_ch_disable(peltier_channel);
			else
				peltier_ch_enable(peltier_channel);
		}
	}
}

void process1_init(uint32_t process_id)
{
	uart_register(&Uart_Drv);
	adc_register(&ADC_Drv);
}
//#define TEST_PELTIER	1

uint32_t	adc_ops = 0;
void process1(uint32_t process_id)
{
uint32_t	wakeup,flags;

	peltier_status = 0;
	peltier_disable(0);
	peltier_disable(1);
	adc_init(&ADC_Drv);
	adc_start(&ADC_Drv);
	uart_start_receive(&Uart_Drv);
	sprintf((char *)uart_tx_buffer,"# Peltier 0.1\n\r");
	uart_send(&Uart_Drv,uart_tx_buffer,strlen((char *)uart_tx_buffer));
	create_timer(TIMER_ID_0,100,TIMERFLAGS_FOREVER | TIMERFLAGS_ENABLED);
	while(1)
	{
		wait_event(EVENT_TIMER | EVENT_UART3_IRQ);
		get_wakeup_flags(&wakeup,&flags);
		if (( wakeup & WAKEUP_FROM_TIMER) == WAKEUP_FROM_TIMER)
		{
			process_led();
#ifdef TEST_PELTIER
			test_peltier();
			pre_counter++;
			if ( pre_counter == 10)
			{
				sprintf((char *)uart_tx_buffer,"# P T0 %d T1 %d C0 %d C1 %d\n\r",adc_data[2],adc_data[3],adc_data[0],adc_data[1]);
				uart_send(&Uart_Drv,uart_tx_buffer,strlen((char *)uart_tx_buffer));
				pre_counter = 0;
			}
#else
			if ( peltier_status == 1 )
			{
				peltier_pid();
			}
			else
				pre_counter = 0;
		}
		if (( wakeup & WAKEUP_FROM_UART3_IRQ) == WAKEUP_FROM_UART3_IRQ)
		{
			parse_packet(uart_rx_buffer,uart_get_rxlen(&Uart_Drv));
		}
		if (( wakeup & WAKEUP_FROM_ADC1_IRQ) == WAKEUP_FROM_ADC1_IRQ)
		{
			adc_ops++;
#endif //#ifdef TEST_PELTIER
		}
	}
}

#endif // #ifndef	SAMPLE_PROCESSES_ENABLED



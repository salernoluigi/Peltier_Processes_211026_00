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
 * peltier_functions.c
 *
 *  Created on: Oct 20, 2026
 *      Author: fil
 */
#include "main.h"
#include "A_os_includes.h"
#ifndef	SAMPLE_PROCESSES_ENABLED
#include "peltier.h"

void peltier_ch_enable(uint8_t channel)
{
	if ( channel == 0 )
	{
		HAL_GPIO_WritePin(EN_A_GPIO_Port, EN_A_Pin, GPIO_PIN_SET);
	}
	else
	{
		HAL_GPIO_WritePin(EN_B_GPIO_Port, EN_B_Pin, GPIO_PIN_SET);
	}
}
void peltier_ch_disable(uint8_t channel)
{
	if ( channel == 0 )
	{
		HAL_GPIO_WritePin(EN_A_GPIO_Port, EN_A_Pin, GPIO_PIN_RESET);
	}
	else
	{
		HAL_GPIO_WritePin(EN_B_GPIO_Port, EN_B_Pin, GPIO_PIN_RESET);
	}
}

void peltier_enable(uint8_t channel)
{
	HAL_GPIO_WritePin(PELTIER_SLEEP_GPIO_Port, PELTIER_SLEEP_Pin, GPIO_PIN_SET);
	if ( channel == 0 )
	{
		HAL_GPIO_WritePin(EN_A_GPIO_Port, EN_A_Pin, GPIO_PIN_SET);
		HAL_GPIO_WritePin(COOL_A_GPIO_Port, COOL_A_Pin, GPIO_PIN_RESET);
		HAL_GPIO_WritePin(HEAT_A_GPIO_Port, HEAT_A_Pin, GPIO_PIN_RESET);
		HAL_GPIO_WritePin(PELTIER1_RED_LED_GPIO_Port, PELTIER1_RED_LED_Pin, GPIO_PIN_SET);
		HAL_GPIO_WritePin(NEOLED1_PELTIER1_BLUE_LED_GPIO_Port, NEOLED1_PELTIER1_BLUE_LED_Pin, GPIO_PIN_SET);
		peltier0_enable = 1;
	}
	else
	{
		HAL_GPIO_WritePin(EN_B_GPIO_Port, EN_B_Pin, GPIO_PIN_SET);
		HAL_GPIO_WritePin(COOL_B_GPIO_Port, COOL_B_Pin, GPIO_PIN_RESET);
		HAL_GPIO_WritePin(HEAT_B_GPIO_Port, HEAT_B_Pin, GPIO_PIN_RESET);
		HAL_GPIO_WritePin(PELTIER2_RED_LED_GPIO_Port, PELTIER2_RED_LED_Pin, GPIO_PIN_SET);
		HAL_GPIO_WritePin(NEOLED2_PELTIER2_BLUE_LED_GPIO_Port, NEOLED2_PELTIER2_BLUE_LED_Pin, GPIO_PIN_SET);
		peltier0_enable = 1;
	}
	peltier_status = 1;
}

void peltier_disable(uint8_t channel)
{
	HAL_GPIO_WritePin(PELTIER_SLEEP_GPIO_Port, PELTIER_SLEEP_Pin, GPIO_PIN_RESET);
	if ( channel == 0 )
	{
		HAL_GPIO_WritePin(EN_A_GPIO_Port, EN_A_Pin, GPIO_PIN_RESET);
		HAL_GPIO_WritePin(COOL_A_GPIO_Port, COOL_A_Pin, GPIO_PIN_RESET);
		HAL_GPIO_WritePin(HEAT_A_GPIO_Port, HEAT_A_Pin, GPIO_PIN_RESET);
		HAL_GPIO_WritePin(PELTIER1_RED_LED_GPIO_Port, PELTIER1_RED_LED_Pin, GPIO_PIN_SET);
		HAL_GPIO_WritePin(NEOLED1_PELTIER1_BLUE_LED_GPIO_Port, NEOLED1_PELTIER1_BLUE_LED_Pin, GPIO_PIN_SET);
		peltier0_enable = 0;
	}
	else
	{
		HAL_GPIO_WritePin(EN_B_GPIO_Port, EN_B_Pin, GPIO_PIN_RESET);
		HAL_GPIO_WritePin(COOL_B_GPIO_Port, COOL_B_Pin, GPIO_PIN_RESET);
		HAL_GPIO_WritePin(HEAT_B_GPIO_Port, HEAT_B_Pin, GPIO_PIN_RESET);
		HAL_GPIO_WritePin(PELTIER2_RED_LED_GPIO_Port, PELTIER2_RED_LED_Pin, GPIO_PIN_SET);
		HAL_GPIO_WritePin(NEOLED2_PELTIER2_BLUE_LED_GPIO_Port, NEOLED2_PELTIER2_BLUE_LED_Pin, GPIO_PIN_SET);
		peltier1_enable = 0;
	}
	peltier_status = 0;
}

void peltier_set_cool(uint8_t channel)
{
	if ( channel == 0 )
	{
		HAL_GPIO_WritePin(COOL_A_GPIO_Port, COOL_A_Pin, GPIO_PIN_SET);
		HAL_GPIO_WritePin(HEAT_A_GPIO_Port, HEAT_A_Pin, GPIO_PIN_RESET);
		HAL_GPIO_WritePin(PELTIER1_RED_LED_GPIO_Port, PELTIER1_RED_LED_Pin, GPIO_PIN_SET);
		HAL_GPIO_WritePin(NEOLED1_PELTIER1_BLUE_LED_GPIO_Port, NEOLED1_PELTIER1_BLUE_LED_Pin, GPIO_PIN_RESET);
	}
	else
	{
		HAL_GPIO_WritePin(COOL_B_GPIO_Port, COOL_B_Pin, GPIO_PIN_SET);
		HAL_GPIO_WritePin(HEAT_B_GPIO_Port, HEAT_B_Pin, GPIO_PIN_RESET);
		HAL_GPIO_WritePin(PELTIER2_RED_LED_GPIO_Port, PELTIER2_RED_LED_Pin, GPIO_PIN_SET);
		HAL_GPIO_WritePin(NEOLED2_PELTIER2_BLUE_LED_GPIO_Port, NEOLED2_PELTIER2_BLUE_LED_Pin, GPIO_PIN_RESET);
	}
}

void peltier_set_heat(uint8_t channel)
{
	if ( channel == 0 )
	{
		HAL_GPIO_WritePin(COOL_A_GPIO_Port, COOL_A_Pin, GPIO_PIN_RESET);
		HAL_GPIO_WritePin(HEAT_A_GPIO_Port, HEAT_A_Pin, GPIO_PIN_SET);
		HAL_GPIO_WritePin(PELTIER1_RED_LED_GPIO_Port, PELTIER1_RED_LED_Pin, GPIO_PIN_RESET);
		HAL_GPIO_WritePin(NEOLED1_PELTIER1_BLUE_LED_GPIO_Port, NEOLED1_PELTIER1_BLUE_LED_Pin, GPIO_PIN_SET);

	}
	else
	{
		HAL_GPIO_WritePin(COOL_B_GPIO_Port, COOL_B_Pin, GPIO_PIN_RESET);
		HAL_GPIO_WritePin(HEAT_B_GPIO_Port, HEAT_B_Pin, GPIO_PIN_SET);
		HAL_GPIO_WritePin(PELTIER2_RED_LED_GPIO_Port, PELTIER2_RED_LED_Pin, GPIO_PIN_RESET);
		HAL_GPIO_WritePin(NEOLED2_PELTIER2_BLUE_LED_GPIO_Port, NEOLED2_PELTIER2_BLUE_LED_Pin, GPIO_PIN_SET);
	}
}


void pump_on(void)
{
	  HAL_GPIO_WritePin(WPUMP_GPIO_Port, WPUMP_Pin, GPIO_PIN_SET);
}

void pump_off(void)
{
	  HAL_GPIO_WritePin(WPUMP_GPIO_Port, WPUMP_Pin, GPIO_PIN_RESET);
}

#endif // #ifndef	SAMPLE_PROCESSES_ENABLED



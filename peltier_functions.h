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
 * peltier_functions.h
 *
 *  Created on: Oct 20, 2026
 *      Author: fil
 */

#ifndef PELTIER_FUNCTIONS_H_
#define PELTIER_FUNCTIONS_H_

extern	void peltier_enable(uint8_t channel);
extern	void peltier_disable(uint8_t channel);
extern	void pump_on(void);
extern	void pump_off(void);
extern	void peltier_set_cool(uint8_t channel);
extern	void peltier_set_heat(uint8_t channel);
extern	void peltier_ch_enable(uint8_t channel);
extern	void peltier_ch_disable(uint8_t channel);

#endif /* PELTIER_FUNCTIONS_H_ */

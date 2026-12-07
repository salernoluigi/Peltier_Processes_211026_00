/*
 * processes_table.c
 *
 *  Created on: Sep 13, 2023
 *      Author: fil
 */
#include "main.h"
#include "A_os_includes.h"

#ifndef	SAMPLE_PROCESSES_ENABLED

extern	void process1(uint32_t process_id);	//This is process1
extern	void process1_init(uint32_t process_id);

extern	void process2(uint32_t process_id);	//This is process2
extern	void process2_init(uint32_t process_id);	//This is process2

extern	void process3(uint32_t process_id);	//This is process1
extern	void process3_init(uint32_t process_id);	//This is process1

extern	void process4(uint32_t process_id);	//This is process2
extern	void process4_init(uint32_t process_id);

USRprcs_t	UserProcesses[USR_PROCESS_NUMBER] =
{
		{
				.user_init = process1_init,
				.user_process = process1,
				.stack_size = 2048,
		},
		{
				.user_init = process2_init,
				.user_process = process2,
				.stack_size = 2048,
		},
		{
				.user_init = process3_init,
				.user_process = process3,
				.stack_size = 256,
		},
		{
				.user_init = process4_init,
				.user_process = process4,
				.stack_size = 256,
		}
};
#endif // #ifndef	SAMPLE_PROCESSES_ENABLED


/**
  * @brief Simulink checkpoint logging of MBSAFE
  *    
  * Copyright (C) 2024, Frank Traenkle, Hochschule Heilbronn
  * 
  * This file is part of MAD.
  * MAD is free software: you can redistribute it and/or modify it under the terms 
  * of the GNU General Public License as published by the Free Software Foundation,
  * either version 3 of the License, or (at your option) any later version.
  * MAD is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY 
  * without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
  * See the GNU General Public License for more details.
  * You should have received a copy of the GNU General Public License along with MAD.
  * If not, see <https://www.gnu.org/licenses/>.
  */

#ifndef TIME_LOGGER_HPP
#define TIME_LOGGER_HPP

#include <cstdint>
#include <cstdlib>

#if ((MCU_RB_MACHINE_FAM != 1))
	#include <time.h>
	#ifdef __QNX__
	#include <sys/slog2.h>
	static bool slog_init = false;
	#else
	#include <stdio.h>
        #include "mbsafe-tp.hpp"
	#endif

#define UINT32_ARRAY_LEN 3

inline int32_t tmp_log_data(uint8_t tmp_id, uint32_t* arrayforuint32_au, uint8_t* arrayforuint8_au)
{
		char timebuf_au8[50] = {0};
		uint32_t buf_index = 0U;

		struct timespec start;
	#ifdef __QNX__
		static slog2_buffer_t buffer_handle_ast[1];//logging the prints
		static slog2_buffer_set_config_t   buffer_config;

		if (!slog_init)
		{
			/* You should use the name of your process to name the buffer set. */
			buffer_config.buffer_set_name = "mbrt_cpu_time_logger";

			/* These two buffers are configured below. */
			buffer_config.num_buffers = 1;

			/* Request an initial verbosity level. */
			buffer_config.verbosity_level = SLOG2_DEBUG1;

			buffer_config.buffer_config[0].buffer_name = "mbrt_cpu_time_log";
			buffer_config.buffer_config[0].num_pages = 7;

			/* registering slog buffer */
			if( -1 == slog2_register( &buffer_config, buffer_handle_ast, 0 ) ) {
				fprintf( stderr, "Error registering slogger2 buffer!\n" );
				return EXIT_FAILURE;
			}
			else
			{
				slog_init = true;
			}		
		}
	#endif
		if( clock_gettime( CLOCK_REALTIME, &start) == -1 ) {
			perror( "clock gettime" );
			return EXIT_FAILURE;
		}

		unsigned long long int clktm = start.tv_sec * 1000000000ULL + start.tv_nsec;

		buf_index += sprintf (&timebuf_au8[buf_index], "%lld", clktm);
		buf_index += sprintf (&timebuf_au8[buf_index], ",%d", tmp_id);
		for (uint32_t index_32 = 0U; index_32 < UINT32_ARRAY_LEN; index_32++) {
			buf_index += sprintf (&timebuf_au8[buf_index], ",%d", arrayforuint32_au[index_32]);
		}
		
	#ifdef __QNX__
		if(slog_init == true)
		{	
			slog2f ( buffer_handle_ast[0], 0, SLOG2_INFO,
					"[ %s ]",
					timebuf_au8);
		}
	#else
        tracepoint(mbsafe, cp, 0ULL, tmp_id, arrayforuint32_au);
	#endif

	return EXIT_SUCCESS;
}
#else
inline int32_T tmp_log_data(uint8_t tmp_id, uint32_t* arrayforuint32_au, uint8_t* arrayforuint8_au)
{
	//Gate Code
}
#endif

#endif //TIME_LOGGER_HPP

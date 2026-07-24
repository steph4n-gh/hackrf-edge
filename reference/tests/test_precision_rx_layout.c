/* SPDX-FileCopyrightText: Copyright 2026 HackRF Edge contributors
 * SPDX-License-Identifier: MIT OR Apache-2.0 */
#include "precision_rx_sidecar_v1.h"

#include <stddef.h>
#include <stdio.h>

#define CHECK_OFFSET(type, member, expected) \
	_Static_assert(offsetof(type, member) == (expected), #type "." #member)

CHECK_OFFSET(prx1_header_t, center_frequency_hz, 0);
CHECK_OFFSET(prx1_header_t, status_reports_generated, 80);
CHECK_OFFSET(prx1_header_t, magic, 96);
CHECK_OFFSET(prx1_header_t, aggregate_continuity_flags, 140);
CHECK_OFFSET(prx1_header_t, retained_record_count, 152);
CHECK_OFFSET(prx1_header_t, final_stream_epoch, 160);
CHECK_OFFSET(prx1_header_t, minimum_rms_dbfs_x10, 168);
CHECK_OFFSET(prx1_header_t, records_crc32c, 200);
CHECK_OFFSET(prx1_header_t, header_crc32c, 204);

CHECK_OFFSET(prx1_record_t, first_input_tick, 0);
CHECK_OFFSET(prx1_record_t, stream_epoch, 40);
CHECK_OFFSET(prx1_record_t, analysis_stride, 60);
CHECK_OFFSET(prx1_record_t, mean_i_q8, 72);
CHECK_OFFSET(prx1_record_t, robust_rms_dbfs_x10, 84);
CHECK_OFFSET(prx1_record_t, coherence_ppm, 100);

int main(void)
{
	puts("Precision RX sidecar v1 layout checks passed");
	return 0;
}

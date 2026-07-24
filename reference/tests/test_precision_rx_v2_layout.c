/* SPDX-FileCopyrightText: Copyright 2026 HackRF Edge contributors
 * SPDX-License-Identifier: MIT OR Apache-2.0 */
#include "precision_rx_sidecar_v2.h"

#include <stddef.h>
#include <stdio.h>

#define CHECK_OFFSET(type, member, expected) \
	_Static_assert(offsetof(type, member) == (expected), #type "." #member)

CHECK_OFFSET(prx2_header_t, center_frequency_hz, 0);
CHECK_OFFSET(prx2_header_t, status_reports_generated, 80);
CHECK_OFFSET(prx2_header_t, magic, 96);
CHECK_OFFSET(prx2_header_t, aggregate_continuity_flags, 140);
CHECK_OFFSET(prx2_header_t, retained_record_count, 152);
CHECK_OFFSET(prx2_header_t, final_stream_epoch, 160);
CHECK_OFFSET(prx2_header_t, minimum_rms_dbfs_x10, 168);
CHECK_OFFSET(prx2_header_t, terminal_reason, 200);
CHECK_OFFSET(prx2_header_t, capture_target_input_samples, 204);
CHECK_OFFSET(prx2_header_t, records_crc32c, 208);
CHECK_OFFSET(prx2_header_t, header_crc32c, 212);

CHECK_OFFSET(prx2_record_t, first_input_tick, 0);
CHECK_OFFSET(prx2_record_t, stream_epoch, 40);
CHECK_OFFSET(prx2_record_t, analysis_stride, 60);
CHECK_OFFSET(prx2_record_t, mean_i_q8, 72);
CHECK_OFFSET(prx2_record_t, robust_rms_dbfs_x10, 84);
CHECK_OFFSET(prx2_record_t, coherence_ppm, 100);

int main(void)
{
	puts("Precision RX sidecar v2 layout checks passed");
	return 0;
}

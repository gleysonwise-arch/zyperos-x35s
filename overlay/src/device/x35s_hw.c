/* SPDX-License-Identifier: GPL-3.0-only */
/* The Powkiddy X35S's facts for the logs pack's report (src/hwreport.h),
 * the R36S's way: its panel and its GPU as the kernel's log names them. */
#include "hwfacts.h"

void plat_hw_facts(hw_facts *f)
{
	static char klog[1 << 18];
	char line[160];

	memset(f, 0, sizeof *f);
	f->closed_total = -1;
	hwf_builtin_panel(f, NULL);
	hwf_common(f);
	hwf_klog(klog, sizeof klog);
	if (hw_klog_line(klog, "panel", line, sizeof line) || hw_klog_line(klog, "dsi", line, sizeof line))
		hwf_builtin_panel(f, line);
	if (hw_klog_line(klog, "panfrost", line, sizeof line))
		hwf_copy(f->gpu_kernel, sizeof f->gpu_kernel, line);
}

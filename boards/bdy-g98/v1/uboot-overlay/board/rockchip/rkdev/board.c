// SPDX-License-Identifier: GPL-2.0+
#include <dm.h>
#include <linux/delay.h>
#include <power/regulator.h>

int rk_board_late_init(void)
{
	struct udevice *dev;
	int ret;

	/* Drive GPIO0_D5 (sata0_pm_reset) high before the SCSI scan. */
	ret = regulator_get_by_platname("sata_pm_reset", &dev);
	if (ret) {
		printf("BDY-G98: sata_pm_reset regulator not found: %d\n", ret);
		return 0;
	}
	ret = regulator_set_enable(dev, true);
	if (ret && ret != -EALREADY)
		printf("BDY-G98: failed to enable sata_pm_reset: %d\n", ret);
	mdelay(200);
	return 0;
}

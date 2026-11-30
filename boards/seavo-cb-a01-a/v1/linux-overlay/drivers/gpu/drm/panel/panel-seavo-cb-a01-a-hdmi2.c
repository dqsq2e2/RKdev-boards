// SPDX-License-Identifier: GPL-2.0-only

#include <linux/delay.h>
#include <linux/module.h>
#include <linux/of.h>

#include <drm/drm_connector.h>
#include <drm/drm_mipi_dsi.h>
#include <drm/drm_modes.h>
#include <drm/drm_panel.h>
#include <video/display_timing.h>
#include <video/of_display_timing.h>
#include <video/videomode.h>

struct seavo_hdmi2 {
	struct drm_panel panel;
	struct drm_display_mode mode;
	u32 bus_flags;
};

static int seavo_hdmi2_prepare(struct drm_panel *panel)
{
	struct mipi_dsi_device *dsi = to_mipi_dsi_device(panel->dev);
	int ret;

	/* Match the Display On command sent by the board's factory firmware. */
	ret = mipi_dsi_dcs_set_display_on(dsi);
	if (ret < 0)
		return ret;

	msleep(120);
	return 0;
}

static int seavo_hdmi2_get_modes(struct drm_panel *panel, struct drm_connector *connector)
{
	struct seavo_hdmi2 *output = container_of(panel, struct seavo_hdmi2, panel);
	struct drm_display_mode *mode;

	mode = drm_mode_duplicate(connector->dev, &output->mode);
	if (!mode)
		return -ENOMEM;

	mode->type = DRM_MODE_TYPE_DRIVER | DRM_MODE_TYPE_PREFERRED;
	drm_mode_set_name(mode);
	drm_mode_probed_add(connector, mode);
	connector->display_info.bpc = 8;
	connector->display_info.bus_flags = output->bus_flags;
	return 1;
}

static const struct drm_panel_funcs seavo_hdmi2_funcs = {
	.prepare = seavo_hdmi2_prepare,
	.get_modes = seavo_hdmi2_get_modes,
};

static void seavo_hdmi2_remove_panel(void *data)
{
	drm_panel_remove(data);
}

static int seavo_hdmi2_probe(struct mipi_dsi_device *dsi)
{
	struct device *dev = &dsi->dev;
	struct seavo_hdmi2 *output;
	struct display_timing timing;
	struct videomode vm;
	int ret;

	output = devm_drm_panel_alloc(dev, struct seavo_hdmi2, panel,
				     &seavo_hdmi2_funcs, DRM_MODE_CONNECTOR_HDMIA);
	if (IS_ERR(output))
		return PTR_ERR(output);

	ret = of_get_display_timing(dev->of_node, "panel-timing", &timing);
	if (ret)
		return dev_err_probe(dev, ret, "Invalid HDMI2 timing\n");
	videomode_from_timing(&timing, &vm);
	drm_display_mode_from_videomode(&vm, &output->mode);
	drm_bus_flags_from_videomode(&vm, &output->bus_flags);

	dsi->lanes = 4;
	dsi->format = MIPI_DSI_FMT_RGB888;
	dsi->mode_flags = MIPI_DSI_MODE_VIDEO | MIPI_DSI_MODE_VIDEO_BURST |
			  MIPI_DSI_MODE_NO_EOT_PACKET | MIPI_DSI_MODE_LPM;

	drm_panel_add(&output->panel);
	ret = devm_add_action_or_reset(dev, seavo_hdmi2_remove_panel, &output->panel);
	if (ret)
		return ret;

	return devm_mipi_dsi_attach(dev, dsi);
}

static const struct of_device_id seavo_hdmi2_of_match[] = {
	{ .compatible = "seavo,cb-a01-a-hdmi2" },
	{ }
};
MODULE_DEVICE_TABLE(of, seavo_hdmi2_of_match);

static struct mipi_dsi_driver seavo_hdmi2_driver = {
	.probe = seavo_hdmi2_probe,
	.driver = {
		.name = "seavo-cb-a01-a-hdmi2",
		.of_match_table = seavo_hdmi2_of_match,
	},
};
module_mipi_dsi_driver(seavo_hdmi2_driver);

MODULE_DESCRIPTION("SEAVO CB-A01-A fixed HDMI2 output");
MODULE_LICENSE("GPL");

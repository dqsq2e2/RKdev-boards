# RKdev-boards

RKdev 的 Rockchip 板包和固件发布仓库。每个板包定义对应主板的设备树、启动介质、外设配置和镜像布局。主线 U-Boot、恢复网页和镜像构建工具来自 [RKdev](https://github.com/dqsq2e2/RKdev)。

| 主板 | 板包 | 启动介质 |
| --- | --- | --- |
| BDY-G98 | [`bdy-g98`](boards/bdy-g98/v1) | SPI NOR / eMMC |
| PHX-R3588 | [`phx-r3588`](boards/phx-r3588/v1) | eMMC |
| 九鼎 I3588 | [`9tripod-i3588`](boards/9tripod-i3588/v1) | eMMC |
| 科大讯飞 RK3588 AIUI | [`aiui-3588`](boards/aiui-3588/v1) | eMMC |
| 视美泰 AIOT-3588A V2.0 | [`aiot-3588a2`](boards/aiot-3588a2/v1) | eMMC |
| 贝启 BQ3588C | [`bearkey-bq3588c`](boards/bearkey-bq3588c/v1) | eMMC |
| Firefly ITX-3588J | [`firefly-itx-3588j`](boards/firefly-itx-3588j/v1) | eMMC |
| 信步 CB-A01-A | [`seavo-cb-a01-a`](boards/seavo-cb-a01-a/v1) | eMMC |
| 创泰丰 CTF3588 | [`ctf3588`](boards/ctf3588/v1) | eMMC |
| 亿道 TVI2211R | [`tvi2211r`](boards/tvi2211r/v1) | eMMC |

## 下载固件

在 [Releases](https://github.com/dqsq2e2/RKdev-boards/releases) 按板型和启动介质下载固件 ZIP。解压后得到完整镜像 `.img` 和配套升级清单 `.json`。镜像包含主线 U-Boot 和 RKdev 恢复系统。发布页也提供独立的 U-Boot 和 `SHA256SUMS`。

BDY-G98 的 SPI NOR 和 eMMC 共用引脚，请选择与硬件装配相符的版本。

## 构建与适配

在 [Actions → 按板型构建并发布](https://github.com/dqsq2e2/RKdev-boards/actions/workflows/ci.yml) 点击 **Run workflow**，选择板型和介质。从 `main` 构建成功后，镜像会发布到 Releases。

本地构建及外部固件输入见[构建指南](docs/build.md)。适配新板可在 `boards/<板型>/<修订>/` 或独立仓库中实现 [RKdev 板包接口](https://github.com/dqsq2e2/RKdev/blob/main/docs/board-package.md)。

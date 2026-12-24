# Changelog

## 1.9.0

- 提高 BLE 发射功率：`HAL/include/CONFIG.h` 的默认 `BLE_TX_POWER` 从 `LL_TX_POWEER_0_DBM`（0 dBm）改为 `LL_TX_POWEER_4_DBM`（+4 dBm），`HAL/MCU.c` 在 `BLE_LibInit` 时写入 `cfg.TxPower` 生效；固件已启用 DC-DC，典型发射电流约 3.5 mA → 8 mA（仅发射瞬间）。
- 版本号 1.9.0（BTHome `0x53`）；采样、计数、BTHome 对象、DataFlash、普通/OTA 协议（仍为 10）与 IAP 均未改。
- MounRiver Studio 工具链编译通过并重新生成 OTA 镜像与 manifest。

## 1.8.0

- 新增 `0x8C DECREMENT_COUNTER`：设备原始计数减 10（0.01 m³，下限 0）并通过 DataFlash 日志持久化、补发广播；普通广播窗口与 OTA 模式通道都接受固定帧 `8C 00 00 00 A5 5A`，响应 `[status, flags]`。
- INFO 协议版本升至 10（能力位保持 `0x1D`），版本号 1.8.0；配套 HA 集成 0.10.3 的「设备计数减0.01立方米」按钮。
- 新增 0x8C 帧策略与 OTA 校验用例；MounRiver Studio 工具链编译通过并重新生成 OTA 镜像。

## 1.7.0

- 新增 `0x89 CLEAR_COUNTER` 清零设备原始计数（追加 value=0 日志并读回校验），`0x8A SET_COUNTING` 暂停/恢复/切换计数（DataFlash 块 4 持久化），`0x8B GET_STATUS` 查询状态；响应统一为 `[status, flags]`，flags bit0 = 已暂停。
- 普通模式广播窗口与 OTA 模式通道都接受三条固定 6 字节配置帧（magic 0xA5 0x5A）；普通模式仍拒绝 ERASE/PROGRAM/VERIFY/END。
- 暂停期间保持采样/基线/广播，仅抑制计数累加与日志保存；进入暂停前先保存未落盘余量。
- INFO 能力位 byte9 增加 bit4（0x10），协议版本升为 9，byte15 上报暂停标志；版本号 1.7.0。
- 新增计数器控制帧策略测试与 OTA 校验用例；实际设备需用 MounRiver Studio 重新构建并烧录。

## 1.6.2

- 修复 OTA 复位前未保存 RAM 中燃气计数余量的问题；共同 `OtaMode_WriteRequest()` 入口现在先调用 `SaveToDataFlashNow()`，再写原 manual/scheduled 请求。
- 手动 B、三天定时窗口和普通模式远程唤醒均经过该共同入口；周期 0.1 m³保存策略、采样、累计、BTHome、协议 8 和 IAP 不变。
- 新增真实回调顺序测试，验证保存严格先于请求、每次请求均保存且 reason 不变；RISC-V 机器码也核对了两个公开入口的调用顺序。
- 35 个源文件全量构建，固件 Python 14 项、HA 58 项及 9 个 C 测试程序通过；完整 HEX 的 APP 与 bin 一致，非 APP 区域与 1.6.1 相同。
- 当前 1.6.1 升级到此版本前仍可能丢失最后不足 0.1 m³的余量，建议按 B 先保存再升级，或升级后按机械表读数校准；新保存路径仍待实机验证。

## 1.6.1

- 普通 BTHome 对象顺序修正为 `0x0C / 0x3D / 0x3E / 0x4C / 0x53`，消除 `0x4C` 排在 `0x3E` 前导致的 HA 顺序警告。
- 交换完整的阈值和燃气五字节对象，同步阈值偏移 14、燃气偏移 19；字段含义和 uint32 小端编码不变。
- 版本长度 5 时版本偏移仍为 24、AD length 为 27、完整广播仍为 31 字节；采样、计量、Flash、P/N、OTA 协议和 IAP 未改。
- 新增完整广播字节回归测试。35 个源文件全量构建、固件 Python 13 项、HA 58 项及 8 个 C 测试程序通过。
- 后续实机自然 OTA 已成功，阈值保持；同时发现 OTA 前未保存计数余量的问题，由 1.6.2 修复。HA 顺序警告停止增长仍待持续观察。

## 1.6.0

- 普通 BTHome 周期窗口改为 300 ms、50 ms 间隔的可连接广播，约 6 帧/分钟，采样周期不变。
- 新增普通模式 `0x88 ENTER_OTA` 固定帧；只写现有 OTA 请求并延迟复位，不开放普通模式擦写。
- 普通控制连接增加 5 秒超时，CONNECTED 与 CONNECTED_ADV 共用同一句柄和超时入口；B、三天定时 OTA、协议 8 CRC、IAP、原始计数和阈值逻辑保持。
- 配套 HA 0.8.0 完成下载校验、跨分钟等待、唤醒、阈值优先和新版本确认。
- 自动化构建和宿主测试通过不等于实机验证；普通窗口连接可靠性与功耗仍待实机测量。

更早版本说明见 `README.md` 和 `VERIFICATION.md`。

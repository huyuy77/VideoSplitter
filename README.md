# 视频分割器

Windows 原生视频分割工具。程序使用 FFmpeg 流复制（`-c copy`）按时间范围切分视频，不重新编码、不改变画质。

## 当前版本

- 支持 Windows 10/11 x64。
- 支持文件选择器多选和拖放导入。
- 后台使用 FFprobe 读取格式、大小和时长，界面保持响应。
- 可为选中文件设置开始时间、结束时间和分卷数量。
- 导入或应用新范围后，后台执行 10 点 × 5 秒的快速码率采样。
- 鼠标指向“分卷数量”单元格，会立即显示各分卷文件名和预估大小。
- 文件大小采用 Windows 常见的 1024 进制显示。
- 使用 FFmpeg `segment` muxer 和流复制输出分卷。
- 输出目录默认是当前用户桌面，也可选择其他固定磁盘目录。
- 支持取消处理，并清理取消时产生的输出目录。
- 发布版将 FFmpeg 与 FFprobe 嵌入 EXE，开发时优先读取相邻的 `ffmpeg-mini` 目录。

## 使用方式

1. 添加或拖入视频文件。
2. 选中文件，设置开始时间、结束时间和分卷数量。
3. 点击“应用范围”。程序会在后台重新执行快速预估。
4. 将鼠标移到该行的“分卷数量”单元格查看预估结果。
5. 点击“开始”执行流复制分割。

预估值只用于参考，不是容量保证。动态码率、关键帧位置、音视频封装开销都会影响最终大小。当前版本仍按时间切点输出，完成后请检查实际文件大小。

## 构建

推荐在 WSL2 中交叉编译 Windows x64：

```bash
cd /mnt/c/Users/wasx/Documents/ChatGPT/ffmpeg
cmake -S . -B build-wsl -G Ninja \
  -DCMAKE_SYSTEM_NAME=Windows \
  -DCMAKE_CXX_COMPILER=x86_64-w64-mingw32-g++ \
  -DCMAKE_RC_COMPILER=x86_64-w64-mingw32-windres
cmake --build build-wsl --parallel
```

产物：

- `build-wsl/VideoSplitter.exe`
- `build-wsl/VideoSplitterCoreTests.exe`

Windows 测试程序不能在 WSL 中执行。构建后应从 PowerShell 运行核心测试，并短暂启动 EXE 检查程序是否正常运行。

## 项目结构

- `src/core.*`：纯逻辑、容量显示、时间解析和快速预估计算。
- `src/main.cpp`：Win32 界面、后台队列、FFmpeg/FFprobe 子进程和分割流程。
- `tests/core_tests.cpp`：核心逻辑单元测试。
- `ffmpeg-mini/`：当前使用的 FFmpeg 与 FFprobe。
- `resources/app.rc`：图标、版本信息和内嵌工具资源。
- `docs/产品规划.md`：当前能力、限制与后续方向。
- `docs/开发执行方案.md`：与当前代码对应的技术说明和待办事项。

更完整的构建与发布注意事项见 [BUILD.md](BUILD.md)。

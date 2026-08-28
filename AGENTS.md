# 项目代理说明

本项目是 Windows 原生视频分割器，源码使用 C++20、Win32 API 和 CMake；开发环境推荐使用 WSL2 交叉编译 Windows x64 版本。

## WSL 编译

在 WSL 中进入 Windows 工作区：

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

MinGW 构建必须保留 `-municode -static-libgcc -static-libstdc++`，否则目标 Windows 机器可能提示缺少 `libgcc_s_seh-1.dll` 或 `libstdc++-6.dll`。

## 测试与 Windows 调试

WSL 不能直接执行 PE 格式的 Windows 测试程序，因此不要只依赖 WSL 中的 `ctest`。构建后从 PowerShell 执行：

```powershell
& .\build-wsl\VideoSplitterCoreTests.exe
$p = Start-Process .\build-wsl\VideoSplitter.exe -PassThru
Start-Sleep -Milliseconds 1500
if ($p.HasExited) { throw "VideoSplitter exited: $($p.ExitCode)" }
Stop-Process -Id $p.Id -Force
```

检查 EXE 是否仍依赖 MinGW DLL：

```bash
x86_64-w64-mingw32-objdump -p build-wsl/VideoSplitter.exe | grep 'DLL Name'
```

正常情况下只应看到 Windows 系统 DLL（如 `KERNEL32.dll`、`USER32.dll`、`COMCTL32.dll`、`ole32.dll` 等），不应出现 `libgcc_s_seh-1.dll` 或 `libstdc++-6.dll`。

## 裁剪版 FFmpeg

仓库中的 `ffmpeg-mini/ffmpeg.exe` 和 `ffmpeg-mini/ffprobe.exe` 是当前应用使用的裁剪版工具。优先复用它们，不要在没有能力矩阵或样本验证的情况下重新裁剪。

检查版本、配置和关键能力：

```bash
./ffmpeg-mini/ffmpeg.exe -version
./ffmpeg-mini/ffprobe.exe -version
./ffmpeg-mini/ffmpeg.exe -formats
./ffmpeg-mini/ffmpeg.exe -codecs
```

当前裁剪配置至少需要：

- 协议：`file`、`pipe`
- 解复用器：`mov`、`matroska`、`mpegts`、`avi`、`flv`
- 封装器：`mp4`、`matroska`、`mpegts`、`avi`、`segment`
- 解析器：`aac`、`h264`、`hevc`、`mpeg4video`、`mpegaudio`
- 比特流滤镜：`aac_adtstoasc`、`h264_mp4toannexb`、`hevc_mp4toannexb`

如果必须从 FFmpeg 源码重新构建，可在 WSL 中使用类似配置，并根据测试矩阵逐项增删：

```bash
./configure \
  --prefix=/opt/build/ffmpeg-mini-out \
  --arch=x86_64 --target-os=mingw32 \
  --cross-prefix=x86_64-w64-mingw32- \
  --enable-cross-compile --disable-autodetect \
  --disable-debug --disable-doc --disable-network \
  --disable-shared --enable-static --enable-small \
  --disable-runtime-cpudetect \
  --disable-avdevice --disable-swresample --disable-swscale \
  --disable-everything --enable-ffmpeg --enable-ffprobe \
  --enable-protocol=file --enable-protocol=pipe \
  --enable-demuxer=mov --enable-demuxer=matroska \
  --enable-demuxer=mpegts --enable-demuxer=avi --enable-demuxer=flv \
  --enable-muxer=mp4 --enable-muxer=matroska \
  --enable-muxer=mpegts --enable-muxer=avi --enable-muxer=segment \
  --enable-parser=aac --enable-parser=h264 --enable-parser=hevc \
  --enable-parser=mpeg4video --enable-parser=mpegaudio \
  --enable-bsf=aac_adtstoasc \
  --enable-bsf=h264_mp4toannexb --enable-bsf=hevc_mp4toannexb \
  --enable-filter=null \
  --extra-ldflags='-static -static-libgcc'
make -j"$(nproc)"
make install
```

重新裁剪后必须用 `ffmpeg -formats`、`-codecs`、`-bsfs`、`-protocols` 检查差异，并重新运行应用的核心测试和至少一个真实视频的 FFprobe/分割/容量验证。

## 资源嵌入

`resources/app.rc` 会把仓库内的两个 FFmpeg 二进制嵌入 EXE。发布构建前先更新 `ffmpeg-mini/`，再重新执行完整 CMake 配置和构建；开发运行时程序优先读取相邻的 `ffmpeg-mini` 目录，便于快速替换工具。


# Build

The project needs Visual Studio 2022 Build Tools (Desktop development with C++), the Windows 10/11 SDK, CMake 3.20+, and Ninja.

```powershell
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build
ctest --test-dir build --output-on-failure
```

`ffmpeg-mini/ffmpeg.exe` and `ffmpeg-mini/ffprobe.exe` are embedded into the Release executable by `resources/app.rc`. During normal development, the application instead prefers the adjacent `ffmpeg-mini` folder so tool updates do not require a full relink.

Run `build/VideoSplitter.exe`. The executable supports drag-and-drop, multi-file selection, DVD/CD presets, or a manually typed capacity such as `700 MB` or `4 GB`.

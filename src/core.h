#pragma once
#include <cstdint>
#include <filesystem>
#include <string>
#include <vector>

namespace vs {
struct MediaInfo { std::wstring format, codecs; std::uint64_t size{}; double duration{}; bool valid{}; std::wstring error; };
struct SplitPlan { std::uint64_t effectiveLimit{}, hardLimit{}; int parts{}; double partDuration{}; std::vector<double> cutTimes; };
struct BitrateSample { double start{}, end{}, bytesPerSecond{}; };

std::wstring FormatBytes(std::uint64_t bytes);
std::wstring FormatDuration(double seconds);
SplitPlan PlanSplits(std::uint64_t size, double duration, std::uint64_t hardLimit, double safety=.98);
SplitPlan PlanEqualSplits(double duration, int parts);
std::vector<std::uint64_t> EstimatePartSizes(double rangeStart, double rangeEnd, int parts, const std::vector<BitrateSample>& samples, std::uint64_t normalizeTo=0);
bool ParseTimecode(const std::wstring& text, double& seconds);
std::wstring ContainerFor(const std::wstring& format);
std::wstring ExtensionFor(const std::wstring& format, const std::wstring& sourceExt);
bool IsSupportedExtension(const std::filesystem::path& p);
bool IsRemovableOutput(const std::filesystem::path& p);
bool HasSpace(const std::filesystem::path& dir, std::uint64_t required);
std::wstring JsonString(const std::wstring& json, const std::wstring& key);
double JsonNumber(const std::wstring& json, const std::wstring& key, double fallback=0);
}

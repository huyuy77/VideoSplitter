#include "../src/core.h"
#include <cassert>
int main(){ using namespace vs; auto p=PlanSplits(700000000,100,650000000); assert(p.parts==2); assert(p.cutTimes.size()==1); assert(FormatDuration(3661)==L"01:01:01"); assert(IsSupportedExtension(L"a.MP4")); const std::wstring probe=L"{\"format\":{\"duration\": \"2782.553333\",\"size\": \"3135350912\"}}"; assert(JsonNumber(probe,L"duration")==2782.553333); assert(JsonNumber(probe,L"size")==3135350912.0); return 0; }

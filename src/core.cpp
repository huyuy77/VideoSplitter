#include "core.h"
#include <windows.h>
#include <algorithm>
#include <cmath>
#include <cwctype>
#include <iomanip>
#include <sstream>

namespace vs {
std::wstring FormatBytes(std::uint64_t b) { const wchar_t* u[]={L"B",L"KB",L"MB",L"GB",L"TB"}; double v=(double)b; int i=0; while(v>=1000&&i<4){v/=1000;i++;} std::wstringstream s; s<<std::fixed<<std::setprecision(i?2:0)<<v<<L' '<<u[i]; return s.str(); }
std::wstring FormatDuration(double x) { if(x<0)x=0; auto t=(int)std::llround(x); int h=t/3600,m=(t%3600)/60,sec=t%60; wchar_t b[32]; swprintf_s(b,L"%02d:%02d:%02d",h,m,sec); return b; }
SplitPlan PlanSplits(std::uint64_t size,double duration,std::uint64_t hard,double safety){ SplitPlan p; p.hardLimit=hard; p.effectiveLimit=(std::uint64_t)std::floor(hard*safety); p.parts=std::max(1,(int)std::ceil((double)size/p.effectiveLimit)); p.partDuration=p.parts?duration/p.parts:0; for(int i=1;i<p.parts;i++)p.cutTimes.push_back(p.partDuration*i); return p; }
SplitPlan PlanEqualSplits(double duration,int parts){ SplitPlan p; p.parts=std::max(1,parts); p.partDuration=std::max(0.0,duration)/p.parts; for(int i=1;i<p.parts;i++)p.cutTimes.push_back(p.partDuration*i); return p; }
bool ParseTimecode(const std::wstring& text,double& seconds){ std::wstring s; for(wchar_t c:text)if(!iswspace(c))s+=c; if(s.empty())return false; std::vector<double> values; size_t begin=0; while(begin<=s.size()){auto end=s.find(L':',begin);auto part=s.substr(begin,end==s.npos?s.size()-begin:end-begin);if(part.empty())return false;wchar_t* parsed=nullptr;double value=wcstod(part.c_str(),&parsed);if(parsed==part.c_str()||*parsed||value<0)return false;values.push_back(value);if(end==s.npos)break;begin=end+1;} if(values.size()>3)return false; if(values.size()>1&&values.back()>=60)return false; if(values.size()>2&&values[values.size()-2]>=60)return false; seconds=0;for(double value:values)seconds=seconds*60+value;return std::isfinite(seconds); }
std::wstring ContainerFor(const std::wstring& f){ auto x=f; std::transform(x.begin(),x.end(),x.begin(),towlower); if(x.find(L"matroska")!=std::wstring::npos||x.find(L"webm")!=std::wstring::npos)return L"matroska"; if(x.find(L"mpegts")!=std::wstring::npos)return L"mpegts"; if(x.find(L"avi")!=std::wstring::npos)return L"avi"; if(x.find(L"flv")!=std::wstring::npos)return L"flv"; return L"mp4"; }
std::wstring ExtensionFor(const std::wstring& f,const std::wstring& src){auto c=ContainerFor(f); if(c==L"matroska")return L".mkv"; if(c==L"mpegts")return L".ts"; if(c==L"avi")return L".avi"; if(c==L"flv")return L".flv"; auto e=src; if(!e.empty()&&e[0]!=L'.')e=L"."+e; return e.empty()?L".mp4":e;}
bool IsSupportedExtension(const std::filesystem::path& p){auto e=p.extension().wstring(); std::transform(e.begin(),e.end(),e.begin(),towlower); static const wchar_t* a[]={L".mp4",L".m4v",L".mkv",L".avi",L".mov",L".wmv",L".asf",L".flv",L".ts",L".mts",L".m2ts",L".mpg",L".mpeg",L".vob",L".webm",L".3gp",L".ogv",L".mxf"}; for(auto x:a)if(e==x)return true; return false;}
bool IsRemovableOutput(const std::filesystem::path& p){ auto root=p.root_path().wstring(); if(root.size()<2)return false; UINT t=GetDriveTypeW(root.c_str()); return t==DRIVE_REMOVABLE; }
bool HasSpace(const std::filesystem::path& d,std::uint64_t req){ ULARGE_INTEGER free{}; return GetDiskFreeSpaceExW(d.c_str(),&free,nullptr,nullptr)&&free.QuadPart>=req; }
std::wstring JsonString(const std::wstring& j,const std::wstring& key){ std::wstring k=L"\""+key+L"\""; auto p=j.find(k); if(p==j.npos)return {}; p=j.find(L':',p); p=j.find(L'\"',p); if(p==j.npos)return {}; auto e=j.find(L'\"',p+1); return e==j.npos?L"":j.substr(p+1,e-p-1); }
double JsonNumber(const std::wstring& j,const std::wstring& key,double fb){ std::wstring k=L"\""+key+L"\""; auto p=j.find(k); if(p==j.npos)return fb; p=j.find(L':',p); if(p==j.npos)return fb; ++p; while(p<j.size()&&(j[p]==L' '||j[p]==L'\t'||j[p]==L'\r'||j[p]==L'\n'||j[p]==L'\"'))++p; wchar_t* e=nullptr; double v=wcstod(j.c_str()+p,&e); return e==(j.c_str()+p)?fb:v; }
}

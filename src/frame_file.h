#pragma once
#include <OpenEXR/ImfRgbaFile.h>
#include <OpenEXR/ImfStdIO.h>
#include <filesystem>
#include <fstream>
#include <system_error>
#include <windows.h>

namespace frame_file {
namespace fs=std::filesystem;
using namespace OPENEXR_IMF_NAMESPACE;

inline void save(const fs::path& path,int w,int h,const Rgba* pixels,bool reuse){
 auto tmp=path;
 tmp+=".part";
 auto existing=fs::symlink_status(tmp);
 if(fs::exists(existing)&&(!fs::is_regular_file(existing)||fs::hard_link_count(tmp)!=1))
   throw std::runtime_error("unexpected staging path "+tmp.string());
 auto mode=std::ios::binary;
 if(reuse&&fs::exists(existing))mode|=std::ios::in;
 std::ofstream file;
 file.exceptions(std::ios::badbit|std::ios::failbit);
 file.open(tmp,mode);
 {
   StdOFStream stream(file,tmp.string().c_str());
   Header header(w,h,1,IMATH_NAMESPACE::V2f(0,0),1,INCREASING_Y,reuse?NO_COMPRESSION:PIZ_COMPRESSION);
   RgbaOutputFile f(stream,header,WRITE_RGB);
   f.setFrameBuffer(pixels,1,w);
   f.writePixels(h);
 }
 file.close();
 HANDLE handle=CreateFileW(tmp.c_str(),GENERIC_WRITE,FILE_SHARE_READ,nullptr,OPEN_EXISTING,0,nullptr);
 if(handle==INVALID_HANDLE_VALUE)throw std::system_error(GetLastError(),std::system_category(),"open for flush");
 DWORD error=FlushFileBuffers(handle)?ERROR_SUCCESS:GetLastError();
 CloseHandle(handle);
 if(error)throw std::system_error(error,std::system_category(),"flush EXR");
 if(!MoveFileExW(tmp.c_str(),path.c_str(),MOVEFILE_WRITE_THROUGH))
   throw std::system_error(GetLastError(),std::system_category(),"publish EXR");
}
}

cmake_minimum_required(VERSION 3.15)
project(StudentRecordManagementSystem CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(WX_ROOT "C:/msys64/mingw64")

include_directories(
    "${WX_ROOT}/lib/wx/include/msw-unicode-static-3.2"
    "${WX_ROOT}/include/wx-3.2"
)
add_definitions(-D__WXMSW__)
link_directories("${WX_ROOT}/lib")

add_executable(StudentRecordManagementSystem WIN32
    Momin/main.cpp
    Momin/MainFrame.cpp
    Furqan/StudentList.cpp
    Qasim/HashTable.cpp
    Qasim/StudentRepository.cpp
    Noor/FileManager.cpp
    Noor/RequestQueue.cpp
    Noor/Role.cpp
)

target_link_options(StudentRecordManagementSystem PRIVATE
    -static -static-libgcc -static-libstdc++
)

target_link_libraries(StudentRecordManagementSystem
    "${WX_ROOT}/lib/libwx_mswu_core-3.2.a"
    "${WX_ROOT}/lib/libwx_baseu-3.2.a"
    wx_baseu-3.2
    wxjpeg-3.2
    wxpng-3.2
    wxtiff-3.2
    wxzlib-3.2
    wxregexu-3.2
    lzma
    kernel32
    user32
    gdi32
    comdlg32
    winspool
    winmm
    shell32
    shlwapi
    comctl32
    ole32
    oleaut32
    uuid
    rpcrt4
    advapi32
    version
    ws2_32
    wininet
    oleacc
    uxtheme
)

add_custom_command(TARGET StudentRecordManagementSystem POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    "${CMAKE_SOURCE_DIR}/Momin/assets"
    "$<TARGET_FILE_DIR:StudentRecordManagementSystem>/assets"
)

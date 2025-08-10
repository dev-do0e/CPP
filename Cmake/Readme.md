CMake 작성 요령 — 외부 라이브러리 사용
빌드 과정 이해
C++ 빌드는 크게 두 단계로 나뉩니다.

단계	                역할	                      필요한 것	                 CMake 명령
컴파일 (.cpp → .obj)	소스 → 목적 파일 변환	       헤더(.h)	                 target_include_directories()
링크 (.obj → .exe/.dll)	목적 파일 + 라이브러리 연결	    라이브러리(.lib / .a)	  target_link_libraries()

.exe 생성 흐름
1. 컴파일 단계
헤더 경로를 /I 또는 -I로 컴파일러에 전달
예: #include <curl/curl.h> 가능하게 함

2. 링크 단계
라이브러리 경로 /LIBPATH 또는 -L와 라이브러리 이름 전달
.obj의 심볼을 .lib/.a에서 찾아 연결

3. 완성
실행 파일 .exe 또는 .dll 생성

외부 라이브러리 사용법
1) 권장 방식 — 패키지 & 임포트 타깃
find_package(CURL CONFIG REQUIRED)
target_link_libraries(MyApp PRIVATE CURL::libcurl)
자동으로 include 경로, 라이브러리, 필요한 시스템 라이브러리까지 연결

2) 수동 방식 — 직접 경로 지정
target_include_directories(MyApp PRIVATE "path/to/include") - 컴파일 단계에서 #include <>가 .h 파일을 찾을 수 있게 함.
target_link_directories(Tapioca PRIVATE "path/to/lib/") - 지정된 경로에서 .lib또는 .a를 검색할 수 있게 함. (하지만 어떤 라이브러리를 사용 할지는 미정.) (생략하고 아래거 하나로 가능)
target_link_libraries(MyApp PRIVATE libcurl Ws2_32 Wldap32 Crypt32 Normaliz) - 링크 단계에서 실제로 어떤 라이브러리를 연결할지 지정. (libcurl -> libcurl.lib 또는 libcurl.a 탐색)
**라이브러리 경로+이름 → 링커가 .lib 또는 .a를 연결
========================================
수동 방식 예시
cmake_minimum_required(VERSION 3.20)

# ✅ C++17 이상 사용
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

project(Tapioca CXX)

set(VCPKG_INSTALLED "D:/vcpkg/installed/x64-windows")

add_executable(Tapioca
    curlwrapper.cpp
    main.cpp
)

# include / lib 연결
target_include_directories(Tapioca PRIVATE
    "${VCPKG_INSTALLED}/include"
)

target_link_libraries(Tapioca PRIVATE
    "${VCPKG_INSTALLED}/lib/libcurl.lib"
    Ws2_32 Wldap32 Crypt32 Normaliz
)

=========================================
작성 팁
모든 설정은 target_* 명령으로 타깃에만 적용
전역 include_directories()/link_directories() 지양
PRIVATE / PUBLIC / INTERFACE 구분 명확히
패키지 매니저(vcpkg, Conan) 사용 시 find_package() + 임포트 타깃 적극 활용
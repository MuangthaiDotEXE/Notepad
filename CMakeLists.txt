cmake_minimum_required(VERSION 3.20)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED TRUE)
set(CMAKE_CXX_EXTENSIONS ON)

project(Notepad VERSION 1.0.0 LANGUAGES C CXX)

set(WX_COMPONENTS core base)

find_package(wxWidgets COMPONENTS ${WX_COMPONENTS} QUIET)
if (wxWidgets_FOUND)
	include(${wxWidgets_USE_FILE})
else ()
	include(FetchContent)

	set(wxBUILD_SHARED OFF CACHE BOOL "Build wxWidgets as static libraries" FORCE)
	set(wxBUILD_SAMPLES OFF CACHE BOOL "Disable wxWidgets samples" FORCE)
	set(wxBUILD_TESTS OFF CACHE BOOL "Disable wxWidgets tests" FORCE)
	set(wxBUILD_DEMOS OFF CACHE BOOL "Disable wxWidgets demos" FORCE)
	set(wxBUILD_BENCHMARKS OFF CACHE BOOL "Disable wxWidgets benchmarks" FORCE)
	
	set(wxUSE_WEBVIEW OFF CACHE BOOL "" FORCE)
	set(wxUSE_MEDIACTRL OFF CACHE BOOL "" FORCE)
	set(wxUSE_STC OFF CACHE BOOL "" FORCE)

	FetchContent_Declare(
		wxWidgets
		DOWNLOAD_EXTRACT_TIMESTAMP OFF
		URL https://github.com/wxWidgets/wxWidgets/releases/download/v3.4.0/wxWidgets-3.4.0.zip
	)

	FetchContent_MakeAvailable(wxWidgets)
endif()

set(SOURCES "Source/Notepad/Main.cpp" "Source/Notepad/App/App.h" "Source/Notepad/App/App.cpp" "Source/Notepad/App/Frame/Frame.h" "Source/Notepad/App/Frame/Frame.cpp")

add_executable(${PROJECT_NAME} WIN32 MACOSX_BUNDLE ${SOURCES})

source_group(TREE ${CMAKE_CURRENT_SOURCE_DIR} FILES ${SOURCES})

target_compile_definitions(${PROJECT_NAME} PRIVATE AppDirectory=\"${PROJECT_SOURCE_DIR}\")

if (wxWidgets_FOUND)
	target_link_libraries(${PROJECT_NAME} PRIVATE ${wxWidgets_LIBRARIES})
else ()
	foreach(wxComponent ${WX_COMPONENTS})
		target_link_libraries(${PROJECT_NAME} PRIVATE wx::${wxComponent})
	endforeach()
endif()

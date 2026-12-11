cmake_minimum_required(VERSION 3.22)

# The Windows VST3 carries the MSVC runtime so that it loads without the Visual C++ Redistributable.
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

project(VoiceEngine VERSION 0.1.0 LANGUAGES C CXX)
if(APPLE)
    enable_language(OBJC OBJCXX)
endif()
set(CMAKE_CXX_STANDARD 17)

set(JUCE_DIR $ENV{HOME}/JUCE CACHE PATH "JUCE source tree")
if(EXISTS ${JUCE_DIR}/CMakeLists.txt)
    add_subdirectory(${JUCE_DIR} ${CMAKE_BINARY_DIR}/juce EXCLUDE_FROM_ALL)
else()
    include(FetchContent)
    FetchContent_Declare(JUCE GIT_REPOSITORY https://github.com/juce-framework/JUCE.git GIT_TAG 8.0.6 GIT_SHALLOW TRUE)
    FetchContent_MakeAvailable(JUCE)
endif()

# The committed header is used where the Faust compiler is not installed.
find_program(FAUST faust)
if(FAUST)
    set(GENERATED ${CMAKE_BINARY_DIR}/generated)
    set(CHAIN ${GENERATED}/chain.hpp)
    add_custom_command(OUTPUT ${CHAIN}
        COMMAND ${CMAKE_COMMAND} -E make_directory ${GENERATED}
        COMMAND ${FAUST} -lang cpp ${CMAKE_SOURCE_DIR}/../chain.dsp -o ${CHAIN}
        DEPENDS ${CMAKE_SOURCE_DIR}/../chain.dsp)
else()
    set(GENERATED ${CMAKE_SOURCE_DIR}/generated)
    set(CHAIN ${GENERATED}/chain.hpp)
endif()

add_library(engine STATIC Engine.cpp ${CHAIN})
target_include_directories(engine PUBLIC ${CMAKE_SOURCE_DIR} PRIVATE ${GENERATED})
set_target_properties(engine PROPERTIES POSITION_INDEPENDENT_CODE ON)

add_executable(EngineTest EngineTest.cpp)
target_link_libraries(EngineTest PRIVATE engine)

juce_add_plugin(VoiceEngine
    COMPANY_NAME "Latticeworks"
    BUNDLE_ID "com.latticeworks.voiceengine"
    PLUGIN_MANUFACTURER_CODE Ltcw
    PLUGIN_CODE Vceg
    PRODUCT_NAME "VoiceEngine"
    FORMATS VST3
    VST3_CATEGORIES Fx "Pitch Shift"
    COPY_PLUGIN_AFTER_BUILD FALSE)
target_sources(VoiceEngine PRIVATE Plugin.cpp)
target_compile_definitions(VoiceEngine PUBLIC JUCE_VST3_CAN_REPLACE_VST2=0 JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0)
target_link_libraries(VoiceEngine PRIVATE engine juce::juce_audio_processors
    PUBLIC juce::juce_recommended_config_flags)

juce_add_console_app(HostCheck)
target_sources(HostCheck PRIVATE HostCheck.cpp)
target_compile_definitions(HostCheck PRIVATE JUCE_PLUGINHOST_VST3=1 JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0)
target_link_libraries(HostCheck PRIVATE juce::juce_audio_processors juce::juce_recommended_config_flags)

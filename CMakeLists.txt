cmake_minimum_required(VERSION 3.15)
set(CMAKE_OSX_DEPLOYMENT_TARGET "10.12" CACHE STRING "Minimum macOS")
set(CMAKE_OSX_ARCHITECTURES "x86_64" CACHE STRING "Architecture")
project(NowavesAnalogTape VERSION 1.0.0)
set(CMAKE_CXX_STANDARD 17)

set(JUCE_DIR_PATH "" CACHE PATH "Local JUCE 7.0.12 folder (optional)")
if(JUCE_DIR_PATH)
    add_subdirectory("${JUCE_DIR_PATH}" JUCE)
else()
    include(FetchContent)
    FetchContent_Declare(JUCE GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
                         GIT_TAG 7.0.12 GIT_SHALLOW TRUE)
    FetchContent_MakeAvailable(JUCE)
endif()

set(PLUGIN_FORMATS AU CACHE STRING "Plugin formats")
juce_add_plugin(NowavesAnalogTape
    PRODUCT_NAME "NOWAVES ANALOG TAPE"
    COMPANY_NAME "NOWAVES"
    BUNDLE_ID com.nowaves.analogtape
    PLUGIN_MANUFACTURER_CODE Nwvs
    PLUGIN_CODE Nwtp
    AU_MAIN_TYPE kAudioUnitType_Effect
    FORMATS ${PLUGIN_FORMATS})

juce_generate_juce_header(NowavesAnalogTape)
target_sources(NowavesAnalogTape PRIVATE
    Source/PluginProcessor.cpp Source/PluginEditor.cpp Source/DSP/Saturation.cpp)
target_compile_definitions(NowavesAnalogTape PUBLIC
    JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0 JUCE_VST3_CAN_REPLACE_VST2=0
    JUCE_DISPLAY_SPLASH_SCREEN=1)
target_link_libraries(NowavesAnalogTape PRIVATE juce::juce_audio_processors
    PUBLIC juce::juce_recommended_config_flags)

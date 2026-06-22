cmake_minimum_required(VERSION 3.15)
project(SeanDSP VERSION 0.1.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_subdirectory(../JUCE JUCE_build)

juce_add_gui_app(SeanDSP
    PRODUCT_NAME "SeanDSP"
)

target_sources(SeanDSP PRIVATE
    main.cpp
    AudioEngine.cpp
    AudioEngine.h
    DelayLine.cpp
    DelayLine.h
)

target_compile_definitions(SeanDSP PRIVATE
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
)

target_link_libraries(SeanDSP PRIVATE
    juce::juce_audio_utils
    juce::juce_gui_extra
    juce::juce_recommended_config_flags
    juce::juce_recommended_warning_flags
)
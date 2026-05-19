cmake_minimum_required(VERSION 3.15)
project(PassThroughApp VERSION 0.1.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_subdirectory(../JUCE JUCE_build)

juce_add_gui_app(PassThroughApp
    PRODUCT_NAME "PassThroughApp"
)

target_sources(PassThroughApp PRIVATE
    main.cpp
    AudioEngine.cpp
    AudioEngine.h
)

target_compile_definitions(PassThroughApp PRIVATE
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
)

target_link_libraries(PassThroughApp PRIVATE
    juce::juce_audio_utils
    juce::juce_gui_extra
    juce::juce_recommended_config_flags
    juce::juce_recommended_warning_flags
)
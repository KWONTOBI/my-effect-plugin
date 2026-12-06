cmake_minimum_required(VERSION 3.22)

project(MyEffectPlugin VERSION 0.1.0)

# JUCE is fetched automatically at a pinned version.
include(FetchContent)
FetchContent_Declare(
    JUCE
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG        9.0.6
    GIT_SHALLOW    TRUE
)
FetchContent_MakeAvailable(JUCE)

# macOS: build universal (Apple Silicon + Intel) binaries.
set(CMAKE_OSX_ARCHITECTURES "arm64;x86_64" CACHE STRING "" FORCE)
set(CMAKE_OSX_DEPLOYMENT_TARGET "11.0" CACHE STRING "" FORCE)

# Plugin formats: Standalone app and VST3 everywhere; AU only on macOS (Logic Pro).
set(PLUGIN_FORMATS Standalone VST3)
if(APPLE)
    list(APPEND PLUGIN_FORMATS AU)
endif()

juce_add_plugin(MyEffectPlugin
    COMPANY_NAME                  "KWONTOBI"
    PLUGIN_MANUFACTURER_CODE      Kwon
    PLUGIN_CODE                   Mefx
    FORMATS                       ${PLUGIN_FORMATS}
    PRODUCT_NAME                  "My Effect Plugin"
    IS_SYNTH                      FALSE
    NEEDS_MIDI_INPUT              FALSE
    NEEDS_MIDI_OUTPUT             FALSE
    IS_MIDI_EFFECT                FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS   FALSE
    COPY_PLUGIN_AFTER_BUILD       FALSE
    PLUGIN_NAME                   "My Effect Plugin"
    NEEDS_WEBVIEW2                FALSE
)

juce_generate_juce_header(MyEffectPlugin)

target_sources(MyEffectPlugin PRIVATE
    Source/PluginProcessor.cpp
    Source/PluginProcessor.h
    Source/PluginEditor.cpp
    Source/PluginEditor.h
)

target_compile_definitions(MyEffectPlugin PRIVATE
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0
    JUCE_DISPLAY_SPLASH_SCREEN=0
)

target_link_libraries(MyEffectPlugin PRIVATE
    juce::juce_audio_basics
    juce::juce_audio_devices
    juce::juce_audio_formats
    juce::juce_audio_plugin_client
    juce::juce_audio_processors
    juce::juce_audio_utils
    juce::juce_dsp
    juce::juce_gui_basics
    juce::juce_gui_extra
    juce::juce_recommended_config_flags
    juce::juce_recommended_lto_flags
    juce::juce_recommended_warning_flags
)

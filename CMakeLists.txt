cmake_minimum_required(VERSION 3.22)

project(ExampleFX VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ── Fetch JUCE from GitHub ──────────────────────────────────────────────────
include(FetchContent)
FetchContent_Declare(
    JUCE
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG        7.0.12                         # pin a stable release
    GIT_SHALLOW    TRUE
)
FetchContent_MakeAvailable(JUCE)

# ── Plugin target ───────────────────────────────────────────────────────────
juce_add_plugin(ExampleFX
    COMPANY_NAME           "MyCompany"
    PLUGIN_MANUFACTURER_CODE Myco
    PLUGIN_CODE              Exfx
    FORMATS                  VST3 AU Standalone    # build these formats
    PRODUCT_NAME             "Alex's Plugin"
    IS_SYNTH                 FALSE
    NEEDS_MIDI_INPUT         FALSE
    NEEDS_MIDI_OUTPUT        FALSE
    IS_MIDI_EFFECT           FALSE
    COPY_PLUGIN_AFTER_BUILD  FALSE
)

# ── Binary data (default cabinet IR) ────────────────────────────────────────
juce_add_binary_data(ExampleFX_BinaryData
    SOURCES
        Resources/default_cabinet.wav
)

# ── Generate JuceHeader.h ───────────────────────────────────────────────────
juce_generate_juce_header(ExampleFX)

# ── Source files ────────────────────────────────────────────────────────────
target_sources(ExampleFX
    PRIVATE
        Source/PluginProcessor.h
        Source/PluginProcessor.cpp
        Source/PluginEditor.h
        Source/PluginEditor.cpp
)

# ── JUCE modules ────────────────────────────────────────────────────────────
target_link_libraries(ExampleFX
    PRIVATE
        juce::juce_audio_utils
        juce::juce_dsp
        ExampleFX_BinaryData
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_lto_flags
        juce::juce_recommended_warning_flags
)

# ── ASIO SDK ────────────────────────────────────────────────────────────────
target_include_directories(ExampleFX
    PRIVATE
        "C:/Users/Alex/Documents/JUCEProjects/ASIOSDK/common"
)

# ── Compile definitions ────────────────────────────────────────────────────
target_compile_definitions(ExampleFX
    PUBLIC
        JUCE_ASIO=1
        JUCE_WEB_BROWSER=0
        JUCE_USE_CURL=0
        JUCE_VST3_CAN_REPLACE_VST2=0
        JUCE_DISPLAY_SPLASH_SCREEN=0
)

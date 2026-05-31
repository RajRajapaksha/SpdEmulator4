cmake_minimum_required(VERSION 3.20)
project(SpdEmulator VERSION 1.0.0 LANGUAGES CXX)

# Enable C++17
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# JUCE will handle Windows subsystem (GUI)
if(WIN32)
    set(CMAKE_WIN32_EXECUTABLE ON)
endif()

# Find JUCE (or download if not available)
# Option 1: system-installed JUCE (set JUCE_ROOT in CMake cache)
if(DEFINED ENV{JUCE_ROOT})
    set(JUCE_ROOT $ENV{JUCE_ROOT} CACHE PATH "JUCE root directory")
else()
    # Option 2: automatically download JUCE from GitHub
    include(FetchContent)
    FetchContent_Declare(
        JUCE
        GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
        GIT_TAG        7.0.12    # Use a stable release
        GIT_SHALLOW    TRUE
    )
    FetchContent_MakeAvailable(JUCE)
endif()

# Add the JUCE library modules
juce_add_gui_app(SpdEmulator
    # Source files (all .cpp files recursively)
    SOURCES
        Source/Main.cpp
        Source/MainComponent.cpp
        Source/Audio/AudioEngine.cpp
        Source/Audio/DrumSynthesizer.cpp
        Source/Audio/VoiceManager.cpp
        Source/Audio/DrumVoice.cpp
        Source/Audio/SampleCache.cpp
        Source/MIDI/MidiManager.cpp
        Source/MIDI/MidiRouter.cpp
        Source/PadEngine/PadData.cpp
        Source/PadEngine/PadManager.cpp
        Source/UI/Components/DrumPad.cpp
        Source/UI/Components/SevenSegDisplay.cpp
        Source/UI/Components/NavButton.cpp
        Source/Core/PatchManager.cpp
        Source/Core/AppState.cpp
        Source/Utils/ThreadUtilities.cpp
    # Header files (for IDE)
    HEADERS
        Source/MainComponent.h
        Source/Audio/AudioEngine.h
        Source/Audio/DrumSynthesizer.h
        Source/Audio/VoiceManager.h
        Source/Audio/DrumVoice.h
        Source/Audio/SampleCache.h
        Source/MIDI/MidiManager.h
        Source/MIDI/MidiRouter.h
        Source/PadEngine/PadData.h
        Source/PadEngine/PadManager.h
        Source/UI/Components/DrumPad.h
        Source/UI/Components/SevenSegDisplay.h
        Source/UI/Components/NavButton.h
        Source/UI/PanelSkin.h
        Source/Core/PatchManager.h
        Source/Core/AppState.h
        Source/Utils/LockFreeQueue.h
        Source/Utils/ThreadUtilities.h
)

# Configure JUCE modules
target_compile_definitions(SpdEmulator PRIVATE
    JUCE_ASIO=1           # Enable ASIO support
    JUCE_WASAPI=1         # Fallback to WASAPI if ASIO not available
    JUCE_DIRECTSOUND=0    # Disable older APIs
)

# ASIO SDK location – provide path via cache variable or environment variable
if(DEFINED ENV{ASIO_SDK_DIR})
    set(ASIO_SDK_DIR $ENV{ASIO_SDK_DIR} CACHE PATH "ASIO SDK root directory")
endif()
if(ASIO_SDK_DIR)
    target_include_directories(SpdEmulator PRIVATE "${ASIO_SDK_DIR}/common")
    message(STATUS "ASIO SDK found at ${ASIO_SDK_DIR}")
else()
    message(WARNING "ASIO SDK not set. ASIO support will be disabled. Set ASIO_SDK_DIR or environment variable ASIO_SDK_DIR.")
    target_compile_definitions(SpdEmulator PRIVATE JUCE_ASIO=0)
endif()

# Windows specific: link required libraries
if(WIN32)
    target_link_libraries(SpdEmulator
        winmm         # Multimedia timers (timeBeginPeriod)
        ws2_32        # Windows sockets (for some JUCE features)
    )
endif()

# Set icon for Windows executable (optional)
if(WIN32 AND EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/resources/app.ico")
    target_sources(SpdEmulator PRIVATE resources/app.ico)
    set_target_properties(SpdEmulator PROPERTIES
        LINK_FLAGS "/ENTRY:mainCRTStartup"
    )
endif()

# Enable link-time optimization in Release builds
set_property(TARGET SpdEmulator PROPERTY INTERPROCEDURAL_OPTIMIZATION_RELEASE TRUE)

# Copy sample files (optional – create a data directory)
add_custom_command(TARGET SpdEmulator POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E make_directory ${CMAKE_CURRENT_BINARY_DIR}/samples
    COMMENT "Creating samples directory"
)
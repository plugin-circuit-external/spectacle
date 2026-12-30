# Spectacle as a WCLAP, see docs/dpf.md in circuit-forge
cmake_minimum_required(VERSION 3.25)
project(spectacle VERSION 2.0.0 LANGUAGES C CXX ASM)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CIRCUIT_FORGE "${CMAKE_CURRENT_LIST_DIR}/../../circuit-forge" CACHE PATH "circuit-forge checkout")

set(ROOT "${CMAKE_CURRENT_LIST_DIR}/..")
set(SRC "${ROOT}/sources")
set(LIBS "${ROOT}/thirdparty")
set(CIRCUIT_FORGE_DPF "${ROOT}/dpf")
include("${CIRCUIT_FORGE}/cmake/circuit-forge-dpf.cmake")

set(BUNDLE "${CMAKE_BINARY_DIR}/spectacle.wclap")
set(INFO "${ROOT}/plugins/spectacle/meta")
add_executable(spectacle "${SRC}/plugin/Parameters.cpp")
target_include_directories(spectacle PRIVATE "${SRC}")
target_compile_definitions(spectacle PRIVATE _GNU_SOURCE=1)

if(EMSCRIPTEN)
    # The fonts as lists of bytes, what the original's Makefile does with od and awk
    foreach(font liberation/LiberationSans-Regular.ttf fontawesome/Font-Awesome-5-Free-Solid-900.otf)
        set(file "${ROOT}/resources/fonts/${font}.gz")
        set(out "${CMAKE_BINARY_DIR}/res/fonts/${font}")
        get_filename_component(folder "${out}" DIRECTORY)
        file(MAKE_DIRECTORY "${folder}")
        execute_process(COMMAND gzip -dc "${file}" OUTPUT_FILE "${out}" COMMAND_ERROR_IS_FATAL ANY)
        file(READ "${out}" bytes HEX)
        string(REGEX REPLACE "(..)" "0x\\1," bytes "${bytes}")
        file(CONFIGURE OUTPUT "${out}.h" CONTENT "${bytes}" @ONLY)
        set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${file}")
    endforeach()
    set(components SpectrumView MainToolBar FloatingWindow SpinBoxChooser Slider TextLabel SelectionRectangle ResizeHandle)
    list(TRANSFORM components REPLACE "(.+)" "${SRC}/ui/components/\\1.cpp")
    target_sources(spectacle PRIVATE ${components} "${SRC}/plugin/UISpectralAnalyzer.cpp" "${SRC}/plugin/Config.cpp"
        "${SRC}/plugin/ColorPalette.cpp" "${SRC}/plugin/FontDefs.cpp" "${SRC}/ui/FontEngine.cpp" "${SRC}/util/format_string.cpp"
        "${LIBS}/spline/spline/spline.cpp" "${LIBS}/simpleini/ConvertUTF.cpp")
    target_include_directories(spectacle PRIVATE "${CMAKE_BINARY_DIR}/res" "${LIBS}/spline" "${LIBS}/simpleini")
    circuit_forge_dpf_editor(spectacle BUNDLE "${BUNDLE}" INFO "${INFO}" PAGE "${CMAKE_CURRENT_LIST_DIR}/index.html")
else()
    include(FetchContent)
    FetchContent_Declare(kissfft URL https://github.com/mborgerding/kissfft/archive/refs/tags/131.1.0.tar.gz
        URL_HASH SHA256=76c1aac87ddb7258f34b08a13f0eebf9e53afa299857568346aa5c82bcafaf1a SOURCE_SUBDIR sources-only DOWNLOAD_EXTRACT_TIMESTAMP FALSE)
    FetchContent_MakeAvailable(kissfft)
    # COPYING only names it: the full text goes beside it, for the notices
    file(COPY_FILE "${kissfft_SOURCE_DIR}/LICENSES/BSD-3-Clause" "${kissfft_SOURCE_DIR}/LICENSE" ONLY_IF_DIFFERENT)
    target_sources(spectacle PRIVATE module.cpp "${SRC}/plugin/PluginSpectralAnalyzer.cpp" "${SRC}/dsp/FFTPlanner.cpp"
        "${SRC}/dsp/SpectralAnalyzer.cpp" "${SRC}/dsp/STFT.cpp" "${SRC}/dsp/MultirateSTFT.cpp"
        "${LIBS}/spin_mutex/src/SpinMutex.cpp" "${kissfft_SOURCE_DIR}/kiss_fft.c" "${kissfft_SOURCE_DIR}/kiss_fftr.c")
    target_include_directories(spectacle PRIVATE kissfft "${kissfft_SOURCE_DIR}" "${LIBS}/blink" "${LIBS}/hiir-1.33"
        "${LIBS}/spin_mutex/src")
    target_compile_definitions(spectacle PRIVATE WCLAP_DPF_VERSION="${PROJECT_VERSION}"
        WCLAP_DPF_DESCRIPTION="A graphical spectral analyzer")
    circuit_forge_dpf_module(spectacle BUNDLE "${BUNDLE}" INFO "${INFO}")
endif()

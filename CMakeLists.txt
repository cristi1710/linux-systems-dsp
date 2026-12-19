cmake_minimum_required(VERSION 3.16)

project(LinuxSystemsDSP LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_compile_options(-Wall -Wextra -Wpedantic)

find_package(Threads REQUIRED)

# DSP library

add_library(dsp_core STATIC
    src/signal_generator.cpp
    src/fir_filter.cpp
    src/iir_filter.cpp
    src/frequency_response.cpp
    src/spectral_analysis.cpp
    src/streaming_filter.cpp
)

target_include_directories(dsp_core PUBLIC include)

# Linux support library

add_library(linux_support STATIC
    src/sample_queue.cpp
    src/timing_stats.cpp
    src/system_monitor.cpp
    src/stream_config.cpp
)

target_include_directories(linux_support PUBLIC include)
target_link_libraries(linux_support PUBLIC Threads::Threads)

# Applications

add_executable(linux_dsp src/main.cpp)
target_link_libraries(linux_dsp PRIVATE dsp_core)

add_executable(linux_stream src/stream_main.cpp)
target_link_libraries(linux_stream PRIVATE dsp_core linux_support)

add_executable(linux_threaded src/threaded_main.cpp)
target_link_libraries(linux_threaded PRIVATE dsp_core linux_support)

# Benchmarks

add_executable(benchmark_fft benchmarks/benchmark_fft.cpp)
target_link_libraries(benchmark_fft PRIVATE dsp_core)

# Tests

enable_testing()

add_executable(test_signal_generator tests/test_signal_generator.cpp)
target_link_libraries(test_signal_generator PRIVATE dsp_core)
add_test(NAME SignalGeneratorTest COMMAND test_signal_generator)

add_executable(test_fir_filter tests/test_fir_filter.cpp)
target_link_libraries(test_fir_filter PRIVATE dsp_core)
add_test(NAME FIRFilterTest COMMAND test_fir_filter)

add_executable(test_frequency_response tests/test_frequency_response.cpp)
target_link_libraries(test_frequency_response PRIVATE dsp_core)
add_test(NAME FrequencyResponseTest COMMAND test_frequency_response)

add_executable(test_spectral_analysis tests/test_spectral_analysis.cpp)
target_link_libraries(test_spectral_analysis PRIVATE dsp_core)
add_test(NAME SpectralAnalysisTest COMMAND test_spectral_analysis)

add_executable(test_iir_filter tests/test_iir_filter.cpp)
target_link_libraries(test_iir_filter PRIVATE dsp_core)
add_test(NAME IIRFilterTest COMMAND test_iir_filter)

add_executable(test_streaming_filter tests/test_streaming_filter.cpp)
target_link_libraries(test_streaming_filter PRIVATE dsp_core)
add_test(NAME StreamingFilterTest COMMAND test_streaming_filter)

add_executable(test_timing_stats tests/test_timing_stats.cpp)
target_link_libraries(test_timing_stats PRIVATE linux_support)
add_test(NAME TimingStatsTest COMMAND test_timing_stats)

add_executable(test_sample_queue tests/test_sample_queue.cpp)
target_link_libraries(test_sample_queue PRIVATE linux_support)
add_test(NAME SampleQueueTest COMMAND test_sample_queue)
set_tests_properties(SampleQueueTest PROPERTIES TIMEOUT 10)

add_executable(test_stream_config tests/test_stream_config.cpp)
target_link_libraries(test_stream_config PRIVATE linux_support)
add_test(
    NAME StreamConfigTest
    COMMAND test_stream_config ${CMAKE_CURRENT_SOURCE_DIR}/tests/data
)

add_executable(test_system_monitor tests/test_system_monitor.cpp)
target_link_libraries(test_system_monitor PRIVATE linux_support)
add_test(NAME SystemMonitorTest COMMAND test_system_monitor)
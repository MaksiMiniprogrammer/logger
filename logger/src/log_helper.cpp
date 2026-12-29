#include <logger/log_helper.h>
#include <logger/spdlog.h>
#include <logger/sinks/rotating_file_sink.h>
#include <logger/sinks/stdout_color_sinks.h>
#include <iostream>
#include <memory>
#include <vector>

namespace model
{
namespace logging 
{

bool InitSpdlogMain(const std::string& processName)
{
    try 
    {
        const std::string log_dir = "/var/log/chronos_build/";
        const size_t max_size = 1024 * 1024 * 10; 
        const size_t max_files = 5;

        auto everything_sink = std::make_shared<spdlog::sinks::rotating_file_sink_mt>(
            log_dir + "everything.log", max_size, max_files);
        everything_sink->set_level(spdlog::level::trace);

        auto info_sink = std::make_shared<spdlog::sinks::rotating_file_sink_mt>(
            log_dir + "info.log", max_size, max_files);
        info_sink->set_level(spdlog::level::info);

        auto warn_sink = std::make_shared<spdlog::sinks::rotating_file_sink_mt>(
            log_dir + "warnings.log", max_size, max_files);
        warn_sink->set_level(spdlog::level::warn);

        auto err_sink = std::make_shared<spdlog::sinks::rotating_file_sink_mt>(
            log_dir + "errors.log", max_size, max_files);
        err_sink->set_level(spdlog::level::err);

        std::vector<spdlog::sink_ptr> sinks 
        {
            everything_sink, info_sink, warn_sink, err_sink
        };
        
        auto logger = std::make_shared<spdlog::logger>(processName, sinks.begin(), sinks.end());
        
        spdlog::set_default_logger(logger);
        spdlog::set_pattern("[%Y-%m-%d %H:%M:%S.%e] [%n] [%l] %v");
        spdlog::set_level(spdlog::level::trace);
        
        spdlog::flush_on(spdlog::level::info);
        spdlog::flush_every(std::chrono::seconds(3));

    } 
    catch (const spdlog::spdlog_ex& ex) 
    {
        std::cerr << "Log initialization failed: " << ex.what() << std::endl;
        return false;
    }
    return true;
}

void ShutdownSpdlogMain() 
{
    spdlog::shutdown();
}
}
} // namespace chronos_build::logging

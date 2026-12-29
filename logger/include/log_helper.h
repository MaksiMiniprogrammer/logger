#pragma once

#ifndef CB_LOGGER_HELPER_H
#define CB_LOGGER_HELPER_H

#include <string>

namespace model
{
namespace logging 
{

bool InitSpdlogMain(const std::string& processName);
void ShutdownSpdlogMain();

} // namespace chronos_build::logging
}
#endif
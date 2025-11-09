#ifndef EFFECT_LOGGER_H
#define EFFECT_LOGGER_H

#include <source_location>
#include <string>
namespace effect {

void log_err(std::string message, std::source_location source_info, bool fatal);

}

#endif

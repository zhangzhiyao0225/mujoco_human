#pragma once

#include "bitbot_kernel/utils/logger.hpp"

namespace bitbot
{
  using ConsoleLoggerLogger = tpl::LoggerTpl<details::ConsoleLoggerImpl>;
  using FileLoggerLogger = tpl::LoggerTpl<details::FileLoggerImpl>;

  typedef FileLoggerLogger Logger;
}

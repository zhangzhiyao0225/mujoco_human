#pragma once
#ifndef LOGGER_TMP_HPP_
#define LOGGER_TMP_HPP_

#include "spdlog/spdlog.h"
#include "cfg/cfgparser.h"

#include "spdlog/async.h"
#include "spdlog/sinks/stdout_color_sinks.h"
#include "spdlog/sinks/basic_file_sink.h"
#include "spdlog/sinks/rotating_file_sink.h"

#ifndef DEFINED_LOGGER_INSTANCE
#define DEFINED_LOGGER_INSTANCE(T) \
  static T &instance()             \
  {                                \
    static T _i;                   \
    return _i;                     \
  }

#endif // DEFINED_LOGGER_INSTANCE
using SpdLoggerSharedPtr = std::shared_ptr<spdlog::logger>;
namespace bitbot
{
  namespace details
  {
    struct LoggerImplBase
    {
      void SetLoggerLevel(spdlog::level::level_enum l)
      {
        _level = l;
      }

      spdlog::level::level_enum _level;
      SpdLoggerSharedPtr _log_ptr;
    };

    struct ConsoleLoggerImpl : public LoggerImplBase
    {
      ConsoleLoggerImpl()
      {
      }

    public:
      void Build(const std::string &logname)
      {
        auto console_sink = std::make_shared<spdlog::sinks::stdout_color_sink_mt>();
        console_sink->set_level(_level);
        // console_sink->set_pattern("[%Y-%m-%d %H:%M:%S.%e] [%^%l%$] %v");
        console_sink->set_pattern("[%H:%M:%S.%e][%^%l%$] %v");

        _log_ptr = std::make_shared<spdlog::logger>(spdlog::logger("main_logger", {console_sink}));
        _log_ptr->set_level(console_sink->level());
        spdlog::register_logger(_log_ptr);
      }

      DEFINED_LOGGER_INSTANCE(ConsoleLoggerImpl);
    };

    struct FileLoggerImpl : public LoggerImplBase
    {
      FileLoggerImpl()
      {
      }

    public:
      void Build(const std::string &logname)
      {
        build_impl(logname);
      }

      DEFINED_LOGGER_INSTANCE(FileLoggerImpl);

    private:
      void build_impl(const std::string &logname)
      {
        auto file_sink = std::make_shared<spdlog::sinks::rotating_file_sink_mt>(logname, 524288000, 50);
        file_sink->set_level(_level);
        file_sink->set_pattern("[%H:%M:%S.%e][%^%l%$] %v");

        _log_ptr = std::make_shared<spdlog::logger>("file_logger", file_sink);
        _log_ptr->set_level(file_sink->level());
        _log_ptr->flush_on(file_sink->level());
        spdlog::register_logger(_log_ptr);
      }
    };
  }

  namespace tpl
  {
    template <typename T>
    class LoggerTpl
    {
    public:
      LoggerTpl() = default; //: impl_(T::instance()){};

      static SpdLoggerSharedPtr ConsoleLogger() { return Instance()._log_ptr; };

      static SpdLoggerSharedPtr Logger() { return Instance()._log_ptr; };
      void SetLoggerCfg(const std::string &cfgfile)
      {
        ConfigParser parser;
        parser.ParseFile(cfgfile);

        std::string pn, ln;
        if (auto logger_node = parser.GetBitbotNode().child("logger"); logger_node != NULL)
        {
          ConfigParser::ParseAttribute2s(pn, logger_node.attribute("path"));
          ConfigParser::ParseAttribute2s(ln, logger_node.attribute("file"));
          std::string level;
          ConfigParser::ParseAttribute2s(level, logger_node.attribute("level"));
          if (!level.empty())
          {
            if (level.compare("off") == 0)
            {
              Instance().SetLoggerLevel(spdlog::level::off);
            }
            else if (level.compare("critical") == 0)
            {
              Instance().SetLoggerLevel(spdlog::level::critical);
            }
            else if (level.compare("error") == 0)
            {
              Instance().SetLoggerLevel(spdlog::level::err);
            }
            else if (level.compare("warn") == 0)
            {
              Instance().SetLoggerLevel(spdlog::level::warn);
            }
            else if (level.compare("info") == 0)
            {
              Instance().SetLoggerLevel(spdlog::level::info);
            }
            else if (level.compare("debug") == 0)
            {
              Instance().SetLoggerLevel(spdlog::level::debug);
            }
            else if (level.compare("trace") == 0)
            {
              Instance().SetLoggerLevel(spdlog::level::trace);
            }
          }
        }

        if (!pn.empty())
        {
          if (*pn.rbegin() != '/' && *pn.rbegin() != '\\')
          {
            pn += "/";
          }
        }
        if (ln.empty())
        {
          ln = "lower.log";
        }
        Instance().Build(pn + ln);
      };

    public:
      using Console = SpdLoggerSharedPtr;

    public:
      static T &Instance() { return T::instance(); };
    };

  } // namespace tpl

}

#endif // LOGGER_TMP_HPP_

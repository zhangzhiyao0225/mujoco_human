#pragma once

#include <execinfo.h>
#include <signal.h>
#include <unistd.h>
#include <cstdlib>
#include <cstdio>
#include <cstring>
#include <ctime>
#include <fstream>
#include <sstream>

namespace realsense_app
{
    inline std::string GetTimestamp()
    {
        time_t now = time(nullptr);
        char buf[64];
        strftime(buf, sizeof(buf), "%Y-%m-%d_%H-%M-%S", localtime(&now));
        return std::string(buf);
    }

    inline std::string GetDumpLogPath()
    {
        std::string dir = "/tmp/realsense_crash_log";
        return dir + ".log";
    }

    inline void PrintStackTraceToFile(FILE* fp)
    {
        constexpr int max_frames = 100;
        void* addrlist[max_frames];
        int addrlen = backtrace(addrlist, max_frames);

        if (addrlen == 0)
        {
            fprintf(fp, "  <empty, possibly corrupt>\n");
            return;
        }

        char** symbollist = backtrace_symbols(addrlist, addrlen);
        fprintf(fp, "========== C++ 崩溃堆栈 ==========\n");
        for (int i = 0; i < addrlen; i++)
        {
            fprintf(fp, "[%02d] %s\n", i, symbollist[i]);
        }
        fprintf(fp, "==================================\n");
        free(symbollist);
    }

    inline void SignalHandler(int signum)
    {
        const char* msg = strsignal(signum);
        std::string path = GetDumpLogPath();

        FILE* fp = fopen(path.c_str(), "w");
        if (fp)
        {
            fprintf(fp, "🛑 捕获到致命信号: %d (%s)\n", signum, msg);
            PrintStackTraceToFile(fp);
            fclose(fp);
            fprintf(stderr, "\n📝 崩溃日志已保存至: %s\n", path.c_str());
        }
        else
        {
            fprintf(stderr, "❌ 无法创建崩溃日志文件: %s\n", path.c_str());
        }

        // 同时输出到控制台
        fprintf(stderr, "\n🛑 捕获到致命信号: %d (%s)\n", signum, msg);
        PrintStackTraceToFile(stderr);

        exit(EXIT_FAILURE);
    }

    inline void installCrashHandler()
    {
        signal(SIGSEGV, SignalHandler); // segmentation fault
        signal(SIGABRT, SignalHandler); // abort
        signal(SIGFPE, SignalHandler);  // divide by zero, floating point
        signal(SIGILL, SignalHandler);  // illegal instruction
        signal(SIGBUS, SignalHandler);  // bus error
    }

} // namespace realsense_app

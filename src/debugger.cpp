#include "headers/debugger.hpp"

void Debugger::run() {
    int wait_status;
    char* line;
    waitpid(m_pid, &wait_status, 0);
    
    while ((line = linenoise("minidgb> ")) != nullptr) {
        handle_command(line);
        linenoiseHistoryAdd(line);
        linenoiseFree(line);
    }
}

void Debugger::continue_execution() {
    ptrace(PTRACE_CONT, m_pid, NULL, NULL);
    int wait_status;
    waitpid(m_pid, &wait_status, 0);
}

void Debugger::handle_command(const std::string& line) {
    std::vector<std::string> commands = Helpers::split(line, ' ');
    if (Helpers::is_prefix(line, "continue")) {
        Debugger::continue_execution();
    } else {
        std::cerr << "Unknown command\n";
    }
}
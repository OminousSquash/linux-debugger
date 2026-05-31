#include <iostream>
#include "linenoise.h"
#include <sys/ptrace.h>
#include <sys/wait.h>
#include "helpers.hpp"
class Debugger {
    public:
    Debugger(std::string prog_name, pid_t pid) : 
        m_prog_name(std::move(prog_name)), 
        m_pid(pid) {}
    
    void run();

    void continue_execution();

    void handle_command(const std::string& line);
        
    private:
    std::string m_prog_name;
    pid_t m_pid;
};
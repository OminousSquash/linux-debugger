#include <iostream>
#include <unistd.h>
#include <stdlib.h>
#include <sys/ptrace.h>
#include "headers/debugger.hpp"


int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Program name is not specified\n";
        return 1;
    }
    auto prog_name = argv[1];
    pid_t pid = fork();
    if (pid == 0) {
        // child process
        ptrace(PTRACE_TRACEME, 0, NULL, NULL);
        execl(prog_name, prog_name, NULL);
    } else {
        Debugger dbg{prog_name, pid};
        dbg.run();
    }
}

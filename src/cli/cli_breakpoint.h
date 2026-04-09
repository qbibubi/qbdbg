#pragma once

#ifndef CLI_BREAKPOINT_H
#define CLI_BREAKPOINT_H

#include "cli.h"

// This function accepts function names passed as input: `bp main` -> looks for main function within the process -> gets pointer -> sets bp
void cli_set_breakpoint(dbg_t* dbg, const user_input_t* input);

#endif // CLI_BREAKPOINT_H

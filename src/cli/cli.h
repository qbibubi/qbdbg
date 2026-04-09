#pragma once

#ifndef CLI_H
#define CLI_H

#include "../fwd.h"

#include <assert.h>
#include <errno.h>
#include <stdio.h>
#include <readline/history.h>
#include <readline/readline.h>
#include <stdlib.h>

#define QBDBG_FMT "qbdbg> "
#define QBDBG_HISTORY ".qbdbg_history"
#define ERROR_FMT "error: %s\n"

typedef struct user_input_t
{
    const char* name;
    char** argv;
    size_t argc;
} user_input_t;

typedef struct
{
    const char* name;
    void (*handler)(dbg_t* dbg, const user_input_t* input);
} command_t;

void dispatch_command(dbg_t* dbg, char* line);

#endif // CLI_H

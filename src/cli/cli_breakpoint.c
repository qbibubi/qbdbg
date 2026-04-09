#include "cli_breakpoint.h"

#include "../dbg/dbg_breakpoint.h"

#include <limits.h>
#include <stdbool.h>
#include <stdio.h>

/**
 * @brief Parses an address provided by the user in a command
 *
 *        There are few issues that are not yet addressed:
 *
 *        1) Octal ambiguity - when a user makes a mistake with writing `01000`
 * instead of `0x100` the base of the number is in octal base (due to C
 * shenanigans of course 0 is a prefix for octal base such as 0x is a prefix for
 * hex)
 *
 * @param str pointer to a string representing an address
 * @param out pointer to an output unsigned long address variable
 * @returns true on success; false otherwise;
 */
static bool parse_address(const char* str, unsigned long* out)
{
    if (str == 0 || *str == '\0')
    {
        return false;
    }

    char* end = NULL;
    errno = 0;
    const unsigned long address = strtoul(str, &end, 0);
    if (errno == ERANGE)
    {
        return false;
    }

    if (end == str)
    {
        return false;
    }

    if (*end == '\0')
    {
        *out = address;
        return true;
    }

    return false;
}

typedef struct
{
    unsigned long start;
    unsigned long end;
    char permissions[5];
} mapped_range_t;

typedef enum
{
    READABLE,
    WRITEABLE,
    EXECUTABLE,
} mapped_range_permission_t;

static bool parse_addr(const pid_t pid, unsigned long address)
{
    char maps_path[PATH_MAX] = { '\0' };
    snprintf(maps_path, sizeof(maps_path), "/proc/%d/maps", pid);
    if (*maps_path == '\0')
    {
        return false;
    }

    FILE* maps = fopen(maps_path, "r");
    if (maps == NULL)
    {
        return false;
    }

    char line[PATH_MAX] = { '\0' };
    while (fgets(line, sizeof(line), maps) != NULL)
    {
        mapped_range_t range;

        if (sscanf(line, "%lx-%lx %4s", &range.start, &range.end, range.permissions) != 3)
        {
            continue;
        }

        const bool is_address_in_range = (address < range.start && address >= range.end);
        const bool is_executable = (range.permissions[EXECUTABLE] == 'x');
        if (is_address_in_range && is_executable)
        {
            printf("%lx -> %lx | permissions: %4s\n", range.start, range.end, range.permissions);
            fclose(maps);
            return true;
        }
    }

    fclose(maps);
    return false;
}

/**
 * Check if an argument is a function string -> check against DBG symbols? ->
 * That means we need to have debug symbols somehow
 *      -> How does that shit work on Linux
 */
void cli_set_breakpoint(dbg_t* dbg, const user_input_t* input)
{
    assert(dbg != NULL);
    assert(input != NULL);

    if (input->argc == 0)
    {
        return;
    }

    for (size_t i = 0; i < input->argc; ++i)
    {
        unsigned long address;

        if (!parse_address(input->argv[i], &address))
        {
            parse_addr(dbg->pid, address);
            // @TODO: check if the argument is not a function name => only then we can
            // continue if it really is a mistake
            // @TODO: check if an address is in the paged memory pool of the process
            continue;
        }

        if (address == 0UL)
        {
            continue;
        }

        const dbg_result_t result = dbg_set_breakpoint(dbg, address);
        const char* message = dbg_result_str(result);
        if (message)
        {
            fprintf(stderr, ERROR_FMT, message);
        }
    }
}

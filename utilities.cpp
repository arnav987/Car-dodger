#include "utilities.h"
#include "splashkit.h"

int read_integer(string prompt)
{
    write(prompt);
    return convert_to_integer(read_line());
}

double read_double(string prompt)
{
    write(prompt);
    return convert_to_double(read_line());
}

string read_string(string prompt)
{
    write(prompt);
    return read_line();
}
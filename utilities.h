#ifndef UTILITIES_H
#define UTILITIES_H

#include "splashkit.h"
#include <string>
using std::to_string;

/**
 * Read an integer from the user with a prompt
 */
int read_integer(string prompt);

/**
 * Read a double from the user with a prompt
 */
double read_double(string prompt);

/**
 * Read a string from the user with a prompt
 */
string read_string(string prompt);

#endif
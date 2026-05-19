# logutils.h

C login simplified.

## Example

```c
#include "logutils.h"

int main(void)
{
	// Log anything except structs with log()
	int score = 100;
	log(score);
	
	// Log structs
	struct {int x;} example;
	logstruct(&example);

	return 0;
}
```


## Overview

`logutils.h` provides macros to extract variable names, evaluate their types, and print their values to standard output. Macros suffixed with `at` prepend the source file name and line number to the output.

## API Reference

### log(a)
Evaluates `a`, determines its type using C11 `_Generic`, and prints its name and value. Supports standard integer types, floats, doubles, strings, and pointers.


### logstruct(p)
Uses Clang's `__builtin_dump_struct` to print the name of the pointer `p` and dump the formatted contents of the struct it points to.


### logtime()
Prints the current system time using `ctime`.


### logerrno()
Prints the current state of `errno` as both an integer and its corresponding human-readable string.


### logenv(a)
Looks up the environment variable `a` via `getenv` and prints its name and resulting value.


### logwd()
Prints the current working directory.



## Compatibility

* `log` / `logat`: Requires C11 `_Generic` support.
* `logstruct` / `logstructat`: Requires Clang compiler extensions.

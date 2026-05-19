#pragma once

#include <errno.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

static inline void log_prefix(const char *file, int line)
{
	if (file)
		printf("[%s:%d] ", file, line);
}


static inline void log_i64(const char *file, int line, const char *name, int64_t value)
{
	log_prefix(file, line);
	printf("%s: %lld\n", name, (long long)value);
}


static inline void log_u64(const char *file, int line, const char *name, uint64_t value)
{
	log_prefix(file, line);
	printf("%s: %llu\n", name, (unsigned long long)value);
}


static inline void log_f64(const char *file, int line, const char *name, double value)
{
	log_prefix(file, line);
	printf("%s: %.2f\n", name, value);
}


static inline void log_ld(const char *file, int line, const char *name, long double value)
{
	log_prefix(file, line);
	printf("%s: %.2Lf\n", name, value);
}


static inline void log_str(const char *file, int line, const char *name, const char *value)
{
	log_prefix(file, line);
	printf("%s: \"%s\"\n", name, value ? value : "(null)");
}


static inline void log_ptr(const char *file, int line, const char *name, const volatile void *value)
{
	log_prefix(file, line);
	printf("%s: %p\n", name, (void *)(uintptr_t)value);
}


static inline void log_time(const char *file, int line)
{
	time_t now = time(0);
	char *text = ctime(&now);

	log_prefix(file, line);

	if (!text) {
		printf("time: <unavailable>\n");
		return;
	}

	printf("time: %.24s\n", text);
}


static inline void log_errno(const char *file, int line)
{
	int error = errno;

	log_prefix(file, line);
	printf("errno: %s (%i)\n", strerror(error), error);
}


static inline void log_env(const char *file, int line, const char *name)
{
	const char *value = getenv(name);

	log_prefix(file, line);
	printf("ENV \"%s\": %s\n", name, value ? value : "(null)");
}


static inline void log_wd(const char *file, int line)
{
	char path[4096];

	log_prefix(file, line);

	if (!getcwd(path, sizeof(path))) {
		printf("cwd: <unavailable>\n");
		return;
	}

	printf("cwd: %s\n", path);
}


#define log_select(a) _Generic((a), \
	_Bool: log_u64, \
	char: log_i64, \
	signed char: log_i64, \
	short: log_i64, \
	int: log_i64, \
	long: log_i64, \
	long long: log_i64, \
	unsigned char: log_u64, \
	unsigned short: log_u64, \
	unsigned int: log_u64, \
	unsigned long: log_u64, \
	unsigned long long: log_u64, \
	float: log_f64, \
	double: log_f64, \
	long double: log_ld, \
	char *: log_str, \
	const char *: log_str, \
	default: log_ptr)

#define log(a) log_select(a)(0, 0, #a, (a))
#define logat(a) log_select(a)(__FILE__, __LINE__, #a, (a))

#define logstruct(p) \
	do { printf("%s:\n", #p); __builtin_dump_struct((p), &printf); } while (0)

#define logstructat(p) \
	do { printf("[%s:%d] %s:\n", __FILE__, __LINE__, #p); \
		__builtin_dump_struct((p), &printf); } while (0)

#define logtime() log_time(0, 0)
#define logtimeat() log_time(__FILE__, __LINE__)

#define logerrno() log_errno(0, 0)
#define logerrnoat() log_errno(__FILE__, __LINE__)

#define logenv(a) log_env(0, 0, (a))
#define logenvat(a) log_env(__FILE__, __LINE__, (a))

#define logwd() log_wd(0, 0)
#define logwdat() log_wd(__FILE__, __LINE__)

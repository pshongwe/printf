#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include "../main.h"

static int failures;

/* Run _printf with stdout redirected to a pipe; copy output into buf. */
#define CAPTURE(buf, ret, ...) do { \
	int p[2], saved; ssize_t n; \
	fflush(stdout); \
	pipe(p); saved = dup(1); dup2(p[1], 1); close(p[1]); \
	(ret) = _printf(__VA_ARGS__); \
	dup2(saved, 1); close(saved); \
	n = read(p[0], buf, sizeof(buf) - 1); \
	buf[n < 0 ? 0 : n] = '\0'; close(p[0]); \
} while (0)

#define CHECK(expected, expected_len, ...) do { \
	char buf[256]; int ret; \
	CAPTURE(buf, ret, __VA_ARGS__); \
	if (strcmp(buf, expected) != 0 || ret != (expected_len)) { \
		printf("FAIL line %d: got \"%s\" (%d), want \"%s\" (%d)\n", \
		       __LINE__, buf, ret, expected, expected_len); \
		failures++; \
	} \
} while (0)

int main(void)
{
	CHECK("hello", 5, "hello");
	CHECK("", 0, "");
	CHECK("a", 1, "%c", 'a');
	CHECK("hi bob", 6, "hi %s", "bob");
	CHECK("(null)", 6, "%s", (char *)NULL);
	CHECK("100%", 4, "100%%");
	CHECK("42", 2, "%d", 42);
	CHECK("-42", 3, "%i", -42);
	CHECK("0", 1, "%d", 0);
	CHECK("-2147483648", 11, "%d", -2147483647 - 1);
	CHECK("2147483647", 10, "%d", 2147483647);
	CHECK("101", 3, "%b", 5);
	CHECK("0", 1, "%b", 0);
	CHECK("cba", 3, "%r", "abc");
	CHECK("Uryyb, Jbeyq!", 13, "%R", "Hello, World!");
	CHECK("%y", 2, "%y");
	CHECK("a1b", 3, "a%db", 1);

	if (_printf(NULL) != -1)
	{
		printf("FAIL: NULL format should return -1\n");
		failures++;
	}
	if (failures == 0)
		printf("All tests passed\n");
	return (failures != 0);
}

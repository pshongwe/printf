#include "main.h"
#include <stdio.h>

/**
* _strchr - finds a char in a string
* @s: string
* @c: char
* Return: pointer to char in string
*/
char *_strchr(char *s, char c)
{
while (*s)
{
if (*s == c)
return (s);
s++;
}

return (NULL);
}

/**
* rot13 - encode string using rot13
* @args: va_list containing the string to be encoded
* Return: count of characters printed
*/
int rot13(va_list args)
{
char *str, *found;
char *input;
char *output;
int i;

str = va_arg(args, char *);
input = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz";
output = "NOPQRSTUVWXYZABCDEFGHIJKLMnopqrstuvwxyzabcdefghijklm";
if (str == NULL)
str = "(null)";

for (i = 0; str[i] != '\0'; i++)
{
found = _strchr(input, str[i]);
if (found)
_putchar(output[found - input]);
else
_putchar(str[i]);
}
return (i);
}

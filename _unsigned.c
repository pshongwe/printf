#include "main.h"

/**
* print_base - Prints an unsigned number in the given base
* @num: number to print
* @base: numeric base (2 to 16)
* @digits: digit characters for the base
* Return: number of characters printed
*/
static int print_base(unsigned int num, unsigned int base, const char *digits)
{
int count;

count = 0;
if (num >= base)
count = print_base(num / base, base, digits);
_putchar(digits[num % base]);
return (count + 1);
}

/**
* print_unsigned - Prints an unsigned decimal number
* @args: Variable argument list containing the number
* Return: number of characters printed
*/
int print_unsigned(va_list args)
{
return (print_base(va_arg(args, unsigned int), 10, "0123456789"));
}

/**
* print_octal - Prints an unsigned number in octal
* @args: Variable argument list containing the number
* Return: number of characters printed
*/
int print_octal(va_list args)
{
return (print_base(va_arg(args, unsigned int), 8, "01234567"));
}

/**
* print_hex - Prints an unsigned number in lowercase hexadecimal
* @args: Variable argument list containing the number
* Return: number of characters printed
*/
int print_hex(va_list args)
{
return (print_base(va_arg(args, unsigned int), 16, "0123456789abcdef"));
}

/**
* print_HEX - Prints an unsigned number in uppercase hexadecimal
* @args: Variable argument list containing the number
* Return: number of characters printed
*/
int print_HEX(va_list args)
{
return (print_base(va_arg(args, unsigned int), 16, "0123456789ABCDEF"));
}
